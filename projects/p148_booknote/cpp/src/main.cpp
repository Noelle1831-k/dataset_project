#include "app.hpp"

#include <iostream>
#include <utility>

namespace bn {

namespace {

std::vector<std::string> listCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    return listNotes(store, args[0]);
}

std::vector<std::string> searchCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    if (!validToken(args[1])) {
        return {"ERR BAD_TOKEN"};
    }
    return searchNotes(store, args[0], args[1]);
}

std::vector<std::string> rankCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    int k = 0;
    if (!parseUint(args[1], 1, MAX_UNDO, k)) {
        return {"ERR BAD_NUM"};
    }
    return rankNotes(store, args[0], k);
}

std::vector<std::string> statsCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    return statsLine(store, args[0]);
}

std::vector<std::string> topsCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG_COUNT"};
    }
    int k = 0;
    if (!parseUint(args[0], 1, MAX_UNDO, k)) {
        return {"ERR BAD_NUM"};
    }
    return topBooks(store, k);
}

}  // namespace

int dispatch(Store &store, const std::vector<std::string> &tokens,
             std::vector<std::string> &out) {
    std::string command = upper(tokens[0]);
    std::vector<std::string> args;
    for (std::size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    std::vector<std::string> result;
    if (command == "BOOK") {
        result = handleBook(store, args);
    } else if (command == "NOTE") {
        result = handleNote(store, args);
    } else if (command == "REVISE") {
        result = handleRevise(store, args);
    } else if (command == "DEL") {
        result = handleDel(store, args);
    } else if (command == "UNDO") {
        result = handleUndo(store, args);
    } else if (command == "LIST") {
        result = listCommand(store, args);
    } else if (command == "SEARCH") {
        result = searchCommand(store, args);
    } else if (command == "RANK") {
        result = rankCommand(store, args);
    } else if (command == "STATS") {
        result = statsCommand(store, args);
    } else if (command == "TOPS") {
        result = topsCommand(store, args);
    } else if (command == "QUIT") {
        return 0;
    } else {
        result.push_back("ERR UNKNOWN_CMD");
    }
    for (std::size_t i = 0; i < result.size(); i += 1) {
        out.push_back(result[i]);
    }
    return 1;
}

}  // namespace bn

int main() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    bn::Store store;
    std::vector<std::string> out;
    for (std::size_t i = 0; i < lines.size(); i += 1) {
        std::vector<std::string> tokens = bn::tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        int keep = bn::dispatch(store, tokens, out);
        if (keep == 0) {
            break;
        }
    }
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
