#include "common.h"

static bool run_filter(const ParsedLine *line, Registry *registry, Status *status) {
    if (lex_field(line, "mode") != NULL) {
        const char *required[] = {"mode", "top"};
        if (!lex_require_keys(line, required, 2, NULL, 0, status)) {
            return false;
        }
        if (!lex_decode_word(lex_field(line, "mode"), status)) {
            return false;
        }
        if (strcmp(lex_field(line, "mode"), "leaderboard") != 0) {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
        int64_t top = 0;
        if (!lex_decode_int(lex_field(line, "top"), 0, 1000000, &top, status)) {
            return false;
        }
        Photo chosen[MAX_PHOTOS];
        int count = srch_leaderboard(registry, top, chosen, MAX_PHOTOS);
        printf("RANKED count=%d\n", count);
        for (int index = 0; index < count; ++index) {
            printf("RANK rank=%d id=%s score=%" PRId64 " revisions=%" PRId64 "\n",
                   index + 1, chosen[index].photo_id, dom_score(&chosen[index]),
                   chosen[index].revisions);
        }
        return true;
    }
    const char *required[] = {"filter"};
    const char *optional[] = {"min", "max", "order", "top"};
    if (!lex_require_keys(line, required, 1, optional, 4, status)) {
        return false;
    }
    if (!dom_decode_filter(lex_field(line, "filter"), status)) {
        return false;
    }
    int64_t minimum = -1;
    int64_t maximum = -1;
    if (lex_field(line, "min") != NULL &&
        !lex_decode_int(lex_field(line, "min"), 0, 100, &minimum, status)) {
        return false;
    }
    if (lex_field(line, "max") != NULL &&
        !lex_decode_int(lex_field(line, "max"), 0, 100, &maximum, status)) {
        return false;
    }
    if (minimum >= 0 && maximum >= 0 && minimum > maximum) {
        st_set(status, ST_BAD_ARG, "RANGE");
        return false;
    }
    const char *order = "id";
    if (lex_field(line, "order") != NULL) {
        if (!lex_decode_word(lex_field(line, "order"), status)) {
            return false;
        }
        order = lex_field(line, "order");
        if (strcmp(order, "id") != 0 && strcmp(order, "score") != 0 &&
            strcmp(order, "intensity") != 0) {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    int64_t top = -1;
    if (lex_field(line, "top") != NULL &&
        !lex_decode_int(lex_field(line, "top"), 0, 1000000, &top, status)) {
        return false;
    }
    Photo chosen[MAX_PHOTOS];
    int count = srch_select(registry, lex_field(line, "filter"), minimum, maximum, chosen, MAX_PHOTOS);
    srch_order(chosen, count, order);
    if (top >= 0) {
        count = srch_truncate(chosen, count, top);
    }
    printf("RESULT count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        char out[256];
        if (!met_format_photo(&chosen[index], out, sizeof(out))) {
            st_set(status, ST_EMPTY, "EMPTY");
            return false;
        }
        printf("%s\n", out);
    }
    return true;
}

static bool dispatch(const ParsedLine *line, OperationEngine *engine, Registry *registry,
                     Journal *journal, bool *stop, Status *status) {
    char out[512];
    if (strcmp(line->command, "LOAD") == 0) {
        if (!ops_load(engine, line, out, sizeof(out), status)) {
            return false;
        }
        printf("%s\n", out);
    } else if (strcmp(line->command, "APPLY") == 0) {
        if (!ops_apply(engine, line, out, sizeof(out), status)) {
            return false;
        }
        printf("%s\n", out);
    } else if (strcmp(line->command, "UPDATE") == 0) {
        if (!ops_update(engine, line, out, sizeof(out), status)) {
            return false;
        }
        printf("%s\n", out);
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        if (!ops_rollback(engine, line, out, sizeof(out), status)) {
            return false;
        }
        printf("%s\n", out);
    } else if (strcmp(line->command, "INSPECT") == 0) {
        if (!ops_inspect(engine, line, out, sizeof(out), status)) {
            return false;
        }
        printf("%s\n", out);
    } else if (strcmp(line->command, "FILTER") == 0) {
        if (!run_filter(line, registry, status)) {
            return false;
        }
    } else if (strcmp(line->command, "REPORT") == 0) {
        if (!lex_require_keys(line, NULL, 0, NULL, 0, status)) {
            return false;
        }
        if (!met_render_report(registry, journal, out, sizeof(out))) {
            st_set(status, ST_EMPTY, "EMPTY");
            return false;
        }
        printf("%s\n", out);
    } else if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (!lex_require_keys(line, NULL, 0, NULL, 0, status)) {
            return false;
        }
        printf("OK BYE\n");
        *stop = true;
    } else {
        st_set(status, ST_BAD_ARG, "UNKNOWN_CMD");
        return false;
    }
    return true;
}

int main(void) {
    Registry *registry = (Registry *)calloc(1, sizeof(Registry));
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (registry == NULL || journal == NULL) {
        fprintf(stderr, "ERR MEMORY\n");
        free(registry);
        free(journal);
        return 1;
    }
    reg_init(registry);
    jrn_init(journal);
    OperationEngine engine;
    ops_init(&engine, registry, journal);
    char line[LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_is_blank(line)) {
            continue;
        }
        ParsedLine parsed;
        Status status;
        st_set(&status, ST_OK, "OK");
        if (!lex_parse_line(line, &parsed, &status)) {
            printf("ERR %s\n", status.text);
            continue;
        }
        bool stop = false;
        if (!dispatch(&parsed, &engine, registry, journal, &stop, &status)) {
            printf("ERR %s\n", status.text);
            continue;
        }
        if (stop) {
            free(registry);
            free(journal);
            return 0;
        }
    }
    free(registry);
    free(journal);
    return 0;
}
