#include "app.hpp"

#include <iostream>
#include <sstream>

std::vector<std::string> handle_command(Game &game,
                                        const std::vector<std::string> &tokens)
{
    std::vector<std::string> out;
    const std::string &command = tokens[0];
    size_t count = tokens.size();
    if (command == "INIT") {
        if (count != 3) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        long long gold = 0;
        long long cap = 0;
        if (!parse_non_negative(tokens[1], gold) ||
            !parse_non_negative(tokens[2], cap)) {
            out.push_back(err_line("BAD_INT"));
            return out;
        }
        return cmd_init(game, gold, cap);
    }
    if (command == "RECRUIT") {
        if (count != 4) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        return cmd_recruit(game, tokens[1], tokens[2], tokens[3]);
    }
    if (command == "DEPLOY") {
        if (count != 3) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        return cmd_deploy(game, tokens[1], tokens[2]);
    }
    if (command == "ATTACK") {
        if (count != 3) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        return cmd_attack(game, tokens[1], tokens[2]);
    }
    if (command == "DISBAND") {
        if (count != 2) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        return cmd_disband(game, tokens[1]);
    }
    if (command == "UNDO") {
        if (count != 1) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        return undo_command(game);
    }
    if (command == "RANK") {
        if (count != 2 && count != 3) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        long long limit = 0;
        if (!parse_non_negative(tokens[1], limit)) {
            out.push_back(err_line("BAD_INT"));
            return out;
        }
        if (limit == 0) {
            out.push_back(err_line("BAD_K"));
            return out;
        }
        bool filtered = count == 3;
        std::string terr_name = filtered ? tokens[2] : "";
        return rank_units(game.cur, limit, filtered, terr_name);
    }
    if (command == "STATS") {
        if (count != 1) {
            out.push_back(err_line("BAD_SYNTAX"));
            return out;
        }
        return stats_report(game.cur);
    }
    out.push_back(err_line("UNKNOWN_CMD"));
    return out;
}

std::vector<std::string> run_transcript(const std::string &text)
{
    Game game;
    game.cur = empty_state();
    std::vector<std::string> output;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() > 1) {
                output.push_back(err_line("BAD_SYNTAX"));
                continue;
            }
            break;
        }
        std::vector<std::string> lines = handle_command(game, tokens);
        for (size_t i = 0; i < lines.size(); i += 1) {
            output.push_back(lines[i]);
        }
    }
    return output;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::string text;
    std::string line;
    while (std::getline(std::cin, line)) {
        text += line;
        text += "\n";
    }
    std::vector<std::string> lines = run_transcript(text);
    for (size_t i = 0; i < lines.size(); i += 1) {
        std::cout << lines[i] << "\n";
    }
    return 0;
}
