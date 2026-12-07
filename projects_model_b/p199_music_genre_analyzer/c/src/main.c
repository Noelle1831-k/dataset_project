#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "genre", "confidence", "energy", "tempo"};
static const char *const UPDATE_KEYS[] = {"id", "confidence", "energy", "tempo"};
static const char *const FILTER_KEYS[] = {"genre", "min_confidence", "max_confidence",
    "min_energy", "max_energy", "max_tempo", "sort", "order", "limit"};
static const char *const LEADER_KEYS[] = {"metric", "genre", "limit"};

static bool decode_field(const ParsedLine *line, const char *key, int64_t *value) {
    const char *text = lex_find_value(line, key);
    return text != NULL && lex_parse_i64(text, value);
}

static const char *apply_bound(const ParsedLine *line, const char *key,
                               bool *flag, int64_t *slot) {
    const char *text = lex_find_value(line, key);
    int64_t value = 0;
    if (text == NULL) return NULL;
    if (!lex_parse_i64(text, &value)) return "ERR SYNTAX";
    if (strstr(key, "confidence") != NULL && (value < 0 || value > 10000)) return "ERR RANGE";
    if (strstr(key, "energy") != NULL && (value < 0 || value > 100)) return "ERR RANGE";
    if (strstr(key, "tempo") != NULL && (value < 40 || value > 300)) return "ERR RANGE";
    *flag = true;
    *slot = value;
    return NULL;
}

