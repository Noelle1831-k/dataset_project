#include "app.hpp"

using namespace std;

string formatItem(const Exercise &record) {
    return "ITEM " + record.id + " " + record.type +
           " sets=" + to_string(record.sets) +
           " reps=" + to_string(record.reps) +
           " load=" + to_string(record.load) +
           " dur=" + to_string(record.duration) +
           " sessions=" + to_string(record.sessions) +
           " score=" + to_string(recordScore(record));
}

vector<string> renderList(State &state, const QuerySpec &spec) {
    vector<int> indices = sortedIndices(state);
    vector<const Exercise *> records;
    for (size_t index = 0; index < indices.size(); index += 1) {
        const Exercise &record = state.exercises[indices[index]];
        if (!spec.hasType || record.type == spec.type) {
            records.push_back(&record);
        }
    }
    vector<string> lines;
    lines.push_back("LIST " + to_string(records.size()));
    for (size_t index = 0; index < records.size(); index += 1) {
        lines.push_back(formatItem(*records[index]));
    }
    return lines;
}

vector<string> renderTop(State &state, const string &token) {
    int limit = 0;
    if (!inRange(token, 1, 1000, limit)) {
        return vector<string>{"ERR BAD_ARG"};
    }
    vector<const Exercise *> selected = topRecords(state, limit);
    vector<string> lines;
    lines.push_back("RANK " + to_string(selected.size()));
    for (size_t index = 0; index < selected.size(); index += 1) {
        lines.push_back("R " + to_string(index + 1) + " " + selected[index]->id +
                        " " + to_string(recordScore(*selected[index])));
    }
    return lines;
}

vector<string> executeQuery(State &state, const vector<string> &tokens) {
    if (!state.ready) {
        return vector<string>{"ERR NO_INIT"};
    }
    QuerySpec spec = parseQueryMode(tokens);
    if (!spec.error.empty()) {
        return vector<string>{"ERR " + spec.error};
    }
    if (spec.mode == "LIST") {
        return renderList(state, spec);
    }
    if (spec.mode == "TOP") {
        return renderTop(state, tokens[2]);
    }
    if (spec.mode == "STATS") {
        return vector<string>{formatStats(state)};
    }
    return formatTips(state);
}
