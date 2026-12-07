#include "app.h"

void game_state_init(GameState *state) {
    memset(state, 0, sizeof(*state));
    state->initialized = false;
    state->count = 0;
    state->active = 0;
    state->paused = false;
}

void state_reset(GameState *state, int count, long long base_ms, long long inc_ms, long long alert_ms) {
    state->initialized = true;
    state->count = count;
    state->base_ms = base_ms;
    state->inc_ms = inc_ms;
    state->alert_ms = alert_ms;
    state->active = 0;
    state->paused = false;
    state->alerts = 0;
    for (int index = 0; index < count; index += 1) {
        Player *player = &state->players[index];
        snprintf(player->name, sizeof(player->name), "Player%d", index + 1);
        player->remaining = base_ms;
        player->used = 0;
        player->turns = 0;
    }
}

Player *active_player(GameState *state) {
    return &state->players[state->active];
}

Snapshot state_snapshot(const GameState *state) {
    Snapshot snapshot;
    snapshot.initialized = state->initialized;
    snapshot.count = state->count;
    snapshot.base_ms = state->base_ms;
    snapshot.inc_ms = state->inc_ms;
    snapshot.alert_ms = state->alert_ms;
    snapshot.active = state->active;
    snapshot.paused = state->paused;
    snapshot.alerts = state->alerts;
    for (int index = 0; index < state->count; index += 1) {
        snapshot.players[index].name[0] = '\0';
        snprintf(snapshot.players[index].name, PLAYER_NAME_MAX, "%s", state->players[index].name);
        snapshot.players[index].remaining = state->players[index].remaining;
        snapshot.players[index].used = state->players[index].used;
        snapshot.players[index].turns = state->players[index].turns;
    }
    return snapshot;
}

void state_restore(GameState *state, const Snapshot *snapshot) {
    state->initialized = snapshot->initialized;
    state->count = snapshot->count;
    state->base_ms = snapshot->base_ms;
    state->inc_ms = snapshot->inc_ms;
    state->alert_ms = snapshot->alert_ms;
    state->active = snapshot->active;
    state->paused = snapshot->paused;
    state->alerts = snapshot->alerts;
    for (int index = 0; index < snapshot->count; index += 1) {
        snprintf(state->players[index].name, PLAYER_NAME_MAX, "%s", snapshot->players[index].name);
        state->players[index].remaining = snapshot->players[index].remaining;
        state->players[index].used = snapshot->players[index].used;
        state->players[index].turns = snapshot->players[index].turns;
    }
}
