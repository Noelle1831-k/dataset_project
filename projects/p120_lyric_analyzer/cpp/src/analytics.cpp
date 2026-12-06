#include "app.hpp"

using namespace std;

namespace {

const set<string> POSITIVE = {"love", "joy", "hope", "light", "smile", "dream", "happy",
                              "shine", "heart", "free", "strong", "rise", "sun", "gold",
                              "sweet", "good"};
const set<string> NEGATIVE = {"cry", "pain", "fear", "hate", "dark", "lost", "lonely",
                              "break", "tears", "cold", "fall", "sad", "hurt", "empty",
                              "shadow", "death"};

string last_word(const string &line) {
    size_t position = line.find_last_of(' ');
    if (position == string::npos) {
        return line;
    }
    return line.substr(position + 1);
}

}

namespace analytics {

int median_length(const Song &song) {
    vector<int> lengths;
    for (size_t index = 0; index < song.lines.size(); index += 1) {
        int count = 0;
        istringstream input(song.lines[index]);
        string word;
        while (input >> word) {
            count += 1;
        }
        lengths.push_back(count);
    }
    if (lengths.empty()) {
        return 0;
    }
    sort(lengths.begin(), lengths.end());
    int middle = static_cast<int>(lengths.size()) / 2;
    if (lengths.size() % 2 == 1) {
        return lengths[static_cast<size_t>(middle)];
    }
    return (lengths[static_cast<size_t>(middle - 1)] +
            lengths[static_cast<size_t>(middle)]) / 2;
}

int score_sentiment(const Song &song) {
    int score = 0;
    for (size_t index = 0; index < song.lines.size(); index += 1) {
        istringstream input(song.lines[index]);
        string word;
        while (input >> word) {
            if (POSITIVE.count(word) > 0) {
                score += 1;
            } else if (NEGATIVE.count(word) > 0) {
                score -= 1;
            }
        }
    }
    return score;
}

char scheme_label(int index) {
    if (index < 26) {
        return static_cast<char>('A' + index);
    }
    if (index < 52) {
        return static_cast<char>('a' + index - 26);
    }
    return '#';
}

string rhyme_scheme(const Song &song) {
    map<string, int> known;
    string labels;
    for (size_t index = 0; index < song.lines.size(); index += 1) {
        string last = last_word(song.lines[index]);
        string key = last.size() >= 2 ? last.substr(last.size() - 2) : last;
        if (known.count(key) == 0) {
            known[key] = static_cast<int>(known.size());
        }
        labels.push_back(scheme_label(known[key]));
    }
    return labels.empty() ? "-" : labels;
}

vector<string> build_report(const Song &song, int limit) {
    int count = static_cast<int>(song.lines.size());
    int total = ranking::total_words(song);
    int unique = static_cast<int>(ranking::collect(song).size());
    int average = count == 0 ? 0 : total / count;
    int sentiment = score_sentiment(song);
    string tone = "neutral";
    if (sentiment > 0) {
        tone = "positive";
    } else if (sentiment < 0) {
        tone = "negative";
    }
    vector<WordPair> ranked = ranking::top_words(song, limit);
    int longest = 0;
    for (size_t index = 0; index < song.lines.size(); index += 1) {
        int length = 0;
        istringstream input(song.lines[index]);
        string word;
        while (input >> word) {
            length += 1;
        }
        if (length > longest) {
            longest = length;
        }
    }
    vector<string> output;
    output.push_back("REPORT " + song.song_id);
    output.push_back("LINES " + to_string(count));
    output.push_back("WORDS " + to_string(total));
    output.push_back("UNIQUE " + to_string(unique));
    output.push_back("AVG " + to_string(average));
    output.push_back("MEDIAN " + to_string(median_length(song)));
    output.push_back("LONGEST " + to_string(longest));
    output.push_back("SENTIMENT " + to_string(sentiment));
    output.push_back("TONE " + tone);
    output.push_back("RHYME " + rhyme_scheme(song));
    output.push_back("TOP " + to_string(static_cast<int>(ranked.size())));
    for (size_t index = 0; index < ranked.size(); index += 1) {
        output.push_back("WORD " + to_string(static_cast<int>(index + 1)) + " " +
                         ranked[index].first + " " + to_string(ranked[index].second));
    }
    output.push_back("END");
    return output;
}

}
