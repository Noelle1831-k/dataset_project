#include "common.h"

static int compare_ranked(const void *left, const void *right) {
    const RankedBook *a = (const RankedBook *)left;
    const RankedBook *b = (const RankedBook *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    if (a->phrases != b->phrases) return a->phrases > b->phrases ? -1 : 1;
    if (a->level != b->level) return a->level > b->level ? -1 : 1;
    return strcmp(a->id, b->id);
}

int srch_leaderboard(const Registry *registry, int top, const char *category,
                     int level, char out[][OUT_LINE_MAX], int max_lines) {
    RankedBook ranked[MAX_BOOKS];
    int64_t scores[MAX_BOOKS];
    int count = 0;
    for (int i = 0; i < registry->count; i++) {
        const Book *book = &registry->books[i];
        if (level != 0 && book->level != level) continue;
        bool match = category == NULL || category[0] == '\0';
        for (int j = 0; j < book->nphrases; j++) {
            if (category != NULL && strcmp(book->phrases[j].category, category) == 0) {
                match = true;
            }
        }
        if (!match) continue;
        int attempts = 0;
        int correct = 0;
        for (int j = 0; j < book->nphrases; j++) {
            attempts += book->phrases[j].attempts;
            correct += book->phrases[j].correct;
        }
        ranked[count].id = book->id;
        ranked[count].score = met_mastery(correct, attempts);
        ranked[count].phrases = book->nphrases;
        ranked[count].level = book->level;
        scores[count] = ranked[count].score;
        count++;
    }
    qsort(ranked, (size_t)count, sizeof(RankedBook), compare_ranked);
    int visible = top < count ? top : count;
    if (visible > max_lines - 1) visible = max_lines - 1;
    for (int i = 0; i < visible; i++) {
        snprintf(out[i], OUT_LINE_MAX, "TOP %d %s mastery=%" PRId64
                 " phrases=%d level=%d", i + 1, ranked[i].id, ranked[i].score,
                 ranked[i].phrases, ranked[i].level);
    }
    met_summary_line(scores, count, out[visible], OUT_LINE_MAX);
    return visible + 1;
}
