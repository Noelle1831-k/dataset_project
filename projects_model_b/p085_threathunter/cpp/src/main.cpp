#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string status_text(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUP_ID";
        case Status::Empty: return "EMPTY";
        default: return "SYNTAX";
    }
}

vector<string> route(const string& command, const vector<string>& tokens,
                     OperationEngine& operations, Registry& registry) {
    if (command == "REGISTER") return {operations.register_command(tokens)};
    if (command == "UPDATE") return {operations.update_command(tokens)};
    if (command == "REMOVE") return {operations.remove_command(tokens)};
    if (command == "ROLLBACK") return {operations.rollback_command(tokens)};
    if (command == "FILTER") {
        vector<Record> chosen = filter_records(registry.values(), parse_filter(tokens));
        vector<string> lines = {"FILTER count=" + to_string(chosen.size())};
        for (const Record& record : chosen) {
            lines.push_back(format_threat(record));
        }
        return lines;
    }
    if (command == "LEADERBOARD") {
        vector<Record> chosen = rank_records(registry.values(), parse_leaderboard(tokens));
        vector<string> lines = {"LEADERBOARD count=" + to_string(chosen.size())};
        int rank = 1;
        for (const Record& record : chosen) {
            lines.push_back("RANK " + to_string(rank) + " id=" + record.id +
                            " risk=" + to_string(risk_score(record)) +
                            " severity=" + to_string(record.severity) +
                            " confidence=" + to_string(record.confidence));
            ++rank;
        }
        return lines;
    }
    if (command == "REPORT") {
        Args args = parse_args(tokens);
        ensure_known(args, KeySet{"id"});
        if (args.empty()) {
            return {format_summary(compute_metrics(registry.values()))};
        }
        if (args.size() != 1 || args.count("id") == 0) {
            fail(Status::BadArg);
        }
        const Record* record = registry.find(decode_id(require_arg(args, "id")));
        if (record == nullptr) {
            fail(Status::NotFound);
        }
        return {format_threat(*record)};
    }
    fail(Status::Syntax);
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        string clean = trim(line);
        if (clean.empty()) {
            continue;
        }
        vector<string> tokens = tokenize(clean);
        string command = tokens[0];
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        vector<string> rest(tokens.begin() + 1, tokens.end());
        try {
            for (const string& output : route(command, rest, operations, registry)) {
                cout << output << '\n';
            }
        } catch (Status status) {
            cout << "ERR " << status_text(status) << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
