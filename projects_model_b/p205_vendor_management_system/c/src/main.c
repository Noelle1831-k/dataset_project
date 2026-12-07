#include "common.h"

#define LINE_CAP 4096

typedef void (*CommandHandler)(Registry *, Journal *, const Token *);

typedef struct {
    const char *name;
    CommandHandler handler;
} CommandRow;

static const CommandRow COMMAND_TABLE[] = {
    {"REGISTER", ops_register},
    {"UPDATE", ops_update},
    {"REMOVE", ops_remove},
    {"RATE", ops_rate},
    {"ROLLBACK", ops_rollback},
    {"FILTER", srch_filter},
    {"REPORT", met_report},
};

static CommandHandler resolve_command(const char *name) {
    size_t index;
    size_t count = sizeof(COMMAND_TABLE) / sizeof(COMMAND_TABLE[0]);
    for (index = 0; index < count; index += 1) {
        if (strcmp(COMMAND_TABLE[index].name, name) == 0) {
            return COMMAND_TABLE[index].handler;
        }
    }
    return NULL;
}

static bool is_stop_word(const char *name) {
    return strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0;
}

static void dispatch(Registry *reg, Journal *jrn, const Token *tok) {
    CommandHandler handler = resolve_command(tok->cmd);
    if (handler == NULL) {
        ops_failf("SYNTAX", "unknown command %s", tok->cmd);
        return;
    }
    if (tok->duplicate != 0) {
        ops_fail("SYNTAX", "duplicate field");
        return;
    }
    if (strcmp(tok->cmd, "FILTER") == 0) {
        srch_filter(reg, jrn, tok);
        return;
    }
    if (strcmp(tok->cmd, "REPORT") == 0) {
        met_report(reg, jrn, tok);
        return;
    }
    handler(reg, jrn, tok);
}

int main(void) {
    char line[LINE_CAP];
    Registry reg;
    Journal jrn;
    reg_init(&reg);
    jrn_init(&jrn, 4096);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = lex_trim(line);
        Token tok;
        if (text[0] == '\0') {
            continue;
        }
        lex_tokenize(text, &tok);
        if (is_stop_word(tok.cmd)) {
            break;
        }
        dispatch(&reg, &jrn, &tok);
    }
    jrn_free(&jrn);
    reg_free(&reg);
    return 0;
}
