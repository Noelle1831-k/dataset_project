#include "app.hpp"

using namespace std;

vector<Session> collect(const Store &store) {
    vector<Session> ordered;
    vector<int> identifiers = store.ids();
    for (int ident : identifiers) {
        map<int, Session>::const_iterator found = store.items.find(ident);
        if (found != store.items.end()) {
            ordered.push_back(found->second);
        }
    }
    return ordered;
}

Session *lookup(Store &store, int ident) {
    if (ident <= 0) {
        return nullptr;
    }
    return store.get(ident);
}

int note_count(const Session *session) {
    if (session == nullptr) {
        return 0;
    }
    return session->size();
}

int distinct_count(const vector<int> &notes) {
    bool seen[12] = {false, false, false, false, false, false,
                     false, false, false, false, false, false};
    int total = 0;
    if (notes.empty()) {
        return 0;
    }
    for (int pitch : notes) {
        if (pitch < 0 || pitch > 11) {
            continue;
        }
        if (!seen[pitch]) {
            seen[pitch] = true;
            total += 1;
        }
    }
    return total;
}

int occurrences(const vector<int> &notes, int pitch) {
    int total = 0;
    for (int note : notes) {
        if (note == pitch) {
            total += 1;
        }
    }
    return total;
}
