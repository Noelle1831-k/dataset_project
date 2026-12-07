#include "common.h"

static const char *GENRES[] = {"pop", "rock", "hiphop", "jazz", "electronic", "classical"};
static const char *MOODS[] = {"happy", "sad", "energetic", "calm", "focus"};

bool dom_genre(const char *value) {
    size_t index;
    for (index = 0; index < sizeof(GENRES) / sizeof(GENRES[0]); ++index) {
        if (strcmp(value, GENRES[index]) == 0) return true;
    }
    return false;
}

bool dom_mood(const char *value) {
    size_t index;
    for (index = 0; index < sizeof(MOODS) / sizeof(MOODS[0]); ++index) {
        if (strcmp(value, MOODS[index]) == 0) return true;
    }
    return false;
}

static bool dom_identifier(const char *value) {
    size_t index;
    size_t length = strlen(value);
    if (length < 1 || length > 24) return false;
    for (index = 0; index < length; ++index) {
        char character = value[index];
        bool accepted = (character >= 'a' && character <= 'z') ||
                        (character >= 'A' && character <= 'Z') ||
                        (character >= '0' && character <= '9') ||
                        character == '_' || character == '-';
        if (!accepted) return false;
    }
    return true;
}

static bool dom_label(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > 32) return false;
    if (strchr(value, '|') != NULL || strchr(value, '=') != NULL) return false;
    if (strchr(value, ' ') != NULL || strchr(value, '\t') != NULL) return false;
    return true;
}

StatusCode dom_checked(const Song *song) {
    if (!dom_identifier(song->id)) return ST_BAD_ARG;
    if (!dom_label(song->title) || !dom_label(song->artist)) return ST_BAD_ARG;
    if (!dom_genre(song->genre) || !dom_mood(song->mood)) return ST_BAD_ARG;
    if (song->bpm < 40 || song->bpm > 200) return ST_BAD_ARG;
    if (song->duration < 10 || song->duration > 600) return ST_BAD_ARG;
    if (song->energy < 0 || song->energy > 100) return ST_BAD_ARG;
    if (song->rating < 0 || song->rating > 100) return ST_BAD_ARG;
    return ST_OK;
}

StatusCode dom_apply_text(Song *song, const char *field, const char *value) {
    if (strcmp(field, "title") == 0) {
        if (!dom_label(value)) return ST_BAD_ARG;
        strcpy(song->title, value);
    } else if (strcmp(field, "artist") == 0) {
        if (!dom_label(value)) return ST_BAD_ARG;
        strcpy(song->artist, value);
    } else if (strcmp(field, "genre") == 0) {
        if (!dom_genre(value)) return ST_BAD_ARG;
        strcpy(song->genre, value);
    } else if (strcmp(field, "mood") == 0) {
        if (!dom_mood(value)) return ST_BAD_ARG;
        strcpy(song->mood, value);
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_apply_int(Song *song, const char *field, int64_t value) {
    if (strcmp(field, "bpm") == 0) {
        if (value < 40 || value > 200) return ST_BAD_ARG;
        song->bpm = value;
    } else if (strcmp(field, "duration") == 0) {
        if (value < 10 || value > 600) return ST_BAD_ARG;
        song->duration = value;
    } else if (strcmp(field, "energy") == 0) {
        if (value < 0 || value > 100) return ST_BAD_ARG;
        song->energy = value;
    } else if (strcmp(field, "rating") == 0) {
        if (value < 0 || value > 100) return ST_BAD_ARG;
        song->rating = value;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int64_t dom_score(const Song *song) {
    int64_t gap = song->bpm - 120;
    if (gap < 0) gap = -gap;
    return song->rating * 3 + song->energy + (100 - gap);
}

void dom_row(const Song *song, char *out, size_t capacity) {
    snprintf(out, capacity, "%s %s %s %s %s %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64,
             song->id, song->title, song->artist, song->genre, song->mood,
             song->bpm, song->duration, song->energy, song->rating);
}
