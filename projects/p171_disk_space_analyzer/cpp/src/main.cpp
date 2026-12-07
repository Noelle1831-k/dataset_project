#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> dispatch(const std::string &verb, const std::vector<std::string> &args,
                                  Store &store, History &history) {
    std::vector<std::string> out;
    if (verb == "ADD") {
        if (args.size() != 3) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        long long size = 0;
        bool okName = validLabel(args[0], kMaxNameLen);
        bool okSize = parseUint(args[1], size);
        bool okDir = validLabel(args[2], kMaxDirLen);
        if (!okName || !okSize || !okDir) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(opAdd(store, history, args[0], size, args[2]));
        return out;
    }
    if (verb == "UPD") {
        if (args.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        long long eid = 0;
        long long size = 0;
        if (!parseUint(args[0], eid) || !parseUint(args[1], size) || eid < 1) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(opUpdate(store, history, static_cast<int>(eid), size));
        return out;
    }
    if (verb == "DEL") {
        if (args.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        long long eid = 0;
        if (!parseUint(args[0], eid) || eid < 1) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(opDelete(store, history, static_cast<int>(eid)));
        return out;
    }
    if (verb == "UNDO") {
        if (args.size() > 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int count = 1;
        if (args.size() == 1 && !parseCount(args[0], kMaxUndo, count)) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(opUndo(store, history, count));
        return out;
    }
    if (verb == "LIST") {
        if (args.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        long long floor = 0;
        bool wildcard = args[0] == "*";
        if (!wildcard && !validLabel(args[0], kMaxDirLen)) {
            out.push_back("ERR ARG");
            return out;
        }
        if (!parseUint(args[1], floor)) {
            out.push_back("ERR ARG");
            return out;
        }
        return listRows(store, args[0], floor);
    }
    if (verb == "TOP") {
        if (args.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int k = 0;
        if (!parseCount(args[0], kMaxTop, k)) {
            out.push_back("ERR ARG");
            return out;
        }
        return topRows(store, k);
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        out.push_back(statsLine(store));
        return out;
    }
    if (verb == "DIRS") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return dirsLines(store);
    }
    out.push_back("ERR SYNTAX");
    return out;
}

int run(std::istream &input) {
    Store store;
    History history;
    std::string raw;
    while (std::getline(input, raw)) {
        std::string verb;
        std::vector<std::string> args;
        classify(raw, verb, args);
        if (verb.empty()) {
            continue;
        }
        if (verb == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(verb, args, store, history);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return run(std::cin);
}
