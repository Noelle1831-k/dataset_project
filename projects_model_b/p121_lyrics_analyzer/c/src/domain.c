#include "common.h"

static const char *dom_genres[] = {
    "pop", "rock", "rap", "folk", "jazz", "electronic", "classical", "metal"
};

static bool dom_ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9');
}

bool dom_valid_id(const char *text) {
    size_t i;
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (i = 0; i < length; i++) {
        char ch = text[i];
        if (!dom_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool dom_valid_title(const char *text) {
    size_t i;
    size_t length = strlen(text);
    if (length < 1 || length > 40) {
        return false;
    }
    for (i = 0; i < length; i++) {
        if ((unsigned char)text[i] < 33) {
            return false;
        }
    }
    return true;
}

bool dom_valid_genre(const char *text) {
    size_t i;
    for (i = 0; i < sizeof dom_genres / sizeof dom_genres[0]; i++) {
        if (strcmp(text, dom_genres[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_status(const char *text) {
    return strcmp(text, "ACTIVE") == 0 || strcmp(text, "ARCHIVED") == 0;
}

bool dom_valid_bpm(int64_t bpm) {
    return bpm >= 20 && bpm <= 300;
}

bool dom_song_init(Song *song, const char *sid, const char *title,
                   const char *genre, int64_t bpm) {
    memset(song, 0, sizeof *song);
    lex_trim_copy(song->id, sizeof song->id, sid);
    lex_trim_copy(song->title, sizeof song->title, title);
    lex_trim_copy(song->genre, sizeof song->genre, genre);
    song->bpm = (int)bpm;
    lex_trim_copy(song->status, sizeof song->status, "ACTIVE");
    song->freq = NULL;
    song->nfreq = 0;
    song->freq_cap = 0;
    return true;
}

void dom_song_free(Song *song) {
    free(song->freq);
    song->freq = NULL;
    song->nfreq = 0;
    song->freq_cap = 0;
}

bool dom_song_copy(Song *dst, const Song *src) {
    size_t i;
    *dst = *src;
    dst->freq = NULL;
    dst->nfreq = 0;
    dst->freq_cap = 0;
    if (src->nfreq == 0) {
        return true;
    }
    dst->freq = (WordCount *)malloc(src->nfreq * sizeof(WordCount));
    if (dst->freq == NULL) {
        return false;
    }
    for (i = 0; i < src->nfreq; i++) {
        dst->freq[i] = src->freq[i];
    }
    dst->nfreq = src->nfreq;
    dst->freq_cap = src->nfreq;
    return true;
}

static bool dom_bump_word(Song *song, const char *word) {
    size_t i;
    for (i = 0; i < song->nfreq; i++) {
        if (strcmp(song->freq[i].word, word) == 0) {
            song->freq[i].count++;
            return true;
        }
    }
    if (song->nfreq == song->freq_cap) {
        size_t next = song->freq_cap == 0 ? 4 : song->freq_cap * 2;
        WordCount *grown = (WordCount *)realloc(song->freq, next * sizeof(WordCount));
        if (grown == NULL) {
            return false;
        }
        song->freq = grown;
        song->freq_cap = next;
    }
    lex_trim_copy(song->freq[song->nfreq].word, MAX_WORD, word);
    song->freq[song->nfreq].count = 1;
    song->nfreq++;
    return true;
}

bool dom_append_line(Song *song, char (*tokens)[MAX_WORD], int count,
                     int64_t letters) {
    int i;
    const char *last;
    char suffix[8];
    size_t last_len;
    if (count <= 0) {
        return false;
    }
    song->lines++;
    song->words += count;
    song->letters += letters;
    for (i = 0; i < count; i++) {
        if (!dom_bump_word(song, tokens[i])) {
            return false;
        }
        if (strcmp(tokens[i], "love") == 0 || strcmp(tokens[i], "joy") == 0 ||
            strcmp(tokens[i], "light") == 0 || strcmp(tokens[i], "smile") == 0 ||
            strcmp(tokens[i], "dream") == 0 || strcmp(tokens[i], "bright") == 0 ||
            strcmp(tokens[i], "warm") == 0 || strcmp(tokens[i], "free") == 0 ||
            strcmp(tokens[i], "hope") == 0 || strcmp(tokens[i], "sun") == 0 ||
            strcmp(tokens[i], "gold") == 0 || strcmp(tokens[i], "shine") == 0) {
            song->pos++;
        } else if (strcmp(tokens[i], "pain") == 0 || strcmp(tokens[i], "cry") == 0 ||
                   strcmp(tokens[i], "cold") == 0 || strcmp(tokens[i], "dark") == 0 ||
                   strcmp(tokens[i], "lost") == 0 || strcmp(tokens[i], "fear") == 0 ||
                   strcmp(tokens[i], "hate") == 0 || strcmp(tokens[i], "break") == 0 ||
                   strcmp(tokens[i], "alone") == 0 || strcmp(tokens[i], "rain") == 0 ||
                   strcmp(tokens[i], "shadow") == 0) {
            song->neg++;
        }
    }
    last = tokens[count - 1];
    last_len = strlen(last);
    if (last_len >= 2) {
        suffix[0] = last[last_len - 2];
        suffix[1] = last[last_len - 1];
        suffix[2] = '\0';
    } else {
        lex_trim_copy(suffix, sizeof suffix, last);
    }
    if (song->suffix[0] != '\0' && strcmp(suffix, song->suffix) == 0) {
        song->rhymes++;
    }
    lex_trim_copy(song->suffix, sizeof song->suffix, suffix);
    return true;
}
