#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", dom_status_code(status));
}

static StatusCode handle_due(const Parsed *parsed, Registry *registry) {
    const char *id_token = lex_get(parsed, "id");
    if (id_token != NULL) {
        static const char *KEYS[] = {"id"};
        StatusCode status = lex_check_exact(parsed, KEYS, 1);
        if (status != ST_OK) {
            return status;
        }
        char id[ID_LEN];
        status = lex_decode_text(id_token, 1, 16, ID_LEN, id);
        if (status != ST_OK) {
            return status;
        }
        const Vehicle *vehicle = reg_find_const(registry, id);
        if (vehicle == NULL) {
            return ST_NOT_FOUND;
        }
        int64_t remaining = 0;
        const char *state = NULL;
        ops_due_state(vehicle, &remaining, &state);
        printf("DUE id=%s remaining=%lld status=%s due=%lld mileage=%lld interval=%lld "
               "services=%d cost=%lld\n",
               vehicle->id, (long long)remaining, state, (long long)vehicle->due,
               (long long)vehicle->mileage, (long long)vehicle->interval,
               vehicle->services, (long long)vehicle->cost);
        return ST_OK;
    }
    StatusCode status = lex_check_allowed(parsed, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    Vehicle *items[MAX_VEHICLES];
    Vehicle *ordered[MAX_VEHICLES];
    int count = reg_values(registry, items, MAX_VEHICLES);
    srch_sort_due(items, count, ordered);
    int overdue = 0;
    int soon = 0;
    int ok = 0;
    for (int index = 0; index < count; ++index) {
        const Vehicle *vehicle = ordered[index];
        int64_t remaining = 0;
        const char *state = NULL;
        ops_due_state(vehicle, &remaining, &state);
        if (strcmp(state, "OVERDUE") == 0) {
            overdue += 1;
        } else if (strcmp(state, "SOON") == 0) {
            soon += 1;
        } else {
            ok += 1;
        }
        printf("DUE id=%s remaining=%lld status=%s due=%lld mileage=%lld interval=%lld "
               "services=%d cost=%lld\n",
               vehicle->id, (long long)remaining, state, (long long)vehicle->due,
               (long long)vehicle->mileage, (long long)vehicle->interval,
               vehicle->services, (long long)vehicle->cost);
    }
    printf("DUE_SUMMARY total=%d overdue=%d soon=%d ok=%d\n", count, overdue, soon, ok);
    return ST_OK;
}

static StatusCode handle_history(const Parsed *parsed, Registry *registry) {
    static const char *KEYS[] = {"id"};
    StatusCode status = lex_check_exact(parsed, KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[ID_LEN];
    status = lex_decode_text(lex_get(parsed, "id"), 1, 16, ID_LEN, id);
    if (status != ST_OK) {
        return status;
    }
    const Vehicle *vehicle = reg_find_const(registry, id);
    if (vehicle == NULL) {
        return ST_NOT_FOUND;
    }
    const ServiceRecord *records[MAX_RECORDS];
    int count = 0;
    srch_history(vehicle, records, &count);
    for (int index = 0; index < count; ++index) {
        printf("HISTORY id=%s seq=%d type=%s km=%lld cost=%lld\n", vehicle->id,
               records[index]->seq, records[index]->kind,
               (long long)records[index]->km, (long long)records[index]->cost);
    }
    printf("HISTORY_END id=%s records=%d cost=%lld\n", vehicle->id, vehicle->services,
           (long long)vehicle->cost);
    return ST_OK;
}

static StatusCode handle_report(const Parsed *parsed, Registry *registry) {
    static const char *KEYS[] = {"year_min", "year_max", "type", "limit"};
    StatusCode status = lex_check_allowed(parsed, KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    int64_t year_min = YEAR_MIN;
    int64_t year_max = YEAR_MAX;
    int64_t limit = 3;
    status = lex_optional_int(parsed, "year_min", YEAR_MIN, YEAR_MAX, YEAR_MIN, &year_min);
    if (status == ST_OK) {
        status = lex_optional_int(parsed, "year_max", YEAR_MIN, YEAR_MAX, YEAR_MAX, &year_max);
    }
    if (status == ST_OK) {
        status = lex_optional_int(parsed, "limit", 1, 10, 3, &limit);
    }
    if (status != ST_OK) {
        return status;
    }
    if (year_min > year_max) {
        return ST_RANGE;
    }
    char kind[KIND_LEN];
    const char *kind_filter = NULL;
    const char *type_raw = lex_get(parsed, "type");
    if (type_raw != NULL) {
        status = dom_normalize_type(type_raw, kind, KIND_LEN);
        if (status != ST_OK) {
            return status;
        }
        kind_filter = kind;
    }
    Vehicle *items[MAX_VEHICLES];
    Vehicle *selected[MAX_VEHICLES];
    int count = reg_values(registry, items, MAX_VEHICLES);
    int selected_count = 0;
    srch_report_select(items, count, (int)year_min, (int)year_max, kind_filter,
                       selected, &selected_count);
    int64_t costs[MAX_VEHICLES * MAX_RECORDS];
    int cost_count = srch_collect_costs(selected, selected_count, kind_filter, costs);
    MetricsSummary summary;
    met_summary(costs, cost_count, selected_count, &summary);
    char line[256];
    met_format_summary(&summary, line, sizeof(line));
    printf("%s\n", line);
    RankRow rows[MAX_VEHICLES];
    int rank_count = srch_rank(selected, selected_count, kind_filter, rows);
    for (int index = 0; index < rank_count && index < (int)limit; ++index) {
        met_format_rank(index + 1, &rows[index], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

static StatusCode handle_rollback(const Parsed *parsed, Registry *registry, Journal *journal) {
    static const char *KEYS[] = {"steps"};
    StatusCode status = lex_check_exact(parsed, KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_decode_int(lex_get(parsed, "steps"), 1, 100, &steps);
    if (status != ST_OK) {
        return status;
    }
    int reverted = 0;
    status = jrn_rollback(journal, registry, (int)steps, &reverted);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%lld reverted=%d depth=%d\n", (long long)steps,
           reverted, jrn_depth(journal));
    return ST_OK;
}

static StatusCode dispatch(const Parsed *parsed, Registry *registry, Journal *journal) {
    if (strcmp(parsed->command, "REGISTER") == 0) {
        char line[256];
        StatusCode status = ops_register(registry, journal, parsed, line, sizeof(line));
        if (status == ST_OK) {
            printf("%s\n", line);
        }
        return status;
    }
    if (strcmp(parsed->command, "SERVICE") == 0) {
        char line[256];
        StatusCode status = ops_service(registry, journal, parsed, line, sizeof(line));
        if (status == ST_OK) {
            printf("%s\n", line);
        }
        return status;
    }
    if (strcmp(parsed->command, "DUE") == 0) {
        return handle_due(parsed, registry);
    }
    if (strcmp(parsed->command, "HISTORY") == 0) {
        return handle_history(parsed, registry);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        return handle_report(parsed, registry);
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        return handle_rollback(parsed, registry, journal);
    }
    return ST_SYNTAX;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[LINE_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            status = lex_check_allowed(&parsed, NULL, 0);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            return 0;
        }
        status = dispatch(&parsed, &registry, &journal);
        if (status != ST_OK) {
            print_error(status);
        }
    }
    return 0;
}
