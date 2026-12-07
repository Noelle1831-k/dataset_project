#include "common.h"

#include <stdarg.h>

static const char *met_theme_names[] = {"LOVE", "NIGHT", "ANTHEM"};
static const char *met_theme_words[][5] = {
    {"love", "heart", "baby", "kiss", "stay"},
    {"night", "dark", "shadow", "cold", "moon"},
    {"fire", "burn", "rise", "fight", "loud"}
};

void res_clear(Result *result) {
    result->count = 0;
}

void res_add(Result *result, const char *format, ...) {
    va_list args;
    if (result->count >= RESULT_MAX_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(result->lines[result->count], RESULT_LINE_LEN, format, args);
    va_end(args);
    result->count++;
}

int64_t met_ratio(int64_t numerator, int64_t denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * SCALE_BP) / denominator;
}

int64_t met_sentiment(const Song *song) {
    int64_t diff = song->pos - song->neg;
    int64_t magnitude;
    if (diff == 0 || song->words <= 0) {
        return 0;
    }
    magnitude = (diff < 0 ? -diff : diff) * SCALE_BP / song->words;
    return diff > 0 ? magnitude : -magnitude;
}

void met_dominant_word(const Song *song, char *out, size_t cap) {
    size_t i;
    int64_t best_count = -1;
    out[0] = '\0';
    for (i = 0; i < song->nfreq; i++) {
        const char *word = song->freq[i].word;
        int64_t count = song->freq[i].count;
        if (count > best_count ||
            (count == best_count && out[0] != '\0' && strcmp(word, out) < 0)) {
            lex_trim_copy(out, cap, word);
            best_count = count;
        }
    }
}

void met_theme(const Song *song, char *out, size_t cap) {
    char top[MAX_WORD];
    size_t rule;
    size_t word_index;
    met_dominant_word(song, top, sizeof top);
    lex_trim_copy(out, cap, "GENERAL");
    if (top[0] == '\0') {
        return;
    }
    for (rule = 0; rule < 3; rule++) {
        for (word_index = 0; word_index < 5; word_index++) {
            if (strcmp(top, met_theme_words[rule][word_index]) == 0) {
                lex_trim_copy(out, cap, met_theme_names[rule]);
                return;
            }
        }
    }
}

Metrics met_compute(const Song *song) {
    Metrics stats;
    int64_t peak = 0;
    size_t i;
    stats.lines = song->lines;
    stats.words = song->words;
    stats.unique = (int64_t)song->nfreq;
    stats.avg_len = met_ratio(song->letters, song->words);
    stats.lexical = met_ratio(stats.unique, song->words);
    stats.sentiment = met_sentiment(song);
    stats.rhyme = met_ratio(song->rhymes, song->lines - 1);
    for (i = 0; i < song->nfreq; i++) {
        if (song->freq[i].count > peak) {
            peak = song->freq[i].count;
        }
    }
    stats.repetition = met_ratio(peak, song->words);
    return stats;
}

int64_t met_metric_value(const Song *song, const char *metric) {
    Metrics stats = met_compute(song);
    if (strcmp(metric, "words") == 0) {
        return stats.words;
    }
    if (strcmp(metric, "unique") == 0) {
        return stats.unique;
    }
    if (strcmp(metric, "avg_len") == 0) {
        return stats.avg_len;
    }
    if (strcmp(metric, "lexical") == 0) {
        return stats.lexical;
    }
    if (strcmp(metric, "sentiment") == 0) {
        return stats.sentiment;
    }
    if (strcmp(metric, "rhyme") == 0) {
        return stats.rhyme;
    }
    if (strcmp(metric, "repetition") == 0) {
        return stats.repetition;
    }
    if (strcmp(metric, "lines") == 0) {
        return stats.lines;
    }
    return 0;
}

void met_render_report(const Song *song, char *out, size_t cap) {
    Metrics stats = met_compute(song);
    char theme[MAX_WORD];
    met_theme(song, theme, sizeof theme);
    snprintf(out, cap,
             "REPORT %s lines=%" PRId64 " words=%" PRId64 " unique=%" PRId64
             " avg_len_bp=%" PRId64 " lexical_bp=%" PRId64
             " sentiment_bp=%" PRId64 " rhyme_bp=%" PRId64
             " repetition_bp=%" PRId64 " theme=%s status=%s bpm=%d genre=%s",
             song->id, stats.lines, stats.words, stats.unique, stats.avg_len,
             stats.lexical, stats.sentiment, stats.rhyme, stats.repetition,
             theme, song->status, song->bpm, song->genre);
}
