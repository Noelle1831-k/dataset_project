#include "common.h"

static StatusCode handle_command(Registry *registry, JournalLog *journal, CommandId cmd,
    const TokenList *args, char *line, size_t cap) {
    if (cmd == CMD_CREATE) return ops_create(registry, args, line, cap);
    if (cmd == CMD_BRUSH) return ops_brush(registry, journal, args, line, cap);
    if (cmd == CMD_NOISE) return ops_noise(registry, journal, args, line, cap);
    if (cmd == CMD_BLEND) return ops_blend(registry, journal, args, line, cap);
    if (cmd == CMD_ROLLBACK) return ops_rollback(registry, journal, args, line, cap);
    if (cmd == CMD_REPORT) {
        char ident[MAX_ID + 1];
        StatusCode status = lex_decode_id(args->item[1], ident);
        if (status != ST_OK) return status;
        Texture *texture = NULL;
        status = reg_get(registry, ident, &texture);
        if (status != ST_OK) return status;
        met_report(texture, jrn_depth(journal, ident));
        line[0] = '\0';
        return ST_OK;
    }
    char metric[10];
    if (!srch_parse_metric(args->item[1], metric)) return ST_BAD_ARG;
    int64_t limit = 0;
    if (lex_to_int(args->item[2], 1, 20, &limit) != ST_OK) return ST_BAD_ARG;
    met_leaderboard(registry, metric, (int)limit);
    line[0] = '\0';
    return ST_OK;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    reg_init(&registry);
    jrn_init(&journal);
    char input[2048];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        CommandId cmd;
        TokenList args;
        StatusCode status = lex_parse_line(input, &cmd, &args);
        if (status == ST_EMPTY) continue;
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (cmd == CMD_EXIT || cmd == CMD_QUIT) {
            printf("BYE\n");
            break;
        }
        char line[192];
        status = handle_command(&registry, &journal, cmd, &args, line, sizeof(line));
        if (status != ST_OK) printf("ERR %s\n", lex_status_name(status));
        else if (line[0] != '\0') printf("%s\n", line);
    }
    return 0;
}
