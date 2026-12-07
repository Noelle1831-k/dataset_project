#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

namespace {
vector<string> report_command(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARGS"};
    }
    if (!lex_is_id(tokens[1])) {
        return {"ERR ID"};
    }
    Dataset* dataset = reg_get(engine.registry, tokens[1]);
    if (dataset == nullptr) {
        return {"ERR NO_DATASET"};
    }
    return met_report(*dataset);
}

vector<string> route(Engine& engine, const vector<string>& tokens, bool& stop) {
    const string command = lex_upper(tokens[0]);
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    if (command == "REGISTER") return ops_register(engine, tokens);
    if (command == "UPSERT") return ops_upsert(engine, tokens);
    if (command == "REMOVE") return ops_remove(engine, tokens);
    if (command == "ROLLBACK") return ops_rollback(engine, tokens);
    if (command == "COMPARE") return srch_compare(engine, tokens);
    if (command == "FILTER") return srch_filter(engine, tokens);
    if (command == "REPORT") return report_command(engine, tokens);
    return {"ERR CMD"};
}
}

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        bool stop = false;
        try {
            lines = route(engine, tokens, stop);
        } catch (...) {
            lines = {"ERR INTERNAL"};
        }
        for (const string& output : lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
