#include "common.h"

int main(void) {
    char line[1024];
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Request request;
        StatusCode parsed = lex_parse_line(line, &request);
        if (parsed == ST_SYNTAX) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed == ST_BAD_ARG) {
            printf("ERR ARG\n");
            continue;
        }
        if (strcmp(request.cmd, "SKIP") == 0) continue;
        if (strcmp(request.cmd, "EXIT") == 0) break;
        OutLines out;
        out_init(&out);
        StatusCode executed = ops_execute(&request, &registry, &journal, &out);
        if (executed != ST_OK) {
            printf("ERR %s\n", status_text(executed));
        } else {
            for (size_t i = 0; i < out.len; ++i) printf("%s\n", out.items[i]);
        }
        out_free(&out);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
