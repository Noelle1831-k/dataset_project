#include "common.h"

static StatusCode handle_filter(const Args *args, const Registry *reg, Lines *lines) {
    const char *optional[] = {"vault", "min_strength", "grade", "sort", "limit"};
    StatusCode status = ops_ensure_keys(args, NULL, 0, optional, 5);
    if (status != ST_OK) return status;
    const char *vault = arg_get(args, "vault");
    if (vault && !lex_valid_vault(vault)) return ST_BAD_ARG;
    int64_t minimum = 0;
    const char *min_text = arg_get(args, "min_strength");
    if (min_text && !lex_parse_bounded(min_text, 0, 10000, &minimum)) return ST_BAD_ARG;
    const char *grade = arg_get(args, "grade");
    if (grade && !dom_grade_valid(grade)) return ST_BAD_ARG;
    const char *order = arg_get(args, "sort");
    if (!order) order = "id";
    if (strcmp(order, "id") && strcmp(order, "strength") && strcmp(order, "service")) {
        return ST_BAD_ARG;
    }
    int64_t limit = 100;
    const char *limit_text = arg_get(args, "limit");
    if (limit_text && !lex_parse_bounded(limit_text, 1, 100, &limit)) return ST_BAD_ARG;
    srch_render_filter(reg, vault, minimum, grade, order, limit, lines);
    return ST_OK;
}

static StatusCode handle_report(const Args *args, const Registry *reg, Lines *lines) {
    const char *optional[] = {"top"};
    StatusCode status = ops_ensure_keys(args, NULL, 0, optional, 1);
    if (status != ST_OK) return status;
    int64_t top = 3;
    const char *top_text = arg_get(args, "top");
    if (top_text && !lex_parse_bounded(top_text, 0, 20, &top)) return ST_BAD_ARG;
    met_render_report(reg, top, lines);
    return ST_OK;
}

static StatusCode dispatch(const char *command, const Args *args,
                           Registry *reg, Journal *jrn, Lines *lines, bool *stop) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(reg, jrn, args, lines);
    if (strcmp(command, "UPDATE") == 0) return ops_update(reg, jrn, args, lines);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(reg, jrn, args, lines);
    if (strcmp(command, "ANALYZE") == 0) return ops_analyze(reg, args, lines);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(reg, jrn, args, lines);
    if (strcmp(command, "FILTER") == 0) return handle_filter(args, reg, lines);
    if (strcmp(command, "REPORT") == 0) return handle_report(args, reg, lines);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (args->count > 0) return ST_BAD_SYNTAX;
        *stop = true;
        return ST_OK;
    }
    return ST_BAD_SYNTAX;
}

int main(void) {
    Registry reg;
    Journal jrn;
    char raw[4096];
    reg_init(&reg);
    jrn_init(&jrn);
    while (fgets(raw, sizeof(raw), stdin)) {
        char *start = raw;
        while (*start && isspace((unsigned char)*start)) start += 1;
        if (!*start) continue;
        char *end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1])) end -= 1;
        *end = '\0';
        char command[64];
        Args args;
        StatusCode status = lex_tokenize(start, command, &args);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        Lines lines;
        lines.count = 0;
        bool stop = false;
        status = dispatch(command, &args, &reg, &jrn, &lines, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
        } else {
            for (int i = 0; i < lines.count; ++i) printf("%s\n", lines.text[i]);
        }
        if (stop) break;
    }
    return 0;
}
