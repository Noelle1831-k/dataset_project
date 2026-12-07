#include "app.h"

static void upper_copy(const char *source, char *target, int size) {
    int i = 0;
    while (source[i] != '\0' && i < size - 1) {
        char ch = source[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        target[i] = ch;
        i += 1;
    }
    target[i] = '\0';
}

static ErrorCode dispatch(State *state, const TokenList *tokens, Output *out,
    int *quit) {
    char command[MODE_MAX];
    if (tokens->count == 0) {
        return ERR_NONE;
    }
    upper_copy(tokens->items[0], command, MODE_MAX);
    if (strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            return ERR_BAD_ARGS;
        }
        *quit = 1;
        return ERR_NONE;
    }
    if (strcmp(command, "CREATE") == 0) {
        return create_challenge(state, tokens, out);
    }
    if (strcmp(command, "MISSION") == 0) {
        return add_mission_cmd(state, tokens, out);
    }
    if (strcmp(command, "LIMIT") == 0) {
        return set_limit(state, tokens, out);
    }
    if (strcmp(command, "PLAY") == 0) {
        return add_play_cmd(state, tokens, out);
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count != 2) {
            return ERR_BAD_ARGS;
        }
        char cid[ID_MAX];
        ErrorCode code = parse_id(tokens->items[1], cid);
        if (code != ERR_NONE) {
            return code;
        }
        ActionKind kind;
        code = undo_last(state, cid, &kind);
        if (code != ERR_NONE) {
            return code;
        }
        char line[OUT_LEN];
        snprintf(line, sizeof(line), "OK UNDO %s %s", cid, action_name(kind));
        output_add(out, line);
        return ERR_NONE;
    }
    if (strcmp(command, "QUERY") == 0) {
        if (tokens->count != 3) {
            return ERR_BAD_ARGS;
        }
        char cid[ID_MAX];
        ErrorCode code = parse_id(tokens->items[1], cid);
        if (code != ERR_NONE) {
            return code;
        }
        Challenge *challenge = find_challenge(state, cid);
        if (challenge == NULL) {
            return ERR_UNKNOWN_ID;
        }
        char view[MODE_MAX];
        upper_copy(tokens->items[2], view, MODE_MAX);
        return query_answer(challenge, view, out);
    }
    if (strcmp(command, "RANK") == 0) {
        if (tokens->count != 3) {
            return ERR_BAD_ARGS;
        }
        char cid[ID_MAX];
        ErrorCode code = parse_id(tokens->items[1], cid);
        if (code != ERR_NONE) {
            return code;
        }
        Challenge *challenge = find_challenge(state, cid);
        if (challenge == NULL) {
            return ERR_UNKNOWN_ID;
        }
        int limit;
        code = parse_int(tokens->items[2], 1, 1000000, &limit);
        if (code != ERR_NONE) {
            return code;
        }
        return rank_lines(challenge, limit, out);
    }
    if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 2) {
            return ERR_BAD_ARGS;
        }
        char cid[ID_MAX];
        ErrorCode code = parse_id(tokens->items[1], cid);
        if (code != ERR_NONE) {
            return code;
        }
        Challenge *challenge = find_challenge(state, cid);
        if (challenge == NULL) {
            return ERR_UNKNOWN_ID;
        }
        return stats_lines(challenge, out);
    }
    return ERR_UNKNOWN_COMMAND;
}

int main(void) {
    static State state;
    static Output out;
    TokenList tokens;
    char line[INPUT_LEN];
    init_state(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        output_clear(&out);
        ErrorCode code = tokenize_line(line, &tokens);
        if (code != ERR_NONE) {
            printf("ERR %s\n", error_name(code));
            continue;
        }
        int quit = 0;
        code = dispatch(&state, &tokens, &out, &quit);
        if (quit) {
            break;
        }
        if (code != ERR_NONE) {
            printf("ERR %s\n", error_name(code));
            continue;
        }
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
