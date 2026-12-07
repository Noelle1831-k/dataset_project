#include "app.h"

static const char AMBIGUOUS[] = "Il1O0o";

void stats_init(Stats *stats) {
    stats->total = 0;
    stats->total_length = 0;
    memset(stats->length_counts, 0, sizeof(stats->length_counts));
    stats->min_score = 101;
    stats->max_score = -1;
}

void stats_record(Stats *stats, const PasswordInfo *info) {
    stats->total += 1;
    stats->total_length += info->length;
    if (info->length <= 128) {
        stats->length_counts[info->length] += 1;
    }
    if (info->score < stats->min_score) {
        stats->min_score = info->score;
    }
    if (info->score > stats->max_score) {
        stats->max_score = info->score;
    }
}

long long stats_median_length(Stats *stats) {
    if (stats->total == 0) {
        return 0;
    }
    long long target = (stats->total + 1) / 2;
    long long seen = 0;
    int length = 0;
    while (length <= 128) {
        seen += stats->length_counts[length];
        if (seen >= target) {
            return length;
        }
        length += 1;
    }
    return 0;
}

PasswordInfo analyze_password(const char *password) {
    PasswordInfo info;
    int seen[128];
    memset(seen, 0, sizeof(seen));
    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_symbol = 0;
    int unique = 0;
    int ambiguous = 0;
    int adjacent = 0;
    int index = 0;
    int length = (int)strlen(password);
    while (index < length) {
        char ch = password[index];
        int code = (int)(unsigned char)ch;
        if (code >= 65 && code <= 90) {
            has_upper = 1;
        } else if (code >= 97 && code <= 122) {
            has_lower = 1;
        } else if (code >= 48 && code <= 57) {
            has_digit = 1;
        } else {
            has_symbol = 1;
        }
        if (code >= 0 && code < 128 && !seen[code]) {
            seen[code] = 1;
            unique += 1;
        }
        if (strchr(AMBIGUOUS, ch) != NULL) {
            ambiguous += 1;
        }
        if (index > 0 && password[index - 1] == ch) {
            adjacent += 1;
        }
        index += 1;
    }
    int class_count = 0;
    if (has_upper) {
        class_count += 1;
    }
    if (has_lower) {
        class_count += 1;
    }
    if (has_digit) {
        class_count += 1;
    }
    if (has_symbol) {
        class_count += 1;
    }
    int score = length * 4;
    if (score > 48) {
        score = 48;
    }
    score += class_count * 8;
    score += unique < 20 ? unique : 20;
    score -= ambiguous * 3;
    score -= adjacent * 5;
    if (score < 0) {
        score = 0;
    }
    if (score > 100) {
        score = 100;
    }
    info.length = length;
    info.score = score;
    info.classes = class_count;
    info.unique = unique;
    info.ambiguous = ambiguous;
    return info;
}
