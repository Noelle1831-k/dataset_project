#include "app.hpp"

static void dispatchTokens(const vector<string> &tokens) {
    const string &name = tokens[0];
    if (name == "UNDO") {
        if (tokens.size() != 1) {
            printf("ERR ARG\n");
            return;
        }
        undoCommand();
    } else if (name == "LIST_ADD") {
        handleListAdd(tokens);
    } else if (name == "ITEM_ADD") {
        handleItemAdd(tokens);
    } else if (name == "ITEM_UPDATE") {
        handleItemUpdate(tokens);
    } else if (name == "ITEM_REMOVE") {
        handleItemRemove(tokens);
    } else if (name == "CHECK") {
        handleCheck(tokens);
    } else if (name == "ROUTE") {
        handleRoute(tokens);
    } else if (name == "TOTAL") {
        handleTotal(tokens);
    } else if (name == "TOP") {
        handleTop(tokens);
    } else if (name == "STATS") {
        handleStats(tokens);
    } else if (name == "FILTER") {
        handleFilter(tokens);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    resetStore();
    resetHistory();
    string line;
    vector<string> tokens;
    while (getline(cin, line)) {
        splitWs(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        if ((int)tokens.size() > MAX_TOKENS) {
            printf("ERR ARG\n");
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        dispatchTokens(tokens);
    }
    return 0;
}
