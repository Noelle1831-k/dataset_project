#include "common.hpp"
using namespace std;
using namespace engine;

static string render_filter(const vector<Sale>& rows) {
    if (rows.empty()) return "NONE count=0";
    string output;
    for (size_t index = 0; index < rows.size(); ++index) {
        if (index != 0) output += "\n";
        const Sale& sale = rows[index];
        output += "REC id=" + sale.id + " rep=" + sale.rep + " region=" + sale.region +
                  " status=" + (sale.closed ? "CLOSED" : "OPEN") +
                  " amount=" + to_string(sale.amount);
    }
    return output;
}

static string handle(const vector<string>& tokens, Registry& registry, Journal& journal) {
    const string command = [&tokens]() {
        string value = tokens[0];
        for (char& ch : value) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        return value;
    }();
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") {
        if (args.size() != 4) return "ERR SYNTAX";
        string id, rep, region;
        i64 amount = 0;
        if (!lex_ident(args[0], kIdMax, id) || !lex_ident(args[1], kRepMax, rep) ||
            !lex_ident(args[2], kRegionMax, region) ||
            !lex_integer(args[3], 0, kAmountMax, amount)) return "ERR ARG";
        return ops_register(registry, journal, id, rep, region, amount);
    }
    if (command == "UPDATE") {
        if (args.size() != 2) return "ERR SYNTAX";
        string id;
        i64 amount = 0;
        if (!lex_ident(args[0], kIdMax, id) || !lex_integer(args[1], 0, kAmountMax, amount))
            return "ERR ARG";
        return ops_update(registry, journal, id, amount);
    }
    if (command == "CLOSE" || command == "REMOVE") {
        if (args.size() != 1) return "ERR SYNTAX";
        string id;
        if (!lex_ident(args[0], kIdMax, id)) return "ERR ARG";
        return command == "CLOSE" ? ops_close(registry, journal, id)
                                  : ops_remove(registry, journal, id);
    }
    if (command == "GOAL") {
        if (args.size() != 2) return "ERR SYNTAX";
        string rep;
        i64 target = 0;
        if (!lex_ident(args[0], kRepMax, rep) || !lex_integer(args[1], 1, kTargetMax, target))
            return "ERR ARG";
        return ops_goal(registry, journal, rep, target);
    }
    if (command == "REPORT") {
        if (args.size() != 1) return "ERR SYNTAX";
        string rep;
        if (!lex_ident(args[0], kRepMax, rep)) return "ERR ARG";
        return met_report(registry, rep);
    }
    if (command == "FILTER") {
        map<string, string> options;
        if (!lex_options(args, {"region", "status", "min", "max"}, options)) return "ERR ARG";
        string region = "ANY", status = "ANY";
        if (options.count("region") && !lex_ident(options["region"], kRegionMax, region))
            return "ERR ARG";
        if (options.count("status") && !lex_status(options["status"], status)) return "ERR ARG";
        const string low_text = options.count("min") ? options["min"] : "0";
        const string high_text = options.count("max") ? options["max"] : to_string(kAmountMax);
        i64 low = 0, high = 0;
        if (!lex_integer(low_text, 0, kAmountMax, low) ||
            !lex_integer(high_text, 0, kAmountMax, high)) return "ERR ARG";
        if (low > high) return "ERR RANGE";
        return render_filter(srch_filter(registry, region, status, low, high));
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 1) return "ERR SYNTAX";
        i64 limit = 0;
        if (!lex_integer(args[0], 1, 100, limit)) return "ERR ARG";
        const vector<BoardRow> rows = srch_leaderboard(registry, static_cast<size_t>(limit));
        if (rows.empty()) return "NONE count=0";
        string output;
        for (size_t index = 0; index < rows.size(); ++index) {
            if (index != 0) output += "\n";
            output += met_board(registry, index + 1, rows[index]);
        }
        return output;
    }
    if (command == "ROLLBACK") {
        if (args.size() != 1) return "ERR SYNTAX";
        i64 steps = 0;
        if (!lex_integer(args[0], 1, 1000, steps)) return "ERR ARG";
        if (!jrn_can_rollback(journal, static_cast<size_t>(steps))) return "ERR RANGE";
        size_t remaining = 0;
        if (!jrn_rewind(registry, journal, static_cast<size_t>(steps), remaining)) return "ERR RANGE";
        return "OK ROLLBACK n=" + to_string(steps) + " remaining=" + to_string(remaining);
    }
    return "ERR CMD";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        Tokenized tokens = lex_line(raw);
        if (!tokens.valid) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (tokens.parts.empty()) continue;
        string command = tokens.parts[0];
        for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.parts.size() == 1) break;
            cout << "ERR SYNTAX\n";
            continue;
        }
        cout << handle(tokens.parts, registry, journal) << '\n';
    }
    return 0;
}
