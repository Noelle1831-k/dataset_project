#include "app.hpp"

using namespace std;

static int word_count(const string &text) {
    int words = 0;
    bool inside = false;
    for (char ch : text) {
        if (ch == ' ' || ch == '\t') {
            inside = false;
        } else if (!inside) {
            inside = true;
            words += 1;
        }
    }
    return words;
}

Stats doc_stats(const Doc &doc) {
    Stats stats;
    stats.lines = static_cast<int>(doc.lines.size());
    stats.chars = 0;
    stats.words = 0;
    stats.longest = 0;
    stats.indent = 0;
    stats.empty = 0;
    for (const string &text : doc.lines) {
        const int size = static_cast<int>(text.size());
        stats.chars += size;
        stats.words += word_count(text);
        if (size > stats.longest) {
            stats.longest = size;
        }
        if (size == 0) {
            stats.empty += 1;
        } else if (text[0] == ' ' || text[0] == '\t') {
            stats.indent += 1;
        }
    }
    stats.score = score_doc(doc);
    return stats;
}

string format_stats(const Doc &doc) {
    const Stats stats = doc_stats(doc);
    string output = "STATS " + to_string(doc.doc_id);
    output += " lines=" + to_string(stats.lines);
    output += " chars=" + to_string(stats.chars);
    output += " words=" + to_string(stats.words);
    output += " longest=" + to_string(stats.longest);
    output += " indent=" + to_string(stats.indent);
    output += " empty=" + to_string(stats.empty);
    output += " score=" + to_string(stats.score);
    return output;
}
