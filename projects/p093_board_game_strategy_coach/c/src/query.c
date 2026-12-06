#include "app.h"

int numeric_key(const Player *player) {
    int value = 0;
    size_t index;
    for (index = 1; player->pid[index] != '\0'; index += 1) {
        char ch = player->pid[index];
        if (ch >= '0' && ch <= '9') {
            value = value * 10 + (ch - '0');
        }
    }
    return value;
}

int compare_int(int left, const char *op, int right) {
    if (strcmp(op, "<") == 0) {
        return left < right;
    }
    if (strcmp(op, "<=") == 0) {
        return left <= right;
    }
    if (strcmp(op, ">") == 0) {
        return left > right;
    }
    if (strcmp(op, ">=") == 0) {
        return left >= right;
    }
    if (strcmp(op, "==") == 0) {
        return left == right;
    }
    if (strcmp(op, "!=") == 0) {
        return left != right;
    }
    return 0;
}

void cmd_query(Game *game, char *tokens[], int ntok, Out *out) {
    char *field;
    char *op;
    int value = 0;
    int valid;
    int known_field;
    int matches = 0;
    int index;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (!arity(ntok, 4)) {
        out_add(out, "ERR ARGS");
        return;
    }
    lower_token(tokens[1]);
    field = tokens[1];
    op = tokens[2];
    valid = parse_int(tokens[3], 0, 10000, &value);
    known_field = is_field(field) || strcmp(field, "score") == 0;
    if (!known_field) {
        out_add(out, "ERR BAD_FIELD");
        return;
    }
    if (strcmp(op, "<") != 0 && strcmp(op, "<=") != 0 && strcmp(op, ">") != 0 &&
        strcmp(op, ">=") != 0 && strcmp(op, "==") != 0 && strcmp(op, "!=") != 0) {
        out_add(out, "ERR BAD_OP");
        return;
    }
    if (!valid) {
        out_add(out, "ERR RANGE");
        return;
    }
    for (index = 0; index < game->count; index += 1) {
        int left = 0;
        if (!player_field(&game->players[index], field, &left)) {
            continue;
        }
        if (compare_int(left, op, value)) {
            matches += 1;
        }
    }
    out_format(out, "QUERY %d", matches);
    for (index = 0; index < game->count; index += 1) {
        int left = 0;
        if (!player_field(&game->players[index], field, &left)) {
            continue;
        }
        if (compare_int(left, op, value)) {
            out_format(out, "Q %s %d", game->players[index].pid, left);
        }
    }
}
