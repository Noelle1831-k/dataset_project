#include "app.hpp"

using namespace std;

int count_occurrences(const string &text, const string &needle) {
    if (needle.empty()) {
        return 0;
    }
    int total = 0;
    size_t start = 0;
    while (true) {
        const size_t hit = text.find(needle, start);
        if (hit == string::npos) {
            break;
        }
        total += 1;
        start = hit + needle.size();
    }
    return total;
}

pair<string, int> replace_all(const string &text, const string &needle, const string &replacement) {
    if (needle.empty()) {
        return pair<string, int>(text, 0);
    }
    string output;
    size_t start = 0;
    int total = 0;
    while (true) {
        const size_t hit = text.find(needle, start);
        if (hit == string::npos) {
            output.append(text.substr(start));
            break;
        }
        output.append(text.substr(start, hit - start));
        output.append(replacement);
        total += 1;
        start = hit + needle.size();
    }
    return pair<string, int>(output, total);
}

SearchResult search_doc(const Doc &doc, const string &needle) {
    SearchResult result;
    result.total = 0;
    result.line = -1;
    result.col = -1;
    for (size_t index = 0; index < doc.lines.size(); index += 1) {
        const string &text = doc.lines[index];
        const int hits = count_occurrences(text, needle);
        result.total += hits;
        if (hits > 0 && result.line < 0) {
            result.line = static_cast<int>(index) + 1;
            result.col = static_cast<int>(text.find(needle)) + 1;
        }
    }
    return result;
}
