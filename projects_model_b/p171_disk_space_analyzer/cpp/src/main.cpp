#include "common.hpp"
using namespace std;
using namespace engine;

static string upper_word(const string &word) {
    string result;
    for (char ch : word) {
        result.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return result;
}

vector<string> engine::route(Registry &registry, Journal &journal,
                             const vector<string> &tokens, bool &stop) {
    stop = false;
    if (tokens.empty()) {
        return {};
    }
    const string command = upper_word(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    if (command == "ADD" && tokens.size() == 4) {
        i64 size = 0;
        string kind;
        if (!lex_size(tokens[2], size) || !lex_kind(tokens[3], kind) || !lex_path(tokens[1])) {
            return {"ERR ARG"};
        }
        return ops_add(registry, journal, tokens[1], size, kind);
    }
    if (command == "UPDATE" && tokens.size() == 3) {
        i64 size = 0;
        if (!lex_size(tokens[2], size) || !lex_path(tokens[1])) {
            return {"ERR ARG"};
        }
        return ops_update(registry, journal, tokens[1], size);
    }
    if (command == "REMOVE" && tokens.size() == 2) {
        if (!lex_path(tokens[1])) {
            return {"ERR ARG"};
        }
        return {ops_remove(registry, journal, tokens[1])};
    }
    if (command == "ROLLBACK" && tokens.size() == 2) {
        i64 steps = 0;
        if (!lex_size(tokens[1], steps)) {
            return {"ERR ARG"};
        }
        return {ops_rollback(registry, journal, steps)};
    }
    if (command == "FILTER" && tokens.size() == 3) {
        string kind;
        i64 minimum = 0;
        if (!lex_kind(tokens[1], kind) || !lex_size(tokens[2], minimum)) {
            return {"ERR ARG"};
        }
        return met_items("FILTER", srch_filter(registry, kind, minimum));
    }
    if (command == "TOP" && tokens.size() == 2) {
        i64 limit = 0;
        if (!lex_size(tokens[1], limit)) {
            return {"ERR ARG"};
        }
        return met_items("TOP", srch_top(registry, limit));
    }
    if (command == "REPORT" && tokens.size() == 1) {
        vector<Entry> entries;
        for (const auto &item : registry.items) {
            entries.push_back(item.second);
        }
        return {met_report(met_summary(entries))};
    }
    return {"ERR SYNTAX"};
}

int engine::main_run() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        const vector<string> lines = route(registry, journal, tokens, stop);
        for (const string &output : lines) {
            cout << output << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

int main() {
    return engine::main_run();
}
