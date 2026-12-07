#include "common.h"

static StatusCode dispatch(Registry *registry, Journal *journal, const char *command,
                           const Args *args, OutBuf *out) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(registry, journal, args, out);
    if (strcmp(command, "ASSIGN") == 0) return ops_assign(registry, journal, args, out);
    if (strcmp(command, "UPDATE") == 0) return ops_update(registry, journal, args, out);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(registry, journal, args, out);
    if (strcmp(command, "FILTER") == 0) return srch_filter(registry, args, out);
    if (strcmp(command, "LEADERBOARD") == 0) return srch_leaderboard(registry, args, out);
    if (strcmp(command, "ROLLBACK") == 0) {
        static const char *const allowed[] = {"steps"};
        int64_t steps;
        StatusCode status = lex_reject_extra(args, allowed, 1);
        if (status != ST_OK) return status;
        if (!lex_has(args, "steps")) return ST_SYNTAX;
        status = lex_int(lex_get(args, "steps"), 1, 1000, &steps);
        if (status != ST_OK) return status;
        return jrn_rollback(journal, registry, steps, out);
    }
    return ST_SYNTAX;
}

static void render(StatusCode status, OutBuf *out) {
    if (status == ST_OK) {
        for (int index = 0; index < out->count; ++index) printf("%s\n", out->lines[index]);
    } else {
        printf("ERR %s\n", status_text(status));
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    static OutBuf out;
    char line[1024];
    memset(&registry, 0, sizeof(registry));
    if (jrn_init(&journal, JOURNAL_LIMIT) != ST_OK) {
        printf("ERR EMPTY\n");
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[32];
        Args args;
        StatusCode status;
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) { }
            printf("ERR SYNTAX\n");
            continue;
        }
        if (line[strspn(line, " \t\r\n")] == '\0') continue;
        status = lex_parse_line(line, command, &args);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (args.count != 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        out_reset(&out);
        status = dispatch(&registry, &journal, command, &args, &out);
        render(status, &out);
    }
    jrn_free(&journal);
    return 0;
}
