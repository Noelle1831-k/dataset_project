#include "app.hpp"

static std::set<std::string> makeLexicon(const char *text) {
    std::set<std::string> words;
    std::istringstream stream(text);
    std::string token;
    while (stream >> token) {
        words.insert(token);
    }
    return words;
}

static const std::set<std::string> POSITIVE = makeLexicon(
    "love light sun gold heart dream free fire rise home sing grace hope warm "
    "bright sweet shine alive young true");
static const std::set<std::string> NEGATIVE = makeLexicon(
    "cold dark rain pain tear lost dead fear break alone shadow fall scream hate "
    "grey empty ghost blade burn torn");

std::map<std::string, int> wordCounts(const Song &song) {
    std::map<std::string, int> counts;
    for (size_t i = 0; i < song.lines.size(); ++i) {
        for (size_t j = 0; j < song.lines[i].size(); ++j) {
            counts[song.lines[i][j]] += 1;
        }
    }
    return counts;
}

int sentiment(const Song &song) {
    int score = 0;
    std::vector<std::string> flat = song.flatWords();
    for (size_t i = 0; i < flat.size(); ++i) {
        if (POSITIVE.count(flat[i]) > 0) {
            score += 2;
        } else if (NEGATIVE.count(flat[i]) > 0) {
            score -= 2;
        }
    }
    return score;
}

std::string theme(const Song &song) {
    int pos = 0;
    int neg = 0;
    std::vector<std::string> flat = song.flatWords();
    for (size_t i = 0; i < flat.size(); ++i) {
        if (POSITIVE.count(flat[i]) > 0) {
            pos += 1;
        } else if (NEGATIVE.count(flat[i]) > 0) {
            neg += 1;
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

static std::string rhymeKey(const std::string &word) {
    std::string letters;
    for (size_t i = 0; i < word.size(); ++i) {
        char ch = word[i];
        if (ch >= 'a' && ch <= 'z') {
            letters.push_back(ch);
        }
    }
    if (letters.size() >= 2) {
        return letters.substr(letters.size() - 2);
    }
    return letters;
}

std::string rhymeScheme(const Song &song) {
    std::map<std::string, char> labels;
    int nextCode = 0;
    std::string scheme;
    for (size_t i = 0; i < song.lines.size(); ++i) {
        const std::vector<std::string> &line = song.lines[i];
        if (line.empty()) {
            continue;
        }
        std::string key = rhymeKey(line[line.size() - 1]);
        if (labels.find(key) == labels.end()) {
            labels[key] = static_cast<char>('A' + (nextCode % 26));
            nextCode += 1;
        }
        scheme.push_back(labels[key]);
        if (scheme.size() >= 24) {
            break;
        }
    }
    return scheme;
}

std::string longestWord(const Song &song) {
    std::string best;
    int bestLen = -1;
    std::vector<std::string> flat = song.flatWords();
    for (size_t i = 0; i < flat.size(); ++i) {
        const std::string &word = flat[i];
        int size = 0;
        for (size_t j = 0; j < word.size(); ++j) {
            if (word[j] >= 'a' && word[j] <= 'z') {
                size += 1;
            }
        }
        if (size > bestLen || (size == bestLen && (best.empty() || word < best))) {
            best = word;
            bestLen = size;
        }
    }
    return best;
}

static bool pairLess(const std::pair<std::string, int> &left,
                     const std::pair<std::string, int> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

std::vector<std::pair<std::string, int>> topWords(const Song &song, int limit) {
    std::vector<std::pair<std::string, int>> pairs;
    std::map<std::string, int> counts = wordCounts(song);
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        pairs.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(pairs.begin(), pairs.end(), pairLess);
    if (limit >= 0 && limit < static_cast<int>(pairs.size())) {
        pairs.resize(static_cast<size_t>(limit));
    }
    return pairs;
}

std::string statsLine(const Song &song) {
    int words = song.words();
    int uniq = static_cast<int>(wordCounts(song).size());
    int letters = song.letters();
    int avg = 0;
    if (words > 0) {
        avg = letters * 100 / words;
    }
    std::vector<std::pair<std::string, int>> tops = topWords(song, 1);
    std::string top = "-";
    if (!tops.empty()) {
        top = tops[0].first;
    }
    std::ostringstream out;
    out << "STAT " << song.sid << " words=" << words << " lines=" << song.lines.size()
        << " uniq=" << uniq << " avg=" << avg << " longest=" << longestWord(song)
        << " top=" << top << " sent=" << sentiment(song) << " theme=" << theme(song)
        << " rhyme=" << rhymeScheme(song);
    return out.str();
}
