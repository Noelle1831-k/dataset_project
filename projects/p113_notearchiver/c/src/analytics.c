#include "app.h"

Stats compute_stats(State *state, const char *notebook) {
    Stats stats;
    stats.total = 0;
    stats.archived = 0;
    stats.active = 0;
    stats.average = 0;
    stats.maximum = 0;
    stats.tags = 0;
    int score_sum = 0;
    char unique[MAX_NOTES * MAX_TAGS][NAME_LEN];
    int unique_count = 0;
    Note *items[MAX_NOTES];
    int count = notes_in_notebook(state, notebook, items, MAX_NOTES);
    for (int index = 0; index < count; index += 1) {
        Note *note = items[index];
        stats.total += 1;
        score_sum += note->score;
        if (note->score > stats.maximum) {
            stats.maximum = note->score;
        }
        for (int tag_index = 0; tag_index < note->tag_count; tag_index += 1) {
            const char *tag = note->tags[tag_index];
            int seen = 0;
            for (int prior = 0; prior < unique_count; prior += 1) {
                if (strcmp(unique[prior], tag) == 0) {
                    seen = 1;
                    break;
                }
            }
            if (!seen && unique_count < MAX_NOTES * MAX_TAGS) {
                size_t length = strlen(tag);
                memcpy(unique[unique_count], tag, length);
                unique[unique_count][length] = '\0';
                unique_count += 1;
            }
        }
    }
    stats.archived = count_archived(state, notebook);
    stats.active = count_active(state, notebook);
    if (stats.total > 0) {
        stats.average = score_sum / stats.total;
    }
    stats.tags = unique_count;
    return stats;
}

void format_stats(const Stats *stats, char *output, size_t cap) {
    snprintf(output, cap,
             "OK total=%d arch=%d active=%d avg=%d max=%d tags=%d",
             stats->total, stats->archived, stats->active, stats->average,
             stats->maximum, stats->tags);
}
