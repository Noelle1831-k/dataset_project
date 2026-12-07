#include "common.h"

static void emit(StatusCode status) {
    printf("%s\n", dom_status_line(status));
}

static void handle_query(char **tokens, int count, const Registry *registry) {
    const char *allowed[] = {"category", "min", "max", "sort", "order", "limit"};
    OptionMap options;
    StatusCode status = lex_parse_options(tokens + 1, count - 1, allowed, 6, &options);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    const char *category_text = lex_option(&options, "category");
    const char *category = NULL;
    char category_buffer[TT_CATEGORY_MAX + 1];
    if (category_text != NULL) {
        status = lex_decode_category(category_text, category_buffer);
        if (status != ST_OK) {
            emit(status);
            return;
        }
        category = category_buffer;
    }
    const char *low_text = lex_option(&options, "min");
    const char *high_text = lex_option(&options, "max");
    const char *field = lex_option(&options, "sort");
    const char *order = lex_option(&options, "order");
    const char *limit_text = lex_option(&options, "limit");
    int64_t low;
    int64_t high;
    int64_t limit_value;
    status = lex_decode_int(low_text == NULL ? "0" : low_text, 0, TT_MAX_PERIOD, &low);
    if (status == ST_OK) {
        status = lex_decode_int(high_text == NULL ? "1000000" : high_text,
                                0, TT_MAX_PERIOD, &high);
    }
    if (status != ST_OK) {
        emit(status);
        return;
    }
    if (low > high) {
        emit(ST_RANGE);
        return;
    }
    if (field == NULL) {
        field = "id";
    }
    if (strcmp(field, "id") != 0 && strcmp(field, "minutes") != 0
        && strcmp(field, "category") != 0) {
        emit(ST_BAD_ARG);
        return;
    }
    if (order == NULL) {
        order = "asc";
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        emit(ST_BAD_ARG);
        return;
    }
    status = lex_decode_int(limit_text == NULL ? "10000" : limit_text,
                            0, TT_MAX_LIMIT, &limit_value);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    Activity *rows = NULL;
    size_t matched = 0;
    size_t returned = 0;
    status = srch_query(registry, category, low, high, field, order,
                        (size_t)limit_value, &rows, &matched, &returned);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    met_print_query(stdout, matched, rows, returned);
    srch_free(rows);
}

static void handle_report(char **tokens, int count, const Registry *registry) {
    if (count > 2) {
        emit(ST_SYNTAX);
        return;
    }
    const char *category = NULL;
    char category_buffer[TT_CATEGORY_MAX + 1];
    if (count == 2) {
        const char *allowed[] = {"category"};
        OptionMap options;
        StatusCode status = lex_parse_options(tokens + 1, 1, allowed, 1, &options);
        if (status != ST_OK) {
            emit(status);
            return;
        }
        status = lex_decode_category(lex_option(&options, "category"), category_buffer);
        if (status != ST_OK) {
            emit(status);
            return;
        }
        category = category_buffer;
    }
    const Activity *entries = registry->items;
    size_t entry_count = registry->count;
    Activity *filtered = NULL;
    if (category != NULL) {
        if (registry->count > 0) {
            filtered = (Activity *)malloc(registry->count * sizeof(Activity));
            if (filtered == NULL) {
                emit(ST_LIMIT);
                return;
            }
        }
        entry_count = 0;
        for (size_t index = 0; index < registry->count; ++index) {
            if (strcmp(registry->items[index].category, category) == 0) {
                filtered[entry_count] = registry->items[index];
                entry_count += 1;
            }
        }
        entries = filtered;
    }
    Report report;
    met_compute_report(entries, entry_count, &report);
    met_print_report(stdout, &report);
    free(filtered);
}

static void handle_leaderboard(char **tokens, int count, const Registry *registry) {
    if (count != 2) {
        emit(ST_SYNTAX);
        return;
    }
    int64_t limit;
    StatusCode status = lex_decode_int(tokens[1], 1, TT_MAX_ROLLBACK, &limit);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    CategoryRow *rows = NULL;
    size_t row_count = 0;
    status = srch_aggregate(registry->items, registry->count, &rows, &row_count);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    size_t selected = (size_t)limit < row_count ? (size_t)limit : row_count;
    met_print_board(stdout, rows, row_count, selected);
    free(rows);
}

static void handle_mutation(char **tokens, int count, const char *command,
                            OperationEngine *engine) {
    char output[160];
    StatusCode status;
    int expected = strcmp(command, "ADD") == 0 ? 4
        : (strcmp(command, "UPDATE") == 0 ? 3 : 2);
    status = lex_require_arity(count, expected);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps;
        status = lex_decode_int(tokens[1], 0, TT_MAX_ROLLBACK, &steps);
        if (status == ST_OK) {
            status = ops_rollback(engine, (size_t)steps, output, sizeof(output));
        }
        if (status == ST_OK) {
            printf("%s\n", output);
        } else {
            emit(status);
        }
        return;
    }
    char ident[TT_IDENT_MAX + 1];
    status = lex_decode_ident(tokens[1], ident);
    if (status != ST_OK) {
        emit(status);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(engine, ident, output, sizeof(output));
    } else {
        int64_t minutes;
        int minutes_at = strcmp(command, "ADD") == 0 ? 3 : 2;
        status = lex_decode_int(tokens[minutes_at], TT_MIN_MINUTES, TT_MAX_MINUTES, &minutes);
        if (status != ST_OK) {
            emit(status);
            return;
        }
        if (strcmp(command, "ADD") == 0) {
            char category[TT_CATEGORY_MAX + 1];
            status = lex_decode_category(tokens[2], category);
            if (status == ST_OK) {
                status = ops_add(engine, ident, category, minutes, output, sizeof(output));
            }
        } else {
            status = ops_update(engine, ident, minutes, output, sizeof(output));
        }
    }
    if (status == ST_OK) {
        printf("%s\n", output);
    } else {
        emit(status);
    }
}

static bool route(char **tokens, int count, OperationEngine *engine,
                  const Registry *registry) {
    const char *command = tokens[0];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            emit(ST_SYNTAX);
            return false;
        }
        return true;
    }
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0
        || strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0) {
        handle_mutation(tokens, count, command, engine);
    } else if (strcmp(command, "QUERY") == 0) {
        handle_query(tokens, count, registry);
    } else if (strcmp(command, "REPORT") == 0) {
        handle_report(tokens, count, registry);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        handle_leaderboard(tokens, count, registry);
    } else {
        emit(ST_UNKNOWN);
    }
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[TT_LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        lex_tokenize(line, &tokens);
        if (tokens.overflow) {
            emit(ST_SYNTAX);
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        bool stop = route(tokens.items, tokens.count, &engine, &registry);
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
