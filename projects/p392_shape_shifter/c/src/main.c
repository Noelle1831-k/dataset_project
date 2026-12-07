#include "app.h"

#include <ctype.h>

static int execute_line(Game *game, const char *line) {
    TokenList tokens;
    int count = tokenize_line(line, &tokens);
    if (count == 0) {
        return 0;
    }
    char command[TOKEN_LEN];
    strncpy(command, tokens.items[0], TOKEN_LEN - 1);
    command[TOKEN_LEN - 1] = '\0';
    for (int index = 0; command[index] != '\0'; ++index) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "QUIT") == 0) {
        if (tokens.count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        return 1;
    }
    if (strcmp(command, "INIT") == 0) {
        InitArgs args;
        const char *error = parse_init(&tokens, &args);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        game_reset(game, args.width, args.height, args.mask);
        printf("OK INIT w=%d h=%d target=%d\n",
               args.width, args.height, target_total(game));
        return 0;
    }
    if (!game->initialized) {
        printf("ERR STATE\n");
        return 0;
    }
    if (strcmp(command, "ADD") == 0) {
        AddArgs args;
        const char *error = parse_add(&tokens, &args);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        char out[128];
        add_piece(game, args.id, args.kind, args.size, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "PLACE") == 0) {
        PlaceArgs args;
        const char *error = parse_place(&tokens, &args);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        char out[128];
        place_piece(game, args.id, args.x, args.y, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "ROTATE") == 0) {
        int id = 0;
        const char *error = parse_rotate(&tokens, &id);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        char out[128];
        rotate_piece(game, id, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "REMOVE") == 0) {
        int id = 0;
        const char *error = parse_remove(&tokens, &id);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        char out[128];
        remove_piece(game, id, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "UNDO") == 0) {
        int undo = 0;
        const char *error = parse_undo(&tokens, &undo);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        char out[128];
        undo_count(game, undo, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "STATE") == 0) {
        const char *error = parse_empty(&tokens);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        print_state(game);
    } else if (strcmp(command, "STATS") == 0) {
        const char *error = parse_empty(&tokens);
        if (error != NULL) {
            printf("%s\n", error);
            return 0;
        }
        print_stats(game);
    } else {
        printf("ERR UNKNOWN\n");
    }
    return 0;
}

int main(void) {
    Game game;
    game_init(&game);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int quit = execute_line(&game, line);
        if (quit) {
            clear_history(&game);
            return 0;
        }
    }
    clear_history(&game);
    return 0;
}
