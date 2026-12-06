#include "app.hpp"

using namespace std;

vector<int> rollFaces(State &state, int count) {
    vector<int> faces;
    for (int d = 0; d < count; d += 1) {
        long long raw = nextRng(state);
        int face = static_cast<int>(raw % state.sides) + 1;
        int drift = 0;
        int level = 0;
        while (level < state.levels) {
            long long step = nextRng(state);
            int kind = static_cast<int>(step % 3);
            if (kind == 0) {
                drift += 1;
            } else if (kind == 1) {
                drift -= 1;
            }
            if (drift > 2 || drift < -2) {
                break;
            }
            level += 1;
        }
        face += drift;
        if (face < 1) {
            face = 1;
        } else if (face > state.sides) {
            face = state.sides;
        }
        faces.push_back(face);
    }
    return faces;
}

vector<string> cmdInit(State &state, const vector<long long> &values, bool ok) {
    if (!ok) {
        return vector<string>{"ERR BAD_ARGS"};
    }
    long long sides = values[0];
    long long dice = values[1];
    long long levels = values[2];
    long long seed = values[3];
    string err = configError(sides, dice, levels);
    if (!err.empty()) {
        return vector<string>{"ERR " + err};
    }
    if (!inRange(seed, 1, MAX_SEED)) {
        return vector<string>{"ERR BAD_RANGE"};
    }
    State fresh = makeStore(static_cast<int>(sides), static_cast<int>(dice), static_cast<int>(levels), seed);
    fresh.inited = true;
    state = fresh;
    string line = "OK INIT " + to_string(sides) + " " + to_string(dice) + " " + to_string(levels);
    return vector<string>{line};
}

vector<string> cmdConfig(State &state, const vector<long long> &values, bool ok) {
    if (!ok) {
        return vector<string>{"ERR BAD_ARGS"};
    }
    long long sides = values[0];
    long long dice = values[1];
    long long levels = values[2];
    string err = configError(sides, dice, levels);
    if (!err.empty()) {
        return vector<string>{"ERR " + err};
    }
    pushHistory(state, "CONFIG", static_cast<int>(sides));
    applyConfig(state, static_cast<int>(sides), static_cast<int>(dice), static_cast<int>(levels));
    string line = "OK CONFIG " + to_string(sides) + " " + to_string(dice) + " " + to_string(levels);
    return vector<string>{line};
}

vector<string> cmdDrop(State &state, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return vector<string>{"ERR BAD_ARGS"};
    }
    long long count = state.dice;
    if (tokens.size() == 2) {
        long long parsed = 0;
        if (!parseInteger(tokens[1], parsed)) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        if (!inRange(parsed, 1, MAX_DICE)) {
            return vector<string>{"ERR BAD_RANGE"};
        }
        count = parsed;
    }
    if (isFull(state)) {
        return vector<string>{"ERR FULL"};
    }
    pushHistory(state, "DROP", state.nextId);
    vector<int> faces = rollFaces(state, static_cast<int>(count));
    Roll roll = addRoll(state, faces);
    string body;
    for (size_t i = 0; i < faces.size(); i += 1) {
        if (i > 0) {
            body += ",";
        }
        body += to_string(faces[i]);
    }
    string line = "ROLL " + to_string(roll.id) + " " + body + " TOTAL " + to_string(roll.total);
    return vector<string>{line};
}
