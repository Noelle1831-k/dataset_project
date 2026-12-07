#include "common.hpp"

using namespace std;
using namespace engine;

Note engine::make_note(const string &nid, const string &book, const string &title,
                       i64 words, const vector<string> &tags) {
    Note note;
    note.nid = nid;
    note.book = book;
    note.title = title;
    note.words = words;
    note.status = kActive;
    note.tags = tags;
    note.rev = 1;
    return note;
}

Note engine::clone_note(const Note &note) {
    return note;
}

string engine::tag_text(const Note &note) {
    if (note.tags.empty()) {
        return "-";
    }
    string joined;
    for (size_t i = 0; i < note.tags.size(); ++i) {
        if (i > 0) {
            joined.push_back(',');
        }
        joined += note.tags[i];
    }
    return joined;
}

string engine::note_line(const Note &note) {
    return "NOTE id=" + note.nid + " book=" + note.book + " title=" + note.title
           + " words=" + to_string(note.words) + " status=" + note.status
           + " tags=" + tag_text(note) + " rev=" + to_string(note.rev);
}

bool engine::status_of(const string &text, string &out) {
    string upper = text;
    for (size_t i = 0; i < upper.size(); ++i) {
        upper[i] = static_cast<char>(toupper(static_cast<unsigned char>(upper[i])));
    }
    if (upper == kActive || upper == kArchived) {
        out = upper;
        return true;
    }
    return false;
}
