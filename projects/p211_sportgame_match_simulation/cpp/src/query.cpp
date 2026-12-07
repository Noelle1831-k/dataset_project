#include "app.hpp"

std::string player_line(const Player &player) {
    return "PLAYER " + player.name + " " + player.team + " " +
           std::to_string(player.attack) + " " + std::to_string(player.defense) +
           " " + std::to_string(player.stamina) + " " + std::to_string(player.points);
}

std::string state_line(const MatchState &state) {
    return "STATE tick=" + std::to_string(state.tick) + "/" +
           std::to_string(state.total_ticks) + " home=" + state.home + ":" +
           std::to_string(state.home_score) + " away=" + state.away + ":" +
           std::to_string(state.away_score) + " momentum=" +
           std::to_string(state.momentum) + " weather=" + state.weather +
           " venue=" + state.venue + " players=" +
           std::to_string(state.players.size());
}

std::vector<std::string> query_command(MatchState &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.ready) {
        lines.push_back("ERR NOINIT");
        return lines;
    }
    if (args.size() < 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    std::string sub = upper(args[0]);
    if (sub == "SCORE" && args.size() == 1) {
        lines.push_back("SCORE " + state.home + " " + std::to_string(state.home_score) +
                        " " + state.away + " " + std::to_string(state.away_score));
        return lines;
    }
    if (sub == "TICKS" && args.size() == 1) {
        lines.push_back("TICKS " + std::to_string(state.tick) + " " +
                        std::to_string(state.total_ticks));
        return lines;
    }
    if (sub == "PLAYER" && args.size() == 2) {
        Player *found = find_player(state, args[1]);
        if (found == nullptr) {
            lines.push_back("ERR PLAYER");
            return lines;
        }
        lines.push_back(player_line(*found));
        return lines;
    }
    if (sub == "ROSTER" && args.size() == 2) {
        std::string side = team_side(state, args[1]);
        if (side == "") {
            lines.push_back("ERR TEAM");
            return lines;
        }
        std::vector<Player *> squad = roster(state, side);
        lines.push_back("ROSTER " + args[1] + " " + std::to_string(squad.size()));
        for (int index = 0; index < (int)squad.size(); index += 1) {
            lines.push_back(player_line(*squad[index]));
        }
        return lines;
    }
    if (sub == "EVENTS" && args.size() == 2) {
        int wanted = 0;
        if (!parse_int(args[1], 1, 1000, wanted)) {
            lines.push_back("ERR RANGE");
            return lines;
        }
        int started = (int)state.events.size() - wanted;
        if (started < 0) {
            started = 0;
        }
        int picked = (int)state.events.size() - started;
        lines.push_back("EVENTS " + std::to_string(picked));
        for (int index = started; index < (int)state.events.size(); index += 1) {
            lines.push_back("EVENT " + std::to_string(state.events[index].tick) + " " +
                            state.events[index].text);
        }
        return lines;
    }
    lines.push_back("ERR SUB");
    return lines;
}
