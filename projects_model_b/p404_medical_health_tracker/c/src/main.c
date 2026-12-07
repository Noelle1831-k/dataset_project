#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    if (!jrn_init(&journal, &registry, P404_HISTORY)) {
        return 1;
    }
    Ops ops;
    ops_init(&ops, &registry, &journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *start = line;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start += 1;
        }
        char *end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1])) {
            end -= 1;
        }
        *end = '\0';
        if (*start == '\0') {
            continue;
        }
        LexLine parsed;
        StatusCode status = lex_parse_line(start, &parsed);
        if (status != ST_OK) {
            printf("%s\n", dom_status_text(status));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.npairs != 0) {
                printf("%s\n", dom_status_text(ST_BAD_ARG));
                continue;
            }
            break;
        }
        OutBuf out;
        ob_init(&out);
        ops_execute(&ops, &parsed, &out);
        if (out.len > 0) {
            fwrite(out.data, 1, out.len, stdout);
        }
    }
    jrn_free(&journal);
    return 0;
}
