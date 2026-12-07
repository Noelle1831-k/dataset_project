#include <iostream>

#include "app.hpp"

static vector<string> failure(const char *code) {
    return {"ERR " + string(code)};
}

static bool number(const string &token, int &out) {
    return parseInteger(token, -100000000, 100000000, out);
}

static vector<string> layerCommand(Doodle &doodle, const vector<string> &args) {
    if (args.size() < 2) {
        return failure("ARGS");
    }
    const string &action = args[0];
    if (action == "ADD") {
        if (args.size() != 3) {
            return failure("ARGS");
        }
        int layerId = 0;
        if (!number(args[1], layerId)) {
            return failure("INT");
        }
        if (layerId < 1 || layerId > 1000000) {
            return failure("RANGE");
        }
        const char *error = addLayer(doodle, layerId, args[2]);
        return error == nullptr ? vector<string>() : failure(error);
    }
    if (action == "MOVE" || action == "DROP") {
        size_t expected = action == "MOVE" ? 3 : 2;
        if (args.size() != expected) {
            return failure("ARGS");
        }
        int layerId = 0;
        if (!number(args[1], layerId)) {
            return failure("INT");
        }
        const char *error = nullptr;
        if (action == "MOVE") {
            int position = 0;
            if (!number(args[2], position)) {
                return failure("INT");
            }
            error = moveLayer(doodle, layerId, position);
        } else {
            error = dropLayer(doodle, layerId);
        }
        return error == nullptr ? vector<string>() : failure(error);
    }
    return failure("CMD");
}

static vector<string> drawCommand(Doodle &doodle, const vector<string> &args) {
    if (args.size() != 9) {
        return failure("ARGS");
    }
    int values[8];
    for (int index = 0; index < 8; index += 1) {
        if (!number(args[index], values[index])) {
            return failure("INT");
        }
    }
    int color = 0;
    if (!parseColor(args[8], color)) {
        return failure("COLOR");
    }
    if (values[6] < 1 || values[6] > 64 ||
        values[7] < 0 || values[7] > 10000) {
        return failure("RANGE");
    }
    const char *error = drawStroke(doodle, values[0], values[1], values[2],
                                   values[3], values[4], values[5], values[6],
                                   values[7], color);
    return error == nullptr ? vector<string>() : failure(error);
}

static vector<string> queryCommand(Doodle &doodle, const vector<string> &args) {
    if (args.empty()) {
        return failure("ARGS");
    }
    const string &kind = args[0];
    if (kind == "LIST" && args.size() == 1) {
        return listView(doodle);
    }
    if (kind == "STATS" && args.size() == 1) {
        return statsView(doodle);
    }
    if (kind == "GET" || kind == "LAYER" || kind == "TOP" ||
        kind == "HIST") {
        if (args.size() != 2) {
            return failure("ARGS");
        }
        int value = 0;
        if (!number(args[1], value)) {
            return failure("INT");
        }
        if (kind == "GET") {
            return getStroke(doodle, value);
        }
        if (kind == "LAYER") {
            return layerView(doodle, value);
        }
        if (kind == "TOP") {
            if (value < 1 || value > 1000) {
                return failure("RANGE");
            }
            return rankView(doodle, value);
        }
        if (value < 1 || value > 32) {
            return failure("RANGE");
        }
        return histogramView(doodle, value);
    }
    return failure("CMD");
}

static vector<string> dispatch(Doodle &doodle, const vector<string> &parts) {
    const string &command = parts[0];
    vector<string> args(parts.begin() + 1, parts.end());
    if (command == "SETUP") {
        if (args.size() != 2) {
            return failure("ARGS");
        }
        int width = 0;
        int height = 0;
        if (!number(args[0], width) || !number(args[1], height)) {
            return failure("INT");
        }
        if (width < 1 || width > 10000 || height < 1 || height > 10000) {
            return failure("RANGE");
        }
        doodle = Doodle(width, height);
        return vector<string>();
    }
    if (command == "LAYER") {
        return layerCommand(doodle, args);
    }
    if (command == "DRAW") {
        return drawCommand(doodle, args);
    }
    if (command == "ERASE") {
        if (args.size() != 1) {
            return failure("ARGS");
        }
        int strokeId = 0;
        if (!number(args[0], strokeId)) {
            return failure("INT");
        }
        const char *error = eraseStroke(doodle, strokeId);
        return error == nullptr ? vector<string>() : failure(error);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return failure("ARGS");
        }
        const char *error = undo(doodle);
        return error == nullptr ? vector<string>() : failure(error);
    }
    if (command == "QUERY") {
        return queryCommand(doodle, args);
    }
    return failure("CMD");
}

int main() {
    Doodle doodle(0, 0);
    string line;
    while (getline(cin, line)) {
        vector<string> parts = splitTokens(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        vector<string> output = dispatch(doodle, parts);
        for (const string &text : output) {
            cout << text << "\n";
        }
    }
    return 0;
}
