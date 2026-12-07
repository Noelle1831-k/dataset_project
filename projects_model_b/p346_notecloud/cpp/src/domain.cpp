#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool pattern_ok(const string& value, bool lower_only, size_t limit) {
    if (value.empty() || value.size() > limit) {
        return false;
    }
    for (char ch : value) {
        bool alpha = lower_only ? (ch >= 'a' && ch <= 'z')
                                : (isalpha(static_cast<unsigned char>(ch)) != 0);
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

}  // namespace

string engine::check_name(const string& value) {
    if (!pattern_ok(value, true, 40)) {
        throw ProtocolError("VALUE");
    }
    return value;
}

string engine::check_title(const string& value) {
    if (!pattern_ok(value, false, 40)) {
        throw ProtocolError("VALUE");
    }
    return value;
}

string engine::check_visibility(const string& value) {
    if (find(kVisibilities.begin(), kVisibilities.end(), value) == kVisibilities.end()) {
        throw ProtocolError("VALUE");
    }
    return value;
}

vector<string> engine::parse_tags(const string& raw) {
    if (raw == "-") {
        return {};
    }
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        parts.push_back(raw.substr(start, comma == string::npos ? string::npos : comma - start));
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (parts.size() > kTagsLimit) {
        throw ProtocolError("ARGS");
    }
    set<string> unique;
    for (const string& part : parts) {
        if (!pattern_ok(part, true, 12)) {
            throw ProtocolError("VALUE");
        }
        unique.insert(part);
    }
    return vector<string>(unique.begin(), unique.end());
}

string engine::canonical_tags(const vector<string>& tags) {
    if (tags.empty()) {
        return "-";
    }
    string out;
    for (size_t i = 0; i < tags.size(); ++i) {
        if (i > 0) {
            out += ",";
        }
        out += tags[i];
    }
    return out;
}

string engine::note_row(const Note& note) {
    return "N " + to_string(note.id) + " " + note.title + " " +
           canonical_tags(note.tags) + " " + to_string(note.words) + " " +
           to_string(note.pinned);
}

string engine::note_detail(const Note& note) {
    return "title=" + note.title + " tags=" + canonical_tags(note.tags) +
           " words=" + to_string(note.words) + " pinned=" + to_string(note.pinned);
}

i64 engine::check_words(i64 value) {
    if (value < 0 || value > kWordsMax) {
        throw ProtocolError("VALUE");
    }
    return value;
}

i64 engine::check_pinned(i64 value) {
    if (value != 0 && value != 1) {
        throw ProtocolError("VALUE");
    }
    return value;
}

i64 engine::lower_median(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    return values[(values.size() - 1) / 2];
}

Note engine::copy_note(const Note& note) {
    Note copy = note;
    copy.tags = note.tags;
    return copy;
}
