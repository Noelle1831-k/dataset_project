#include "common.h"

static const char *POSITIVE[] = {
    "love", "hope", "light", "dream", "smile", "joy", "free",
    "rise", "shine", "good", "peace", "sun", "warm", "home"
};
static const char *NEGATIVE[] = {
    "rain", "pain", "cry", "dark", "lost", "fear", "break",
    "cold", "alone", "hate", "fall", "tears", "shadow", "storm"
};

static bool in_list(const char *word, const char *const *list, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, list[i]) == 0) return true;
    }
    return false;
}

static bool tails_equal(const char *left, const char *right) {
    size_t a_len = strlen(left);
    size_t b_len = strlen(right);
    size_t a_start = a_len > 2 ? a_len - 2 : 0;
    size_t b_start = b_len > 2 ? b_len - 2 : 0;
    size_t a_size = a_len - a_start;
    size_t b_size = b_len - b_start;
    if (a_size != b_size) return false;
    return strcmp(left + a_start, right + b_start) == 0;
}

StatusCode met_calculate(const Song *song, Stats *stats) {
    char unique[MAX_LINES * MAX_WORDS][MAX_WORD_LEN + 1];
    int unique_count = 0;
    int64_t chars = 0;
    int64_t positive = 0;
    int64_t negative = 0;
    for (int line = 0; line < song->line_count; line++) {
        for (int index = 0; index < song->word_count[line]; index++) {
            const char *word = song->words[line][index];
            chars += (int64_t)strlen(word);
            bool seen = false;
            for (int u = 0; u < unique_count; u++) {
                if (strcmp(unique[u], word) == 0) { seen = true; break; }
            }
            if (!seen) strcpy(unique[unique_count++], word);
            if (in_list(word, POSITIVE, 14)) positive++;
            else if (in_list(word, NEGATIVE, 14)) negative++;
        }
    }
    stats->lines = song->line_count;
    stats->words = song->word_total;
    stats->unique = unique_count;
    stats->avg_len = chars / stats->words;
    int64_t difference = positive > negative ? positive - negative : negative - positive;
    int64_t direction = positive > negative ? 1 : (negative > positive ? -1 : 0);
    int64_t adjustment = difference * 100 / stats->words;
    if (adjustment > 50) adjustment = 50;
    stats->tone = 50 + direction * adjustment;
    int64_t matches = 0;
    for (int line = 1; line < song->line_count; line++) {
        const char *previous = song->words[line - 1][song->word_count[line - 1] - 1];
        const char *current = song->words[line][song->word_count[line] - 1];
        if (tails_equal(previous, current)) matches++;
    }
    int64_t denominators = stats->lines > 1 ? stats->lines - 1 : 1;
    stats->rhyme = matches * 10000 / denominators;
    int64_t unique_bp = stats->unique * 10000 / stats->words;
    stats->repeat = (stats->words - stats->unique) * 10000 / stats->words;
    int64_t distance = stats->tone > 50 ? stats->tone - 50 : 50 - stats->tone;
    int64_t closeness = 100 - distance * 2;
    stats->score = (unique_bp * 30 + stats->rhyme * 20 + closeness * 20 + stats->repeat * 30) / 100;
    return ST_OK;
}

int64_t met_metric_value(const Stats *stats, const char *name) {
    if (strcmp(name, "words") == 0) return stats->words;
    if (strcmp(name, "tone") == 0) return stats->tone;
    if (strcmp(name, "rhyme") == 0) return stats->rhyme;
    if (strcmp(name, "repeat") == 0) return stats->repeat;
    return stats->score;
}

StatusCode met_render_song(const Song *song, char *out, size_t cap) {
    int written = snprintf(out, cap, "SONG id=%s title=%s genre=%s theme=%s words=%d",
                           song->sid, song->title, song->genre, song->theme, song->word_total);
    return written < 0 ? ST_SYNTAX : ST_OK;
}

StatusCode met_render_stats(const Song *song, const Stats *stats, char *out, size_t cap) {
    (void)song;
    int written = snprintf(out, cap,
        "STATS lines=%lld words=%lld unique=%lld avg_len=%lld tone=%lld rhyme=%lld repeat=%lld score=%lld",
        (long long)stats->lines, (long long)stats->words, (long long)stats->unique,
        (long long)stats->avg_len, (long long)stats->tone, (long long)stats->rhyme,
        (long long)stats->repeat, (long long)stats->score);
    if (written < 0) return ST_SYNTAX;
    return ST_OK;
}
