#include "app.hpp"

vector<string> rankEntries(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARG");
    }
    int limit = 0;
    if (!parseUint(tokens[1], 1, 100, limit)) {
        return vector<string>(1, "ERR ARG");
    }
    vector<Entry> entries = store.allEntries();
    sort(entries.begin(), entries.end(), [](const Entry &left, const Entry &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.eid < right.eid;
    });
    int shown = limit;
    if (shown > static_cast<int>(entries.size())) {
        shown = static_cast<int>(entries.size());
    }
    vector<string> lines;
    lines.push_back("RANK " + to_string(shown));
    int position = 1;
    int index = 0;
    while (index < shown) {
        const Entry &entry = entries[index];
        lines.push_back("R " + to_string(position) + " " + to_string(entry.eid) + " " +
                        entry.vault + " " + to_string(entry.score) + " " + entry.grade);
        position += 1;
        index += 1;
    }
    return lines;
}
