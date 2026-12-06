#include "app.h"

void roll_faces(State *state, int count, int *faces) {
    int d = 0;
    while (d < count) {
        long long raw = next_rng(state);
        int face = (int)(raw % state->sides) + 1;
        int drift = 0;
        int level = 0;
        while (level < state->levels) {
            long long step = next_rng(state);
            int kind = (int)(step % 3);
            if (kind == 0) {
                drift += 1;
            } else if (kind == 1) {
                drift -= 1;
            }
            if (drift > 2 || drift < -2) {
                break;
            }
            level += 1;
        }
        face += drift;
        if (face < 1) {
            face = 1;
        } else if (face > state->sides) {
            face = state->sides;
        }
        faces[d] = face;
        d += 1;
    }
}

void cmd_init(State *state, const long long *values, bool ok) {
    if (!ok) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long sides = values[0];
    long long dice = values[1];
    long long levels = values[2];
    long long seed = values[3];
    const char *err = config_error(sides, dice, levels);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    if (!in_range(seed, 1, MAX_SEED)) {
        printf("ERR BAD_RANGE\n");
        return;
    }
    State fresh = make_store((int)sides, (int)dice, (int)levels, seed);
    fresh.inited = true;
    *state = fresh;
    printf("OK INIT %lld %lld %lld\n", sides, dice, levels);
}

void cmd_config(State *state, const long long *values, bool ok) {
    if (!ok) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long sides = values[0];
    long long dice = values[1];
    long long levels = values[2];
    const char *err = config_error(sides, dice, levels);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    push_history(state, "CONFIG", (int)sides);
    apply_config(state, (int)sides, (int)dice, (int)levels);
    printf("OK CONFIG %lld %lld %lld\n", sides, dice, levels);
}

void cmd_drop(State *state, const TokenList *tokens) {
    if (tokens->count > 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long count = state->dice;
    if (tokens->count == 2) {
        long long parsed = 0;
        if (!parse_integer(tokens->items[1], &parsed)) {
            printf("ERR BAD_ARGS\n");
            return;
        }
        if (!in_range(parsed, 1, MAX_DICE)) {
            printf("ERR BAD_RANGE\n");
            return;
        }
        count = parsed;
    }
    if (is_full(state)) {
        printf("ERR FULL\n");
        return;
    }
    push_history(state, "DROP", state->next_id);
    int faces[MAX_DICE];
    roll_faces(state, (int)count, faces);
    Roll *roll = add_roll(state, faces, (int)count);
    if (roll == NULL) {
        printf("ERR FULL\n");
        return;
    }
    char body[256];
    join_faces(roll, body, sizeof(body));
    printf("ROLL %d %s TOTAL %lld\n", roll->id, body, roll->total);
}
