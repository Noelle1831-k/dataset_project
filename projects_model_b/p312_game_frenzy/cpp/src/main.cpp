#include "common.hpp"

#include <cctype>
#include <initializer_list>
#include <iostream>

using namespace std;
using namespace engine;

namespace {

string lower_copy(const string& text) {
    string result = text;
    for (char& character : result) {
        character = static_cast<char>(
            tolower(static_cast<unsigned char>(character)));
    }
    return result;
}

bool only_keys(const map<string, string>& args,
               initializer_list<string> keys) {
    for (const auto& pair : args) {
        if (find(keys.begin(), keys.end(), pair.first) == keys.end()) {
            return false;
        }
    }
    return true;
}

}  // namespace

OpResult engine::build_report(Registry& registry,
                              const map<string, string>& args) {
    vector<string> allowed{"id", "mode", "role", "status", "min_score",
                           "min_hp", "max_hp", "sort", "top"};
    vector<string> none;
    string error;
    if (!check_keys(args, none, allowed, error)) {
        return make_error(error);
    }
    if (args.count("id") != 0) {
        if (args.size() != 1) {
            return make_error("BAD_ARG");
        }
        const Player* player = registry.find(args.at("id"));
        if (player == nullptr) {
            return make_error("NO_PLAYER");
        }
        return make_ok({render_player(*player)});
    }
    string mode = args.count("mode") != 0 ? lower_copy(args.at("mode"))
                                          : "summary";
    vector<Player> entries = registry.ordered();
    if (mode == "summary") {
        if (!only_keys(args, {"mode"})) {
            return make_error("BAD_ARG");
        }
        Metrics metrics = evaluate_metrics(entries);
        vector<Player> top = leaderboard(entries, 1);
        string leader = top.empty() ? "-" : top.front().pid;
        return make_ok({"REPORT mode=summary tick=" + to_string(registry.tick())
                        + " players=" + to_string(registry.count())
                        + " alive=" + to_string(registry.alive_count())
                        + " kos=" + to_string(registry.total_kos())
                        + " mean_score=" + to_string(metrics.mean_score)
                        + " median_score=" + to_string(metrics.median_score)
                        + " top=" + leader});
    }
    if (mode == "stats") {
        if (!only_keys(args, {"mode"})) {
            return make_error("BAD_ARG");
        }
        Metrics metrics = evaluate_metrics(entries);
        return make_ok({"REPORT mode=stats players="
                        + to_string(registry.count()) + " mean_score="
                        + to_string(metrics.mean_score) + " median_score="
                        + to_string(metrics.median_score) + " p90_score="
                        + to_string(metrics.p90_score) + " top_score="
                        + to_string(metrics.top_score)});
    }
    if (mode == "leaderboard") {
        if (!only_keys(args, {"mode", "top"})) {
            return make_error("BAD_ARG");
        }
        i64 limit = 3;
        if (args.count("top") != 0) {
            if (!parse_i64(args.at("top"), 1, 20, limit, error)) {
                return make_error(error);
            }
        }
        vector<Player> rows = leaderboard(entries, limit);
        vector<string> lines{"REPORT mode=leaderboard count="
                             + to_string(registry.count()) + " shown="
                             + to_string(rows.size())};
        for (size_t index = 0; index < rows.size(); ++index) {
            lines.push_back(render_rank(index + 1, rows[index]));
        }
        return make_ok(lines);
    }
    if (mode == "filter") {
        bool has_role = false;
        string role;
        if (args.count("role") != 0) {
            role = lower_copy(args.at("role"));
            for (char& character : role) {
                character = static_cast<char>(
                    toupper(static_cast<unsigned char>(character)));
            }
            if (!role_exists(role)) {
                return make_error("UNKNOWN_ROLE");
            }
            has_role = true;
        }
        string status = args.count("status") != 0
            ? lower_copy(args.at("status")) : "any";
        if (status != "any" && status != "alive" && status != "ko") {
            return make_error("BAD_FILTER");
        }
        string sort_mode = args.count("sort") != 0
            ? lower_copy(args.at("sort")) : "score";
        if (sort_mode != "score" && sort_mode != "kos"
            && sort_mode != "hp" && sort_mode != "id") {
            return make_error("BAD_SORT");
        }
        bool has_min_score = false;
        i64 min_score = 0;
        if (args.count("min_score") != 0) {
            if (!parse_i64(args.at("min_score"), 0, 1000000, min_score,
                           error)) {
                return make_error(error);
            }
            has_min_score = true;
        }
        bool has_min_hp = false;
        i64 min_hp = 0;
        if (args.count("min_hp") != 0) {
            if (!parse_i64(args.at("min_hp"), 0, 1000, min_hp, error)) {
                return make_error(error);
            }
            has_min_hp = true;
        }
        bool has_max_hp = false;
        i64 max_hp = 0;
        if (args.count("max_hp") != 0) {
            if (!parse_i64(args.at("max_hp"), 0, 1000, max_hp, error)) {
                return make_error(error);
            }
            has_max_hp = true;
        }
        if (has_min_hp && has_max_hp && min_hp > max_hp) {
            return make_error("BAD_FILTER");
        }
        vector<Player> matching = filter_players(
            entries, has_role, role, status, has_min_score, min_score,
            has_min_hp, min_hp, has_max_hp, max_hp);
        vector<Player> selected;
        if (args.count("top") != 0) {
            i64 limit = 0;
            if (!parse_i64(args.at("top"), 1, 20, limit, error)) {
                return make_error(error);
            }
            selected = top_k(matching, limit, sort_mode);
        } else {
            selected = sort_players(matching, sort_mode);
        }
        vector<string> lines{"REPORT mode=filter count="
                             + to_string(matching.size()) + " shown="
                             + to_string(selected.size())};
        for (size_t index = 0; index < selected.size(); ++index) {
            lines.push_back(render_row(index + 1, selected[index]));
        }
        return make_ok(lines);
    }
    return make_error("BAD_MODE");
}

OpResult engine::route(OperationEngine& engine, Registry& registry,
                       const string& command,
                       const map<string, string>& args) {
    if (command == "INIT") {
        return engine.init(args);
    }
    if (command == "REGISTER") {
        return engine.register_fighter(args);
    }
    if (command == "EQUIP") {
        return engine.equip(args);
    }
    if (command == "STRIKE") {
        return engine.strike(args);
    }
    if (command == "STEP") {
        return engine.step(args);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(args);
    }
    if (command == "REPORT") {
        return build_report(registry, args);
    }
    return make_error("UNKNOWN_COMMAND");
}

int engine::run_cli() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string command = normalize_command(tokens.front());
        if (command.empty()) {
            cout << "ERR BAD_SYNTAX\n";
            continue;
        }
        vector<string> tail(tokens.begin() + 1, tokens.end());
        map<string, string> args;
        string error;
        if (!parse_kv(tail, args, error)) {
            cout << "ERR " << error << '\n';
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            cout << "BYE\n";
            break;
        }
        OpResult result = route(engine, registry, command, args);
        if (!result.ok) {
            cout << "ERR " << result.error << '\n';
            continue;
        }
        for (const string& line : result.lines) {
            cout << line << '\n';
        }
    }
    return 0;
}

int main(void) {
    return engine::run_cli();
}
