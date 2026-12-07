#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> executeCommand(int code, const Command &cmd, Registry &repo,
                                     Operations &ops) {
    vector<string> output;
    if (code == 1) {
        const OperationResult result = ops.registerPiece(cmd);
        if (result.status != Status::Ok) {
            output.push_back(renderError(result.status));
        } else {
            output.push_back(renderRegister(result));
        }
    } else if (code == 2) {
        const OperationResult result = ops.place(cmd);
        if (result.status != Status::Ok) {
            output.push_back(renderError(result.status));
        } else {
            output.push_back(renderStatus(result));
        }
    } else if (code == 3) {
        const OperationResult result = ops.rotate(cmd);
        if (result.status != Status::Ok) {
            output.push_back(renderError(result.status));
        } else {
            output.push_back(renderStatus(result));
        }
    } else if (code == 4) {
        const OperationResult result = ops.remove(cmd);
        if (result.status != Status::Ok) {
            output.push_back(renderError(result.status));
        } else {
            output.push_back(renderRemove(result));
        }
    } else if (code == 5) {
        const OperationResult result = ops.rollback(cmd);
        if (result.status != Status::Ok) {
            output.push_back(renderError(result.status));
        } else {
            output.push_back(renderRollback(result));
        }
    } else if (code == 6) {
        FilterSpec spec;
        const Status status = parseFilterSpec(cmd, spec);
        if (status != Status::Ok) {
            output.push_back(renderError(status));
        } else {
            output = renderFilter(filterPieces(repo, spec));
        }
    } else if (code == 7) {
        if (!cmd.args.empty()) {
            output.push_back(renderError(Status::BadArg));
        } else {
            output.push_back(renderReport(aggregatePieces(repo.pieces(), repo.counters())));
        }
    }
    return output;
}

int main() {
    map<string, int> table = {
        {"REGISTER", 1}, {"PLACE", 2}, {"ROTATE", 3}, {"REMOVE", 4},
        {"ROLLBACK", 5}, {"FILTER", 6}, {"REPORT", 7}, {"EXIT", 8}, {"QUIT", 8}
    };
    Registry repo;
    Journal journal;
    Operations ops(repo, journal);
    string line;
    while (getline(cin, line)) {
        if (trim(line).empty()) {
            continue;
        }
        Command cmd;
        if (!tokenize(line, cmd)) {
            cout << renderError(Status::Syntax) << '\n';
            continue;
        }
        auto found = table.find(cmd.name);
        if (found == table.end()) {
            cout << renderError(Status::UnknownCmd) << '\n';
            continue;
        }
        if (found->second == 8) {
            break;
        }
        const vector<string> output = executeCommand(found->second, cmd, repo, ops);
        for (const string &entry : output) {
            cout << entry << '\n';
        }
    }
    return 0;
}
