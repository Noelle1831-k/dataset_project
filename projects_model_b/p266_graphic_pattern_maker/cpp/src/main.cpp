#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> route(const string &command, const Fields &fields,
                            Registry &registry, OperationEngine &operations) {
    if (command == "DEFINE") return operations.define(fields);
    if (command == "UPDATE") return operations.update(fields);
    if (command == "REMOVE") return operations.remove(fields);
    if (command == "ROLLBACK") return operations.rollback(fields);
    if (command == "FILTER") {
        Selection selection = select_patterns(registry, fields);
        vector<string> lines = {"FILTER count=" + to_string(selection.matches.size())};
        const size_t shown = min(selection.limit, selection.matches.size());
        for (size_t index = 0; index < shown; index += 1) lines.push_back(render_item(selection.matches[index]));
        return lines;
    }
    if (command == "LEADERBOARD") {
        vector<Pattern> ranked = leaderboard(registry, fields);
        vector<string> lines = {"LEADERBOARD count=" + to_string(ranked.size())};
        for (size_t index = 0; index < ranked.size(); index += 1) {
            lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + ranked[index].pid +
                            " score=" + to_string(ranked[index].score));
        }
        return lines;
    }
    if (command == "REPORT") {
        if (!fields.values.empty()) fail("ERR_ARG");
        return report_lines(registry.all());
    }
    fail("ERR_SYNTAX");
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        try {
            const TokenLine tokenLine = lex_line(line);
            if (tokenLine.command == "EXIT" || tokenLine.command == "QUIT") {
                if (!tokenLine.tokens.empty()) fail("ERR_SYNTAX");
                break;
            }
            const Fields fields = parse_fields(tokenLine.tokens);
            for (const string &output : route(tokenLine.command, fields, registry, operations)) cout << output << '\n';
        } catch (const CliError &error) {
            cout << "ERR " << error.code.substr(4) << '\n';
        }
    }
    return 0;
}
