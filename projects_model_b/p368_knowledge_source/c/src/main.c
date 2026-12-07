#include "common.h"

static void emit_error(StatusCode status) {
    if (status != ST_OK) {
        printf("ERR %s\n", st_name(status));
    }
}

static bool valid_sort(const char *sort_field) {
    return strcmp(sort_field, "id") == 0 || strcmp(sort_field, "title") == 0 ||
           strcmp(sort_field, "category") == 0 || strcmp(sort_field, "pages") == 0 ||
           strcmp(sort_field, "quality") == 0;
}

static bool handle_line(const char *line, OperationEngine *engine) {
    Parsed parsed;
    StatusCode status = lex_parse(line, &parsed);
    if (status != ST_OK) {
        emit_error(status);
        return false;
    }
    if (parsed.verb[0] == '\0') {
        return false;
    }
    if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) {
        if (parsed.count > 0) {
            emit_error(ST_BAD_ARG);
            return false;
        }
        return true;
    }
    if (strcmp(parsed.verb, "REGISTER") == 0) {
        const char *keys[] = {"id", "title", "category", "pages", "quality"};
        char id[KS_ID_CAP];
        int64_t pages = 0;
        int64_t quality = 0;
        int64_t version = 0;
        status = lex_exact(&parsed, keys, 5);
        if (status == ST_OK) {
            status = lex_id(lex_value(&parsed, "id"), id, sizeof(id));
        }
        if (status == ST_OK) {
            status = lex_int(lex_value(&parsed, "pages"), 1, 100000, &pages);
        }
        if (status == ST_OK) {
            status = lex_int(lex_value(&parsed, "quality"), 0, 1000, &quality);
        }
        if (status == ST_OK) {
            status = ops_register(engine, id, lex_value(&parsed, "title"),
                                  lex_value(&parsed, "category"), pages, quality, &version);
        }
        if (status == ST_OK) {
            printf("OK id=%s version=%" PRId64 "\n", id, version);
        } else {
            emit_error(status);
        }
        return false;
    }
    if (strcmp(parsed.verb, "UPDATE") == 0) {
        const char *keys[] = {"id", "field", "value"};
        char id[KS_ID_CAP];
        char field[KS_MAX_KEY];
        int64_t version = 0;
        status = lex_exact(&parsed, keys, 3);
        if (status == ST_OK) {
            status = lex_id(lex_value(&parsed, "id"), id, sizeof(id));
        }
        if (status == ST_OK) {
            dom_lower(lex_value(&parsed, "field"), field, sizeof(field));
            status = ops_update(engine, id, field, lex_value(&parsed, "value"), &version);
        }
        if (status == ST_OK) {
            printf("OK id=%s version=%" PRId64 "\n", id, version);
        } else {
            emit_error(status);
        }
        return false;
    }
    if (strcmp(parsed.verb, "REMOVE") == 0) {
        const char *keys[] = {"id"};
        char id[KS_ID_CAP];
        int64_t version = 0;
        status = lex_exact(&parsed, keys, 1);
        if (status == ST_OK) {
            status = lex_id(lex_value(&parsed, "id"), id, sizeof(id));
        }
        if (status == ST_OK) {
            status = ops_remove(engine, id, &version);
        }
        if (status == ST_OK) {
            printf("OK id=%s version=%" PRId64 "\n", id, version);
        } else {
            emit_error(status);
        }
        return false;
    }
    if (strcmp(parsed.verb, "HIGHLIGHT") == 0) {
        const char *keys[] = {"id", "start", "end"};
        char id[KS_ID_CAP];
        int64_t start = 0;
        int64_t end = 0;
        HighlightResult result;
        status = lex_exact(&parsed, keys, 3);
        if (status == ST_OK) {
            status = lex_id(lex_value(&parsed, "id"), id, sizeof(id));
        }
        if (status == ST_OK) {
            status = lex_int(lex_value(&parsed, "start"), 0, 100000, &start);
        }
        if (status == ST_OK) {
            status = lex_int(lex_value(&parsed, "end"), 0, 100000, &end);
        }
        if (status == ST_OK) {
            status = ops_highlight(engine, id, start, end, &result);
        }
        if (status == ST_OK) {
            printf("OK id=%s highlights=%d coverage_bp=%" PRId64 "\n",
                   id, result.span_count, result.coverage_bp);
        } else {
            emit_error(status);
        }
        return false;
    }
    if (strcmp(parsed.verb, "SEARCH") == 0) {
        const char *keys[] = {"category", "min_quality", "max_pages", "sort", "order", "limit"};
        SearchFilter filter;
        char sort_field[KS_MAX_KEY];
        char order[KS_MAX_KEY];
        DomSource **found = NULL;
        int count = 0;
        int64_t limit = -1;
        int index = 0;
        memset(&filter, 0, sizeof(filter));
        status = lex_optional(&parsed, keys, 6);
        if (status == ST_OK && lex_has(&parsed, "category")) {
            const char *category = lex_value(&parsed, "category");
            if (!dom_text_valid(category) || strlen(category) > 16) {
                status = ST_BAD_ARG;
            } else {
                filter.has_category = true;
                memcpy(filter.category, category, strlen(category) + 1);
            }
        }
        if (status == ST_OK && lex_has(&parsed, "min_quality")) {
            filter.has_min_quality = true;
            status = lex_int(lex_value(&parsed, "min_quality"), 0, 1000, &filter.min_quality);
        }
        if (status == ST_OK && lex_has(&parsed, "max_pages")) {
            filter.has_max_pages = true;
            status = lex_int(lex_value(&parsed, "max_pages"), 1, 100000, &filter.max_pages);
        }
        if (lex_has(&parsed, "sort")) {
            dom_lower(lex_value(&parsed, "sort"), sort_field, sizeof(sort_field));
        } else {
            memcpy(sort_field, "id", 3);
        }
        if (lex_has(&parsed, "order")) {
            dom_lower(lex_value(&parsed, "order"), order, sizeof(order));
        } else {
            memcpy(order, "asc", 4);
        }
        if (status == ST_OK && (!valid_sort(sort_field) ||
            (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0))) {
            status = ST_BAD_ARG;
        }
        if (status == ST_OK && lex_has(&parsed, "limit")) {
            status = lex_int(lex_value(&parsed, "limit"), 1, 1000, &limit);
        }
        if (status == ST_OK) {
            status = srch_search(engine->registry, &filter, sort_field, order, limit, &found, &count);
        }
        if (status == ST_OK) {
            printf("OK search=%d\n", count);
            for (index = 0; index < count; index += 1) {
                char line_out[256];
                met_format_source(found[index], line_out, sizeof(line_out));
                printf("%s\n", line_out);
            }
            free(found);
        } else {
            emit_error(status);
            free(found);
        }
        return false;
    }
    if (strcmp(parsed.verb, "REPORT") == 0) {
        char report[2048];
        status = lex_exact(&parsed, NULL, 0);
        if (status == ST_OK) {
            status = met_report(engine->registry, report, sizeof(report));
        }
        if (status == ST_OK) {
            printf("%s", report);
        } else {
            emit_error(status);
        }
        return false;
    }
    if (strcmp(parsed.verb, "ROLLBACK") == 0) {
        const char *keys[] = {"steps"};
        int64_t steps = 0;
        RollbackResult result;
        status = lex_exact(&parsed, keys, 1);
        if (status == ST_OK) {
            status = lex_int(lex_value(&parsed, "steps"), 1, 100000, &steps);
        }
        if (status == ST_OK) {
            status = ops_rollback(engine, steps, &result);
        }
        if (status == ST_OK) {
            printf("OK rollback=%" PRId64 " version=%" PRId64 " records=%d\n",
                   steps, result.version, result.count);
        } else {
            emit_error(status);
        }
        return false;
    }
    emit_error(ST_SYNTAX);
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[1024];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        bool stop = handle_line(line, &engine);
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
