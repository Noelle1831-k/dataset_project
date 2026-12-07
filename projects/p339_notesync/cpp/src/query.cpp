#include "app.hpp"

using namespace std;

bool match_tag(const Note &note, const string &tag) {
    if (tag == "*") {
        return true;
    }
    return note.tag == tag;
}

vector<const Note *> filter_notes(Store &st, const string &tag) {
    vector<const Note *> picked;
    for (map<string, Note>::iterator it = st.notes.begin(); it != st.notes.end(); ++it) {
        if (match_tag(it->second, tag)) {
            picked.push_back(&it->second);
        }
    }
    sort(picked.begin(), picked.end(), [](const Note *left, const Note *right) {
        return left->id < right->id;
    });
    return picked;
}

vector<const Note *> live_notes(Store &st) {
    return filter_notes(st, "*");
}

map<string, int> tag_counts(Store &st) {
    map<string, int> counts;
    for (map<string, Note>::iterator it = st.notes.begin(); it != st.notes.end(); ++it) {
        counts[it->second.tag] += 1;
    }
    return counts;
}

vector<int> revision_values(Store &st) {
    vector<int> values;
    for (map<string, Note>::iterator it = st.notes.begin(); it != st.notes.end(); ++it) {
        values.push_back(it->second.rev);
    }
    sort(values.begin(), values.end());
    return values;
}

vector<const Note *> pending_for_device(Store &st, int cursor) {
    vector<const Note *> ready;
    for (map<string, Note>::iterator it = st.notes.begin(); it != st.notes.end(); ++it) {
        if (it->second.mod_seq > cursor) {
            ready.push_back(&it->second);
        }
    }
    sort(ready.begin(), ready.end(), [](const Note *left, const Note *right) {
        if (left->mod_seq != right->mod_seq) {
            return left->mod_seq < right->mod_seq;
        }
        return left->id < right->id;
    });
    return ready;
}
