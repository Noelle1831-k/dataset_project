#include "common.h"

static bool met_rank_before(const MetricRow *rows, int left, int right) {
    if (rows[left].score != rows[right].score) {
        return rows[left].score > rows[right].score;
    }
    return strcmp(rows[left].id, rows[right].id) < 0;
}

void met_build_rows(const Registry *registry, MetricRow *rows, int *count) {
    char previous = '\0';
    *count = registry->count;
    for (int index = 0; index < registry->count; index += 1) {
        const Chord *chord = &registry->items[index];
        snprintf(rows[index].id, sizeof(rows[index].id), "%s", chord->id);
        rows[index].tension = dom_tension(chord->quality);
        rows[index].beats = chord->beats;
        rows[index].score = dom_score(chord->root, chord->quality, chord->beats, previous);
        previous = chord->root;
    }
}

void met_render(const MetricRow *rows, int count, Output *out) {
    int64_t total_tension = 0;
    int64_t total_beats = 0;
    int64_t total_complexity = 0;
    for (int index = 0; index < count; index += 1) {
        total_tension += rows[index].tension;
        total_beats += rows[index].beats;
        total_complexity += rows[index].score;
    }
    int64_t average = count > 0 ? total_tension / count : 0;
    int64_t scores[MAX_CHORDS];
    for (int index = 0; index < count; index += 1) {
        scores[index] = rows[index].score;
    }
    for (int index = 1; index < count; index += 1) {
        int64_t key = scores[index];
        int position = index - 1;
        while (position >= 0 && key < scores[position]) {
            scores[position + 1] = scores[position];
            position -= 1;
        }
        scores[position + 1] = key;
    }
    int64_t median = count > 0 ? scores[count / 2] : 0;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "COUNT %d", count);
    out_add(out, line);
    snprintf(line, sizeof(line), "BEATS %" PRId64, total_beats);
    out_add(out, line);
    snprintf(line, sizeof(line), "AVG_TENSION %" PRId64, average);
    out_add(out, line);
    snprintf(line, sizeof(line), "TOTAL_COMPLEXITY %" PRId64, total_complexity);
    out_add(out, line);
    snprintf(line, sizeof(line), "MEDIAN_COMPLEXITY %" PRId64, median);
    out_add(out, line);
    if (count == 0) {
        out_add(out, "TOP NONE");
        return;
    }
    int ranked[MAX_CHORDS];
    for (int index = 0; index < count; index += 1) {
        ranked[index] = index;
    }
    for (int index = 1; index < count; index += 1) {
        int key = ranked[index];
        int position = index - 1;
        while (position >= 0 && met_rank_before(rows, key, ranked[position])) {
            ranked[position + 1] = ranked[position];
            position -= 1;
        }
        ranked[position + 1] = key;
    }
    int top = count < 3 ? count : 3;
    for (int rank = 0; rank < top; rank += 1) {
        const MetricRow *row = &rows[ranked[rank]];
        snprintf(line, sizeof(line), "TOP %d %s %" PRId64, rank + 1, row->id, row->score);
        out_add(out, line);
    }
}
