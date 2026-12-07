#include "common.h"

const char *const GENRES[] = {"pop", "rock", "folk", "rap", "jazz"};
const int GENRE_COUNT = 5;
const char *const THEMES[] = {"love", "loss", "hope", "city", "nature", "time"};
const int THEME_COUNT = 6;

static StatusCode parse_lyrics(const char *raw, Song *song) {
    size_t length = strlen(raw);
    if (length == 0 || length > MAX_LYRIC_CHARS) return ST_BAD_ARG;
    char buffer[MAX_LYRIC_CHARS + 1];
    strcpy(buffer, raw);
    char *cursor = buffer;
    song->line_count = 0;
    song->word_total = 0;
    while (true) {
        char *slash = strchr(cursor, '/');
        if (slash != NULL) *slash = '\0';
        if (cursor[0] == '\0' || song->line_count >= MAX_LINES) return ST_BAD_ARG;
        char *word_ptr = cursor;
        int word_count = 0;
        while (true) {
            char *plus = strchr(word_ptr, '+');
            if (plus != NULL) *plus = '\0';
            size_t word_len = strlen(word_ptr);
            if (word_len == 0 || word_len > MAX_WORD_LEN || word_count >= MAX_WORDS) return ST_BAD_ARG;
            for (size_t i = 0; i < word_len; i++) {
                char ch = word_ptr[i];
                if (ch >= 'A' && ch <= 'Z') ch = (char)(ch - 'A' + 'a');
                bool letter = (ch >= 'a' && ch <= 'z');
                if (!letter && ch != '\'') return ST_BAD_ARG;
                song->words[song->line_count][word_count][i] = ch;
            }
            song->words[song->line_count][word_count][word_len] = '\0';
            word_count++;
            if (plus == NULL) break;
            word_ptr = plus + 1;
        }
        song->word_count[song->line_count] = word_count;
        song->word_total += word_count;
        song->line_count++;
        if (slash == NULL) break;
        cursor = slash + 1;
    }
    return ST_OK;
}

StatusCode dom_build(const FieldMap *map, Song *song, const Song *base) {
    StatusCode status;
    if (base == NULL) {
        memset(song, 0, sizeof(Song));
        status = lex_text_arg(map, "id", true, MAX_ID_LEN, song->sid, sizeof(song->sid));
        if (status != ST_OK) return status;
        status = lex_text_arg(map, "title", true, MAX_TEXT_LEN, song->title, sizeof(song->title));
        if (status != ST_OK) return status;
        status = lex_text_arg(map, "artist", true, MAX_TEXT_LEN, song->artist, sizeof(song->artist));
        if (status != ST_OK) return status;
        status = lex_allowed_arg(map, "genre", GENRES, GENRE_COUNT, true, song->genre, sizeof(song->genre));
        if (status != ST_OK) return status;
        int64_t bpm = 0;
        status = lex_int_arg(map, "bpm", 40, 220, true, 0, &bpm);
        if (status != ST_OK) return status;
        song->bpm = (int)bpm;
        status = lex_allowed_arg(map, "theme", THEMES, THEME_COUNT, true, song->theme, sizeof(song->theme));
        if (status != ST_OK) return status;
        const char *lyrics = "";
        for (int i = 0; i < map->count; i++) {
            if (strcmp(map->items[i].key, "lyrics") == 0) lyrics = map->items[i].value;
        }
        return parse_lyrics(lyrics, song);
    }
    dom_clone(song, base);
    bool has_genre = false;
    bool has_theme = false;
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->items[i].key, "genre") == 0) has_genre = true;
        if (strcmp(map->items[i].key, "theme") == 0) has_theme = true;
    }
    if (lex_text_arg(map, "title", false, MAX_TEXT_LEN, song->title, sizeof(song->title)) == ST_BAD_ARG) return ST_BAD_ARG;
    if (lex_text_arg(map, "artist", false, MAX_TEXT_LEN, song->artist, sizeof(song->artist)) == ST_BAD_ARG) return ST_BAD_ARG;
    if (has_genre && lex_allowed_arg(map, "genre", GENRES, GENRE_COUNT, false, song->genre, sizeof(song->genre)) == ST_BAD_ARG) return ST_BAD_ARG;
    int64_t bpm = base->bpm;
    if (lex_int_arg(map, "bpm", 40, 220, false, base->bpm, &bpm) == ST_BAD_ARG) return ST_BAD_ARG;
    song->bpm = (int)bpm;
    if (has_theme && lex_allowed_arg(map, "theme", THEMES, THEME_COUNT, false, song->theme, sizeof(song->theme)) == ST_BAD_ARG) return ST_BAD_ARG;
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->items[i].key, "lyrics") == 0) return parse_lyrics(map->items[i].value, song);
    }
    return ST_OK;
}

void dom_clone(Song *dst, const Song *src) {
    memcpy(dst, src, sizeof(Song));
}

int64_t dom_word_chars(const Song *song) {
    int64_t total = 0;
    for (int line = 0; line < song->line_count; line++) {
        for (int word = 0; word < song->word_count[line]; word++) {
            total += (int64_t)strlen(song->words[line][word]);
        }
    }
    return total;
}
