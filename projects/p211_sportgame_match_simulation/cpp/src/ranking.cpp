#include "app.hpp"

int compare_players(const Player &left, const Player &right) {
    if (left.points != right.points) {
        return left.points > right.points ? -1 : 1;
    }
    if (left.attack != right.attack) {
        return left.attack > right.attack ? -1 : 1;
    }
    if (left.name < right.name) {
        return -1;
    }
    if (left.name > right.name) {
        return 1;
    }
    return 0;
}

std::vector<Player *> ranked_players(MatchState &state) {
    std::vector<Player *> ordered;
    for (int index = 0; index < (int)state.players.size(); index += 1) {
        ordered.push_back(&state.players[index]);
    }
    int index = 0;
    while (index < (int)ordered.size()) {
        int best = index;
        int scan = index + 1;
        while (scan < (int)ordered.size()) {
            if (compare_players(*ordered[scan], *ordered[best]) < 0) {
                best = scan;
            }
            scan += 1;
        }
        if (best != index) {
            Player *swap = ordered[index];
            ordered[index] = ordered[best];
            ordered[best] = swap;
        }
        index += 1;
    }
    return ordered;
}

std::vector<std::string> rank_command(MatchState &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.ready) {
        lines.push_back("ERR NOINIT");
        return lines;
    }
    if (args.size() != 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int limit = 0;
    if (!parse_int(args[0], 1, 100, limit)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<Player *> ordered = ranked_players(state);
    if (ordered.size() == 0) {
        lines.push_back("RANK EMPTY");
        return lines;
    }
    if (limit > (int)ordered.size()) {
        limit = (int)ordered.size();
    }
    for (int position = 0; position < limit; position += 1) {
        lines.push_back("RANK " + std::to_string(position + 1) + " " +
                        ordered[position]->name + " " + ordered[position]->team + " " +
                        std::to_string(ordered[position]->points));
    }
    return lines;
}
