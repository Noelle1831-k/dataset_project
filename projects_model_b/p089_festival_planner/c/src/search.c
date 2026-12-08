#include "common.h"

static void lower_copy(char *out, const char *raw, size_t size)
{
    size_t i;
    for (i = 0; raw[i] != '\0' && i + 1 < size; ++i) {
        out[i] = (char) tolower((unsigned char) raw[i]);
    }
    out[i] = '\0';
}

static bool lineup_less(const Registry *reg, int left_index, int right_index, const char *mode)
{
    const Artist *left = &reg->artists[left_index];
    const Artist *right = &reg->artists[right_index];
    if (strcmp(mode, "fee") == 0) {
        if (left->fee != right->fee) return left->fee < right->fee;
    } else if (strcmp(mode, "draw") == 0) {
        if (left->draw != right->draw) return left->draw > right->draw;
    } else if (strcmp(mode, "score") == 0) {
        int64_t left_score = dom_score(left);
        int64_t right_score = dom_score(right);
        if (left_score != right_score) return left_score > right_score;
    } else if (strcmp(left->name, right->name) != 0) {
        return strcmp(left->name, right->name) < 0;
    }
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_print_lineup(const Registry *reg, const ParsedLine *line)
{
    const char *raw_sort = lex_get(line, "sort");
    const char *raw_genre = lex_get(line, "genre");
    char mode[16];
    char genre[16];
    int indices[MAX_ARTISTS];
    int count = 0;
    int i;
    int64_t limit = MAX_ARTISTS;
    int64_t shown;
    if (raw_sort == NULL) {
        strcpy(mode, "name");
    } else {
        lower_copy(mode, raw_sort, sizeof(mode));
    }
    if (strcmp(mode, "name") != 0 && strcmp(mode, "fee") != 0
        && strcmp(mode, "draw") != 0 && strcmp(mode, "score") != 0) {
        return ST_BAD_ARG;
    }
    if (raw_genre != NULL && dom_parse_genre(raw_genre, genre) != ST_OK) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < reg->count; ++i) {
        if (raw_genre == NULL || strcmp(reg->artists[i].genre, genre) == 0) {
            indices[count++] = i;
        }
    }
    for (i = 1; i < count; ++i) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0 && lineup_less(reg, key, indices[j], mode)) {
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = key;
    }
    if (lex_get(line, "limit") != NULL
        && lex_int(line, "limit", 1, MAX_ARTISTS, &limit) != ST_OK) {
        return ST_BAD_ARG;
    }
    printf("LINEUP count=%d\n", count);
    shown = limit < count ? limit : count;
    for (i = 0; i < shown; ++i) {
        const Artist *artist = &reg->artists[indices[i]];
        printf("ROW id=%s name=%s genre=%s fee=%" PRId64 " draw=%" PRId64
               " status=%s score=%" PRId64 "\n",
               artist->id, artist->name, artist->genre, artist->fee, artist->draw,
               artist->active ? "active" : "inactive", dom_score(artist));
    }
    return ST_OK;
}

static bool leader_less(const Registry *reg, int left_index, int right_index)
{
    const Artist *left = &reg->artists[left_index];
    const Artist *right = &reg->artists[right_index];
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score != right_score) return left_score > right_score;
    if (left->draw != right->draw) return left->draw > right->draw;
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_print_leaderboard(const Registry *reg, const ParsedLine *line)
{
    int indices[MAX_ARTISTS];
    int count = 0;
    int i;
    int64_t limit = 10;
    int64_t shown;
    for (i = 0; i < reg->count; ++i) {
        if (reg->artists[i].active) {
            indices[count++] = i;
        }
    }
    for (i = 1; i < count; ++i) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0 && leader_less(reg, key, indices[j])) {
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = key;
    }
    if (lex_get(line, "limit") != NULL
        && lex_int(line, "limit", 1, MAX_ARTISTS, &limit) != ST_OK) {
        return ST_BAD_ARG;
    }
    printf("LEADERBOARD count=%d\n", count);
    shown = limit < count ? limit : count;
    for (i = 0; i < shown; ++i) {
        const Artist *artist = &reg->artists[indices[i]];
        printf("RANK rank=%d id=%s score=%" PRId64 " draw=%" PRId64 " fee=%" PRId64 "\n",
               i + 1, artist->id, dom_score(artist), artist->draw, artist->fee);
    }
    return ST_OK;
}
