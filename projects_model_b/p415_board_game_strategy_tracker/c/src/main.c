#include "common.h"

static int blank_line(const char *line) {
    int i;
    for (i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) return 0;
    }
    return 1;
}

static int dispatch(Registry *reg, Journal *log, const Tokens *tokens) {
    const char *command = tokens->words[0];
    if (strcmp(command, "INIT") == 0) return ops_init(reg, log, tokens);
    if (strcmp(command, "MOVE") == 0) return ops_move(reg, log, tokens);
    if (strcmp(command, "UNDO") == 0) return ops_undo(reg, log, tokens);
    if (strcmp(command, "EVAL") == 0) return ops_eval(reg, tokens);
    if (strcmp(command, "FILTER") == 0) return ops_filter(reg, tokens);
    if (strcmp(command, "REPORT") == 0) return ops_report(reg, tokens);
    lex_fail("CMD");
    return 0;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        size_t end = strcspn(line, "\r\n");
        line[end] = '\0';
        if (blank_line(line)) continue;
        if (!lex_split(line, &tokens)) { printf("ERR %s\n", g_error); continue; }
        if (tokens.count == 0) continue;
        if (strcmp(tokens.words[0], "QUIT") == 0 || strcmp(tokens.words[0], "EXIT") == 0) return 0;
        if (!dispatch(&registry, &journal, &tokens)) printf("ERR %s\n", g_error);
    }
    return 0;
}
