#include "common.h"

static void main_print_status(StatusCode status) {
    printf("%s\n", lex_status_text(status));
}

int main(void) {
    GameState state;
    memset(&state, 0, sizeof(GameState));
    Journal journal;
    jrn_init(&journal);
    bool initialized = false;
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        lex_tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        const char *command = tokens.items[0];

        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "INIT") == 0) {
            if (tokens.count != 5) {
                main_print_status(ST_BAD_ARG);
                continue;
            }
            i64 values[4];
            StatusCode status = ST_OK;
            for (int index = 0; index < 4 && status == ST_OK; index += 1) {
                status = lex_decode_int(tokens.items[index + 1], &values[index]);
            }
            if (status == ST_OK) status = lex_require_range(values[0], 4, 10);
            if (status == ST_OK) status = lex_require_range(values[1], 4, 10);
            if (status == ST_OK) status = lex_require_range(values[2], 3, 5);
            if (status == ST_OK) status = lex_require_range(values[3], 0, 2147483647LL);
            if (status != ST_OK) {
                main_print_status(status);
                continue;
            }
            GameState fresh;
            status = ops_initial_state(&fresh, (int)values[0], (int)values[1],
                                       (int)values[2], values[3]);
            if (status != ST_OK) {
                main_print_status(status);
                continue;
            }
            if (initialized) {
                dom_free(&state);
            }
            state = fresh;
            initialized = true;
            jrn_clear(&journal);
            printf("OK INIT w=%lld h=%lld colors=%lld seed=%lld score=0 level=1\n",
                   values[0], values[1], values[2], values[3]);
            continue;
        }
        if (!initialized) {
            main_print_status(ST_STATE);
            continue;
        }
        if (strcmp(command, "SWAP") == 0) {
            i64 coords[4];
            StatusCode status = lex_parse_exact(&tokens, 4,
                -2147483648LL, 2147483647LL, coords);
            if (status != ST_OK) {
                main_print_status(status);
                continue;
            }
            SwapOutcome outcome = ops_attempt_swap(&state, coords, &journal);
            if (outcome.status != ST_OK) {
                main_print_status(outcome.status);
                continue;
            }
            printf("OK SWAP cleared=%lld cascades=%d gain=%lld score=%lld level=%lld\n",
                   outcome.cleared, outcome.cascades, outcome.gain,
                   state.score, dom_level(state.score));
        } else if (strcmp(command, "UNDO") == 0) {
            if (tokens.count != 1) {
                main_print_status(ST_BAD_ARG);
                continue;
            }
            StatusCode status = ops_undo(&state, &journal);
            if (status != ST_OK) {
                main_print_status(status);
                continue;
            }
            printf("OK UNDO score=%lld moves=%d level=%lld\n",
                   state.score, state.moves, dom_level(state.score));
        } else if (strcmp(command, "STATE") == 0) {
            if (tokens.count != 1) {
                main_print_status(ST_BAD_ARG);
                continue;
            }
            printf("STATE score=%lld moves=%d level=%lld cells=%d colors=%d rng=%lld\n",
                   state.score, state.moves, dom_level(state.score),
                   state.width * state.height, state.colors, state.rng);
            for (int y = 0; y < state.height; y += 1) {
                printf("R%d ", y);
                for (int x = 0; x < state.width; x += 1) {
                    if (x > 0) printf(",");
                    printf("%d", state.board[y * state.width + x]);
                }
                printf("\n");
            }
        } else if (strcmp(command, "QUERY") == 0) {
            char text[SRCH_LINE_LEN];
            StatusCode status = ST_OK;
            if (tokens.count == 3 && strcmp(tokens.items[1], "FILTER") == 0) {
                i64 color;
                status = lex_decode_int(tokens.items[2], &color);
                if (status == ST_OK) status = srch_filter(&state, (int)color, text, sizeof(text));
            } else if (tokens.count == 4 && strcmp(tokens.items[1], "CELL") == 0) {
                i64 x, y;
                status = lex_decode_int(tokens.items[2], &x);
                if (status == ST_OK) status = lex_decode_int(tokens.items[3], &y);
                if (status == ST_OK) status = srch_cell(&state, x, y, text, sizeof(text));
            } else if (tokens.count == 3 && strcmp(tokens.items[1], "RANK") == 0) {
                i64 limit;
                status = lex_decode_int(tokens.items[2], &limit);
                char rank_lines[SRCH_MAX_LINES][SRCH_LINE_LEN];
                int count = status == ST_OK ? srch_rank(&state, (int)limit, rank_lines) : -1;
                if (status == ST_OK && count < 0) status = ST_BOUNDS;
                if (status == ST_OK) {
                    for (int index = 0; index < count; index += 1) {
                        printf("%s\n", rank_lines[index]);
                    }
                }
                if (status != ST_OK) main_print_status(status);
                continue;
            } else {
                status = ST_BAD_ARG;
            }
            if (status != ST_OK) main_print_status(status);
            else printf("%s\n", text);
        } else if (strcmp(command, "REPORT") == 0) {
            if (tokens.count != 1) {
                main_print_status(ST_BAD_ARG);
                continue;
            }
            char report[MET_REPORT_LEN];
            met_report(&state, report, sizeof(report));
            printf("%s\n", report);
        } else {
            main_print_status(ST_CMD);
        }
    }

    jrn_clear(&journal);
    if (initialized) {
        dom_free(&state);
    }
    return 0;
}
