#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct DispatchResult {
    vector<string> lines;
    bool stop = false;
};

DispatchResult handleFilter(Registry& registry, const vector<string>& args) {
    DispatchResult result;
    if (args.size() != 4) {
        result.lines = {"ERR SYNTAX"};
        return result;
    }
    i64 low = 0;
    i64 high = 0;
    if (decodeBound(args[0], 0, 100, low) != Status::Ok ||
        decodeBound(args[1], 0, 100, high) != Status::Ok) {
        result.lines = {"ERR VALUE"};
        return result;
    }
    if (low > high) {
        result.lines = {"ERR BAD_RANGE"};
        return result;
    }
    const string& symptom = args[2];
    if (symptom != "*" && !validSymptom(symptom)) {
        result.lines = {"ERR SYNTAX"};
        return result;
    }
    const string& order = args[3];
    const vector<string>& orders = sortOrders();
    if (find(orders.begin(), orders.end(), order) == orders.end()) {
        result.lines = {"ERR BAD_ARG"};
        return result;
    }
    result.lines = filterConditions(registry, static_cast<int>(low), static_cast<int>(high),
                                   symptom, order);
    return result;
}

DispatchResult handleAnalyze(Registry& registry, const vector<string>& args) {
    DispatchResult result;
    if (args.size() != 1) {
        result.lines = {"ERR SYNTAX"};
        return result;
    }
    vector<string> symptoms;
    if (decodeSymptoms(args[0], symptoms) != Status::Ok) {
        result.lines = {"ERR SYNTAX"};
        return result;
    }
    set<string> query(symptoms.begin(), symptoms.end());
    result.lines = analyze(registry, query);
    return result;
}

DispatchResult dispatch(OperationEngine& operations, Registry& registry,
                        const vector<string>& tokens) {
    DispatchResult result;
    const string& verb = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (verb == "EXIT" || verb == "QUIT") {
        result.stop = true;
        return result;
    }
    if (verb == "REGISTER") {
        result.lines = operations.registerCmd(args);
    } else if (verb == "UPDATE") {
        result.lines = operations.updateCmd(args);
    } else if (verb == "REMOVE") {
        result.lines = operations.removeCmd(args);
    } else if (verb == "ANALYZE") {
        result = handleAnalyze(registry, args);
    } else if (verb == "FILTER") {
        result = handleFilter(registry, args);
    } else if (verb == "ROLLBACK") {
        result.lines = operations.rollbackCmd(args);
    } else if (verb == "REPORT") {
        if (args.empty()) {
            result.lines = buildReport(registry);
        } else {
            result.lines = {"ERR SYNTAX"};
        }
    } else {
        result.lines = {"ERR UNKNOWN_CMD"};
    }
    return result;
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        DispatchResult result = dispatch(operations, registry, tokens);
        for (size_t i = 0; i < result.lines.size(); ++i) {
            cout << result.lines[i] << '\n';
        }
        if (result.stop) break;
    }
    return 0;
}
