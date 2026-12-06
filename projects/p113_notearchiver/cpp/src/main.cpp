#include "app.hpp"
#include <iostream>
using namespace std;

static void reject(const string &code) {
    cout << "ERR " << code << "\n";
}

static void handleAdd(const vector<string> &tokens, App &app) {
    if (tokens.size() != 5) {
        reject("ARGS");
        return;
    }
    int noteId = 0;
    int score = 0;
    bool idOk = parseId(tokens[1], noteId);
    bool scoreOk = parseUint(tokens[3], score);
    if (!idOk || !scoreOk) {
        reject("INT");
        return;
    }
    if (!validName(tokens[2]) || !validName(tokens[4])) {
        reject("NAME");
        return;
    }
    if (!scoreInRange(score)) {
        reject("RANGE");
        return;
    }
    string error = mutateAdd(app, noteId, tokens[2], score, tokens[4]);
    if (!error.empty()) {
        reject(error);
    } else {
        cout << "OK ADD " << noteId << "\n";
    }
}

static void handleStateChange(const vector<string> &tokens, App &app, bool archived) {
    const string command = archived ? "ARCH" : "REST";
    if (tokens.size() != 2) {
        reject("ARGS");
        return;
    }
    int noteId = 0;
    if (!parseId(tokens[1], noteId)) {
        reject("INT");
        return;
    }
    string error = archived ? mutateArchive(app, noteId) : mutateRestore(app, noteId);
    if (!error.empty()) {
        reject(error);
    } else {
        cout << "OK " << command << " " << noteId << "\n";
    }
}

static void handleTag(const vector<string> &tokens, App &app) {
    if (tokens.size() != 3) {
        reject("ARGS");
        return;
    }
    int noteId = 0;
    if (!parseId(tokens[1], noteId)) {
        reject("INT");
        return;
    }
    if (!validName(tokens[2])) {
        reject("NAME");
        return;
    }
    string error = mutateTag(app, noteId, tokens[2]);
    if (!error.empty()) {
        reject(error);
    } else {
        cout << "OK TAG " << noteId << " " << tokens[2] << "\n";
    }
}

static void handleSearch(const vector<string> &tokens, App &app) {
    if (tokens.size() != 3) {
        reject("ARGS");
        return;
    }
    if (!validName(tokens[1])) {
        reject("NAME");
        return;
    }
    int minimum = 0;
    if (!parseUint(tokens[2], minimum)) {
        reject("INT");
        return;
    }
    if (!scoreInRange(minimum)) {
        reject("RANGE");
        return;
    }
    vector<Note *> matches = searchArchived(app.state, tokens[1], minimum);
    rankMatches(matches);
    cout << "OK " << matches.size() << "\n";
    for (Note *note : matches) {
        cout << "N " << note->id << " " << note->score << " " << note->notebook << "\n";
    }
}

static void handleStats(const vector<string> &tokens, App &app) {
    if (tokens.size() != 2) {
        reject("ARGS");
        return;
    }
    if (!validName(tokens[1])) {
        reject("NAME");
        return;
    }
    cout << formatStats(computeStats(app.state, tokens[1])) << "\n";
}

static void handleUndo(App &app) {
    string error = undoLast(app);
    if (!error.empty()) {
        reject(error);
    } else {
        cout << "OK UNDO\n";
    }
}

void dispatch(const vector<string> &tokens, App &app) {
    const string &command = tokens[0];
    if (command == "ADD") {
        handleAdd(tokens, app);
    } else if (command == "ARCH" || command == "REST") {
        handleStateChange(tokens, app, command == "ARCH");
    } else if (command == "TAG") {
        handleTag(tokens, app);
    } else if (command == "SEARCH") {
        handleSearch(tokens, app);
    } else if (command == "STATS") {
        handleStats(tokens, app);
    } else if (command == "UNDO") {
        if (tokens.size() != 1) {
            reject("ARGS");
        } else {
            handleUndo(app);
        }
    } else {
        reject("CMD");
    }
}

int main() {
    App app;
    initApp(app);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            reject("ARGS");
            continue;
        }
        dispatch(tokens, app);
    }
    return 0;
}
