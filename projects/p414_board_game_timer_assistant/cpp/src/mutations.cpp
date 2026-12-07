#include "app.hpp"

std::string do_init(GameState &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    long long count = 0;
    long long base_ms = 0;
    long long inc_ms = 0;
    long long alert_ms = 0;
    bool ok_count = parse_integer(args[0], count);
    bool ok_base = parse_integer(args[1], base_ms);
    bool ok_inc = parse_integer(args[2], inc_ms);
    bool ok_alert = parse_integer(args[3], alert_ms);
    if (!ok_count || !ok_base || !ok_inc || !ok_alert) {
        return "ERR BAD_INT";
    }
    if (!in_range(count, 1, 12) || !in_range(base_ms, 1, 86400000)) {
        return "ERR RANGE";
    }
    if (!in_range(inc_ms, 0, 600000) || !in_range(alert_ms, 0, base_ms)) {
        return "ERR RANGE";
    }
    state.reset(static_cast<int>(count), base_ms, inc_ms, alert_ms);
    history.clear();
    return "OK INIT " + std::to_string(count) + " " + std::to_string(base_ms) + " " +
           std::to_string(inc_ms) + " " + std::to_string(alert_ms);
}

std::string do_name(GameState &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    long long player_id = 0;
    if (!parse_integer(args[0], player_id)) {
        return "ERR BAD_INT";
    }
    if (!valid_player_id(player_id, state.count)) {
        return "ERR NO_PLAYER";
    }
    if (!valid_name(args[1])) {
        return "ERR BAD_NAME";
    }
    history.push("NAME", state.snapshot());
    state.players[static_cast<size_t>(player_id - 1)].name = args[1];
    return "OK NAME " + std::to_string(player_id) + " " + args[1];
}

std::string do_tick(GameState &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    long long tick_ms = 0;
    if (!parse_integer(args[0], tick_ms)) {
        return "ERR BAD_INT";
    }
    if (!in_range(tick_ms, 0, 86400000)) {
        return "ERR RANGE";
    }
    if (state.paused) {
        return "ERR PAUSED";
    }
    Player &player = state.active_player();
    if (player.remaining == 0) {
        return "ERR TIME_UP";
    }
    long long consumed = tick_ms;
    if (consumed > player.remaining) {
        consumed = player.remaining;
    }
    if (consumed == 0) {
        return "OK TICK " + std::to_string(state.active + 1) + " 0 " +
               std::to_string(player.remaining) + " 0";
    }
    history.push("TICK", state.snapshot());
    long long old_remaining = player.remaining;
    player.remaining -= consumed;
    player.used += consumed;
    int alert = 0;
    if (old_remaining > state.alert_ms && player.remaining <= state.alert_ms) {
        state.alerts += 1;
        alert = 1;
    }
    return "OK TICK " + std::to_string(state.active + 1) + " " + std::to_string(consumed) +
           " " + std::to_string(player.remaining) + " " + std::to_string(alert);
}

std::string do_pause(GameState &state, History &history, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    if (state.paused) {
        return "ERR ALREADY_PAUSED";
    }
    history.push("PAUSE", state.snapshot());
    state.paused = true;
    return "OK PAUSE";
}

std::string do_resume(GameState &state, History &history, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    if (!state.paused) {
        return "ERR NOT_PAUSED";
    }
    history.push("RESUME", state.snapshot());
    state.paused = false;
    return "OK RESUME";
}

std::string do_next(GameState &state, History &history, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    if (state.paused) {
        return "ERR PAUSED";
    }
    history.push("NEXT", state.snapshot());
    int outgoing = state.active;
    Player &player = state.players[static_cast<size_t>(outgoing)];
    player.remaining += state.inc_ms;
    player.turns += 1;
    state.active = (outgoing + 1) % state.count;
    return "OK NEXT " + std::to_string(outgoing + 1) + " " + std::to_string(state.active + 1) +
           " " + std::to_string(player.remaining);
}
