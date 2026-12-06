#include "app.hpp"
using namespace std;

bool noteMatches(const Note &note, const string &tag, int minimum) {
    if (!note.archived) {
        return false;
    }
    if (note.score < minimum) {
        return false;
    }
    return hasTag(note, tag);
}

vector<Note *> searchArchived(State &state, const string &tag, int minimum) {
    vector<Note *> matches;
    for (Note &note : state.notes) {
        if (noteMatches(note, tag, minimum)) {
            matches.push_back(&note);
        }
    }
    return matches;
}

int countArchived(State &state, const string &notebook) {
    int total = 0;
    for (Note &note : state.notes) {
        if (note.notebook != notebook) {
            continue;
        }
        if (note.archived) {
            total += 1;
        }
    }
    return total;
}

int countActive(State &state, const string &notebook) {
    int total = 0;
    for (Note &note : state.notes) {
        if (note.notebook != notebook) {
            continue;
        }
        if (!note.archived) {
            total += 1;
        }
    }
    return total;
}
