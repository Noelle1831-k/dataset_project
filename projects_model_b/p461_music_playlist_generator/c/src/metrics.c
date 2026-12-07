#include "common.h"

typedef struct {
    bool has_genre;
    bool has_mood;
    char genre[SONG_TAG_CAP];
    char mood[SONG_TAG_CAP];
} Scope;

static StatusCode read_scope(const LexLine *line, Scope *scope) {
    const char *ALLOWED[] = {"genre", "mood"};
    StatusCode status = lex_enforce(line, ALLOWED, 2, NULL, 0);
    if (status != ST_OK) return status;
    memset(scope, 0, sizeof(*scope));
    if (lex_has(line, "genre")) {
        status = lex_text(line, "genre", true, scope->genre, sizeof(scope->genre));
        if (status != ST_OK || !dom_genre(scope->genre)) return ST_BAD_ARG;
        scope->has_genre = true;
    }
    if (lex_has(line, "mood")) {
        status = lex_text(line, "mood", true, scope->mood, sizeof(scope->mood));
        if (status != ST_OK || !dom_mood(scope->mood)) return ST_BAD_ARG;
        scope->has_mood = true;
    }
    return ST_OK;
}

static int compare_int64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b;
}

static const char *top_tag(const Song *songs, int count, bool genre) {
    const char *best = "none";
    int best_count = -1;
    int index;
    for (index = 0; index < count; ++index) {
        const char *tag = genre ? songs[index].genre : songs[index].mood;
        int prior;
        int occurrences = 0;
        bool seen = false;
        for (prior = 0; prior < index; ++prior) {
            const char *other = genre ? songs[prior].genre : songs[prior].mood;
            if (strcmp(tag, other) == 0) seen = true;
        }
        if (seen) continue;
        for (prior = 0; prior < count; ++prior) {
            const char *other = genre ? songs[prior].genre : songs[prior].mood;
            if (strcmp(tag, other) == 0) occurrences += 1;
        }
        if (occurrences > best_count ||
            (occurrences == best_count && strcmp(tag, best) < 0)) {
            best = tag;
            best_count = occurrences;
        }
    }
    return best;
}

StatusCode met_report(const Registry *registry, const LexLine *line, FILE *out) {
    Scope scope;
    Song songs[REG_CAP];
    int64_t durations[REG_CAP];
    int64_t ratings[REG_CAP];
    StatusCode status = read_scope(line, &scope);
    int count;
    int kept = 0;
    int index;
    int64_t duration_sum = 0;
    int64_t rating_sum = 0;
    if (status != ST_OK) return status;
    count = reg_collect(registry, songs, REG_CAP);
    for (index = 0; index < count; ++index) {
        if (scope.has_genre && strcmp(songs[index].genre, scope.genre) != 0) continue;
        if (scope.has_mood && strcmp(songs[index].mood, scope.mood) != 0) continue;
        songs[kept] = songs[index];
        durations[kept] = songs[index].duration;
        ratings[kept] = songs[index].rating;
        kept += 1;
    }
    if (kept == 0) return ST_EMPTY;
    qsort(durations, (size_t)kept, sizeof(int64_t), compare_int64);
    qsort(ratings, (size_t)kept, sizeof(int64_t), compare_int64);
    for (index = 0; index < kept; ++index) {
        duration_sum += durations[index];
        rating_sum += ratings[index];
    }
    int64_t mean_duration = duration_sum / kept;
    int64_t avg_rating = rating_sum / kept;
    int64_t median = kept % 2 == 1 ? durations[kept / 2]
        : (durations[kept / 2 - 1] + durations[kept / 2]) / 2;
    int p90_index = (9 * kept + 9) / 10 - 1;
    int outliers = 0;
    for (index = 0; index < kept; ++index) {
        if (ratings[index] > avg_rating + 15) outliers += 1;
    }
    fprintf(out, "REPORT count=%d duration=%" PRId64 " mean_duration=%" PRId64
            " median_duration=%" PRId64 " p90_rating=%" PRId64 " avg_rating=%" PRId64
            " outliers=%d top_genre=%s top_mood=%s\n",
            kept, duration_sum, mean_duration, median, ratings[p90_index], avg_rating,
            outliers, top_tag(songs, kept, true), top_tag(songs, kept, false));
    return ST_OK;
}
