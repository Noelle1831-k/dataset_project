#include "common.hpp"
using namespace std;
using namespace engine;

const vector<string>& engine::kinds() {
    static const vector<string> values = {"text", "image", "diagram"};
    return values;
}

const vector<string>& engine::sorts() {
    static const vector<string> values = {"nid_asc", "words_asc", "words_desc", "score_desc"};
    return values;
}

bool engine::is_word(const string& value, size_t limit) {
    if (value.empty() || value.size() > limit) return false;
    if (!isalpha(static_cast<unsigned char>(value[0])) || value[0] > 127) return false;
    for (char ch : value) {
        if (ch > 127 || (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-')) {
            return false;
        }
    }
    return true;
}

Book engine::make_book(const string& book, const string& subject, const string& title) {
    if (!is_word(book, 16) || !is_word(subject, 24) || !is_word(title, 24)) {
        throw Fault{Status::BadArg};
    }
    return {book, subject, title};
}

Note engine::make_note(const string& nid, const string& book, const string& kind,
                       i64 words, const vector<string>& tags, int bookmark, int highlight) {
    if (!is_word(nid, 16) || find(kinds().begin(), kinds().end(), kind) == kinds().end()) {
        throw Fault{Status::BadArg};
    }
    if (words < 0 || words > MAX_WORDS || bookmark < 0 || bookmark > 1 ||
        highlight < 0 || highlight > 1 || tags.size() > static_cast<size_t>(MAX_TAGS)) {
        throw Fault{Status::BadArg};
    }
    return {nid, book, kind, words, tags, bookmark, highlight};
}

vector<string> engine::parse_tags(const string& raw) {
    if (raw == "-") return {};
    vector<string> tags;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        string value = raw.substr(start, comma == string::npos ? string::npos : comma - start);
        if (!is_word(value, 12) || find(tags.begin(), tags.end(), value) != tags.end()) {
            throw Fault{Status::BadArg};
        }
        tags.push_back(value);
        if (comma == string::npos) break;
        start = comma + 1;
    }
    if (tags.size() > static_cast<size_t>(MAX_TAGS)) throw Fault{Status::BadArg};
    return tags;
}

i64 engine::note_score(const Note& note) {
    i64 bonus = note.kind == "text" ? 5 : (note.kind == "image" ? 3 : 1);
    return note.words * 10 + note.bookmark * 40 + note.highlight * 25 + bonus;
}

string engine::format_tags(const vector<string>& tags) {
    if (tags.empty()) return "-";
    string result;
    for (size_t i = 0; i < tags.size(); ++i) {
        if (i) result += ',';
        result += tags[i];
    }
    return result;
}
