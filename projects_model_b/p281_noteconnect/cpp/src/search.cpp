#include "common.hpp"

using namespace std;
using namespace engine;

vector<Note> engine::filter_notes(const Registry& registry, const string& tag,
                                  i64 min_score) {
    vector<Note> selected;
    for (const auto& entry : registry.notes()) {
        const Note& note = entry.second;
        if (tag != "all" && note.tag != tag) {
            continue;
        }
        if (note.score < min_score) {
            continue;
        }
        selected.push_back(note);
    }
    return selected;
}

void engine::rank_notes(vector<Note>& notes) {
    std::sort(notes.begin(), notes.end(), [](const Note& left, const Note& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
}

vector<Note> engine::top_notes(const vector<Note>& notes, size_t limit) {
    vector<Note> ranked = notes;
    rank_notes(ranked);
    if (ranked.size() > limit) {
        ranked.resize(limit);
    }
    return ranked;
}

Traversal engine::traverse(const Registry& registry, const string& start,
                           i64 depth) {
    Traversal result;
    std::map<size_t, vector<string>> levels;
    std::set<string> visited{start};
    vector<string> frontier{start};
    levels[0] = frontier;
    size_t distance = 1;

    while (distance <= static_cast<size_t>(depth) && !frontier.empty()) {
        std::set<string> discovered;
        for (const string& current : frontier) {
            for (const string& neighbor : registry.neighbors(current)) {
                if (visited.count(neighbor) == 0) {
                    discovered.insert(neighbor);
                }
            }
        }
        if (discovered.empty()) {
            break;
        }
        vector<string> ordered(discovered.begin(), discovered.end());
        for (const string& id : ordered) {
            visited.insert(id);
        }
        levels[distance] = ordered;
        frontier = ordered;
        ++distance;
    }

    size_t edge_count = 0;
    for (const string& id : visited) {
        for (const string& neighbor : registry.neighbors(id)) {
            if (visited.count(neighbor) != 0) {
                ++edge_count;
            }
        }
    }
    result.nodes = visited.size();
    result.edges = edge_count / 2;
    for (const auto& entry : levels) {
        result.levels.push_back(entry);
    }
    return result;
}
