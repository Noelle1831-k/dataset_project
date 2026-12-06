#include "app.hpp"

#include <set>

int component_count(Store &store) {
    std::set<int> seen;
    int components = 0;
    std::vector<Note *> all = store.all_notes();
    for (size_t index = 0; index < all.size(); index += 1) {
        int start = all[index]->id;
        if (seen.find(start) != seen.end()) {
            continue;
        }
        components += 1;
        seen.insert(start);
        std::vector<int> stack;
        stack.push_back(start);
        while (!stack.empty()) {
            int current = stack.back();
            stack.pop_back();
            Note *node = store.find(current);
            if (node == 0) {
                continue;
            }
            for (size_t cursor = 0; cursor < node->nbrs.size(); cursor += 1) {
                int neighbor = node->nbrs[cursor];
                if (seen.find(neighbor) == seen.end()) {
                    seen.insert(neighbor);
                    stack.push_back(neighbor);
                }
            }
        }
    }
    return components;
}

int truncated_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

long long density_ppm(int note_count, int link_count) {
    if (note_count < 2) {
        return 0;
    }
    long long numerator = 2000000LL * static_cast<long long>(link_count);
    long long denominator = static_cast<long long>(note_count) * (note_count - 1);
    return numerator / denominator;
}

std::string stats_line(Store &store) {
    std::vector<Note *> notes = store.all_notes();
    int note_count = static_cast<int>(notes.size());
    int total_score = 0;
    int max_degree = 0;
    int isolated = 0;
    for (size_t index = 0; index < notes.size(); index += 1) {
        total_score += notes[index]->score;
        int degree = static_cast<int>(notes[index]->nbrs.size());
        if (degree > max_degree) {
            max_degree = degree;
        }
        if (degree == 0) {
            isolated += 1;
        }
    }
    int average = truncated_mean(total_score, note_count);
    int components = component_count(store);
    long long density = density_ppm(note_count, store.link_count);
    return "STATS " + std::to_string(note_count) + " " + std::to_string(store.link_count) + " " +
           std::to_string(components) + " " + std::to_string(average) + " " +
           std::to_string(max_degree) + " " + std::to_string(isolated) + " " +
           std::to_string(density);
}
