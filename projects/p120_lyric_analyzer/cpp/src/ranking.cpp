#include "app.hpp"

using namespace std;

namespace ranking {

map<string, int> collect(const Song &song) {
    map<string, int> counts;
    for (size_t line_index = 0; line_index < song.lines.size(); line_index += 1) {
        istringstream input(song.lines[line_index]);
        string word;
        while (input >> word) {
            counts[word] += 1;
        }
    }
    return counts;
}

int total_words(const Song &song) {
    int total = 0;
    for (size_t index = 0; index < song.lines.size(); index += 1) {
        istringstream input(song.lines[index]);
        string word;
        while (input >> word) {
            total += 1;
        }
    }
    return total;
}

vector<WordPair> ordered_pairs(const Song &song) {
    map<string, int> counts = collect(song);
    vector<WordPair> ranked;
    for (map<string, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        ranked.push_back(WordPair(it->first, it->second));
    }
    sort(ranked.begin(), ranked.end(), [](const WordPair &left, const WordPair &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
    return ranked;
}

vector<WordPair> top_words(const Song &song, int limit) {
    vector<WordPair> ranked = ordered_pairs(song);
    vector<WordPair> selected;
    if (limit <= 0) {
        return selected;
    }
    for (int index = 0; index < limit && index < static_cast<int>(ranked.size()); index += 1) {
        selected.push_back(ranked[static_cast<size_t>(index)]);
    }
    return selected;
}

}
