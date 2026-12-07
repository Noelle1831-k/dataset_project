#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace search {

vector<Note> filter_notes(const vector<Note> &notes, const string &notebook,
                          int min_priority) {
    vector<Note> result;
    for (const Note &note : notes) {
        if (notebook != "*" && note.notebook != notebook) continue;
        if (note.priority < min_priority) continue;
        result.push_back(note);
    }
    return result;
}

vector<Note> sort_notes(const vector<Note> &notes, const string &order) {
    vector<Note> result = notes;
    if (order == "id") {
        sort(result.begin(), result.end(),
             [](const Note &left, const Note &right) { return left.id < right.id; });
    } else if (order == "priority") {
        sort(result.begin(), result.end(), [](const Note &left, const Note &right) {
            if (left.priority != right.priority) {
                return left.priority > right.priority;
            }
            return left.id < right.id;
        });
    } else {
        sort(result.begin(), result.end(), [](const Note &left, const Note &right) {
            if (left.title != right.title) return left.title < right.title;
            return left.id < right.id;
        });
    }
    return result;
}

vector<Note> rank_notes(const vector<Note> &notes, int limit) {
    vector<Note> result = notes;
    sort(result.begin(), result.end(), [](const Note &left, const Note &right) {
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.title != right.title) return left.title < right.title;
        return left.id < right.id;
    });
    if (static_cast<int>(result.size()) > limit) {
        result.resize(static_cast<size_t>(limit));
    }
    return result;
}

optional<Note> best_by_notebook(const vector<Note> &notes,
                                const string &notebook) {
    vector<Note> candidates = filter_notes(notes, notebook, 0);
    if (candidates.empty()) return nullopt;
    return sort_notes(candidates, "priority").front();
}

vector<Note> range_scan(const vector<Note> &notes, int low, int high) {
    if (low > high) return {};
    vector<Note> result;
    for (const Note &note : notes) {
        if (note.priority >= low && note.priority <= high) result.push_back(note);
    }
    return result;
}

}  // namespace search
}  // namespace engine
