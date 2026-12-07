#include "common.h"

static const char *METRICS[] = {"words", "tone", "rhyme", "repeat", "score"};

StatusCode srch_filter(const Registry *registry, const FieldMap *map, FILE *out) {
    const char *allowed[] = {"genre", "theme", "min_words", "max_words"};
    StatusCode status = lex_reject_unknown(map, allowed, 4);
    if (status != ST_OK) return status;
    char genre[8] = "";
    char theme[8] = "";
    status = lex_allowed_arg(map, "genre", GENRES, GENRE_COUNT, false, genre, sizeof(genre));
    if (status != ST_OK) return status;
    status = lex_allowed_arg(map, "theme", THEMES, THEME_COUNT, false, theme, sizeof(theme));
    if (status != ST_OK) return status;
    int64_t minimum = -1;
    int64_t maximum = -1;
    status = lex_int_arg(map, "min_words", 0, 1000, false, -1, &minimum);
    if (status != ST_OK) return status;
    status = lex_int_arg(map, "max_words", 0, 1000, false, -1, &maximum);
    if (status != ST_OK) return status;
    if (minimum >= 0 && maximum >= 0 && minimum > maximum) return ST_BAD_ARG;
    const Song *ordered[MAX_SONGS];
    int ordered_count = reg_ordered(registry, ordered, MAX_SONGS);
    const Song *picked[MAX_SONGS];
    int picked_count = 0;
    for (int i = 0; i < ordered_count; i++) {
        const Song *song = ordered[i];
        if (genre[0] != '\0' && strcmp(song->genre, genre) != 0) continue;
        if (theme[0] != '\0' && strcmp(song->theme, theme) != 0) continue;
        if (minimum >= 0 && song->word_total < minimum) continue;
        if (maximum >= 0 && song->word_total > maximum) continue;
        picked[picked_count++] = song;
    }
    fprintf(out, "OK FILTER count=%d\n", picked_count);
    char line[160];
    for (int i = 0; i < picked_count; i++) {
        met_render_song(picked[i], line, sizeof(line));
        fprintf(out, "%s\n", line);
    }
    return ST_OK;
}

typedef struct {
    const Song *song;
    int64_t value;
} LeaderRow;

static int compare_rows(const void *left, const void *right) {
    const LeaderRow *a = (const LeaderRow *)left;
    const LeaderRow *b = (const LeaderRow *)right;
    if (a->value != b->value) return a->value > b->value ? -1 : 1;
    return strcmp(a->song->sid, b->song->sid);
}

StatusCode srch_leaderboard(const Registry *registry, const FieldMap *map, FILE *out) {
    const char *allowed[] = {"by", "top"};
    StatusCode status = lex_reject_unknown(map, allowed, 2);
    if (status != ST_OK) return status;
    char by[16];
    status = lex_allowed_arg(map, "by", METRICS, 5, true, by, sizeof(by));
    if (status != ST_OK) return status;
    int64_t top = 0;
    status = lex_int_arg(map, "top", 1, 20, true, 0, &top);
    if (status != ST_OK) return status;
    LeaderRow rows[MAX_SONGS];
    int count = 0;
    for (int i = 0; i < registry->count; i++) {
        Stats stats;
        met_calculate(&registry->songs[i], &stats);
        rows[count].song = &registry->songs[i];
        rows[count].value = met_metric_value(&stats, by);
        count++;
    }
    if (count == 0) return ST_EMPTY;
    qsort(rows, (size_t)count, sizeof(LeaderRow), compare_rows);
    int visible = top < count ? (int)top : count;
    fprintf(out, "OK LEADERBOARD by=%s count=%d\n", by, visible);
    for (int i = 0; i < visible; i++) {
        fprintf(out, "RANK pos=%d id=%s value=%lld\n", i + 1, rows[i].song->sid,
                (long long)rows[i].value);
    }
    return ST_OK;
}
