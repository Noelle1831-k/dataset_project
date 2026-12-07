#include "common.h"

static const char *handle_inspect(Registry *reg, const Args *args, OutBuf *out) {
    static const char *const required[] = {"id"};
    const char *error = require_keys(args, required, 1, NULL, 0);
    if (error != NULL) {
        return error;
    }
    char pid[MAX_WORD_LEN + 1];
    if (!parse_word(args_get(args, "id"), 32, pid, sizeof(pid))) {
        return "BAD_ID";
    }
    const Project *project = reg_get(reg, pid);
    if (project == NULL) {
        return "NOT_FOUND";
    }
    char rendered[256];
    dom_render(project, rendered, sizeof(rendered));
    out_line(out, rendered);
    return NULL;
}

int main(void) {
    Registry registry;
    Journal journal;
    OutBuf out;
    reg_init(&registry);
    jrn_init(&journal);
    out_init(&out);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        bool ok = lex_line(line, &parsed);
        if (parsed.blank) {
            continue;
        }
        if (!ok) {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) {
            break;
        }
        out_reset(&out);
        const char *error = NULL;
        if (strcmp(parsed.verb, "REGISTER") == 0) {
            error = ops_register(&registry, &journal, &parsed.args, &out);
        } else if (strcmp(parsed.verb, "UPDATE") == 0) {
            error = ops_update(&registry, &journal, &parsed.args, &out);
        } else if (strcmp(parsed.verb, "REMOVE") == 0) {
            error = ops_remove(&registry, &journal, &parsed.args, &out);
        } else if (strcmp(parsed.verb, "ROLLBACK") == 0) {
            error = ops_rollback(&registry, &journal, &parsed.args, &out);
        } else if (strcmp(parsed.verb, "FILTER") == 0) {
            error = srch_filter(&registry, &parsed.args, &out);
        } else if (strcmp(parsed.verb, "REPORT") == 0) {
            met_report(&registry, &out);
        } else if (strcmp(parsed.verb, "INSPECT") == 0) {
            error = handle_inspect(&registry, &parsed.args, &out);
        } else {
            error = "UNKNOWN_CMD";
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            fputs(out.data, stdout);
        }
    }
    fflush(stdout);
    out_free(&out);
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
