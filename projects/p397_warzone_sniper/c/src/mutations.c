#include "app.h"

int parse_target_args(int argc, char tokens[][TOKEN_LEN], Target *parsed,
                      char *error) {
    if (argc != 5) {
        strcpy(error, "ERR ARGS");
        return 0;
    }
    if (!valid_identifier(tokens[1])) {
        strcpy(error, "ERR ID");
        return 0;
    }
    int priority = 0;
    int distance = 0;
    int value = 0;
    if (!parse_integer(tokens[2], &priority) ||
        !parse_integer(tokens[3], &distance) ||
        !parse_integer(tokens[4], &value)) {
        strcpy(error, "ERR ARGS");
        return 0;
    }
    if (!within(priority, 1, 100) || !within(distance, 1, 1500)) {
        strcpy(error, "ERR RANGE");
        return 0;
    }
    if (!within(value, 0, 10000)) {
        strcpy(error, "ERR RANGE");
        return 0;
    }
    snprintf(parsed->id, sizeof(parsed->id), "%s", tokens[1]);
    parsed->priority = priority;
    parsed->distance = distance;
    parsed->value = value;
    parsed->status = ACTIVE;
    return 1;
}

void command_init(int argc, char tokens[][TOKEN_LEN], State *state,
                  History *history) {
    if (argc != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int wind = 0;
    int visibility = 0;
    if (!parse_integer(tokens[1], &wind) || !parse_integer(tokens[2], &visibility)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!within(wind, -20, 20) || !within(visibility, 1, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    reset_state(state);
    history_clear(history);
    state->initialized = 1;
    state->wind = wind;
    state->visibility = visibility;
    printf("OK INIT wind=%d vis=%d ammo=%d alert=%d score=%d\n", wind,
           visibility, state->ammo, state->alert, state->score);
}

void command_add(int argc, char tokens[][TOKEN_LEN], State *state,
                 History *history) {
    if (!state->initialized) {
        printf("ERR NOINIT\n");
        return;
    }
    if (state->failed) {
        printf("ERR FAILED\n");
        return;
    }
    Target parsed;
    char error[32];
    if (!parse_target_args(argc, tokens, &parsed, error)) {
        printf("%s\n", error);
        return;
    }
    if (find_target(state, parsed.id) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (state->target_count >= MAX_TARGETS) {
        printf("ERR FULL\n");
        return;
    }
    history_record(history, state);
    add_target(state, parsed.id, parsed.priority, parsed.distance, parsed.value);
    printf("OK ADD %s\n", parsed.id);
}

void command_update(int argc, char tokens[][TOKEN_LEN], State *state,
                    History *history) {
    if (!state->initialized) {
        printf("ERR NOINIT\n");
        return;
    }
    if (state->failed) {
        printf("ERR FAILED\n");
        return;
    }
    Target parsed;
    char error[32];
    if (!parse_target_args(argc, tokens, &parsed, error)) {
        printf("%s\n", error);
        return;
    }
    int index = find_target(state, parsed.id);
    if (index < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (state->targets[index].status != ACTIVE) {
        printf("ERR STATE\n");
        return;
    }
    history_record(history, state);
    state->targets[index].priority = parsed.priority;
    state->targets[index].distance = parsed.distance;
    state->targets[index].value = parsed.value;
    printf("OK UPDATE %s\n", parsed.id);
}

void command_shot(int argc, char tokens[][TOKEN_LEN], State *state,
                  History *history) {
    if (!state->initialized) {
        printf("ERR NOINIT\n");
        return;
    }
    if (state->failed) {
        printf("ERR FAILED\n");
        return;
    }
    if (argc != 2 || !valid_identifier(tokens[1])) {
        printf("ERR ARGS\n");
        return;
    }
    int index = find_target(state, tokens[1]);
    if (index < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    Target *target = &state->targets[index];
    if (target->status != ACTIVE) {
        printf("ERR STATE\n");
        return;
    }
    if (state->ammo <= 0) {
        printf("ERR NOAMMO\n");
        return;
    }
    history_record(history, state);
    state->ammo -= 1;
    state->shots += 1;
    int drift = abs(state->wind) * target->distance / 100;
    int bonus = state->visibility / 4;
    int effective = target->distance + drift - bonus;
    char prefix[32];
    if (target->distance <= 1200 && effective <= 1000) {
        int points = target->value + target->priority * 10;
        points -= target->distance / 10 + abs(state->wind) * 5;
        if (points < 0) {
            points = 0;
        }
        state->score += points;
        state->hits += 1;
        state->alert -= 1;
        if (state->alert < 0) {
            state->alert = 0;
        }
        target->status = NEUTRALIZED;
        snprintf(prefix, sizeof(prefix), "HIT %s +%d", target->id, points);
    } else {
        state->score -= 25;
        if (state->score < 0) {
            state->score = 0;
        }
        state->alert += 1;
        if (state->alert >= 5) {
            state->failed = 1;
        }
        snprintf(prefix, sizeof(prefix), "MISS %s", target->id);
    }
    printf("%s ammo=%d alert=%d score=%d failed=%d\n", prefix, state->ammo,
           state->alert, state->score, state->failed);
}
