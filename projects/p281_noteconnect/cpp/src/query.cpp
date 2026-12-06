#include "app.hpp"

std::vector<std::string> note_lines(Store &store, int id) {
    Note *note = store.find(id);
    if (note == 0) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    int degree = static_cast<int>(note->nbrs.size());
    std::vector<std::string> lines;
    lines.push_back("NOTE " + std::to_string(note->id) + " " + note->title + " " + note->tag +
                    " " + std::to_string(note->score) + " " + std::to_string(degree));
    std::string neighbors = "NBRS " + std::to_string(degree);
    for (size_t index = 0; index < note->nbrs.size(); index += 1) {
        neighbors += " " + std::to_string(note->nbrs[index]);
    }
    lines.push_back(neighbors);
    return lines;
}

std::vector<std::string> list_tag(Store &store, const std::string &tag) {
    std::vector<Note *> matches;
    std::vector<Note *> all = store.all_notes();
    for (size_t index = 0; index < all.size(); index += 1) {
        if (tag == "*" || all[index]->tag == tag) {
            matches.push_back(all[index]);
        }
    }
    std::vector<Note *> ordered = sort_notes(matches);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(static_cast<int>(ordered.size())));
    for (size_t index = 0; index < ordered.size(); index += 1) {
        Note *note = ordered[index];
        lines.push_back("ITEM " + std::to_string(note->id) + " " + note->title + " " + note->tag +
                        " " + std::to_string(note->score) + " " +
                        std::to_string(static_cast<int>(note->nbrs.size())));
    }
    return lines;
}

std::vector<std::string> top_notes(Store &store, int limit) {
    std::vector<Note *> notes = top_k(store.all_notes(), limit);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(static_cast<int>(notes.size())));
    for (size_t index = 0; index < notes.size(); index += 1) {
        Note *note = notes[index];
        lines.push_back("ITEM " + std::to_string(note->id) + " " + note->title + " " + note->tag +
                        " " + std::to_string(note->score) + " " +
                        std::to_string(static_cast<int>(note->nbrs.size())));
    }
    return lines;
}

std::vector<std::string> path_lines(Store &store, int first, int second) {
    if (store.find(first) == 0 || store.find(second) == 0) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    if (first == second) {
        return std::vector<std::string>{"PATH 0 1 " + std::to_string(first)};
    }
    std::map<int, int> previous;
    previous[first] = 0;
    std::vector<int> queue;
    queue.push_back(first);
    size_t head = 0;
    bool found = false;
    while (head < queue.size() && !found) {
        int current = queue[head];
        head += 1;
        Note *node = store.find(current);
        if (node == 0) {
            continue;
        }
        for (size_t index = 0; index < node->nbrs.size(); index += 1) {
            int neighbor = node->nbrs[index];
            if (previous.find(neighbor) != previous.end()) {
                continue;
            }
            previous[neighbor] = current;
            if (neighbor == second) {
                found = true;
                break;
            }
            queue.push_back(neighbor);
        }
    }
    if (!found) {
        return std::vector<std::string>{"PATH -1 0"};
    }
    std::vector<int> route;
    int cursor = second;
    while (cursor != 0) {
        route.push_back(cursor);
        if (cursor == first) {
            break;
        }
        cursor = previous[cursor];
    }
    std::reverse(route.begin(), route.end());
    std::string text = "PATH " + std::to_string(static_cast<int>(route.size()) - 1) + " " +
                       std::to_string(static_cast<int>(route.size()));
    for (size_t index = 0; index < route.size(); index += 1) {
        text += " " + std::to_string(route[index]);
    }
    return std::vector<std::string>{text};
}

struct Candidate {
    int affinity;
    Note *note;
    Candidate(int value, Note *candidate_note) : affinity(value), note(candidate_note) {}
};

std::vector<std::string> suggest_lines(Store &store, int id, int limit) {
    Note *origin = store.find(id);
    if (origin == 0) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    std::vector<Candidate> candidates;
    std::vector<Note *> all = store.all_notes();
    for (size_t index = 0; index < all.size(); index += 1) {
        Note *note = all[index];
        if (note->id == id || store.has_link(id, note->id)) {
            continue;
        }
        int shared = 0;
        for (size_t left = 0; left < origin->nbrs.size(); left += 1) {
            for (size_t right = 0; right < note->nbrs.size(); right += 1) {
                if (origin->nbrs[left] == note->nbrs[right]) {
                    shared += 1;
                }
            }
        }
        int affinity = shared * 3 + (note->tag == origin->tag ? 5 : 0);
        candidates.push_back(Candidate(affinity, note));
    }
    std::sort(candidates.begin(), candidates.end(), [](const Candidate &one, const Candidate &two) {
        if (one.affinity != two.affinity) {
            return one.affinity > two.affinity;
        }
        return one.note->id < two.note->id;
    });
    int count = limit;
    if (count > static_cast<int>(candidates.size())) {
        count = static_cast<int>(candidates.size());
    }
    std::vector<std::string> lines;
    lines.push_back("SUGGEST " + std::to_string(count));
    for (int index = 0; index < count; index += 1) {
        Candidate &candidate = candidates[static_cast<size_t>(index)];
        Note *note = candidate.note;
        lines.push_back("SUGGEST-ITEM " + std::to_string(note->id) + " " + note->title + " " +
                        note->tag + " " + std::to_string(note->score) + " " +
                        std::to_string(static_cast<int>(note->nbrs.size())) + " " +
                        std::to_string(candidate.affinity));
    }
    return lines;
}

std::vector<std::string> stats_lines(Store &store) {
    return std::vector<std::string>{stats_line(store)};
}
