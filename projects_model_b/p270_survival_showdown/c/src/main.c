#include "common.h"

static void print_goodbye(const Engine *engine) {
    if (!engine->initialized) {
        printf("BYE score=0 kills=0 wave=0 tick=0\n");
        return;
    }
    printf("BYE score=%" PRId64 " kills=%d wave=%d tick=%d\n",
           engine->score, engine->kills,
           dom_current_wave(&engine->player, engine->kills), engine->tick);
}

int main(void) {
    Engine engine;
    char raw[4096];
    ops_boot(&engine);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Lexed lexed;
        lex_tokenize(raw, &lexed);
        if (lexed.blank) {
            continue;
        }
        if (lexed.error[0] != '\0') {
            printf("ERR %s\n", lexed.error);
            continue;
        }
        if (strcmp(lexed.command, "EXIT") == 0 ||
            strcmp(lexed.command, "QUIT") == 0) {
            if (lexed.token_count > 0) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            print_goodbye(&engine);
            break;
        }
        ops_handle(&engine, lexed.command, &lexed);
    }
    ops_shutdown(&engine);
    return 0;
}
