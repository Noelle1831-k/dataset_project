#include "common.h"

static StatusCode cmd_filter(Registry *registry, const LineInput *line)
{
    static const char *const allowed[] = {
        "kind", "status", "min_risk", "max_risk", NULL
    };
    char kind[KIND_MAX];
    char status[STATUS_MAX];
    const char *kind_ptr = NULL;
    const char *status_ptr = NULL;
    int64_t minimum = 0;
    int64_t maximum = 0;
    bool has_min = false;
    bool has_max = false;
    StatusCode code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return code;
    }
    if (lex_has_key(line, "kind")) {
        code = dom_normalize_kind(lex_value(line, "kind"), kind);
        if (code != ST_OK) {
            return code;
        }
        kind_ptr = kind;
    }
    if (lex_has_key(line, "status")) {
        code = dom_parse_status(lex_value(line, "status"), status);
        if (code != ST_OK) {
            return code;
        }
        status_ptr = status;
    }
    if (lex_has_key(line, "min_risk")) {
        code = lex_parse_bounded(line, "min_risk", 0, 10000, false, 0, &minimum);
        if (code != ST_OK) {
            return code;
        }
        has_min = true;
    }
    if (lex_has_key(line, "max_risk")) {
        code = lex_parse_bounded(line, "max_risk", 0, 10000, false, 0, &maximum);
        if (code != ST_OK) {
            return code;
        }
        has_max = true;
    }
    if (has_min && has_max && minimum > maximum) {
        return ST_RANGE;
    }
    srch_filter_print(registry, kind_ptr, status_ptr, has_min, minimum, has_max, maximum);
    return ST_OK;
}

static StatusCode cmd_leaderboard(Registry *registry, const LineInput *line)
{
    static const char *const allowed[] = {"k", NULL};
    int64_t limit;
    StatusCode code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return code;
    }
    code = lex_parse_bounded(line, "k", 1, 10, true, 3, &limit);
    if (code != ST_OK) {
        return code;
    }
    if (reg_count(registry) == 0) {
        return ST_EMPTY;
    }
    srch_leaderboard_print(registry, limit);
    return ST_OK;
}

static StatusCode cmd_report(Registry *registry, const LineInput *line)
{
    static const char *const allowed[] = {"id", NULL};
    char asset_id[ID_MAX];
    const Asset *asset;
    char output[256];
    StatusCode code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return code;
    }
    if (!lex_has_key(line, "id")) {
        met_format_summary(registry, output, sizeof(output));
        printf("%s\n", output);
        return ST_OK;
    }
    code = lex_parse_id(lex_value(line, "id"), asset_id);
    if (code != ST_OK) {
        return code;
    }
    asset = reg_get(registry, asset_id);
    if (asset == NULL) {
        return ST_NOTFOUND;
    }
    met_format_report(asset, output, sizeof(output));
    printf("%s\n", output);
    return ST_OK;
}

static void print_outcome(OpResult result)
{
    if (result.status != ST_OK) {
        printf("ERR %s\n", lex_status_text(result.status));
    } else {
        printf("%s\n", result.line);
    }
}

int main(void)
{
    static Registry registry;
    static JournalLog journal;
    char line[LINE_MAX_TEXT];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LineInput parsed;
        StatusCode code;
        OpResult result;
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }
        code = lex_tokenize(line, &parsed);
        if (code != ST_OK) {
            printf("ERR %s\n", lex_status_text(code));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.npairs > 0) {
                printf("ERR FIELD\n");
                continue;
            }
            break;
        }
        if (strcmp(parsed.command, "REGISTER") == 0) {
            result = ops_register(&registry, &journal, &parsed);
            print_outcome(result);
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            result = ops_update(&registry, &journal, &parsed);
            print_outcome(result);
        } else if (strcmp(parsed.command, "REMOVE") == 0) {
            result = ops_remove(&registry, &journal, &parsed);
            print_outcome(result);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            result = ops_rollback(&registry, &journal, &parsed);
            print_outcome(result);
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            code = cmd_filter(&registry, &parsed);
            if (code != ST_OK) {
                printf("ERR %s\n", lex_status_text(code));
            }
        } else if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            code = cmd_leaderboard(&registry, &parsed);
            if (code != ST_OK) {
                printf("ERR %s\n", lex_status_text(code));
            }
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            code = cmd_report(&registry, &parsed);
            if (code != ST_OK) {
                printf("ERR %s\n", lex_status_text(code));
            }
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
