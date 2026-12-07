#include "app.hpp"

using namespace std;

static const string AMBIGUOUS = "Il1O0o";

void stats_init(Stats &stats) {
    stats.total = 0;
    stats.total_length = 0;
    stats.length_counts.assign(129, 0);
    stats.min_score = 101;
    stats.max_score = -1;
}

void stats_record(Stats &stats, const PasswordInfo &info) {
    stats.total += 1;
    stats.total_length += info.length;
    if (info.length <= 128) {
        stats.length_counts[info.length] += 1;
    }
    if (info.score < stats.min_score) {
        stats.min_score = info.score;
    }
    if (info.score > stats.max_score) {
        stats.max_score = info.score;
    }
}

long long stats_median_length(Stats &stats) {
    if (stats.total == 0) {
        return 0;
    }
    long long target = (stats.total + 1) / 2;
    long long seen = 0;
    int length = 0;
    while (length <= 128) {
        seen += stats.length_counts[length];
        if (seen >= target) {
            return length;
        }
        length += 1;
    }
    return 0;
}

PasswordInfo analyze_password(const string &password) {
    bool has_upper = false;
    bool has_lower = false;
    bool has_digit = false;
    bool has_symbol = false;
    bool seen[128] = {false};
    int unique = 0;
    int ambiguous = 0;
    int adjacent = 0;
    int index = 0;
    while (index < static_cast<int>(password.size())) {
        char ch = password[index];
        int code = static_cast<int>(ch);
        if (code >= 65 && code <= 90) {
            has_upper = true;
        } else if (code >= 97 && code <= 122) {
            has_lower = true;
        } else if (code >= 48 && code <= 57) {
            has_digit = true;
        } else {
            has_symbol = true;
        }
        if (code >= 0 && code < 128 && !seen[code]) {
            seen[code] = true;
            unique += 1;
        }
        if (AMBIGUOUS.find(ch) != string::npos) {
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
    int score = min(static_cast<int>(password.size()) * 4, 48);
    score += class_count * 8;
    score += min(unique, 20);
    score -= ambiguous * 3;
    score -= adjacent * 5;
    if (score < 0) {
        score = 0;
    }
    if (score > 100) {
        score = 100;
    }
    PasswordInfo info;
    info.length = static_cast<int>(password.size());
    info.score = score;
    info.classes = class_count;
    info.unique = unique;
    info.ambiguous = ambiguous;
    return info;
}
