#include "common.h"
static void emit(StatusCode status) {
    printf("%s\n", st_text(status));
}
static int handle(Registry *registry, JournalLog *journal, char *line) {
    char verb[TEXT_MAX], out[TEXT_MAX], row[TEXT_MAX], archetype[16];
    Strategy rows[REG_MAX], sorted[REG_MAX];
    Fields fields;
    int64_t k, i, used;
    StatusCode status = (StatusCode)lex_parse_line(line, verb, &fields);
    if (status != ST_OK) {
        emit(status);
        return 1;
    }
    if (verb[0] == '\0') return 1;
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) return 0;
    OpsContext ctx = {registry, journal};
    if (strcmp(verb, "REGISTER") == 0) {
        status = (StatusCode)ops_register(&ctx, &fields, out, sizeof(out));
    } else if (strcmp(verb, "UPDATE") == 0) {
        status = (StatusCode)ops_update(&ctx, &fields, out, sizeof(out));
    } else if (strcmp(verb, "REMOVE") == 0) {
        status = (StatusCode)ops_remove(&ctx, &fields, out, sizeof(out));
    } else if (strcmp(verb, "ROLLBACK") == 0) {
        status = (StatusCode)ops_rollback(&ctx, &fields, out, sizeof(out));
    } else if (strcmp(verb, "FILTER") == 0) {
        if (lex_value(&fields, "id") != NULL) {
            status = (StatusCode)ops_detail(&ctx, &fields, out, sizeof(out));
            if (status == ST_OK) printf("%s\n", out); else emit(status);
            return 1;
        }
        status = (StatusCode)lex_require(&fields, (const char *const[]){ "archetype" }, 1);
        if (status != ST_OK) { emit(status); return 1; }
        if (registry->count == 0) { emit(ST_EMPTY); return 1; }
        snprintf(archetype, sizeof(archetype), "%s", lex_value(&fields, "archetype"));
        text_upper(archetype);
        used = srch_filter(registry->rows, registry->count, archetype, rows);
        printf("OK FILTERED %" PRId64 "\n", used);
        for (i = 0; i < used; ++i) { srch_row(&rows[i], row, sizeof(row)); printf("%s\n", row); }
        return 1;
    } else if (strcmp(verb, "LEADERBOARD") == 0) {
        status = (StatusCode)lex_require(&fields, (const char *const[]){ "k" }, 1);
        if (status != ST_OK) { emit(status); return 1; }
        if (registry->count == 0) { emit(ST_EMPTY); return 1; }
        status = (StatusCode)lex_parse_int(lex_value(&fields, "k"), &k);
        if (status != ST_OK) { emit(status); return 1; }
        if (k <= 0) { emit(ST_BAD_ARG); return 1; }
        used = srch_top(registry->rows, registry->count, k, sorted);
        printf("OK LEADERBOARD %" PRId64 "\n", used);
        for (i = 0; i < used; ++i) {
            srch_row(&sorted[i], row, sizeof(row));
            printf("%" PRId64 " %s\n", i + 1, row);
        }
        return 1;
    } else if (strcmp(verb, "REPORT") == 0) {
        status = (StatusCode)lex_require(&fields, NULL, 0);
        if (status != ST_OK) { emit(status); return 1; }
        if (registry->count == 0) { emit(ST_EMPTY); return 1; }
        met_report(registry->rows, registry->count, out, sizeof(out));
        printf("%s\n", out);
        return 1;
    } else {
        emit(ST_UNKNOWN);
        return 1;
    }
    if (status == ST_OK) printf("%s\n", out); else emit(status);
    return 1;
}
int main(void) {
    Registry registry;
    JournalLog journal;
    char line[TEXT_MAX * 2];
    reg_init(&registry);
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!handle(&registry, &journal, line)) break;
    }
    jrn_clear(&journal);
    return 0;
}