static void handle_filter(const Registry *registry, const ParsedLine *line) {
    if (!lex_subset_keys(line, FILTER_KEYS, 9)) {
        printf("ERR ARG\n");
        return;
    }
    FilterSpec spec;
    srch_spec_init(&spec);
    const char *genre = lex_find_value(line, "genre");
    if (genre != NULL) {
        if (!dom_genre_valid(genre)) {
            printf("ERR ARG\n");
            return;
        }
        spec.has_genre = true;
        strncpy(spec.genre, genre, MAX_GENRE - 1);
    }
    const char *error = apply_bound(line, "min_confidence", &spec.has_min_confidence, &spec.min_confidence);
    if (error == NULL) error = apply_bound(line, "max_confidence", &spec.has_max_confidence, &spec.max_confidence);
    if (error == NULL) error = apply_bound(line, "min_energy", &spec.has_min_energy, &spec.min_energy);
    if (error == NULL) error = apply_bound(line, "max_energy", &spec.has_max_energy, &spec.max_energy);
    if (error == NULL) error = apply_bound(line, "max_tempo", &spec.has_max_tempo, &spec.max_tempo);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    if (spec.has_min_confidence && spec.has_max_confidence && spec.min_confidence > spec.max_confidence) {
        printf("ERR ARG\n");
        return;
    }
    if (spec.has_min_energy && spec.has_max_energy && spec.min_energy > spec.max_energy) {
        printf("ERR ARG\n");
        return;
    }
    const char *sort = lex_find_value(line, "sort");
    const char *order = lex_find_value(line, "order");
    if (sort != NULL) strncpy(spec.sort_field, sort, MAX_GENRE - 1);
    if (order != NULL) strncpy(spec.direction, order, MAX_GENRE - 1);
    if (strcmp(spec.sort_field, "id") != 0 && strcmp(spec.sort_field, "confidence") != 0 &&
        strcmp(spec.sort_field, "energy") != 0 && strcmp(spec.sort_field, "tempo") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(spec.direction, "asc") != 0 && strcmp(spec.direction, "desc") != 0) {
        printf("ERR ARG\n");
        return;
    }
    const char *limit_text = lex_find_value(line, "limit");
    if (limit_text != NULL) {
        int64_t limit = 0;
        if (!lex_parse_i64(limit_text, &limit)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (limit < 1 || limit > 100) {
            printf("ERR RANGE\n");
            return;
        }
        spec.has_limit = true;
        spec.limit = limit;
    }
    Track matched[MAX_TRACKS];
    Track shown[MAX_TRACKS];
    FilterSpec full = spec;
    full.has_limit = false;
    int matched_count = srch_filter(registry, &full, matched, MAX_TRACKS);
    int shown_count = srch_filter(registry, &spec, shown, MAX_TRACKS);
    Summary summary;
    met_summarize_tracks(matched, matched_count, &summary);
    printf("FILTER count=%" PRId64 " mean_confidence=%" PRId64 " median_confidence=%" PRId64 "\n",
           summary.count, summary.mean_confidence, summary.median_confidence);
    for (int index = 0; index < shown_count; index++) {
        printf("ROW %s %s %" PRId64 " %" PRId64 " %" PRId64 "\n",
               shown[index].id, shown[index].genre, shown[index].confidence,
               shown[index].energy, shown[index].tempo);
    }
}

static void handle_leaderboard(const Registry *registry, const ParsedLine *line) {
    if (!lex_subset_keys(line, LEADER_KEYS, 3)) {
        printf("ERR ARG\n");
        return;
    }
    const char *metric_text = lex_find_value(line, "metric");
    const char *genre = lex_find_value(line, "genre");
    const char *limit_text = lex_find_value(line, "limit");
    const char *metric = metric_text == NULL ? "confidence" : metric_text;
    if (strcmp(metric, "confidence") != 0 && strcmp(metric, "energy") != 0 &&
        strcmp(metric, "tempo") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (genre != NULL && !dom_genre_valid(genre)) {
        printf("ERR ARG\n");
        return;
    }
    int64_t limit = 5;
    if (limit_text != NULL) {
        if (!lex_parse_i64(limit_text, &limit)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (limit < 1 || limit > 100) {
            printf("ERR RANGE\n");
            return;
        }
    }
    static TrackList eligible;
    static TrackList top;
    srch_rank(registry, metric, genre == NULL ? "" : genre, genre != NULL, limit, &eligible, &top);
    int64_t values[MAX_TRACKS];
    for (int index = 0; index < eligible.count; index++) {
        if (strcmp(metric, "energy") == 0) values[index] = eligible.items[index].energy;
        else if (strcmp(metric, "tempo") == 0) values[index] = eligible.items[index].tempo;
        else values[index] = eligible.items[index].confidence;
    }
    printf("LEADERBOARD count=%d mean=%" PRId64 " median=%" PRId64 "\n",
           eligible.count, met_mean(values, eligible.count),
           met_lower_median(values, eligible.count));
    for (int index = 0; index < top.count; index++) {
        int64_t value;
        if (strcmp(metric, "energy") == 0) value = top.items[index].energy;
        else if (strcmp(metric, "tempo") == 0) value = top.items[index].tempo;
        else value = top.items[index].confidence;
        printf("RANK %d %s %" PRId64 "\n", index + 1, top.items[index].id, value);
    }
}

static void handle_inspect(const Registry *registry, const ParsedLine *line) {
    static const char *const SUMMARY_KEY[] = {"summary"};
    static const char *const ID_KEY[] = {"id"};
    if (lex_exact_keys(line, SUMMARY_KEY, 1) && strcmp(lex_find_value(line, "summary"), "1") == 0) {
        Summary summary;
        char output[256];
        met_summarize_registry(registry, &summary);
        met_render_summary(&summary, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    if (lex_exact_keys(line, ID_KEY, 1) && lex_valid_id(lex_find_value(line, "id"))) {
        Track track;
        char output[256];
        if (!reg_get(registry, lex_find_value(line, "id"), &track)) {
            printf("ERR NOT_FOUND\n");
            return;
        }
        met_render_track(&track, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    printf("ERR ARG\n");
}

static bool route(Registry *registry, JournalLog *journal, const ParsedLine *line) {
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->pair_count > 0) {
            printf("ERR ARG\n");
            return false;
        }
        return true;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        if (!lex_exact_keys(line, REGISTER_KEYS, 5)) {
            printf("ERR ARG\n");
            return false;
        }
        const char *id = lex_find_value(line, "id");
        const char *genre = lex_find_value(line, "genre");
        int64_t confidence = 0;
        int64_t energy = 0;
        int64_t tempo = 0;
        if (!lex_valid_id(id) || !dom_genre_valid(genre)) {
            printf("ERR ARG\n");
            return false;
        }
        if (!decode_field(line, "confidence", &confidence) ||
            !decode_field(line, "energy", &energy) ||
            !decode_field(line, "tempo", &tempo)) {
            printf("ERR SYNTAX\n");
            return false;
        }
        char output[128];
        StatusCode status = ops_register(registry, journal, id, genre, confidence, energy, tempo,
                                         output, sizeof(output));
        printf("%s\n", status == ST_OK ? output : met_status_error(status));
        return false;
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        const char *id = lex_find_value(line, "id");
        if (id == NULL || line->pair_count < 2 || !lex_valid_id(id) ||
            !lex_subset_keys(line, UPDATE_KEYS, 4)) {
            printf("ERR ARG\n");
            return false;
        }
        int64_t confidence = 0;
        int64_t energy = 0;
        int64_t tempo = 0;
        int64_t *confidence_ptr = NULL;
        int64_t *energy_ptr = NULL;
        int64_t *tempo_ptr = NULL;
        if (lex_find_value(line, "confidence") != NULL) {
            if (!decode_field(line, "confidence", &confidence)) {
                printf("ERR SYNTAX\n");
                return false;
            }
            confidence_ptr = &confidence;
        }
        if (lex_find_value(line, "energy") != NULL) {
            if (!decode_field(line, "energy", &energy)) {
                printf("ERR SYNTAX\n");
                return false;
            }
            energy_ptr = &energy;
        }
        if (lex_find_value(line, "tempo") != NULL) {
            if (!decode_field(line, "tempo", &tempo)) {
                printf("ERR SYNTAX\n");
                return false;
            }
            tempo_ptr = &tempo;
        }
        char output[128];
        StatusCode status = ops_update(registry, journal, id, confidence_ptr, energy_ptr,
                                       tempo_ptr, output, sizeof(output));
        printf("%s\n", status == ST_OK ? output : met_status_error(status));
        return false;
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        static const char *const keys[] = {"id"};
        const char *id = lex_find_value(line, "id");
        if (!lex_exact_keys(line, keys, 1) || id == NULL || !lex_valid_id(id)) {
            printf("ERR ARG\n");
            return false;
        }
        char output[128];
        StatusCode status = ops_remove(registry, journal, id, output, sizeof(output));
        printf("%s\n", status == ST_OK ? output : met_status_error(status));
        return false;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        if (line->pair_count > 0) {
            printf("ERR ARG\n");
            return false;
        }
        char output[128];
        StatusCode status = ops_rollback(registry, journal, output, sizeof(output));
        printf("%s\n", status == ST_OK ? output : met_status_error(status));
        return false;
    }
    if (strcmp(line->command, "FILTER") == 0) {
        handle_filter(registry, line);
        return false;
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        handle_leaderboard(registry, line);
        return false;
    }
    if (strcmp(line->command, "INSPECT") == 0) {
        handle_inspect(registry, line);
        return false;
    }
    printf("ERR SYNTAX\n");
    return false;
}

int main(void) {
    static Registry registry;
    static JournalLog journal;
    char line[MAX_LINE];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        ParsedLine parsed;
        if (lex_parse_line(line, &parsed) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (route(&registry, &journal, &parsed)) {
            break;
        }
    }
    return 0;
}
