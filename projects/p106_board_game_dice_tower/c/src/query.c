#include "app.h"

void join_faces(const Roll *roll, char *out, size_t cap) {
    out[0] = '\0';
    size_t used = 0;
    int index = 0;
    while (index < roll->face_count) {
        char piece[16];
        snprintf(piece, sizeof(piece), "%s%d", index > 0 ? "," : "", roll->faces[index]);
        size_t need = strlen(piece);
        if (used + need + 1 > cap) {
            break;
        }
        memcpy(out + used, piece, need);
        used += need;
        out[used] = '\0';
        index += 1;
    }
}

void cmd_query(State *state, const TokenList *tokens) {
    long long values[TOKEN_COUNT];
    if (!parse_args(tokens, 1, values)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    Roll *roll = find_roll(state, values[0]);
    if (roll == NULL) {
        printf("ERR NO_ROLL\n");
        return;
    }
    char body[256];
    join_faces(roll, body, sizeof(body));
    printf("ROLL %d %s TOTAL %lld\n", roll->id, body, roll->total);
}

void cmd_list(State *state, const TokenList *tokens) {
    long long values[TOKEN_COUNT];
    if (!parse_args(tokens, 1, values)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long threshold = values[0];
    int matched = 0;
    int index = 0;
    while (index < state->roll_count) {
        Roll *roll = &state->rolls[index];
        index += 1;
        if (roll->total < threshold) {
            continue;
        }
        char body[256];
        join_faces(roll, body, sizeof(body));
        printf("ROW %d %lld %s\n", roll->id, roll->total, body);
        matched += 1;
    }
    printf("END %d\n", matched);
}
