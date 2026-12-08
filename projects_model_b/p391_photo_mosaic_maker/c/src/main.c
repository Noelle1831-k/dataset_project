#include "common.h"

#define LINE_BUFFER 8192

typedef struct {
    const char *name;
    CommandKind kind;
} CommandEntry;

static const CommandEntry COMMANDS[] = {
    {"TILE", CMD_TILE},
    {"MOSAIC", CMD_MOSAIC},
    {"PLACE", CMD_PLACE},
    {"CLEAR", CMD_CLEAR},
    {"FILTER", CMD_FILTER},
    {"REPORT", CMD_REPORT},
    {"ROLLBACK", CMD_ROLLBACK},
    {"EXIT", CMD_EXIT},
    {"QUIT", CMD_EXIT},
};

static CommandKind classify(const char *command) {
    const int size = (int)(sizeof(COMMANDS) / sizeof(COMMANDS[0]));
    for (int i = 0; i < size; i += 1) {
        if (strcmp(COMMANDS[i].name, command) == 0) {
            return COMMANDS[i].kind;
        }
    }
    return CMD_UNKNOWN;
}

static void handle_filter(char *const *tokens, int ntok, Registry *reg) {
    if (ntok != 7 && ntok != 8) {
        puts("ERR SYNTAX");
        return;
    }
    WindowSpec window = lex_window(tokens + 1, ntok - 1);
    if (!window.ok) {
        printf("ERR %s\n", window.error);
        return;
    }
    Hit hits[MAX_TILES];
    const int count = srch_filter(reg, window.bounds, window.top, hits,
                                  MAX_TILES);
    char line[LINE_CAP];
    met_format_filter_head(count, reg_total_tiles(reg), line, sizeof(line));
    puts(line);
    for (int i = 0; i < count; i += 1) {
        met_format_hit(&hits[i], line, sizeof(line));
        puts(line);
    }
}

static void handle_report(char *const *tokens, int ntok, Registry *reg) {
    if (ntok != 2) {
        puts("ERR SYNTAX");
        return;
    }
    if (!lex_ident(tokens[1])) {
        puts("ERR ARG");
        return;
    }
    Mosaic *mosaic = reg_mosaic(reg, tokens[1]);
    if (mosaic == NULL) {
        puts("ERR NO_MOSAIC");
        return;
    }
    Report report;
    met_report(reg, mosaic, &report);
    char line[LINE_CAP];
    met_format_report(&report, line, sizeof(line));
    puts(line);
}

int main(void) {
    Registry registry;
    JournalLog journal;
    Ops ops;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&ops, &registry, &journal);

    char line[LINE_BUFFER];
    char *tokens[MAX_TOKENS];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        const int ntok = lex_tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        char out[LINE_CAP];
        switch (classify(tokens[0])) {
            case CMD_TILE:
                ops_register_tile(&ops, tokens, ntok, out, sizeof(out));
                puts(out);
                break;
            case CMD_MOSAIC:
                ops_create_mosaic(&ops, tokens, ntok, out, sizeof(out));
                puts(out);
                break;
            case CMD_PLACE:
                ops_place(&ops, tokens, ntok, out, sizeof(out));
                puts(out);
                break;
            case CMD_CLEAR:
                ops_clear(&ops, tokens, ntok, out, sizeof(out));
                puts(out);
                break;
            case CMD_FILTER:
                handle_filter(tokens, ntok, &registry);
                break;
            case CMD_REPORT:
                handle_report(tokens, ntok, &registry);
                break;
            case CMD_ROLLBACK:
                ops_rollback(&ops, tokens, ntok, out, sizeof(out));
                puts(out);
                break;
            case CMD_EXIT:
                stop = true;
                break;
            default:
                puts("ERR SYNTAX");
                break;
        }
    }
    reg_destroy(&registry);
    jrn_free(&journal);
    return 0;
}
