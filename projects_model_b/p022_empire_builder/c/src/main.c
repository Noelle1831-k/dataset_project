#include "common.h"

static void print_result(OpResult result) {
    if (result.code == ST_OK) printf("%s\n", result.text);
    else printf("%s\n", ops_error(result.code));
}

static void report(const Registry *reg, const ParsedLine *line) {
    const char *mode = lex_value(line, "mode");
    char output[4096];
    int64_t number = 0;
    const char *state_keys[] = {"mode"};
    const char *rank_keys[] = {"mode", "top"};
    const char *filter_keys[] = {"mode", "type", "min_level"};
    const char *kind = NULL;
    if (mode == NULL) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(mode, "state") == 0 && lex_keys_only(line, state_keys, 1)) {
        met_state(reg, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    if (strcmp(mode, "stats") == 0 && lex_keys_only(line, state_keys, 1)) {
        met_stats(reg, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    if (strcmp(mode, "rank") == 0 && lex_keys_only(line, rank_keys, 2)) {
        if (!reg->active) {
            printf("ERR STATE\n");
            return;
        }
        if (!lex_uint_default(line, "top", 1, 10, 3, &number)) {
            printf("ERR ARG\n");
            return;
        }
        met_rank(reg, (int)number, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    if (strcmp(mode, "filter") == 0 && lex_keys_only(line, filter_keys, 3)) {
        if (!reg->active) {
            printf("ERR STATE\n");
            return;
        }
        kind = lex_value(line, "type");
        if (kind != NULL && !dom_valid_type(kind)) {
            printf("ERR ARG\n");
            return;
        }
        if (!lex_uint_default(line, "min_level", 1, 3, 1, &number)) {
            printf("ERR ARG\n");
            return;
        }
        met_filter(reg, kind, (int)number, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    printf("ERR ARG\n");
}

int main(void) {
    char line[4096];
    Registry reg;
    Journal journal;
    memset(&reg, 0, sizeof(reg));
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        OpResult result;
        int stop = 0;
        const char *id_keys[] = {"id", "type"};
        const char *recruit_keys[] = {"n"};
        const char *raid_keys[] = {"target", "units"};
        const char *step_keys[] = {"turns"};
        const char *rollback_keys[] = {"n"};
        lex_parse(line, &parsed);
        if (parsed.blank) continue;
        if (parsed.error[0] != '\0') {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        if (strcmp(parsed.command, "INIT") == 0) {
            print_result(ops_init(&reg, &journal, &parsed));
            continue;
        }
        if (strcmp(parsed.command, "BUILD") == 0) {
            if (!lex_keys_only(&parsed, id_keys, 2)) result.code = ST_BAD_ARG;
            else result = ops_build(&reg, &journal, &parsed);
            print_result(result);
            continue;
        }
        if (strcmp(parsed.command, "RECRUIT") == 0) {
            if (!lex_keys_only(&parsed, recruit_keys, 1)) result.code = ST_BAD_ARG;
            else result = ops_recruit(&reg, &journal, &parsed);
            print_result(result);
            continue;
        }
        if (strcmp(parsed.command, "RAID") == 0) {
            if (!lex_keys_only(&parsed, raid_keys, 2)) result.code = ST_BAD_ARG;
            else result = ops_raid(&reg, &journal, &parsed);
            print_result(result);
            continue;
        }
        if (strcmp(parsed.command, "STEP") == 0) {
            if (!lex_keys_only(&parsed, step_keys, 1)) result.code = ST_BAD_ARG;
            else result = ops_step(&reg, &journal, &parsed);
            print_result(result);
            continue;
        }
        if (strcmp(parsed.command, "ROLLBACK") == 0) {
            if (!lex_keys_only(&parsed, rollback_keys, 1)) result.code = ST_BAD_ARG;
            else result = ops_rollback(&reg, &journal, &parsed);
            print_result(result);
            continue;
        }
        if (strcmp(parsed.command, "REPORT") == 0) {
            report(&reg, &parsed);
            continue;
        }
        printf("ERR UNKNOWN\n");
        if (stop) break;
    }
    return 0;
}
