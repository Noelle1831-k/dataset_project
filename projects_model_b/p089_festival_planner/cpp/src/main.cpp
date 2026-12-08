#include "common.hpp"

using namespace std;
using namespace engine;

static void dispatch(Registry &reg, Journal &journal, const ParsedLine &line) {
    if (line.command == "INIT") {
        ops_init(reg, journal, line);
    } else if (line.command == "BOOK") {
        ops_book(reg, journal, line);
    } else if (line.command == "UPDATE") {
        ops_update(reg, journal, line);
    } else if (line.command == "REMOVE") {
        ops_remove(reg, journal, line);
    } else if (line.command == "RUN") {
        ops_run(reg, journal, line);
    } else if (line.command == "ROLLBACK") {
        ops_rollback(reg, journal, line);
    } else if (line.command == "REPORT") {
        if (!reg.initialized) {
            throw Status::State;
        }
        string mode = line.has("mode") ? line.get("mode") : "summary";
        transform(mode.begin(), mode.end(), mode.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (mode == "summary") {
            lex_reject(line, {"mode"});
            met_print_summary(reg);
        } else if (mode == "lineup") {
            lex_reject(line, {"mode", "genre", "sort", "limit"});
            srch_print_lineup(reg, line);
        } else if (mode == "leaderboard") {
            lex_reject(line, {"mode", "limit"});
            srch_print_leaderboard(reg, line);
        } else if (mode == "journal") {
            lex_reject(line, {"mode", "limit"});
            i64 limit = line.has("limit") ? lex_int(line, "limit", 1, 50) : 10;
            jrn_print_entries(journal, limit);
        } else {
            throw Status::BadArg;
        }
    } else {
        throw Status::Command;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry reg;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        if (raw.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }
        try {
            ParsedLine line;
            lex_parse(raw, line);
            if (line.command == "EXIT" || line.command == "QUIT") {
                break;
            }
            dispatch(reg, journal, line);
        } catch (Status code) {
            cout << "ERR " << status_code(code) << "\n";
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
