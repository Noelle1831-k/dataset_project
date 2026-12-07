#include "common.h"

typedef struct {
    Note note;
    int64_t score;
} RankRow;

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    return strcmp(left->note.id, right->note.id);
}

void met_summarize(Note notes[], int count, Summary *summary) {
    memset(summary, 0, sizeof(Summary));
    if (count == 0) {
        return;
    }
    int64_t values[MAX_NOTES];
    int64_t total = 0;
    for (int index = 0; index < count; index += 1) {
        values[index] = notes[index].words;
        total += notes[index].words;
    }
    for (int index = 1; index < count; index += 1) {
        int64_t key = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > key) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = key;
    }
    summary->count = count;
    summary->average = total / count;
    summary->median = values[(count - 1) / 2];
    int64_t rank = (9LL * count + 9) / 10;
    summary->p90 = values[rank - 1];
}

void met_note_row(Registry *registry, Note *note, char output[LINE_CAP]) {
    int outgoing = 0;
    int incoming = 0;
    reg_degrees(registry, note->id, &outgoing, &incoming);
    int64_t score = dom_score(note, outgoing, incoming);
    snprintf(output, LINE_CAP,
             "NOTE id=%s title=%s color=%s priority=%d words=%d score=%" PRId64
             " out=%d in=%d",
             note->id, note->title, note->color, note->priority, note->words,
             score, outgoing, incoming);
}

StatusCode met_inspect(Registry *registry, const char *ident, OutputLine *line) {
    Note *note = reg_find_active(registry, ident);
    if (note == NULL) {
        err_set("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Note active[MAX_NOTES];
    int count = reg_active_notes(registry, active);
    RankRow ranked[MAX_NOTES];
    for (int index = 0; index < count; index += 1) {
        ranked[index].note = active[index];
        int outgoing = 0;
        int incoming = 0;
        reg_degrees(registry, active[index].id, &outgoing, &incoming);
        ranked[index].score = dom_score(&active[index], outgoing, incoming);
    }
    qsort(ranked, (size_t)count, sizeof(RankRow), rank_compare);
    int rank = 1;
    for (int index = 0; index < count; index += 1) {
        if (strcmp(ranked[index].note.id, ident) == 0) {
            rank = index + 1;
            break;
        }
    }
    int less_or_equal = 0;
    for (int index = 0; index < count; index += 1) {
        if (active[index].words <= note->words) {
            less_or_equal += 1;
        }
    }
    int percent = less_or_equal * 100 / count;
    int outgoing = 0;
    int incoming = 0;
    reg_degrees(registry, ident, &outgoing, &incoming);
    int64_t score = dom_score(note, outgoing, incoming);
    snprintf(line->text, LINE_CAP,
             "OK INSPECT id=%s title=%s color=%s priority=%d words=%d score=%" PRId64
             " out=%d in=%d rank=%d pct=%d",
             ident, note->title, note->color, note->priority, note->words,
             score, outgoing, incoming, rank, percent);
    return ST_OK;
}
