#include "common.hpp"

namespace engine {
using namespace std;

vector<string> app_inspect(Registry &registry, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    if (!lex_id(args[0])) {
        return {"ERR ARG"};
    }
    const Document *doc = registry.find(args[0]);
    return doc == nullptr ? vector<string>{"ERR NOT_FOUND"} : vector<string>{met_document(*doc)};
}

vector<string> app_filter(Registry &registry, const vector<string> &args) {
    if (args.size() != 6) {
        return {"ERR SYNTAX"};
    }
    if (args[0] != "*" && !lex_category(args[0])) {
        return {"ERR ARG"};
    }
    if (!srch_sort_key(args[4])) {
        return {"ERR ARG"};
    }
    auto minimum = lex_amount(args[1]);
    auto maximum = lex_amount(args[2]);
    auto security = lex_security(args[3]);
    auto limit = lex_limit(args[5]);
    if (!minimum || !maximum || !security || !limit) {
        return {"ERR RANGE"};
    }
    if (*minimum > *maximum) {
        return {"ERR RANGE"};
    }
    vector<Document> rows = srch_filter(registry.records(), args[0], *minimum,
                                        *maximum, *security, args[4], *limit);
    vector<string> lines{"FILTER count=" + to_string(static_cast<i64>(rows.size()))};
    for (const Document &doc : rows) {
        lines.push_back(met_row(doc));
    }
    return lines;
}

vector<string> app_report(Registry &registry, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    auto day = lex_day(args[0]);
    auto top_k = lex_topk(args[1]);
    if (!day || !top_k) {
        return {"ERR RANGE"};
    }
    return met_report(*day, registry.records(), *top_k);
}

int app_run() {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        vector<string> output{"ERR SYNTAX"};
        if (tokens[0] == "REGISTER") {
            output = operations.reg(args);
        } else if (tokens[0] == "UPDATE") {
            output = operations.update(args);
        } else if (tokens[0] == "REMOVE") {
            output = operations.remove(args);
        } else if (tokens[0] == "ROLLBACK") {
            output = operations.rollback(args);
        } else if (tokens[0] == "INSPECT") {
            output = app_inspect(registry, args);
        } else if (tokens[0] == "FILTER") {
            output = app_filter(registry, args);
        } else if (tokens[0] == "REPORT") {
            output = app_report(registry, args);
        }
        for (const string &row : output) {
            cout << row << '\n';
        }
    }
    return 0;
}
}

int main() {
    return engine::app_run();
}
