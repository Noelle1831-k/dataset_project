#include "common.h"

static bool blank_line(const char *line) {
    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) return false;
    }
    return true;
}

static void print_output(const Output *out) {
    for (int i = 0; i < out->count; ++i) printf("%s\n", out->lines[i]);
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[1024];
    reg_init(&registry);
    jrn_init(&journal);

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) continue;
        Parsed input;
        StatusCode status = (StatusCode)lex_tokenize(line, &input);
        Output out;
        out.count = 0;
        if (status != ST_OK) {
            out_error(&out, status);
            print_output(&out);
            continue;
        }
        if (strcmp(input.command, "EXIT") == 0 || strcmp(input.command, "QUIT") == 0) {
            if (lex_require(&input, NULL, 0) != ST_OK) out_error(&out, ST_BAD_ARG);
            else break;
        } else if (strcmp(input.command, "REGISTER") == 0) {
            ops_create(&registry, &journal, &input, &out);
        } else if (strcmp(input.command, "CONJUGATE") == 0) {
            ops_conjugate(&registry, &journal, &input, &out);
        } else if (strcmp(input.command, "UPDATE") == 0) {
            ops_update(&registry, &journal, &input, &out);
        } else if (strcmp(input.command, "REMOVE") == 0) {
            ops_remove(&registry, &journal, &input, &out);
        } else if (strcmp(input.command, "ROLLBACK") == 0) {
            if (lex_require(&input, NULL, 0) != ST_OK) out_error(&out, ST_BAD_ARG);
            else jrn_rollback(&journal, &registry, &out);
        } else if (strcmp(input.command, "REPORT") == 0) {
            if (lex_require(&input, NULL, 0) != ST_OK) out_error(&out, ST_BAD_ARG);
            else met_report(&registry, &journal, &out);
        } else if (strcmp(input.command, "SEARCH") == 0) {
            srch_handle(&registry, &input, &out);
        } else {
            out_error(&out, ST_SYNTAX);
        }
        print_output(&out);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
