#include "app.h"

static const char *error_text(int code)
{
    switch (code) {
    case E_ARG:
        return "ARG";
    case E_UNKNOWN_COMMAND:
        return "UNKNOWN_COMMAND";
    case E_NOT_INITIALIZED:
        return "NOT_INITIALIZED";
    case E_UNKNOWN_PLAYER:
        return "UNKNOWN_PLAYER";
    case E_DUPLICATE_PLAYER:
        return "DUPLICATE_PLAYER";
    case E_NO_HISTORY:
        return "NO_HISTORY";
    case E_TOO_MANY_PLAYERS:
        return "TOO_MANY_PLAYERS";
    default:
        return "ARG";
    }
}

static void emit_error(int code)
{
    printf("ERR %s\n", error_text(code));
}

static void upper_word(char *word)
{
    int index = 0;
    while (word[index] != '\0') {
        if (word[index] >= 'a' && word[index] <= 'z') {
            word[index] = (char)(word[index] - 32);
        }
        index += 1;
    }
}

static void handle_rank(const State *state, char **tokens, int count)
{
    char out[1024];
    int limit = 0;
    int parsed = 0;
    if (!state->initialized) {
        emit_error(E_NOT_INITIALIZED);
        return;
    }
    if (count > 2) {
        emit_error(E_ARG);
        return;
    }
    limit = state->player_count;
    if (count == 2) {
        if (!parser_int(tokens[1], 1, 8, &parsed)) {
            emit_error(E_ARG);
            return;
        }
        limit = parsed;
    }
    query_leaderboard(state, limit, out, sizeof(out));
    printf("%s", out);
}

int main(void)
{
    State state;
    char line[4096];
    char *tokens[MAX_TOKENS];
    memset(&state, 0, sizeof(state));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = parser_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        upper_word(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                emit_error(E_ARG);
                continue;
            }
            printf("OK BYE\n");
            return 0;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            int code = 0;
            if (count < 3) {
                emit_error(E_ARG);
                continue;
            }
            code = mutations_init(&state, tokens[1], &tokens[2], count - 2);
            if (code != E_OK) {
                emit_error(code);
            } else {
                printf("OK INIT %s players=%d\n", state.game,
                       state.player_count);
            }
            continue;
        }
        if (strcmp(tokens[0], "SCORE") == 0) {
            int raw = 0;
            int code = 0;
            int index = 0;
            Player *player = NULL;
            if (count != 3 || !parser_int(tokens[2], -1000, 1000, &raw)) {
                emit_error(E_ARG);
                continue;
            }
            code = mutations_score(&state, tokens[1], raw);
            if (code != E_OK) {
                emit_error(code);
                continue;
            }
            index = store_find_player(&state, tokens[1]);
            player = &state.players[index];
            printf("OK SCORE %s raw=%d applied=%d total=%d turn=%d\n",
                   player->name, raw, player->last, player->total, state.turn);
        } else if (strcmp(tokens[0], "RULE") == 0) {
            int threshold = 0;
            int bonus = 0;
            int code = 0;
            if (count == 2) {
                upper_word(tokens[1]);
            }
            if (count == 2 && strcmp(tokens[1], "OFF") == 0) {
                code = mutations_clear_rule(&state);
                if (code != E_OK) {
                    emit_error(code);
                } else {
                    printf("OK RULE OFF threshold=0 bonus=0\n");
                }
                continue;
            }
            if (count != 3 || !parser_int(tokens[1], -500, 500, &threshold) ||
                !parser_int(tokens[2], -500, 500, &bonus)) {
                emit_error(E_ARG);
                continue;
            }
            code = mutations_set_rule(&state, threshold, bonus);
            if (code != E_OK) {
                emit_error(code);
            } else {
                printf("OK RULE ON threshold=%d bonus=%d\n", threshold, bonus);
            }
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            int count_value = 1;
            int done = 0;
            if (count > 2) {
                emit_error(E_ARG);
                continue;
            }
            if (count == 2) {
                if (!parser_int(tokens[1], 1, 100, &count_value)) {
                    emit_error(E_ARG);
                    continue;
                }
            }
            if (state.history_count == 0) {
                emit_error(E_NO_HISTORY);
                continue;
            }
            done = history_undo(&state, count_value);
            printf("OK UNDO %d turn=%d\n", done, state.turn);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            handle_rank(&state, tokens, count);
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            char out[256];
            if (!state.initialized) {
                emit_error(E_NOT_INITIALIZED);
                continue;
            }
            if (count != 2) {
                emit_error(E_ARG);
                continue;
            }
            if (!query_player(&state, tokens[1], out, sizeof(out))) {
                emit_error(E_UNKNOWN_PLAYER);
            } else {
                printf("%s\n", out);
            }
        } else if (strcmp(tokens[0], "STATS") == 0) {
            char out[512];
            if (!state.initialized) {
                emit_error(E_NOT_INITIALIZED);
            } else if (count != 1) {
                emit_error(E_ARG);
            } else {
                analytics_stats(&state, out, sizeof(out));
                printf("%s\n", out);
            }
        } else {
            emit_error(E_UNKNOWN_COMMAND);
        }
    }
    return 0;
}
