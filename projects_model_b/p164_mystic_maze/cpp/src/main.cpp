#include <iostream>

#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Status run_filter(Registry& registry, const Command& command, vector<string>& lines) {
    Status status = lex_require(command, {"kind", "min_score"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"kind", "min_score"});
    if (status != Status::Ok) {
        return status;
    }
    string kind = *lex_find(command, "kind");
    for (char& ch : kind) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (kind != "active" && kind != "fallen" && kind != "all") {
        return Status::BadArg;
    }
    i64 min_score = 0;
    status = lex_parse_uint(*lex_find(command, "min_score"), 0, 100000, min_score);
    if (status != Status::Ok) {
        return status;
    }
    vector<Hero> chosen = srch_filter(registry.all(), kind, min_score);
    lines.push_back(met_summary_line(met_summarize(chosen)));
    for (const Hero& hero : chosen) {
        lines.push_back(met_hero_line(hero));
    }
    return Status::Ok;
}

Status run_score(Registry& registry, const Command& command, vector<string>& lines) {
    Status status = lex_require(command, {"top"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"top"});
    if (status != Status::Ok) {
        return status;
    }
    i64 top = 0;
    status = lex_parse_uint(*lex_find(command, "top"), 1, 10, top);
    if (status != Status::Ok) {
        return status;
    }
    vector<Hero> chosen = srch_top_k(registry.all(), static_cast<size_t>(top));
    lines.push_back("LEADERBOARD count=" + to_string(chosen.size()) + " top=" + to_string(top));
    for (size_t i = 0; i < chosen.size(); ++i) {
        lines.push_back(met_rank_line(i + 1, chosen[i]));
    }
    return Status::Ok;
}

Status run_rollback(Registry& registry, Journal& journal, const Command& command, vector<string>& lines) {
    Status status = lex_require(command, {"steps"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"steps"});
    if (status != Status::Ok) {
        return status;
    }
    i64 steps = 0;
    status = lex_parse_uint(*lex_find(command, "steps"), 1, 20, steps);
    if (status != Status::Ok) {
        return status;
    }
    vector<Hero> state;
    if (!jrn_rewind(journal, static_cast<size_t>(steps), state)) {
        return Status::NoHistory;
    }
    reg_restore(registry, state);
    lines.push_back("OK ROLLBACK steps=" + to_string(steps) + " heroes=" + to_string(reg_count(registry)));
    return Status::Ok;
}

Status execute(const string& line, Registry& registry, Journal& journal, vector<string>& lines, bool& stop) {
    Command command;
    Status status = lex_tokenize(line, command);
    if (status != Status::Ok) {
        return status;
    }
    if (!lex_known_verb(command.verb)) {
        return Status::Syntax;
    }
    if (command.verb == "EXIT" || command.verb == "QUIT") {
        if (!command.params.empty()) {
            return Status::Syntax;
        }
        stop = true;
        return Status::Ok;
    }
    string text;
    if (command.verb == "REGISTER") {
        status = ops_register(registry, journal, command, text);
    } else if (command.verb == "MOVE") {
        status = ops_move(registry, journal, command, text);
    } else if (command.verb == "ENGAGE") {
        status = ops_engage(registry, journal, command, text);
    } else if (command.verb == "UPGRADE") {
        status = ops_upgrade(registry, journal, command, text);
    } else if (command.verb == "FILTER") {
        return run_filter(registry, command, lines);
    } else if (command.verb == "SCORE") {
        return run_score(registry, command, lines);
    } else if (command.verb == "ROLLBACK") {
        return run_rollback(registry, journal, command, lines);
    } else {
        return Status::Syntax;
    }
    if (status == Status::Ok) {
        lines.push_back(text);
    }
    return status;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        size_t begin = raw.find_first_not_of(" \t\r\v\f");
        if (begin == string::npos) {
            continue;
        }
        size_t end = raw.find_last_not_of(" \t\r\v\f");
        string line = raw.substr(begin, end - begin + 1);
        vector<string> lines;
        bool stop = false;
        Status status = execute(line, registry, journal, lines, stop);
        if (status != Status::Ok) {
            cout << "ERR " << dom_status_code(status) << "\n";
            continue;
        }
        for (const string& text : lines) {
            cout << text << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
