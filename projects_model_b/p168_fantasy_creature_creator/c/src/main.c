#include "common.h"
#include <stdarg.h>

static const char *const kFilterKeys[] = {"id", "species", "min_score", "max_score",
    "sort", "order", "limit"};
static const char *const kLeaderboardKeys[] = {"k"};
static const char *const kStatsKeys[] = {"species"};

static void append_piece(char *out, size_t cap, size_t *used, const char *fmt, ...) {
    va_list args;
    if (*used >= cap) return;
    va_start(args, fmt);
    int wrote = vsnprintf(out + *used, cap - *used, fmt, args);
    va_end(args);
    if (wrote > 0) *used += (size_t)wrote;
    if (*used >= cap) *used = cap - 1;
}

static ErrCode handle_filter(OperationEngine *engine, const ParsedLine *line,
                             char *out, size_t cap) {
    const char *cid = NULL;
    const char *species = NULL;
    const char *sort_name = NULL;
    const char *order_name = NULL;
    bool has_min = false, has_max = false, has_limit = false;
    int64_t minimum = 0, maximum = 0, limit = 0;
    FilterOptions options;
    int indices[MAX_ITEMS];
    size_t used = 0;
    ErrCode code = lex_require_keys(line, kFilterKeys, 7);
    if (code != ERR_NONE) return code;
    if ((code = lex_opt_text(line, "id", &cid)) != ERR_NONE) return code;
    if ((code = lex_opt_text(line, "species", &species)) != ERR_NONE) return code;
    if ((code = lex_opt_int(line, "min_score", 0, SCORE_CEILING, &has_min, &minimum)) != ERR_NONE) return code;
    if ((code = lex_opt_int(line, "max_score", 0, SCORE_CEILING, &has_max, &maximum)) != ERR_NONE) return code;
    if ((code = lex_opt_text(line, "sort", &sort_name)) != ERR_NONE) return code;
    if ((code = lex_opt_text(line, "order", &order_name)) != ERR_NONE) return code;
    if ((code = lex_opt_int(line, "limit", 0, 100, &has_limit, &limit)) != ERR_NONE) return code;
    if (cid != NULL && !lex_token_ok(cid)) return ERR_ARG;
    if (species != NULL && !dom_species_known(species)) return ERR_ARG;
    memset(&options, 0, sizeof(options));
    options.cid = cid;
    options.species = species;
    options.has_min = has_min;
    options.min_score = minimum;
    options.has_max = has_max;
    options.max_score = maximum;
    options.sort_key = sort_name == NULL ? SORT_SCORE : srch_parse_sort(sort_name);
    if (options.sort_key < 0) return ERR_ARG;
    if (order_name != NULL && strcmp(order_name, "asc") != 0 && strcmp(order_name, "desc") != 0) return ERR_ARG;
    options.descending = order_name == NULL || strcmp(order_name, "desc") == 0;
    options.limit = has_limit ? limit : 0;
    int matched = srch_select(engine->registry->items, reg_count(engine->registry),
                              &options, indices, MAX_ITEMS);
    int index = 0;
    while (index < matched) {
        char row[256];
        dom_describe(&engine->registry->items[indices[index]], row, sizeof(row));
        if (used > 0) append_piece(out, cap, &used, "\n");
        append_piece(out, cap, &used, "%s", row);
        index += 1;
    }
    if (used > 0) append_piece(out, cap, &used, "\n");
    append_piece(out, cap, &used, "FILTER matched=%d", matched);
    return ERR_NONE;
}

