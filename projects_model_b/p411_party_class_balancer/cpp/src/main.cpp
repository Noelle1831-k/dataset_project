#include "common.hpp"

using namespace std;
using namespace engine;

static Lines run_filter(const Lines &tokens, const Registry &registry) {
    if (!lex::token_count(tokens, 4)) {
        return {"ERR SYNTAX"};
    }
    const string &role = tokens[1];
    if (role != "ALL" && !dom::is_role(role)) {
        return {"ERR BAD_ARG"};
    }
    i64 min_power = 0;
    i64 max_cost = 0;
    if (!lex::decode_int(tokens[2], 0, 100, min_power)
            || !lex::decode_int(tokens[3], 0, 999, max_cost)) {
        return {"ERR BAD_ARG"};
    }
    return metrics::render_filter(
        search::filter_entries(registry, role, min_power, max_cost));
}

static Lines run_leaderboard(const Lines &tokens, const Registry &registry) {
    if (!lex::token_count(tokens, 2)) {
        return {"ERR SYNTAX"};
    }
    i64 limit = 0;
    if (!lex::decode_int(tokens[1], 1, 1000, limit)) {
        return {"ERR BAD_ARG"};
    }
    return metrics::render_leaderboard(search::leaderboard_entries(registry, limit));
}

static Lines run_recommend(const Lines &tokens, const Registry &registry) {
    if (!lex::token_count(tokens, 2)) {
        return {"ERR SYNTAX"};
    }
    i64 budget = 0;
    if (!lex::decode_int(tokens[1], 1, MAX_BUDGET, budget)) {
        return {"ERR BAD_ARG"};
    }
    return metrics::render_recommendation(search::recommend_party(registry, budget));
}

static Lines dispatch(const Lines &tokens, Registry &registry, JournalLog &journal) {
    string command = lex::command_of(tokens);
    if (command == "REGISTER") {
        return ops::register_class(registry, journal, tokens);
    }
    if (command == "UPDATE") {
        return ops::update_class(registry, journal, tokens);
    }
    if (command == "REMOVE") {
        return ops::remove_class(registry, journal, tokens);
    }
    if (command == "ROLLBACK") {
        return ops::rollback(registry, journal, tokens);
    }
    if (command == "FILTER") {
        return run_filter(tokens, registry);
    }
    if (command == "LEADERBOARD") {
        return run_leaderboard(tokens, registry);
    }
    if (command == "RECOMMEND") {
        return run_recommend(tokens, registry);
    }
    if (command == "REPORT") {
        return lex::token_count(tokens, 1)
            ? Lines{metrics::render_report(registry)} : Lines{"ERR SYNTAX"};
    }
    return {"ERR SYNTAX"};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    JournalLog journal;
    string raw;
    while (getline(cin, raw)) {
        Lines tokens = lex::split_line(raw);
        if (tokens.empty()) {
            continue;
        }
        string command = lex::command_of(tokens);
        if (command == "EXIT" || command == "QUIT") {
            if (!lex::token_count(tokens, 1)) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        Lines lines = dispatch(tokens, registry, journal);
        for (const auto &line : lines) {
            cout << line << '\n';
        }
    }
    return 0;
}
