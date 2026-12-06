#include "app.h"

static const char *POSITIVE[] = {
    "love", "light", "sun", "gold", "heart", "dream", "free", "fire", "rise",
    "home", "sing", "grace", "hope", "warm", "bright", "sweet", "shine",
    "alive", "young", "true"
};

static const char *NEGATIVE[] = {
    "cold", "dark", "rain", "pain", "tear", "lost", "dead", "fear", "break",
    "alone", "shadow", "fall", "scream", "hate", "grey", "empty", "ghost",
    "blade", "burn", "torn"
};

static int in_lexicon(const char *word, const char *const *list, int count) {
    int index;
    for (index = 0; index < count; index++) {
        if (strcmp(word, list[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

static int pos_count(void) {
    return (int)(sizeof(POSITIVE) / sizeof(POSITIVE[0]));
}

static int neg_count(void) {
    return (int)(sizeof(NEGATIVE) / sizeof(NEGATIVE[0]));
}

int letter_count(const char *word) {
    int total = 0;
    size_t index;
    for (index = 0; word[index] != '\0'; index++) {
        if (word[index] >= 'a' && word[index] <= 'z') {
            total++;
        }
    }
    return total;
}

int sentiment(const Song *song) {
    int score = 0;
    int index;
    for (index = 0; index < song->nwords; index++) {
        if (in_lexicon(song->words[index], POSITIVE, pos_count())) {
            score += 2;
        } else if (in_lexicon(song->words[index], NEGATIVE, neg_count())) {
            score -= 2;
        }
    }
    return score;
}

const char *theme(const Song *song) {
    int pos = 0;
    int neg = 0;
    int index;
    for (index = 0; index < song->nwords; index++) {
        if (in_lexicon(song->words[index], POSITIVE, pos_count())) {
            pos++;
        } else if (in_lexicon(song->words[index], NEGATIVE, neg_count())) {
            neg++;
        }
    }
    if (pos > neg) {
        return "HOPE";
    }
    if (neg > pos) {
        return "MELANCHOLY";
    }
    if (pos > 0) {
        return "BALANCE";
    }
    return "NEUTRAL";
}

void rhyme_scheme(const Song *song, char *out, int cap) {
    char keys[24][WORD_LEN];
    int key_count = 0;
    int used = 0;
    int line;
    out[0] = '\0';
    for (line = 0; line < song->nlines; line++) {
        int last;
        char letters[WORD_LEN];
        char key[WORD_LEN];
        int length = 0;
        int found = -1;
        int probe;
        const char *word;
        if (used + 1 >= cap || used >= 24) {
            break;
        }
        last = song->line_end[line] - 1;
        if (last < 0 || last >= song->nwords) {
            continue;
        }
        word = song->words[last];
        for (probe = 0; word[probe] != '\0' && length + 1 < WORD_LEN; probe++) {
            char ch = word[probe];
            if (ch >= 'a' && ch <= 'z') {
                letters[length] = ch;
                length++;
            }
        }
        letters[length] = '\0';
        if (length >= 2) {
            key[0] = letters[length - 2];
            key[1] = letters[length - 1];
            key[2] = '\0';
        } else {
            strcpy(key, letters);
        }
        for (probe = 0; probe < key_count; probe++) {
            if (strcmp(keys[probe], key) == 0) {
                found = probe;
                break;
            }
        }
        if (found < 0) {
            found = key_count;
            if (key_count < 24) {
                strcpy(keys[key_count], key);
                key_count++;
            }
        }
        out[used] = (char)('A' + (found % 26));
        used++;
    }
    out[used] = '\0';
}

void longest_word(const Song *song, char *out, int cap) {
    int best_len = -1;
    int index;
    out[0] = '\0';
    for (index = 0; index < song->nwords; index++) {
        int size = letter_count(song->words[index]);
        if (size > best_len ||
            (size == best_len && (out[0] == '\0' || strcmp(song->words[index], out) < 0))) {
            strncpy(out, song->words[index], (size_t)(cap - 1));
            out[cap - 1] = '\0';
            best_len = size;
        }
    }
}

void do_stats(Store *store, char **args, int argc) {
    Song *song;
    WordFreq freqs[MAX_WORDS];
    char longest[WORD_LEN];
    char rhyme[32];
    char top[WORD_LEN];
    int uniq;
    int avg = 0;
    int top_count = 0;
    if (argc != 1) {
        out_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_err("ID");
        return;
    }
    song = store_get(store, args[0]);
    if (song == NULL) {
        out_err("NOTFOUND");
        return;
    }
    uniq = collect_freq(song, freqs, MAX_WORDS);
    if (song->nwords > 0) {
        int letters = 0;
        int index;
        for (index = 0; index < song->nwords; index++) {
            letters += letter_count(song->words[index]);
        }
        avg = letters * 100 / song->nwords;
    }
    longest_word(song, longest, WORD_LEN);
    rhyme_scheme(song, rhyme, 32);
    best_word(song, top, WORD_LEN, &top_count);
    printf("STAT %s words=%d lines=%d uniq=%d avg=%d longest=%s top=%s sent=%d theme=%s rhyme=%s\n",
           song->id, song->nwords, song->nlines, uniq, avg, longest, top,
           sentiment(song), theme(song), rhyme);
}
