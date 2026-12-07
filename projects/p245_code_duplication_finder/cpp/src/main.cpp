#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static string upperCommand(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

static string handle(const vector<string> &fields, Store &store) {
    string command = upperCommand(fields[0]);
    if (command == "ADD" || command == "UPDATE") {
        if (fields.size() != 5) {
            return "ERR ARGS";
        }
        long long blockId = 0;
        long long lineNo = 0;
        if (!parseInteger(fields[1], 1, 999999, blockId)) {
            return "ERR ID";
        }
        if (!parseInteger(fields[3], 1, 1000000000LL, lineNo)) {
            return "ERR LINE";
        }
        if (!validName(fields[2], FILE_LEN)) {
            return "ERR FILE";
        }
        vector<string> tokens;
        if (!parseTokens(fields[4], tokens)) {
            return "ERR TOKENS";
        }
        string error;
        if (command == "ADD") {
            error = addBlock(store, static_cast<int>(blockId), fields[2], lineNo, tokens);
            return error.empty() ? "OK ADD " + to_string(blockId) : error;
        }
        error = updateBlock(store, static_cast<int>(blockId), fields[2], lineNo, tokens);
        return error.empty() ? "OK UPDATE " + to_string(blockId) : error;
    }
    if (command == "DELETE") {
        if (fields.size() != 2) {
            return "ERR ARGS";
        }
        long long blockId = 0;
        if (!parseInteger(fields[1], 1, 999999, blockId)) {
            return "ERR ID";
        }
        string error = deleteBlock(store, static_cast<int>(blockId));
        return error.empty() ? "OK DELETE " + to_string(blockId) : error;
    }
    if (command == "UNDO") {
        if (fields.size() != 1) {
            return "ERR ARGS";
        }
        string message;
        if (!undo(store, message)) {
            return "ERR HISTORY";
        }
        return message;
    }
    if (command == "DUP") {
        if (fields.size() != 2 && fields.size() != 3) {
            return "ERR ARGS";
        }
        long long threshold = 0;
        if (!parseInteger(fields[1], 0, 10000, threshold)) {
            return "ERR NUM";
        }
        long long limit = 20;
        if (fields.size() == 3 && !parseInteger(fields[2], 1, 100, limit)) {
            return "ERR LIMIT";
        }
        findPairs(store, static_cast<int>(threshold), static_cast<int>(limit));
        return "";
    }
    if (command == "LIST") {
        if (fields.size() != 4) {
            return "ERR ARGS";
        }
        if (!validPrefix(fields[1])) {
            return "ERR PREFIX";
        }
        long long minLine = 0;
        long long maxLine = 0;
        if (!parseInteger(fields[2], 1, 1000000000LL, minLine)) {
            return "ERR LINE";
        }
        if (!parseInteger(fields[3], 1, 1000000000LL, maxLine)) {
            return "ERR LINE";
        }
        if (minLine > maxLine) {
            return "ERR RANGE";
        }
        vector<string> lines = listBlocks(store, fields[1], minLine, maxLine);
        for (const string &line : lines) {
            cout << line << "\n";
        }
        return "";
    }
    if (command == "STATS") {
        if (fields.size() != 1) {
            return "ERR ARGS";
        }
        statsLines(store);
        return "";
    }
    return "ERR UNKNOWN";
}

int main() {
    Store store = newStore();
    string line;
    while (getline(cin, line)) {
        vector<string> fields = splitFields(line);
        if (fields.empty()) {
            continue;
        }
        if (upperCommand(fields[0]) == "QUIT") {
            if (fields.size() == 1) {
                return 0;
            }
            cout << "ERR ARGS\n";
            continue;
        }
        string message = handle(fields, store);
        if (!message.empty()) {
            cout << message << "\n";
        }
    }
    return 0;
}
