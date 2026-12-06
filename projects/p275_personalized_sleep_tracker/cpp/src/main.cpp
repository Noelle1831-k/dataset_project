#include "app.hpp"

using namespace std;

bool dispatch(World &world, const string &line) {
    vector<string> toks = tokenize(line);
    if (toks.empty()) {
        return true;
    }
    const string &command = toks[0];
    if (command == "EOF" || command == "QUIT") {
        return false;
    }
    if (command == "USER") {
        handleUser(world, toks);
    } else if (command == "LOG") {
        handleLog(world, toks);
    } else if (command == "UPD") {
        handleUpd(world, toks);
    } else if (command == "DEL") {
        handleDel(world, toks);
    } else if (command == "UNDO") {
        handleUndo(world, toks);
    } else if (command == "LIST") {
        handleList(world, toks);
    } else if (command == "STATS") {
        handleStats(world, toks);
    } else if (command == "RANK") {
        handleRank(world, toks);
    } else if (command == "REC") {
        handleRec(world, toks);
    } else {
        cout << "ERR UNKNOWN\n";
    }
    return true;
}

int main() {
    World world;
    string line;
    while (getline(cin, line)) {
        if (!dispatch(world, line)) {
            break;
        }
    }
    return 0;
}
