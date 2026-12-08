#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> handle_command(Operations &ops, const vector<string> &parts,
                              bool &stop) {
    const string &command = parts[0];
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    if (command == "REGISTER") {
        const OpResult result = ops.reg(parts);
        if (!result.ok) {
            return {"ERR " + result.error};
        }
        const Finding &f = result.finding;
        return {"OK REGISTER id=" + f.ident + " score=" + to_string(f.score) +
                " status=" + f.status + " alert=" + to_string(f.alert)};
    }
    if (command == "UPDATE") {
        const OpResult result = ops.update(parts);
        if (!result.ok) {
            return {"ERR " + result.error};
        }
        const Finding &f = result.finding;
        return {"OK UPDATE id=" + f.ident + " score=" + to_string(f.score) +
                " status=" + f.status + " alert=" + to_string(f.alert)};
    }
    if (command == "REMOVE") {
        const OpResult result = ops.remove(parts);
        if (!result.ok) {
            return {"ERR " + result.error};
        }
        return {"OK REMOVE id=" + result.finding.ident};
    }
    if (command == "ROLLBACK") {
        const OpResult result = ops.rollback(parts);
        if (!result.ok) {
            return {"ERR " + result.error};
        }
        return {"OK ROLLBACK steps=" + to_string(result.steps) +
                " total=" + to_string(ops.journal().size())};
    }
    if (command == "FILTER") {
        vector<string> tokens(parts.begin() + 1, parts.end());
        vector<FilterPredicate> predicates;
        string error;
        if (!parse_filters(tokens, predicates, error)) {
            return {"ERR " + error};
        }
        const vector<Finding> rows = filter_findings(ops.registry(), predicates);
        vector<string> lines = {"RESULT count=" + to_string(rows.size())};
        for (const auto &finding : rows) {
            lines.push_back(finding_row(finding));
        }
        return lines;
    }
    if (command == "LEADERBOARD") {
        if (parts.size() > 2) {
            return {"ERR SYNTAX"};
        }
        i64 top = 5;
        if (parts.size() == 2) {
            const auto parsed = parse_int(parts[1]);
            if (!parsed || *parsed < 1 || *parsed > 100) {
                return {"ERR ARG"};
            }
            top = *parsed;
        }
        const vector<Finding> ranked = leaderboard(ops.registry(), top);
        vector<string> lines = {"BOARD count=" + to_string(ranked.size())};
        i64 position = 1;
        for (const auto &finding : ranked) {
            lines.push_back("RANK pos=" + to_string(position) + " id=" +
                            finding.ident + " score=" + to_string(finding.score) +
                            " severity=" + to_string(finding.severity));
            position += 1;
        }
        return lines;
    }
    if (command == "REPORT") {
        if (parts.size() != 1) {
            return {"ERR SYNTAX"};
        }
        return report_lines(ops.registry());
    }
    return {"ERR COMMAND"};
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Operations ops;
    string line;
    while (getline(cin, line)) {
        const vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        bool stop = false;
        const vector<string> lines = handle_command(ops, parts, stop);
        for (const auto &output : lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
