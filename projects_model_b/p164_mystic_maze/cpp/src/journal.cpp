#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_record(Journal& journal, const string& op, const vector<Hero>& state) {
    vector<Hero> frame;
    frame.reserve(state.size());
    for (const Hero& hero : state) {
        frame.push_back(hero);
    }
    journal.frames.push_back(make_pair(op, frame));
    while (journal.frames.size() > kJournalCapacity) {
        journal.frames.pop_front();
    }
}

size_t engine::jrn_depth(const Journal& journal) {
    return journal.frames.size();
}

vector<string> engine::jrn_labels(const Journal& journal) {
    vector<string> labels;
    labels.reserve(journal.frames.size());
    for (const auto& frame : journal.frames) {
        labels.push_back(frame.first);
    }
    return labels;
}

bool engine::jrn_rewind(Journal& journal, size_t steps, vector<Hero>& state) {
    if (steps < 1 || steps > journal.frames.size()) {
        return false;
    }
    size_t index = journal.frames.size() - steps;
    state = journal.frames[index].second;
    while (journal.frames.size() > index) {
        journal.frames.pop_back();
    }
    return true;
}

bool engine::jrn_peek(const Journal& journal, const string& op, vector<Hero>& state) {
    for (size_t offset = 0; offset < journal.frames.size(); ++offset) {
        size_t index = journal.frames.size() - 1 - offset;
        const auto& frame = journal.frames[index];
        if (frame.first == op) {
            state = frame.second;
            return true;
        }
    }
    return false;
}

void engine::jrn_clear(Journal& journal) {
    journal.frames.clear();
}

void engine::Journal::record(const string& op, const vector<Hero>& state) {
    jrn_record(*this, op, state);
}

size_t engine::Journal::depth() const {
    return jrn_depth(*this);
}

bool engine::Journal::rewind(size_t steps, vector<Hero>& state) {
    return jrn_rewind(*this, steps, state);
}
