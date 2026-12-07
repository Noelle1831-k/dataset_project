#include "common.hpp"
namespace engine {
using namespace std;

namespace {
const set<string> POSITIVE = {"love", "hope", "light", "dream", "smile", "joy", "free",
                              "rise", "shine", "good", "peace", "sun", "warm", "home"};
const set<string> NEGATIVE = {"rain", "pain", "cry", "dark", "lost", "fear", "break",
                              "cold", "alone", "hate", "fall", "tears", "shadow", "storm"};

string rhymeKey(const string& word) {
    return word.size() >= 2 ? word.substr(word.size() - 2) : word;
}
}

Stats calculateSong(const Song& song) {
    vector<string> words = songWords(song);
    i64 total = static_cast<i64>(words.size());
    set<string> unique_set;
    i64 chars = 0;
    for (const string& word : words) {
        unique_set.insert(word);
        chars += static_cast<i64>(word.size());
    }
    i64 positive = 0;
    i64 negative = 0;
    for (const string& word : words) {
        if (POSITIVE.count(word) != 0) positive += 1;
        else if (NEGATIVE.count(word) != 0) negative += 1;
    }
    i64 difference = positive > negative ? positive - negative : negative - positive;
    i64 direction = positive > negative ? 1 : (negative > positive ? -1 : 0);
    i64 adjustment = difference * 100 / total;
    if (adjustment > 50) adjustment = 50;
    Stats stats;
    stats.lines = static_cast<i64>(song.lines.size());
    stats.words = total;
    stats.unique = static_cast<i64>(unique_set.size());
    stats.avg_len = chars / total;
    stats.tone = 50 + direction * adjustment;
    i64 matches = 0;
    for (size_t index = 1; index < song.lines.size(); ++index) {
        if (rhymeKey(song.lines[index - 1].back()) == rhymeKey(song.lines[index].back())) matches += 1;
    }
    stats.rhyme = matches * 10000 / max<i64>(1, stats.lines - 1);
    i64 unique_bp = stats.unique * 10000 / total;
    stats.repeat = (total - stats.unique) * 10000 / total;
    i64 closeness = 100 - (stats.tone > 50 ? stats.tone - 50 : 50 - stats.tone) * 2;
    stats.score = (unique_bp * 30 + stats.rhyme * 20 + closeness * 20 + stats.repeat * 30) / 100;
    return stats;
}

i64 metricValue(const Stats& stats, const string& name) {
    if (name == "words") return stats.words;
    if (name == "tone") return stats.tone;
    if (name == "rhyme") return stats.rhyme;
    if (name == "repeat") return stats.repeat;
    return stats.score;
}

string renderSong(const Song& song) {
    return "SONG id=" + song.sid + " title=" + song.title + " genre=" + song.genre +
           " theme=" + song.theme + " words=" + to_string(songWords(song).size());
}

vector<string> renderAnalysis(const Song& song, const Stats& stats) {
    return {"OK ANALYZE id=" + song.sid,
            "STATS lines=" + to_string(stats.lines) + " words=" + to_string(stats.words) +
            " unique=" + to_string(stats.unique) + " avg_len=" + to_string(stats.avg_len) +
            " tone=" + to_string(stats.tone) + " rhyme=" + to_string(stats.rhyme) +
            " repeat=" + to_string(stats.repeat) + " score=" + to_string(stats.score)};
}

} // namespace engine
