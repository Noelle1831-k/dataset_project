#include "app.hpp"

static void handle_rank(const std::vector<std::string> &tokens, State &state) {
    int size = (int)tokens.size();
    if (size < 2 || size > 4) {
        std::printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parse_integer(tokens[1], 0, 32, limit)) {
        std::printf("ERR ARGS\n");
        return;
    }
    bool use_role = false;
    std::string role = "";
    int min_power = 0;
    if (size >= 3 && !is_all(tokens[2])) {
        if (!parse_role(tokens[2], role)) {
            std::printf("ERR ROLE\n");
            return;
        }
        use_role = true;
    }
    if (size == 4 && !parse_integer(tokens[3], 0, 500, min_power)) {
        std::printf("ERR ARGS\n");
        return;
    }
    std::vector<Unit *> rows = rank_rows(state, limit, role, use_role, min_power);
    std::printf("RANK %d\n", (int)rows.size());
    for (int i = 0; i < (int)rows.size(); i += 1) {
        Unit *unit = rows[i];
        std::printf("%d %d %s %d\n", i + 1, unit->uid, unit->role.c_str(), unit_score(*unit));
    }
}

int main() {
    State state = create_state();
    History history;
    char line[4096];
    while (std::fgets(line, sizeof(line), stdin) != nullptr) {
        std::vector<std::string> tokens;
        split_line(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        std::string command = parse_command(tokens[0]);
        if (command == "QUIT") {
            break;
        }
        if (command == "INIT") {
            if (tokens.size() != 1) {
                std::printf("ERR ARGS\n");
            } else {
                clear_state(state);
                clear_history(history);
                std::printf("OK INIT\n");
            }
            continue;
        }
        if (command == "RECRUIT") {
            if (tokens.size() != 6) {
                std::printf("ERR ARGS\n");
                continue;
            }
            int uid = 0;
            int power = 0;
            int armor = 0;
            int hp = 0;
            std::string role = "";
            bool numbers = parse_integer(tokens[1], 1, 9999, uid);
            numbers = numbers && parse_integer(tokens[3], 1, 500, power);
            numbers = numbers && parse_integer(tokens[4], 0, 300, armor);
            numbers = numbers && parse_integer(tokens[5], 20, 2000, hp);
            if (!numbers) {
                std::printf("ERR ARGS\n");
            } else if (!parse_role(tokens[2], role)) {
                std::printf("ERR ROLE\n");
            } else {
                Unit created;
                std::string error = "";
                if (recruit_unit(state, uid, role, power, armor, hp, created, error)) {
                    record_recruit(history, uid);
                    std::printf("OK RECRUIT %d %d\n", uid, unit_score(created));
                } else {
                    std::printf("ERR %s\n", error.c_str());
                }
            }
            continue;
        }
        if (command == "DISMISS") {
            if (tokens.size() != 2) {
                std::printf("ERR ARGS\n");
                continue;
            }
            int uid = 0;
            if (!parse_integer(tokens[1], 1, 9999, uid)) {
                std::printf("ERR ARGS\n");
            } else {
                Unit snapshot;
                std::string error = "";
                if (dismiss_unit(state, uid, snapshot, error)) {
                    record_dismiss(history, snapshot);
                    std::printf("OK DISMISS %d\n", uid);
                } else {
                    std::printf("ERR %s\n", error.c_str());
                }
            }
            continue;
        }
        if (command == "DEPLOY") {
            if (tokens.size() != 2) {
                std::printf("ERR ARGS\n");
                continue;
            }
            int uid = 0;
            if (!parse_integer(tokens[1], 1, 9999, uid)) {
                std::printf("ERR ARGS\n");
            } else {
                int active = 0;
                std::string error = "";
                if (deploy_unit(state, uid, active, error)) {
                    record_deploy(history, uid);
                    std::printf("OK DEPLOY %d %d\n", uid, active);
                } else {
                    std::printf("ERR %s\n", error.c_str());
                }
            }
            continue;
        }
        if (command == "UNDO") {
            if (tokens.size() != 1) {
                std::printf("ERR ARGS\n");
            } else {
                std::string kind = "";
                int uid = 0;
                if (undo_action(history, state, kind, uid)) {
                    std::printf("OK UNDO %s %d\n", kind.c_str(), uid);
                } else {
                    std::printf("ERR NO_HISTORY\n");
                }
            }
            continue;
        }
        if (command == "BATTLE") {
            if (tokens.size() != 4) {
                std::printf("ERR ARGS\n");
                continue;
            }
            int power = 0;
            int armor = 0;
            int hp = 0;
            bool numbers = parse_integer(tokens[1], -1000000, 1000000, power);
            numbers = numbers && parse_integer(tokens[2], -1000000, 1000000, armor);
            numbers = numbers && parse_integer(tokens[3], -1000000, 1000000, hp);
            if (!numbers) {
                std::printf("ERR ARGS\n");
            } else if (power < 1 || power > 9999 || armor < 0 || armor > 9999 || hp < 1 || hp > 99999) {
                std::printf("ERR BATTLE_RANGE\n");
            } else {
                BattleResult result = battle(state, power, armor, hp);
                if (!result.valid) {
                    std::printf("ERR NO_SQUAD\n");
                } else if (result.win) {
                    std::printf("BATTLE WIN %d %d\n", result.rounds, result.remaining);
                } else {
                    std::printf("BATTLE LOSE %d %d\n", result.rounds, result.remaining);
                }
            }
            continue;
        }
        if (command == "RANK") {
            handle_rank(tokens, state);
            continue;
        }
        if (command == "STATS") {
            if (tokens.size() != 1) {
                std::printf("ERR ARGS\n");
            } else {
                std::string line_out = stats_line(state);
                std::printf("%s\n", line_out.c_str());
            }
            continue;
        }
        std::printf("ERR UNKNOWN\n");
    }
    return 0;
}
