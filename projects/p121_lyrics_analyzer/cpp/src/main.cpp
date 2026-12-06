#include "app.hpp"

Rows doStats(Store &store, const Rows &args) {
    if (args.size() != 1) {
        return Rows{"ERR ARGS"};
    }
    const std::string &sid = args[0];
    if (!validId(sid)) {
        return Rows{"ERR ID"};
    }
    Song *song = store.get(sid);
    if (song == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    return Rows{statsLine(*song)};
}

static Rows handle(Store &store, History &history, const std::string &command,
                   const Rows &args) {
    if (command == "LOAD") {
        return doLoad(store, history, args);
    }
    if (command == "APPEND") {
        return doAppend(store, history, args);
    }
    if (command == "UPDATE") {
        return doUpdate(store, history, args);
    }
    if (command == "DELETE") {
        return doDelete(store, history, args);
    }
    if (command == "UNDO") {
        return doUndo(store, history, args);
    }
    if (command == "LIST") {
        return doList(store, args);
    }
    if (command == "STATS") {
        return doStats(store, args);
    }
    if (command == "TOP") {
        return doTop(store, args);
    }
    if (command == "RANK") {
        return doRank(store, args);
    }
    return Rows{"ERR CMD"};
}

int main(void) {
    Store store;
    History history;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        Rows fields = splitFields(raw);
        if (fields.empty()) {
            continue;
        }
        if (fields[0] == "QUIT" || fields[0] == "EOF") {
            break;
        }
        Rows args(fields.begin() + 1, fields.end());
        Rows rows = handle(store, history, fields[0], args);
        for (size_t i = 0; i < rows.size(); ++i) {
            std::cout << rows[i] << "\n";
        }
    }
    return 0;
}
