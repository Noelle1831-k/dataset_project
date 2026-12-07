#include "common.h"

typedef struct {
    bool has_genre;
    bool has_mood;
    bool has_min_rating;
    bool has_max_bpm;
    bool has_limit;
    char genre[SONG_TAG_CAP];
    char mood[SONG_TAG_CAP];
    char sort[SONG_TAG_CAP];
    char order[8];
    int64_t min_rating;
    int64_t max_bpm;
    int64_t limit;
} Predicate;

static StatusCode parse_filter(const LexLine *line, Predicate *predicate) {
    const char *ALLOWED[] = {"genre", "mood", "min_rating", "max_bpm", "sort", "order", "limit"};
    StatusCode status = lex_enforce(line, ALLOWED, 7, NULL, 0);
    if (status != ST_OK) return status;
    memset(predicate, 0, sizeof(*predicate));
    snprintf(predicate->sort, sizeof(predicate->sort), "id");
    snprintf(predicate->order, sizeof(predicate->order), "asc");
    if (lex_has(line, "genre")) {
        status = lex_text(line, "genre", true, predicate->genre, sizeof(predicate->genre));
        if (status != ST_OK || !dom_genre(predicate->genre)) return ST_BAD_ARG;
        predicate->has_genre = true;
    }
    if (lex_has(line, "mood")) {
        status = lex_text(line, "mood", true, predicate->mood, sizeof(predicate->mood));
        if (status != ST_OK || !dom_mood(predicate->mood)) return ST_BAD_ARG;
        predicate->has_mood = true;
    }
    if (lex_has(line, "min_rating")) {
        status = lex_int(line, "min_rating", 0, 100, true, &predicate->min_rating);
        if (status != ST_OK) return status;
        predicate->has_min_rating = true;
    }
    if (lex_has(line, "max_bpm")) {
        status = lex_int(line, "max_bpm", 40, 200, true, &predicate->max_bpm);
        if (status != ST_OK) return status;
        predicate->has_max_bpm = true;
    }
    if (lex_has(line, "limit")) {
        status = lex_int(line, "limit", 1, 1000, true, &predicate->limit);
        if (status != ST_OK) return status;
        predicate->has_limit = true;
    }
    if (lex_has(line, "sort")) {
        status = lex_text(line, "sort", true, predicate->sort, sizeof(predicate->sort));
        if (status != ST_OK) return status;
    }
    if (lex_has(line, "order")) {
        status = lex_text(line, "order", true, predicate->order, sizeof(predicate->order));
        if (status != ST_OK) return status;
    }
    if (strcmp(predicate->sort, "id") != 0 && strcmp(predicate->sort, "bpm") != 0 &&
        strcmp(predicate->sort, "rating") != 0 && strcmp(predicate->sort, "duration") != 0 &&
        strcmp(predicate->sort, "title") != 0) return ST_BAD_ARG;
    if (strcmp(predicate->order, "asc") != 0 && strcmp(predicate->order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static bool filter_match(const Song *song, const Predicate *predicate) {
    if (predicate->has_genre && strcmp(song->genre, predicate->genre) != 0) return false;
    if (predicate->has_mood && strcmp(song->mood, predicate->mood) != 0) return false;
    if (predicate->has_min_rating && song->rating < predicate->min_rating) return false;
    if (predicate->has_max_bpm && song->bpm > predicate->max_bpm) return false;
    return true;
}

static int compare_field(const Song *left, const Song *right, const char *field) {
    int compared;
    if (strcmp(field, "id") == 0) return strcmp(left->id, right->id);
    if (strcmp(field, "title") == 0) return strcmp(left->title, right->title);
    if (strcmp(field, "bpm") == 0) compared = left->bpm < right->bpm ? -1 : left->bpm > right->bpm;
    else if (strcmp(field, "rating") == 0) compared = left->rating < right->rating ? -1 : left->rating > right->rating;
    else compared = left->duration < right->duration ? -1 : left->duration > right->duration;
    return compared;
}

static int before(const Song *left, const Song *right, const Predicate *predicate) {
    int compared = compare_field(left, right, predicate->sort);
    if (strcmp(predicate->order, "desc") == 0) compared = -compared;
    if (compared != 0) return compared < 0;
    return strcmp(left->id, right->id) < 0;
}

static bool playlist_before(const Song *left, const Song *right) {
    int64_t a = dom_score(left) * 1000 / left->duration;
    int64_t b = dom_score(right) * 1000 / right->duration;
    if (a != b) return a > b;
    if (dom_score(left) != dom_score(right)) return dom_score(left) > dom_score(right);
    if (left->duration != right->duration) return left->duration < right->duration;
    return strcmp(left->id, right->id) < 0;
}

static void insert_sort(Song *songs, int count) {
    int index;
    for (index = 1; index < count; ++index) {
        Song key = songs[index];
        int position = index - 1;
        while (position >= 0 && playlist_before(&key, &songs[position])) {
            songs[position + 1] = songs[position];
            position -= 1;
        }
        songs[position + 1] = key;
    }
}

StatusCode srch_filter(const Registry *registry, const LexLine *line, FILE *out) {
    Predicate predicate;
    Song songs[REG_CAP];
    int count;
    int index;
    StatusCode status = parse_filter(line, &predicate);
    if (status != ST_OK) return status;
    count = reg_collect(registry, songs, REG_CAP);
    int kept = 0;
    for (index = 0; index < count; ++index) {
        if (filter_match(&songs[index], &predicate)) songs[kept++] = songs[index];
    }
    count = kept;
    for (index = 1; index < count; ++index) {
        Song key = songs[index];
        int position = index - 1;
        while (position >= 0 && before(&key, &songs[position], &predicate)) {
            songs[position + 1] = songs[position];
            position -= 1;
        }
        songs[position + 1] = key;
    }
    if (predicate.has_limit && count > predicate.limit) count = (int)predicate.limit;
    fprintf(out, "FILTER count=%d\n", count);
    for (index = 0; index < count; ++index) {
        char row[512];
        dom_row(&songs[index], row, sizeof(row));
        fprintf(out, "SONG %s\n", row);
    }
    return ST_OK;
}

StatusCode srch_playlist(const Registry *registry, const LexLine *line, FILE *out) {
    const char *ALLOWED[] = {"mood", "genre", "minutes"};
    char mood[SONG_TAG_CAP];
    char genre[SONG_TAG_CAP];
    int64_t minutes;
    int64_t used = 0;
    int64_t total = 0;
    Song songs[REG_CAP];
    Song chosen[REG_CAP];
    int count;
    int chosen_count = 0;
    int index;
    StatusCode status = lex_enforce(line, ALLOWED, 3, ALLOWED, 3);
    if (status != ST_OK) return status;
    status = lex_text(line, "mood", true, mood, sizeof(mood));
    if (status == ST_OK) status = lex_text(line, "genre", true, genre, sizeof(genre));
    if (status == ST_OK) status = lex_int(line, "minutes", 1, 600, true, &minutes);
    if (status != ST_OK) return status;
    if (strcmp(mood, "ANY") != 0 && !dom_mood(mood)) return ST_BAD_ARG;
    if (strcmp(genre, "ANY") != 0 && !dom_genre(genre)) return ST_BAD_ARG;
    count = reg_collect(registry, songs, REG_CAP);
    int kept = 0;
    for (index = 0; index < count; ++index) {
        if (strcmp(mood, "ANY") != 0 && strcmp(songs[index].mood, mood) != 0) continue;
        if (strcmp(genre, "ANY") != 0 && strcmp(songs[index].genre, genre) != 0) continue;
        songs[kept++] = songs[index];
    }
    insert_sort(songs, kept);
    for (index = 0; index < kept; ++index) {
        if (used + songs[index].duration > minutes * 60) continue;
        chosen[chosen_count++] = songs[index];
        used += songs[index].duration;
        total += dom_score(&songs[index]);
    }
    fprintf(out, "PLAYLIST count=%d total_duration=%" PRId64 " total_score=%" PRId64 "\n",
            chosen_count, used, total);
    for (index = 0; index < chosen_count; ++index) {
        fprintf(out, "PICK %d %s %s %" PRId64 " %" PRId64 "\n", index + 1,
                chosen[index].id, chosen[index].title, chosen[index].duration,
                dom_score(&chosen[index]));
    }
    return ST_OK;
}
