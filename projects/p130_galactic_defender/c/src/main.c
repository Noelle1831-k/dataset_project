#include "app.h"

static GameState game;
static History history;

int main(void) {
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = parser_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        parser_upper(tokens[0]);
        char *name = tokens[0];
        char **args = &tokens[1];
        int argc = count - 1;
        if (strcmp(name, "QUIT") == 0) {
            puts("BYE");
            return 0;
        }
        if (!parser_known_command(name)) {
            puts("ERR BAD_SYNTAX");
            continue;
        }
        if (strcmp(name, "INIT") == 0) {
            if (argc != 1) {
                puts("ERR BAD_ARG");
                continue;
            }
            int planets = 0;
            if (!parser_parse_bounded(args[0], 1, MAX_PLANETS, &planets)) {
                puts("ERR BAD_ARG");
                continue;
            }
            store_create(&game, planets);
            history_reset(&history);
            printf("OK INIT %d %d\n", planets, store_capacity(&game));
            continue;
        }
        if (!game.initialized) {
            puts("ERR STATE");
            continue;
        }
        if (strcmp(name, "DEPLOY") == 0) {
            OpResult result = op_deploy(&game, &history, args, argc);
            puts(result.message);
        } else if (strcmp(name, "MOVE") == 0) {
            OpResult result = op_move(&game, &history, args, argc);
            puts(result.message);
        } else if (strcmp(name, "ENGAGE") == 0) {
            OpResult result = op_engage(&game, &history, args, argc);
            puts(result.message);
        } else if (strcmp(name, "UNDO") == 0) {
            if (argc != 1) {
                puts("ERR BAD_ARG");
                continue;
            }
            int steps = 0;
            if (!parser_parse_bounded(args[0], 1, 1000, &steps)) {
                puts("ERR BAD_ARG");
                continue;
            }
            GameState restored;
            if (!history_undo(&history, steps, &restored)) {
                puts("ERR NO_HISTORY");
                continue;
            }
            game = restored;
            printf("OK UNDO %d\n", steps);
        } else if (strcmp(name, "QUERY") == 0) {
            OpResult result = handle_query(&game, args, argc);
            puts(result.message);
        }
    }
    return 0;
}
