#include "app.hpp"

std::string player_state_line(const Player &player) {
    return "STATE " + player.id + " " + std::to_string(player.pos) + " " +
           std::to_string(player.res) + " " + std::to_string(player.score);
}

Lines cmd_query(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    const std::string pid = tokens[1];
    if (!is_identifier(pid)) {
        out.push_back("ERR ARG");
        return out;
    }
    Player *player = get_player(state, pid);
    if (player == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    out.push_back(player_state_line(*player));
    return out;
}

std::string board_line(const GameState &state) {
    std::string line = "CELLS " + std::to_string(state.n);
    for (int index = 0; index < state.n; ++index) {
        line += " " + std::to_string(state.cells[static_cast<std::size_t>(index)]);
    }
    return line;
}

Lines cmd_cells(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    out.push_back(board_line(state));
    return out;
}

int cell_at(const GameState &state, int pos) {
    if (!in_bounds(state, pos)) {
        return 0;
    }
    return state.cells[static_cast<std::size_t>(pos)];
}

std::vector<Player> active_players(const GameState &state) {
    std::vector<Player> rows;
    for (std::map<std::string, Player>::const_iterator it = state.players.begin();
         it != state.players.end(); ++it) {
        rows.push_back(it->second);
    }
    return rows;
}
