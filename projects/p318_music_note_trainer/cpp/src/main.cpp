#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

static bool checkArguments(const vector<string> &args, size_t count,
                           vector<long long> &values, string &error) {
    if (args.size() != count) {
        error = "ERR SYNTAX";
        return false;
    }
    if (!parseIntegers(args, values)) {
        error = "ERR TYPE";
        return false;
    }
    return true;
}

static string handleAdd(Store &store, vector<HistoryEntry> &history,
                        const vector<string> &args) {
    vector<long long> values;
    string error;
    if (!checkArguments(args, 4, values, error)) {
        return error;
    }
    if (!inIntegerRange(values[0], 1, 999999) || !inIntegerRange(values[1], 0, 11)) {
        return "ERR RANGE";
    }
    if (!inIntegerRange(values[2], 1, 12) || !inIntegerRange(values[3], 1, 5)) {
        return "ERR RANGE";
    }
    return addExercise(store, history, static_cast<int>(values[0]),
                       static_cast<int>(values[1]), static_cast<int>(values[2]),
                       static_cast<int>(values[3]));
}

static string handleAnswer(Store &store, vector<HistoryEntry> &history,
                           const vector<string> &args) {
    vector<long long> values;
    string error;
    if (!checkArguments(args, 2, values, error)) {
        return error;
    }
    if (!inIntegerRange(values[0], 1, 999999) || !inIntegerRange(values[1], 0, 11)) {
        return "ERR RANGE";
    }
    return answerExercise(store, history, static_cast<int>(values[0]),
                          static_cast<int>(values[1]));
}

static string handleUpdate(Store &store, vector<HistoryEntry> &history,
                           const vector<string> &args) {
    vector<long long> values;
    string error;
    if (!checkArguments(args, 4, values, error)) {
        return error;
    }
    if (!inIntegerRange(values[0], 1, 999999) || !inIntegerRange(values[1], 0, 11)) {
        return "ERR RANGE";
    }
    if (!inIntegerRange(values[2], 1, 12) || !inIntegerRange(values[3], 1, 5)) {
        return "ERR RANGE";
    }
    return updateExercise(store, history, static_cast<int>(values[0]),
                          static_cast<int>(values[1]), static_cast<int>(values[2]),
                          static_cast<int>(values[3]));
}

static string handleDelete(Store &store, vector<HistoryEntry> &history,
                           const vector<string> &args) {
    vector<long long> values;
    string error;
    if (!checkArguments(args, 1, values, error)) {
        return error;
    }
    if (!inIntegerRange(values[0], 1, 999999)) {
        return "ERR RANGE";
    }
    return deleteExercise(store, history, static_cast<int>(values[0]));
}

int main(void) {
    Store store;
    vector<HistoryEntry> history;
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> args;
        if (!splitCommand(line, command, args)) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        string output;
        if (command == "ADD") {
            output = handleAdd(store, history, args);
        } else if (command == "ANSWER") {
            output = handleAnswer(store, history, args);
        } else if (command == "UPDATE") {
            output = handleUpdate(store, history, args);
        } else if (command == "DELETE") {
            output = handleDelete(store, history, args);
        } else if (command == "UNDO") {
            if (!args.empty()) {
                output = "ERR SYNTAX";
            } else if (!historyUndo(store, history)) {
                output = "ERR EMPTY_HISTORY";
            } else {
                output = "OK UNDO";
            }
        } else if (command == "RANK") {
            vector<long long> values;
            string error;
            if (!checkArguments(args, 3, values, error)) {
                output = error;
            } else {
                bool valid = inIntegerRange(values[0], 1, 5)
                    && inIntegerRange(values[1], 1, 5)
                    && inIntegerRange(values[2], 0, 100000) && values[0] <= values[1];
                if (!valid) {
                    output = "ERR RANGE";
                } else {
                    vector<Exercise *> rows = rankingTop(store,
                        static_cast<int>(values[0]), static_cast<int>(values[1]),
                        static_cast<int>(values[2]));
                    cout << "RANK " << rows.size() << "\n";
                    for (size_t index = 0; index < rows.size(); ++index) {
                        cout << formatRankRow(*rows[index]) << "\n";
                    }
                    continue;
                }
            }
        } else if (command == "STATS") {
            output = args.empty() ? statsLine(store) : "ERR SYNTAX";
        } else {
            output = "ERR SYNTAX";
        }
        cout << output << "\n";
    }
    return 0;
}
