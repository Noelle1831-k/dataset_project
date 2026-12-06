#include "app.hpp"

#include <iostream>

using namespace std;

namespace app {

bool isMutation(const string &name) {
    const char *names[] = {"SPAWN", "ENGAGE", "RELOAD", "UPGRADE"};
    for (int i = 0; i < 4; i++) {
        if (name == names[i]) {
            return true;
        }
    }
    return false;
}

string handleInit(World &world, vector<Snapshot> &stack, const vector<string> &tokens) {
    if (!hasArgs(tokens, 2)) {
        return err("ARGS");
    }
    int soldiers = 0;
    int funds = 0;
    if (!argInt(tokens, 1, soldiers) || !argInt(tokens, 2, funds)) {
        return err("ARGS");
    }
    if (!inRange(soldiers, 1, 20) || !inRange(funds, 0, 100000)) {
        return err("RANGE");
    }
    clearHistory(stack);
    world = makeWorld(soldiers, funds);
    return "OK INIT soldiers=" + to_string(soldiers) + " funds=" + to_string(funds);
}

string handleMutation(World &world, vector<Snapshot> &stack, const vector<string> &tokens) {
    string name = cmdName(tokens);
    pushHistory(stack, world);
    string out;
    if (name == "SPAWN") {
        out = spawnEnemy(world, tokens);
    } else if (name == "ENGAGE") {
        out = engage(world, tokens);
    } else if (name == "RELOAD") {
        out = reloadWeapon(world, tokens);
    } else {
        out = upgradeWeapon(world, tokens);
    }
    if (out.compare(0, 3, "OK ") != 0) {
        Snapshot discarded;
        popHistory(stack, discarded);
    }
    return out;
}

string processTokens(World &world, vector<Snapshot> &stack, const vector<string> &tokens) {
    string name = cmdName(tokens);
    if (name == "INIT") {
        return handleInit(world, stack, tokens);
    }
    if (!world.inited) {
        return err("NO_INIT");
    }
    if (name == "UNDO") {
        if (!hasArgs(tokens, 0)) {
            return err("ARGS");
        }
        return undoAction(world, stack);
    }
    if (name == "QUERY") {
        return queryDispatch(world, tokens);
    }
    if (name == "STATS") {
        if (!hasArgs(tokens, 0)) {
            return err("ARGS");
        }
        return statsReport(world);
    }
    if (isMutation(name)) {
        return handleMutation(world, stack, tokens);
    }
    return err("UNKNOWN_CMD");
}

}  // namespace app

using namespace app;

int main(void) {
    World world = emptyWorld();
    vector<Snapshot> stack;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (cmdName(tokens) == "QUIT") {
            break;
        }
        string out = processTokens(world, stack, tokens);
        if (!out.empty()) {
            cout << out << "\n";
        }
    }
    return 0;
}
