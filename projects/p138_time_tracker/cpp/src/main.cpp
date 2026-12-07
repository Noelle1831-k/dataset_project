#include "app.hpp"

using namespace std;

static bool isMutation(const string &command) {
    return command == "TASK" || command == "DEL" || command == "START" ||
           command == "STOP" || command == "ALARM";
}

static Result dispatch(Store &store, History &history, const string &command,
                       const vector<string> &args) {
    if (isMutation(command)) {
        Store snapshot = storeSnapshot(store);
        Result result = errResult("ERR CMD");
        if (command == "TASK") {
            result = createTask(store, args);
        } else if (command == "DEL") {
            result = deleteTask(store, args);
        } else if (command == "START") {
            result = startTimer(store, args);
        } else if (command == "STOP") {
            result = stopTimer(store, args);
        } else if (command == "ALARM") {
            result = addAlarm(store, args);
        }
        if (result.ok) {
            historyPush(history, snapshot);
        }
        return result;
    }
    if (command == "QUERY") {
        return runQuery(store, args);
    }
    if (command == "RANK") {
        return runRank(store, args);
    }
    if (command == "STATS") {
        return runStats(store, args);
    }
    return errResult("ERR CMD");
}

int runEngine(istream &input, ostream &output) {
    Store store;
    History history;
    string line;
    while (getline(input, line)) {
        vector<string> tokens;
        tokenizeLine(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        vector<string> args;
        for (size_t index = 1; index < tokens.size(); index += 1) {
            args.push_back(tokens[index]);
        }
        if (command == "QUIT") {
            break;
        }
        Result result;
        if (command == "UNDO") {
            result = historyUndo(history, store);
        } else {
            result = dispatch(store, history, command, args);
        }
        output << result.line << "\n";
    }
    return 0;
}

int main(void) {
    return runEngine(cin, cout);
}
