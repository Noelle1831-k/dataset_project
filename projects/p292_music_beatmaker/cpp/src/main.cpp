#include "app.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<string> error(const string &code) {
    return {"ERR " + code};
}

string kindName(int kind) {
    if (kind == KIND_ADD) {
        return "ADD";
    }
    if (kind == KIND_SET) {
        return "SET";
    }
    return "DEL";
}

vector<string> handleConfig(App &app, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return error("ARGS");
    }
    int values[3] = {0, 0, 0};
    for (int index = 1; index <= 3; index += 1) {
        int code = bounded(tokens[index], 0, 300, values[index - 1]);
        if (code == 1) {
            return error("ARGS");
        }
        if (code == 2) {
            return error("RANGE");
        }
    }
    int bpm = values[0];
    int swing = values[1];
    int grid = values[2];
    if (bpm < 40 || bpm > 300 || swing > 100 || grid < 1 || grid > 16) {
        return error("RANGE");
    }
    changeConfig(app, bpm, swing, grid);
    return {"OK CONFIG bpm=" + to_string(bpm) + " swing=" + to_string(swing)
            + " grid=" + to_string(grid)};
}

vector<string> handleAdd(App &app, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return error("ARGS");
    }
    const string &id = tokens[1];
    const string &sound = tokens[2];
    if (!isId(id)) {
        return error("ID");
    }
    if (!isSound(sound)) {
        return error("SOUND");
    }
    int step = 0;
    int velocity = 0;
    int code = bounded(tokens[3], 0, 63, step);
    if (code == 1) {
        return error("ARGS");
    }
    if (code == 2) {
        return error("RANGE");
    }
    code = bounded(tokens[4], 1, 127, velocity);
    if (code == 1) {
        return error("ARGS");
    }
    if (code == 2) {
        return error("RANGE");
    }
    string result = addHit(app, id, sound, step, velocity);
    if (!result.empty()) {
        return error(result);
    }
    return {"OK ADD " + id};
}

vector<string> handleSet(App &app, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return error("ARGS");
    }
    const string &id = tokens[1];
    const string &field = tokens[2];
    const string &raw = tokens[3];
    if (!isId(id)) {
        return error("ID");
    }
    if (!isField(field)) {
        return error("FIELD");
    }
    if (findHit(app, id) == nullptr) {
        return error("NOTFOUND");
    }
    string soundValue;
    int numberValue = 0;
    string shown = raw;
    if (field == "sound") {
        if (!isSound(raw)) {
            return error("SOUND");
        }
        soundValue = raw;
    } else {
        int high = field == "step" ? 63 : 127;
        int code = bounded(raw, 0, high, numberValue);
        if (code == 1) {
            return error("ARGS");
        }
        if (code == 2) {
            return error("RANGE");
        }
        if (field == "vel" && numberValue < 1) {
            return error("RANGE");
        }
        shown = to_string(numberValue);
    }
    string result = setHit(app, id, field, soundValue, numberValue);
    if (!result.empty()) {
        return error(result);
    }
    return {"OK SET " + id + " " + field + " " + shown};
}

vector<string> handleDel(App &app, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return error("ARGS");
    }
    const string &id = tokens[1];
    if (!isId(id)) {
        return error("ID");
    }
    string result = deleteHit(app, id);
    if (!result.empty()) {
        return error(result);
    }
    return {"OK DEL " + id};
}

vector<string> handleUndo(App &app, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return error("ARGS");
    }
    UndoRec record;
    if (!undoLast(app, record)) {
        return error("EMPTY");
    }
    return {"OK UNDO " + kindName(record.kind) + " " + record.id};
}

vector<string> handleQuery(App &app, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return error("ARGS");
    }
    const string &sound = tokens[1];
    if (sound != "*" && !isSound(sound)) {
        return error("SOUND");
    }
    int low = 0;
    int high = 0;
    int code = bounded(tokens[2], 0, 63, low);
    if (code == 1) {
        return error("ARGS");
    }
    if (code == 2) {
        return error("RANGE");
    }
    code = bounded(tokens[3], 0, 63, high);
    if (code == 1) {
        return error("ARGS");
    }
    if (code == 2) {
        return error("RANGE");
    }
    if (low > high) {
        return error("RANGE");
    }
    vector<Hit> hits = queryHits(app, sound, low, high);
    vector<string> lines;
    lines.push_back("Q " + to_string(hits.size()));
    for (const Hit &hit : hits) {
        lines.push_back("H " + hit.id + " " + hit.sound + " "
                        + to_string(hit.step) + " " + to_string(hit.vel));
    }
    return lines;
}

vector<string> handleRank(App &app, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return error("ARGS");
    }
    int limit = 0;
    int code = bounded(tokens[1], 1, 100, limit);
    if (code == 1) {
        return error("ARGS");
    }
    if (code == 2) {
        return error("RANGE");
    }
    vector<RankRow> rows = topRanked(app, limit);
    vector<string> lines;
    lines.push_back("K " + to_string(rows.size()));
    for (const RankRow &row : rows) {
        lines.push_back("R " + to_string(row.rank) + " " + row.id
                        + " " + to_string(row.score));
    }
    return lines;
}

vector<string> handleStats(App &app, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return error("ARGS");
    }
    return {formatStats(computeStats(app))};
}

vector<string> dispatch(App &app, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "CONFIG") {
        return handleConfig(app, tokens);
    }
    if (command == "ADD") {
        return handleAdd(app, tokens);
    }
    if (command == "SET") {
        return handleSet(app, tokens);
    }
    if (command == "DEL") {
        return handleDel(app, tokens);
    }
    if (command == "UNDO") {
        return handleUndo(app, tokens);
    }
    if (command == "QUERY") {
        return handleQuery(app, tokens);
    }
    if (command == "RANK") {
        return handleRank(app, tokens);
    }
    if (command == "STATS") {
        return handleStats(app, tokens);
    }
    return error("CMD");
}

int main() {
    App app = makeApp();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        for (const string &output : dispatch(app, tokens)) {
            cout << output << "\n";
        }
    }
    return 0;
}
