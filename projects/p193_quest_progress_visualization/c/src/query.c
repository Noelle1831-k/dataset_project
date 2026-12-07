#include "app.h"

void progress_bar(char *output, size_t output_size, int percent) {
    int filled = percent / 10;
    if (filled < 0) {
        filled = 0;
    }
    if (filled > 10) {
        filled = 10;
    }
    size_t used = 0;
    output[used] = '[';
    used += 1;
    int index = 0;
    while (index < 10 && used + 2 < output_size) {
        output[used] = index < filled ? '#' : '.';
        used += 1;
        index += 1;
    }
    output[used] = ']';
    used += 1;
    output[used] = '\0';
}

void format_quest(const Quest *quest, char *output, size_t output_size) {
    char bar[16];
    int percent = quest_percent(quest);
    progress_bar(bar, sizeof(bar), percent);
    snprintf(output, output_size, "Q %d %d/%d %d %d %d %s %s",
             quest->qid, quest->progress, quest->target, percent,
             quest->reward, quest->priority, quest_status(quest), bar);
}

bool quest_matches(const Quest *quest, const char *mode) {
    if (strcmp(mode, "all") == 0) {
        return true;
    }
    if (strcmp(mode, "active") == 0) {
        return quest->progress < quest->target;
    }
    if (strcmp(mode, "done") == 0) {
        return quest->progress >= quest->target;
    }
    return false;
}

static int qid_compare(const void *left, const void *right) {
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    if (a->qid < b->qid) {
        return -1;
    }
    if (a->qid > b->qid) {
        return 1;
    }
    return 0;
}

int select_quests(const State *state, const char *mode, Quest *out, int max_out) {
    int chosen = 0;
    int index = 0;
    while (index < state->count && chosen < max_out) {
        if (quest_matches(&state->quests[index], mode)) {
            out[chosen] = state->quests[index];
            chosen += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)chosen, sizeof(Quest), qid_compare);
    return chosen;
}

void render_one(const State *state, int qid, char *output, size_t output_size) {
    const Quest *quest = get_quest_const(state, qid);
    if (quest == NULL) {
        snprintf(output, output_size, "ERR NOT_FOUND");
        return;
    }
    format_quest(quest, output, output_size);
}
