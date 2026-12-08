#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string uppercase_copy(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

vector<string> run_filter(Repository &repo, const vector<string> &args) {
    string role_token = uppercase_copy(args[0]);
    string role;
    if (role_token == "ALL") {
        role = "ALL";
    } else if (!lex_decode_role(args[0], role)) {
        return {"ERR BAD_ROLE"};
    }
    i64 low = 0;
    i64 high = 0;
    if (!lex_decode_int(args[1], 0, 10000, low) ||
        !lex_decode_int(args[2], 0, 10000, high) || low > high) {
        return {"ERR BAD_ARG"};
    }
    const vector<Color> rows = srch_filter(repo.values(), role,
                                           static_cast<int>(low), static_cast<int>(high));
    if (rows.empty()) {
        return {"NONE"};
    }
    vector<string> lines;
    for (const Color &color : rows) {
        lines.push_back(dom_render(color));
    }
    return lines;
}

vector<string> run_leaderboard(Repository &repo, const vector<string> &args) {
    i64 limit = 0;
    if (!lex_decode_int(args[0], 1, 1000000, limit)) {
        return {"ERR BAD_ARG"};
    }
    const vector<Color> ranked = srch_leaderboard(repo.values(), static_cast<int>(limit));
    if (ranked.empty()) {
        return {"NONE"};
    }
    vector<string> lines;
    for (size_t index = 0; index < ranked.size(); ++index) {
        const Color &color = ranked[index];
        lines.push_back("RANK rank=" + std::to_string(index + 1) + " id=" + color.ident +
                        " score=" + std::to_string(color.score));
    }
    return lines;
}
}  // namespace

int main() {
    Repository repo;
    JournalLog journal;
    OperationEngine ops(repo, journal);
    string line;
    while (std::getline(std::cin, line)) {
        const vector<string> tokens = lex_split(line);
        if (tokens.empty()) {
            continue;
        }
        const string command = uppercase_copy(tokens[0]);
        const vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                std::cout << "ERR ARITY\n";
                continue;
            }
            break;
        }
        const bool known = command == "DEFINE" || command == "UPDATE" || command == "REMOVE" ||
                           command == "ROLLBACK" || command == "FILTER" ||
                           command == "LEADERBOARD" || command == "REPORT";
        vector<string> lines;
        if (!known) {
            lines = {"ERR UNKNOWN_CMD"};
        } else if (!lex_check_arity(command, args.size())) {
            lines = {"ERR ARITY"};
        } else if (command == "DEFINE") {
            lines = ops.define(args);
        } else if (command == "UPDATE") {
            lines = ops.update(args);
        } else if (command == "REMOVE") {
            lines = ops.remove(args);
        } else if (command == "ROLLBACK") {
            lines = ops.rollback(args);
        } else if (command == "FILTER") {
            lines = run_filter(repo, args);
        } else if (command == "LEADERBOARD") {
            lines = run_leaderboard(repo, args);
        } else {
            lines = met_report(repo.values());
        }
        for (const string &output : lines) {
            std::cout << output << '\n';
        }
    }
    return 0;
}
