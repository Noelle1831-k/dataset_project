#include "app.h"

static void set_error(char *out, size_t cap, const char *message) {
    snprintf(out, cap, "%s", message);
}

void cmd_init(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 4) {
        set_error(out, cap, "ERR ARGS");
        return;
    }
    long long count = 0;
    long long base_ms = 0;
    long long inc_ms = 0;
    long long alert_ms = 0;
    bool ok_count = parse_integer(command->args[0], &count);
    bool ok_base = parse_integer(command->args[1], &base_ms);
    bool ok_inc = parse_integer(command->args[2], &inc_ms);
    bool ok_alert = parse_integer(command->args[3], &alert_ms);
    if (!ok_count || !ok_base || !ok_inc || !ok_alert) {
        set_error(out, cap, "ERR BAD_INT");
        return;
    }
    if (!in_range(count, 1, 12) || !in_range(base_ms, 1, 86400000)) {
        set_error(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(inc_ms, 0, 600000) || !in_range(alert_ms, 0, base_ms)) {
        set_error(out, cap, "ERR RANGE");
        return;
    }
    state_reset(state, (int)count, base_ms, inc_ms, alert_ms);
    history_clear(history);
    snprintf(out, cap, "OK INIT %lld %lld %lld %lld", count, base_ms, inc_ms, alert_ms);
}

void cmd_name(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 2) {
        set_error(out, cap, "ERR ARGS");
        return;
    }
    long long player_id = 0;
    if (!parse_integer(command->args[0], &player_id)) {
        set_error(out, cap, "ERR BAD_INT");
        return;
    }
    if (!valid_player_id(player_id, state->count)) {
        set_error(out, cap, "ERR NO_PLAYER");
        return;
    }
    if (!valid_name(command->args[1])) {
        set_error(out, cap, "ERR BAD_NAME");
        return;
    }
    Snapshot snapshot = state_snapshot(state);
    history_push(history, "NAME", &snapshot);
    snprintf(state->players[player_id - 1].name, PLAYER_NAME_MAX, "%s", command->args[1]);
    snprintf(out, cap, "OK NAME %lld %s", player_id, command->args[1]);
}

void cmd_tick(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 1) {
        set_error(out, cap, "ERR ARGS");
        return;
    }
    long long tick_ms = 0;
    if (!parse_integer(command->args[0], &tick_ms)) {
        set_error(out, cap, "ERR BAD_INT");
        return;
    }
    if (!in_range(tick_ms, 0, 86400000)) {
        set_error(out, cap, "ERR RANGE");
        return;
    }
    if (state->paused) {
        set_error(out, cap, "ERR PAUSED");
        return;
    }
    Player *player = active_player(state);
    if (player->remaining == 0) {
        set_error(out, cap, "ERR TIME_UP");
        return;
    }
    long long consumed = tick_ms;
    if (consumed > player->remaining) {
        consumed = player->remaining;
    }
    if (consumed == 0) {
        snprintf(out, cap, "OK TICK %d 0 %lld 0", state->active + 1, player->remaining);
        return;
    }
    Snapshot snapshot = state_snapshot(state);
    history_push(history, "TICK", &snapshot);
    long long old_remaining = player->remaining;
    player->remaining -= consumed;
    player->used += consumed;
    int alert = 0;
    if (old_remaining > state->alert_ms && player->remaining <= state->alert_ms) {
        state->alerts += 1;
        alert = 1;
    }
    snprintf(out, cap, "OK TICK %d %lld %lld %d", state->active + 1, consumed, player->remaining, alert);
}

void cmd_pause(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 0) {
        set_error(out, cap, "ERR ARGS");
        return;
    }
    if (state->paused) {
        set_error(out, cap, "ERR ALREADY_PAUSED");
        return;
    }
    Snapshot snapshot = state_snapshot(state);
    history_push(history, "PAUSE", &snapshot);
    state->paused = true;
    set_error(out, cap, "OK PAUSE");
}

void cmd_resume(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 0) {
        set_error(out, cap, "ERR ARGS");
        return;
    }
    if (!state->paused) {
        set_error(out, cap, "ERR NOT_PAUSED");
        return;
    }
    Snapshot snapshot = state_snapshot(state);
    history_push(history, "RESUME", &snapshot);
    state->paused = false;
    set_error(out, cap, "OK RESUME");
}

void cmd_next(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 0) {
        set_error(out, cap, "ERR ARGS");
        return;
    }
    if (state->paused) {
        set_error(out, cap, "ERR PAUSED");
        return;
    }
    Snapshot snapshot = state_snapshot(state);
    history_push(history, "NEXT", &snapshot);
    int outgoing = state->active;
    Player *player = &state->players[outgoing];
    player->remaining += state->inc_ms;
    player->turns += 1;
    state->active = (outgoing + 1) % state->count;
    snprintf(out, cap, "OK NEXT %d %d %lld", outgoing + 1, state->active + 1, player->remaining);
}
