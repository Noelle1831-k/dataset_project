#include "app.h"

#include <ctype.h>

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void upper_text(char *text) {
    for (int index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

static void perform_init(char words[WORD_MAX][TOKEN_MAX], int tokens,
                         Game *game, int *has_game) {
    int values[4];
    if (!parse_ints(words, 1, tokens - 1, 4, values)) {
        print_error("INIT_ARGS");
        return;
    }
    int n = values[0];
    int colors = values[1];
    int moves = values[2];
    int target = values[3];
    if (!in_range(n, 3, 9) || !in_range(colors, 3, 6) ||
        !in_range(moves, 1, 200) || !in_range(target, 1, 100000)) {
        print_error("INIT_ARGS");
        return;
    }
    create_game(game, n, colors, moves, target);
    *has_game = 1;
    printf("OK INIT n=%d colors=%d moves=%d target=%d\n", n, colors, moves,
           target);
}

static void perform_move(char words[WORD_MAX][TOKEN_MAX], int tokens,
                         Game *game) {
    int values[4];
    if (!parse_ints(words, 1, tokens - 1, 4, values)) {
        print_error("ARGS");
        return;
    }
    Snapshot saved = snapshot_game(game);
    MoveInfo info;
    memset(&info, 0, sizeof(info));
    char err[64];
    if (!apply_move(game, values[0], values[1], values[2], values[3], &info,
                    err)) {
        printf("%s\n", err);
        return;
    }
    history_record(game, &saved);
    printf("MOVE ok score=%d moves=%d cleared=%d combo=%d\n", game->score,
           game->moves, info.blocks, info.combo);
    if (info.level_up) {
        printf("LEVEL level=%d target=%d moves=%d\n", game->level,
               game->target, game->moves);
    }
    if (game->game_over) {
        printf("OVER\n");
    }
}

static void perform_query(char words[WORD_MAX][TOKEN_MAX], int tokens,
                          Game *game) {
    if (tokens < 2) {
        print_error("ARGS");
        return;
    }
    char kind[TOKEN_MAX];
    strcpy(kind, words[1]);
    upper_text(kind);
    char line[TEXT_MAX];
    int values[2];
    if (strcmp(kind, "ROW") == 0 || strcmp(kind, "COL") == 0 ||
        strcmp(kind, "COUNT") == 0 || strcmp(kind, "FIND") == 0) {
        if (!parse_ints(words, 2, tokens - 2, 1, values)) {
            print_error("ARGS");
            return;
        }
        if (strcmp(kind, "ROW") == 0) {
            if (query_row(game, values[0], line, TEXT_MAX)) {
                printf("%s\n", line);
            } else {
                print_error("BAD_CELL");
            }
            return;
        }
        if (strcmp(kind, "COL") == 0) {
            if (query_col(game, values[0], line, TEXT_MAX)) {
                printf("%s\n", line);
            } else {
                print_error("BAD_CELL");
            }
            return;
        }
        if (strcmp(kind, "COUNT") == 0) {
            int total = count_color(game, values[0]);
            if (total < 0) {
                print_error("BAD_COLOR");
            } else {
                printf("COUNT %d %d\n", values[0], total);
            }
            return;
        }
        int rows[BOARD_MAX * BOARD_MAX];
        int cols[BOARD_MAX * BOARD_MAX];
        int count = find_color(game, values[0], rows, cols,
                              BOARD_MAX * BOARD_MAX);
        if (count < 0) {
            print_error("BAD_COLOR");
            return;
        }
        printf("FIND %d %d\n", values[0], count);
        for (int index = 0; index < count; ++index) {
            printf("F %d %d\n", rows[index], cols[index]);
        }
        return;
    }
    if (strcmp(kind, "CELL") == 0) {
        if (!parse_ints(words, 2, tokens - 2, 2, values)) {
            print_error("ARGS");
            return;
        }
        if (query_cell(game, values[0], values[1], line, TEXT_MAX)) {
            printf("%s\n", line);
        } else {
            print_error("BAD_CELL");
        }
        return;
    }
    print_error("ARGS");
}

int main(void) {
    char raw[1024];
    Game game;
    int has_game = 0;
    memset(&game, 0, sizeof(game));
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char words[WORD_MAX][TOKEN_MAX];
        int tokens = split_words(raw, words);
        if (tokens == 0) {
            continue;
        }
        if (tokens < 0) {
            print_error("UNKNOWN");
            continue;
        }
        upper_text(words[0]);
        if (strcmp(words[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(words[0], "INIT") == 0) {
            perform_init(words, tokens, &game, &has_game);
        } else if (strcmp(words[0], "MOVE") == 0) {
            if (!has_game) {
                print_error("NO_GAME");
            } else {
                perform_move(words, tokens, &game);
            }
        } else if (strcmp(words[0], "UNDO") == 0) {
            if (!has_game) {
                print_error("NO_GAME");
            } else if (tokens != 1) {
                print_error("ARGS");
            } else {
                Snapshot restored;
                if (history_undo(&game, &restored)) {
                    printf("UNDO ok score=%d moves=%d\n", restored.score,
                           restored.moves);
                } else {
                    print_error("NO_UNDO");
                }
            }
        } else if (strcmp(words[0], "STATE") == 0) {
            if (!has_game) {
                print_error("NO_GAME");
            } else {
                printf("STATE level=%d score=%d moves=%d target=%d colors=%d "
                       "n=%d combo=%d status=%s\n",
                       game.level, game.score, game.moves, game.target,
                       game.colors, game.n, game.last_combo,
                       game.game_over ? "OVER" : "PLAY");
            }
        } else if (strcmp(words[0], "QUERY") == 0) {
            if (!has_game) {
                print_error("NO_GAME");
            } else {
                perform_query(words, tokens, &game);
            }
        } else if (strcmp(words[0], "BEST") == 0) {
            if (!has_game) {
                print_error("NO_GAME");
            } else {
                int limit = 0;
                if (!parse_best(words, 1, tokens - 1, &limit)) {
                    print_error("ARGS");
                } else {
                    char lines[32][TEXT_MAX];
                    int count = best_moves(&game, limit, lines, 32);
                    for (int index = 0; index < count; ++index) {
                        printf("%s\n", lines[index]);
                    }
                }
            }
        } else if (strcmp(words[0], "STATS") == 0) {
            if (!has_game) {
                print_error("NO_GAME");
            } else if (tokens != 1) {
                print_error("ARGS");
            } else {
                char lines[16][TEXT_MAX];
                int count = report_stats(&game, lines, 16);
                for (int index = 0; index < count; ++index) {
                    printf("%s\n", lines[index]);
                }
            }
        } else {
            print_error("UNKNOWN");
        }
    }
    return 0;
}
