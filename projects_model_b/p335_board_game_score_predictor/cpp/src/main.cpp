#include "common.hpp"

using namespace std;
using namespace engine;

static Response fail(Status status) {
    Response response;
    response.lines.push_back(status_error(status));
    return response;
}

static Response fail_text(const string &line) {
    Response response;
    response.lines.push_back(line);
    return response;
}

Response engine::dispatch(const vector<string> &tokens, Registry &registry,
                          Journal &journal) {
    if (!lex_command_shape(tokens)) {
        return fail(Status::Syntax);
    }
    const string &name = tokens[0];
    if (name == "EXIT" || name == "QUIT") {
        Response response;
        response.stop = true;
        return response;
    }
    if (name == "REGISTER") {
        if (!lex_identifier(tokens[1]) || !lex_game_code(tokens[2])) {
            return fail(Status::Arg);
        }
        i64 skill = 0;
        Status checked = lex_checked(tokens[3], 0, 10000, skill);
        if (checked != Status::Ok) {
            return fail(checked);
        }
        Strategy strategy;
        if (!strategy_from_token(tokens[4], strategy)) {
            return fail(Status::Arg);
        }
        return fail_text(op_register(registry, journal, tokens[1], tokens[2],
                                     skill, strategy));
    }
    if (name == "RECORD") {
        if (!lex_identifier(tokens[1])) {
            return fail(Status::Arg);
        }
        i64 score = 0;
        Status checked = lex_checked(tokens[2], 0, 1000, score);
        if (checked != Status::Ok) {
            return fail(checked);
        }
        i64 table = 0;
        checked = lex_checked(tokens[3], 2, 8, table);
        if (checked != Status::Ok) {
            return fail(checked);
        }
        return fail_text(op_record(registry, journal, tokens[1], score, table));
    }
    if (name == "PREDICT") {
        if (!lex_identifier(tokens[1])) {
            return fail(Status::Arg);
        }
        i64 table = 0;
        Status checked = lex_checked(tokens[2], 2, 8, table);
        if (checked != Status::Ok) {
            return fail(checked);
        }
        return fail_text(op_predict(registry, tokens[1], table));
    }
    if (name == "LEADERBOARD") {
        if (!lex_game_code(tokens[1])) {
            return fail(Status::Arg);
        }
        i64 limit = 5;
        if (tokens.size() == 3) {
            Status checked = lex_checked(tokens[2], 1, 10, limit);
            if (checked != Status::Ok) {
                return fail(checked);
            }
        }
        Response response;
        response.lines = build_leaderboard(registry, tokens[1], limit);
        return response;
    }
    if (name == "INSPECT") {
        if (!lex_identifier(tokens[1])) {
            return fail(Status::NotFound);
        }
        const Player *player = registry.find(tokens[1]);
        if (player == nullptr) {
            return fail(Status::NotFound);
        }
        return fail_text(format_inspect(*player));
    }
    if (name == "ROLLBACK") {
        i64 steps = 0;
        Status checked = lex_checked(tokens[1], 1, 1000, steps);
        if (checked != Status::Ok) {
            return fail(checked);
        }
        if (!replay_depth(journal, steps)) {
            return fail(Status::Empty);
        }
        i64 remaining = journal.rollback(registry, steps);
        if (remaining < 0) {
            return fail(Status::Empty);
        }
        return fail_text(format_rollback(steps, remaining));
    }
    if (name == "STATS") {
        if (!lex_game_code(tokens[1])) {
            return fail(Status::Arg);
        }
        i64 player_count = static_cast<i64>(
            registry.players_for_game(tokens[1]).size());
        vector<i64> values = range_scores(registry, tokens[1], 0, 1000);
        return fail_text(format_stats(tokens[1], player_count, values));
    }
    return fail(Status::Syntax);
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_split(line);
        if (tokens.empty()) {
            continue;
        }
        Response response;
        try {
            response = dispatch(tokens, registry, journal);
        } catch (...) {
            response = fail(Status::Syntax);
        }
        for (const string &output : response.lines) {
            cout << output << '\n';
        }
        if (response.stop) {
            break;
        }
    }
    return 0;
}