static ErrCode handle_leaderboard(OperationEngine *engine, const ParsedLine *line,
                                  char *out, size_t cap) {
    int64_t k = 0;
    int indices[MAX_ITEMS];
    size_t used = 0;
    ErrCode code = lex_require_keys(line, kLeaderboardKeys, 1);
    if (code != ERR_NONE) return code;
    if ((code = lex_demand_int(line, "k", 1, 50, &k)) != ERR_NONE) return code;
    int matched = srch_leaderboard(engine->registry->items, reg_count(engine->registry),
                                   k, indices, MAX_ITEMS);
    int index = 0;
    while (index < matched) {
        if (used > 0) append_piece(out, cap, &used, "\n");
        append_piece(out, cap, &used, "RANK pos=%d id=%s score=%" PRId64,
                     index + 1, engine->registry->items[indices[index]].cid,
                     dom_score(&engine->registry->items[indices[index]]));
        index += 1;
    }
    if (used > 0) append_piece(out, cap, &used, "\n");
    append_piece(out, cap, &used, "LEADERBOARD count=%d", matched);
    return ERR_NONE;
}

static ErrCode handle_stats(OperationEngine *engine, const ParsedLine *line,
                            char *out, size_t cap) {
    const char *species = NULL;
    Creature population[MAX_ITEMS];
    SpCount counts[5];
    MetStats stats;
    ErrCode code = lex_require_keys(line, kStatsKeys, 1);
    if (code != ERR_NONE) return code;
    if ((code = lex_opt_text(line, "species", &species)) != ERR_NONE) return code;
    if (species != NULL && !dom_species_known(species)) return ERR_ARG;
    int total = reg_count(engine->registry);
    int count = 0, index = 0;
    while (index < total) {
        if (species == NULL || strcmp(engine->registry->items[index].species, species) == 0) {
            dom_clone(&population[count], &engine->registry->items[index]);
            count += 1;
        }
        index += 1;
    }
    met_evaluate(population, count, &stats);
    int unique = met_species_counts(population, count, counts, 5);
    met_format(&stats, counts, unique, out, cap);
    return ERR_NONE;
}

static ErrCode dispatch(OperationEngine *engine, const ParsedLine *line,
                        char *out, size_t cap) {
    if (strcmp(line->verb, "CREATE") == 0) return ops_create(engine, line, out, cap);
    if (strcmp(line->verb, "EVOLVE") == 0) return ops_evolve(engine, line, out, cap);
    if (strcmp(line->verb, "REMOVE") == 0) return ops_remove(engine, line, out, cap);
    if (strcmp(line->verb, "ROLLBACK") == 0) return ops_rollback(engine, line, out, cap);
    if (strcmp(line->verb, "FILTER") == 0) return handle_filter(engine, line, out, cap);
    if (strcmp(line->verb, "LEADERBOARD") == 0) return handle_leaderboard(engine, line, out, cap);
    if (strcmp(line->verb, "STATS") == 0) return handle_stats(engine, line, out, cap);
    return ERR_SYNTAX;
}

static void trim_line(char *line) {
    size_t begin = 0;
    size_t end = strlen(line);
    while (line[begin] != '\0' && isspace((unsigned char)line[begin]) != 0) begin += 1;
    while (end > begin && isspace((unsigned char)line[end - 1]) != 0) end -= 1;
    if (begin > 0) memmove(line, line + begin, end - begin);
    line[end - begin] = '\0';
}

int main(void) {
    static Registry registry;
    static JournalLog journal;
    static char output[65536];
    OperationEngine engine;
    char raw[LINE_BUFFER];
    reg_init(&registry, MAX_ITEMS);
    jrn_init(&journal, JOURNAL_DEPTH);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        size_t length = strlen(raw);
        bool newline = length > 0 && raw[length - 1] == '\n';
        if (!newline && !feof(stdin)) {
            int ch = 0;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) { }
            puts("ERR SYNTAX");
            continue;
        }
        trim_line(raw);
        if (raw[0] == '\0') continue;
        if (strlen(raw) > MAX_LINE) {
            puts("ERR SYNTAX");
            continue;
        }
        ParsedLine parsed;
        ErrCode code = lex_parse_line(raw, &parsed);
        if (code != ERR_NONE) {
            printf("ERR %s\n", err_name(code));
            continue;
        }
        if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) break;
        output[0] = '\0';
        code = dispatch(&engine, &parsed, output, sizeof(output));
        if (code != ERR_NONE) {
            printf("ERR %s\n", err_name(code));
        } else {
            printf("%s\n", output);
        }
    }
    return 0;
}
