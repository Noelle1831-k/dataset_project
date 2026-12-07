#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::ratio_bp(i64 numerator, i64 denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * 10000) / denominator;
}

i64 engine::sentiment_bp(const Song &song) {
    i64 diff = song.pos - song.neg;
    if (diff == 0 || song.words <= 0) {
        return 0;
    }
    i64 magnitude = (std::llabs(diff) * 10000) / song.words;
    return diff > 0 ? magnitude : -magnitude;
}

string engine::dominant_word(const Song &song) {
    string best;
    i64 best_count = -1;
    for (const auto &entry : song.freq) {
        if (entry.second > best_count) {
            best = entry.first;
            best_count = entry.second;
        }
    }
    return best;
}

string engine::theme_of(const Song &song) {
    string top = dominant_word(song);
    if (top.empty()) {
        return "GENERAL";
    }
    for (const auto &rule : THEME_WORDS) {
        if (rule.second.count(top) > 0) {
            return rule.first;
        }
    }
    return "GENERAL";
}

Metrics engine::compute_metrics(const Song &song) {
    Metrics stats;
    stats.lines = song.lines;
    stats.words = song.words;
    stats.unique = static_cast<i64>(song.freq.size());
    stats.avg_len = ratio_bp(song.letters, song.words);
    stats.lexical = ratio_bp(stats.unique, song.words);
    stats.sentiment = sentiment_bp(song);
    stats.rhyme = ratio_bp(song.rhymes, song.lines - 1);
    i64 peak = 0;
    for (const auto &entry : song.freq) {
        if (entry.second > peak) {
            peak = entry.second;
        }
    }
    stats.repetition = ratio_bp(peak, song.words);
    return stats;
}

i64 engine::metric_value(const Song &song, const string &metric) {
    Metrics stats = compute_metrics(song);
    if (metric == "words") {
        return stats.words;
    }
    if (metric == "unique") {
        return stats.unique;
    }
    if (metric == "avg_len") {
        return stats.avg_len;
    }
    if (metric == "lexical") {
        return stats.lexical;
    }
    if (metric == "sentiment") {
        return stats.sentiment;
    }
    if (metric == "rhyme") {
        return stats.rhyme;
    }
    if (metric == "repetition") {
        return stats.repetition;
    }
    if (metric == "lines") {
        return stats.lines;
    }
    return 0;
}

string engine::render_report(const Song &song) {
    Metrics stats = compute_metrics(song);
    return "REPORT " + song.sid + " lines=" + to_string(stats.lines) +
           " words=" + to_string(stats.words) + " unique=" + to_string(stats.unique) +
           " avg_len_bp=" + to_string(stats.avg_len) +
           " lexical_bp=" + to_string(stats.lexical) +
           " sentiment_bp=" + to_string(stats.sentiment) +
           " rhyme_bp=" + to_string(stats.rhyme) +
           " repetition_bp=" + to_string(stats.repetition) +
           " theme=" + theme_of(song) + " status=" + song.status +
           " bpm=" + to_string(song.bpm) + " genre=" + song.genre;
}

vector<string> engine::render_leaderboard(
    const string &metric, const vector<pair<i64, string>> &ranked) {
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + metric + " count=" + to_string(ranked.size()));
    for (size_t i = 0; i < ranked.size(); ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " id=" + ranked[i].second +
                        " value=" + to_string(ranked[i].first));
    }
    return lines;
}
