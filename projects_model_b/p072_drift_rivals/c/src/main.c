#include "common.h"

static const char *const STAT_KEYS[] = {NULL};
static const char *const BOARD_KEYS[] = {"top", "car", "min"};

static bool blank_line(const char *line) {
    size_t i;
    for (i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

static bool exit_line(const char *line) {
    char upper[32];
    size_t i;
    size_t length = strlen(line);
    if (length >= sizeof(upper)) {
        return false;
    }
    for (i = 0; i < length; ++i) {
        upper[i] = (char)toupper((unsigned char)line[i]);
    }
    upper[length] = '\0';
    return strcmp(upper, "EXIT") == 0 || strcmp(upper, "QUIT") == 0;
}

static StatusCode print_board(Registry *registry, const ParsedLine *line) {
    const char *value;
    int64_t top = 10;
    int64_t minimum = 0;
    char car[8];
    char output[160];
    bool has_car = false;
    RankedRows ranked;
    size_t i;
    StatusCode status = lex_only(line, BOARD_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    value = lex_value(line, "top");
    if (value != NULL) {
        status = lex_i64(value, 1, 100, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    value = lex_value(line, "min");
    if (value != NULL) {
        status = lex_i64(value, 0, 1000000000000LL, &minimum);
        if (status != ST_OK) {
            return status;
        }
    }
    value = lex_value(line, "car");
    if (value != NULL) {
        size_t j;
        if (strlen(value) >= sizeof(car)) {
            return ST_RANGE;
        }
        for (j = 0; value[j] != '\0'; ++j) {
            car[j] = (char)toupper((unsigned char)value[j]);
        }
        car[j] = '\0';
        if (!dom_is_car(car)) {
            return ST_RANGE;
        }
        has_car = true;
    }
    status = srch_rank(registry, top, car, has_car, minimum, &ranked);
    if (status != ST_OK) {
        return status;
    }
    met_board_header(ranked.count, ranked.eligible, output, sizeof(output));
    puts(output);
    for (i = 0; i < ranked.count; ++i) {
        met_rank_line(i + 1, &ranked.rows[i], output, sizeof(output));
        puts(output);
    }
    srch_free(&ranked);
    return ST_OK;
}

static StatusCode dispatch(Registry *registry, Journal *journal, const ParsedLine *line) {
    char output[256];
    StatusCode status;
    if (strcmp(line->command, "REGISTER") == 0) {
        status = ops_register(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "RUN") == 0) {
        status = ops_run(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "UPDATE") == 0) {
        status = ops_update(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "REMOVE") == 0) {
        status = ops_remove(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        status = ops_rollback(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "LEADERBOARD") == 0) {
        return print_board(registry, line);
    } else if (strcmp(line->command, "STATS") == 0) {
        MetricsSummary summary;
        if (lex_require_exact(line, STAT_KEYS, 0) != ST_OK) {
            return ST_BAD_ARG;
        }
        met_evaluate(registry, &summary);
        met_stats_line(&summary, output, sizeof(output));
        puts(output);
        return ST_OK;
    } else {
        return ST_UNKNOWN;
    }
    if (status == ST_OK) {
        puts(output);
    }
    return status;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[LEX_MAX_LINE + 8];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
        }
        if (blank_line(line)) {
            continue;
        }
        if (exit_line(line)) {
            break;
        }
        ParsedLine parsed;
        StatusCode status = lex_split(line, &parsed);
        if (status == ST_OK) {
            status = dispatch(&registry, &journal, &parsed);
        }
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
