#include "app.hpp"

int connected_components(const App &app) {
    std::set<std::string> seen;
    int components = 0;
    for (const std::string &origin : sorted_ids(app)) {
        if (seen.find(origin) != seen.end()) {
            continue;
        }
        components += 1;
        std::vector<std::string> stack;
        stack.push_back(origin);
        seen.insert(origin);
        while (!stack.empty()) {
            std::string current = stack.back();
            stack.pop_back();
            for (const std::string &other : neighbors(app, current)) {
                if (seen.find(other) == seen.end()) {
                    seen.insert(other);
                    stack.push_back(other);
                }
            }
        }
    }
    return components;
}

std::vector<int> enum_counts(const std::vector<Note> &notes,
                             const std::string &field, int size) {
    std::vector<int> counts(size, 0);
    for (const Note &note : notes) {
        int index = -1;
        if (field == "template") {
            index = note.template_id;
        } else if (field == "color") {
            index = note.color_id;
        } else {
            index = note.font_id;
        }
        if (index >= 0 && index < size) {
            counts[index] += 1;
        }
    }
    return counts;
}

void cmd_stats(App &app, const std::vector<std::string> &args) {
    if (!args.empty()) {
        emit_error("SYNTAX");
        return;
    }
    std::vector<Note> notes = all_notes(app);
    int count = static_cast<int>(notes.size());
    int total = 0;
    for (const Note &note : notes) {
        total += note.priority;
    }
    int average = count > 0 ? total / count : 0;
    std::vector<int> priorities;
    for (const Note &note : notes) {
        priorities.push_back(note.priority);
    }
    std::sort(priorities.begin(), priorities.end());
    int median = count > 0 ? priorities[(count - 1) / 2] : 0;
    std::vector<std::pair<std::string, int>> pairs;
    for (const Note &note : notes) {
        pairs.push_back(std::make_pair(note.id, degree(app, note.id)));
    }
    std::pair<std::string, int> hub = pick_hub(pairs);
    std::vector<int> templates = enum_counts(notes, "template", 3);
    std::vector<int> colors = enum_counts(notes, "color", 5);
    std::vector<int> fonts = enum_counts(notes, "font", 3);
    std::cout << "STATS\n";
    std::cout << "NOTES " << count << "\n";
    std::cout << "LINKS " << edge_count(app) << "\n";
    std::cout << "AVGPRI " << average << "\n";
    std::cout << "MEDIAN " << median << "\n";
    std::cout << "HUB " << hub.first << " " << hub.second << "\n";
    std::cout << "COMPONENTS " << connected_components(app) << "\n";
    std::cout << "TEMPLATES";
    for (int value : templates) {
        std::cout << " " << value;
    }
    std::cout << "\nCOLORS";
    for (int value : colors) {
        std::cout << " " << value;
    }
    std::cout << "\nFONTS";
    for (int value : fonts) {
        std::cout << " " << value;
    }
    std::cout << "\n";
}
