#include "common.h"

static StatusCode dispatch(Registry *reg, Journal *journal, const char *command,
                           const Pairs *pairs, const char **err) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(reg, pairs, err);
    if (strcmp(command, "BUDGET") == 0) return ops_budget(reg, journal, pairs, err);
    if (strcmp(command, "SPEND") == 0) return ops_spend(reg, journal, pairs, err);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(reg, journal, pairs, err);
    if (strcmp(command, "FILTER") == 0) {
        FilterQuery query;
        StatusCode status = dom_filter(pairs, &query, err);
        if (status != ST_OK) return status;
        return srch_filter(reg, &query, err);
    }
    if (strcmp(command, "TOP") == 0) {
        TopQuery query;
        StatusCode status = dom_top(pairs, &query, err);
        if (status != ST_OK) return status;
        return srch_top(reg, &query, err);
    }
    if (strcmp(command, "REPORT") == 0) {
        static const char *const required[] = {"id"};
        StatusCode status = lex_check_keys(pairs, required, 1, NULL, 0, err);
        if (status != ST_OK) return status;
        char uid[16];
        status = lex_word(lex_get(pairs, "id"), uid, sizeof(uid), 1, 12, err);
        if (status != ST_OK) return status;
        int index = reg_find(reg, uid);
        if (index < 0) {
            *err = "NOT_FOUND";
            return ST_NOT_FOUND;
        }
        Report report;
        met_calculate(&reg->users[index], &report);
        char output[512];
        met_render(uid, &report, output, sizeof(output));
        printf("%s\n", output);
        return ST_OK;
    }
    *err = "COMMAND";
    return ST_BAD_ARG;
}

int main(void) {
    Registry reg;
    reg_init(&reg);
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) {
        fprintf(stderr, "allocation failure\n");
        return 1;
    }
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_blank(line)) continue;
        LexLine tokens;
        const char *err = NULL;
        StatusCode status = lex_split(line, &tokens, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err == NULL ? "ARG" : err);
            continue;
        }
        lex_upper(tokens.items[0]);
        if (strcmp(tokens.items[0], "EXIT") == 0 ||
            strcmp(tokens.items[0], "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        Pairs pairs;
        status = lex_pairs(&tokens, 1, &pairs, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err == NULL ? "ARG" : err);
            continue;
        }
        status = dispatch(&reg, journal, tokens.items[0], &pairs, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err == NULL ? "ARG" : err);
        }
    }
    free(journal);
    return 0;
}
