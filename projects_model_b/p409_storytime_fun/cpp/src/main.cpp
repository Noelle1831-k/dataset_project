#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const set<string> COMMANDS = {
    "REGISTER", "UPDATE", "REMOVE", "RATE", "ROLLBACK",
    "FILTER", "LEADERBOARD", "REPORT", "INSPECT", "EXIT",
};

vector<string> handle_query(const string& command, const Pairs& pairs,
                            Registry& registry) {
    if (command == "FILTER") {
        Criteria criteria;
        if (!srch_parse_filter(pairs, criteria)) return {"ERR BAD_ARG"};
        const vector<Story> matches = srch_filter(registry, criteria);
        vector<string> lines = {"FILTER count=" + to_string(matches.size())};
        for (const Story& story : matches) {
            lines.push_back(met_format_story(story, "STORY"));
        }
        return lines;
    }
    if (command == "LEADERBOARD") {
        i64 limit = 5;
        const string* raw = lex_value(pairs, "limit");
        if (raw != nullptr) {
            if (!lex_parse_int(*raw, limit) || limit < 1 || limit > 100) {
                return {"ERR BAD_ARG"};
            }
        }
        const vector<Story> rows = srch_leaderboard(registry, limit);
        vector<string> lines = {"LEADERBOARD count=" + to_string(rows.size())};
        for (size_t i = 0; i < rows.size(); ++i) {
            lines.push_back(met_format_rank(static_cast<i64>(i + 1), rows[i]));
        }
        return lines;
    }
    if (command == "REPORT") {
        return {met_build_report(registry.all_stories())};
    }
    if (command == "INSPECT") {
        const string* id = lex_value(pairs, "id");
        if (id == nullptr || id->empty()) return {"ERR BAD_ARG"};
        const Story* story = registry.find(*id);
        if (story == nullptr) return {"ERR NOT_FOUND"};
        return {met_format_story(*story, "INSPECT")};
    }
    return {"ERR SYNTAX"};
}
}  // namespace

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    bool stop = false;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!lex_split_line(line, tokens)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (tokens.empty()) continue;
        string command = tokens[0];
        for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (COMMANDS.count(command) == 0) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        Pairs pairs;
        if (!lex_decode_pairs(tokens, pairs) || !ops_accepted_keys(command, pairs)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> lines;
        if (command == "EXIT") {
            lines.push_back("BYE");
            stop = true;
        } else if (command == "REGISTER") {
            lines = engine.register_story(pairs);
        } else if (command == "UPDATE") {
            lines = engine.update(pairs);
        } else if (command == "REMOVE") {
            lines = engine.remove_story(pairs);
        } else if (command == "RATE") {
            lines = engine.rate(pairs);
        } else if (command == "ROLLBACK") {
            lines = engine.rollback(pairs);
        } else {
            lines = handle_query(command, pairs, registry);
        }
        for (const string& output : lines) cout << output << '\n';
        if (stop) break;
    }
    if (!stop) cout << "BYE\n";
    return 0;
}
