#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> errorLine(Status status) {
    return {"ERR " + statusCode(status)};
}

static vector<string> handleInit(OperationEngine &engine,
                                 const vector<string> &tokens) {
    i64 capacity = 64;
    if (tokens.size() == 1) {
        capacity = 64;
    } else if (tokens.size() == 2) {
        if (tokens[1].find('=') == string::npos) {
            Status status = parseI64(tokens[1], 1, 512, capacity);
            if (status != Status::Ok) {
                return errorLine(status);
            }
        } else {
            vector<string> allowed = {"capacity"};
            map<string, string> fields;
            Status status = parseOptions({tokens[1]}, allowed, fields);
            if (status != Status::Ok) {
                return errorLine(status);
            }
            status = parseI64(fields["capacity"], 1, 512, capacity);
            if (status != Status::Ok) {
                return errorLine(status);
            }
        }
    } else {
        return errorLine(Status::Syntax);
    }
    return engine.init(capacity);
}

static vector<string> handleRegister(OperationEngine &engine,
                                     const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return errorLine(Status::Syntax);
    }
    if (!validId(tokens[1])) {
        return errorLine(Status::BadId);
    }
    string role;
    if (!roleValue(tokens[2], role)) {
        return errorLine(Status::BadRole);
    }
    i64 hp = 0;
    i64 atk = 0;
    Status status = parseI64(tokens[3], 1, 1000, hp);
    if (status != Status::Ok) {
        return errorLine(status);
    }
    status = parseI64(tokens[4], 1, 500, atk);
    if (status != Status::Ok) {
        return errorLine(status);
    }
    OpResult result = engine.registerUnit(tokens[1], role, hp, atk);
    return result.ok ? result.lines : errorLine(result.status);
}

static vector<string> handleEngage(OperationEngine &engine,
                                   const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return errorLine(Status::Syntax);
    }
    if (!validId(tokens[1]) || !validId(tokens[2])) {
        return errorLine(Status::BadId);
    }
    i64 power = 0;
    Status status = parseI64(tokens[3], 0, 500, power);
    if (status != Status::Ok) {
        return errorLine(status);
    }
    OpResult result = engine.engage(tokens[1], tokens[2], power);
    return result.ok ? result.lines : errorLine(result.status);
}

static vector<string> handleReport(OperationEngine &engine,
                                   const vector<string> &tokens) {
    vector<string> allowed = {"role", "top"};
    map<string, string> fields;
    Status status = parseOptions(vector<string>(tokens.begin() + 1,
        tokens.end()), allowed, fields);
    if (status != Status::Ok) {
        return errorLine(status);
    }
    string role;
    bool useRole = false;
    if (fields.count("role") != 0) {
        if (!roleValue(fields["role"], role)) {
            return errorLine(Status::BadRole);
        }
        useRole = true;
    }
    i64 top = 3;
    if (fields.count("top") != 0) {
        status = parseI64(fields["top"], 0, 10, top);
        if (status != Status::Ok) {
            return errorLine(status);
        }
    }
    vector<Unit> units = filterByRole(engine.registry().ordered(), role, useRole);
    return reportLines(units, top);
}

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        vector<string> output;
        bool stop = false;
        if (command == "EXIT" || command == "QUIT") {
            stop = true;
        } else if (command == "INIT") {
            output = handleInit(engine, tokens);
        } else if (command == "REGISTER") {
            output = handleRegister(engine, tokens);
        } else if (command == "ENGAGE") {
            output = handleEngage(engine, tokens);
        } else if (command == "REMOVE") {
            if (tokens.size() != 2) {
                output = errorLine(Status::Syntax);
            } else if (!validId(tokens[1])) {
                output = errorLine(Status::BadId);
            } else {
                OpResult result = engine.removeUnit(tokens[1]);
                output = result.ok ? result.lines : errorLine(result.status);
            }
        } else if (command == "ROLLBACK") {
            i64 steps = 0;
            if (tokens.size() != 2) {
                output = errorLine(Status::Syntax);
            } else {
                Status status = parseI64(tokens[1], 1, 128, steps);
                output = status == Status::Ok ? engine.rollback(steps)
                                              : errorLine(status);
            }
        } else if (command == "REPORT") {
            output = handleReport(engine, tokens);
        } else {
            output = errorLine(Status::Unknown);
        }
        for (const string &entry : output) {
            cout << entry << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
