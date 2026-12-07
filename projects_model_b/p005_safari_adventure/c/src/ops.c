#include "common.h"

static const char *ALLOWED_START[] = {"energy", "supplies", "days"};
static const char *ALLOWED_REGISTER[] = {"id", "species", "zone", "count", "distance"};
static const char *ALLOWED_PHOTO[] = {"id", "shots"};
static const char *ALLOWED_CONSERVE[] = {"id", "effort"};
static const char *ALLOWED_QUERY[] = {"species", "zone", "min_count", "min_value",
                                      "sort", "order", "limit", "mode"};
static const char *ALLOWED_ROLLBACK[] = {"steps"};

static const char *ALLOWED_KEYS(const LexLine *line, const char *const *keys, int count) {
    return lex_check_keys(line, keys, count);
}

static void lower_copy(const char *source, char *target, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = (char)tolower((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

static Frame ops_snapshot(const OperationEngine *engine) {
    Frame frame;
    frame.energy = engine->energy;
    frame.supplies = engine->supplies;
    frame.days = engine->days;
    frame.turn = engine->turn;
    frame.credits = engine->credits;
    frame.conservation = engine->conservation;
    frame.photos_total = engine->photos_total;
    frame.count = engine->registry.count;
    frame.items = NULL;
    if (frame.count > 0) {
        frame.items = (Sighting *)malloc((size_t)frame.count * sizeof(Sighting));
        if (frame.items != NULL) {
            memcpy(frame.items, engine->registry.items, (size_t)frame.count * sizeof(Sighting));
        } else {
            frame.count = 0;
        }
    }
    return frame;
}

static void ops_commit(OperationEngine *engine) {
    Frame snapshot = ops_snapshot(engine);
    jrn_record(&engine->journal, &snapshot);
    frame_free(&snapshot);
}

static void ops_restore(OperationEngine *engine, const Frame *frame) {
    engine->energy = frame->energy;
    engine->supplies = frame->supplies;
    engine->days = frame->days;
    engine->turn = frame->turn;
    engine->credits = frame->credits;
    engine->conservation = frame->conservation;
    engine->photos_total = frame->photos_total;
    reg_restore(&engine->registry, frame->items, frame->count);
}

static const char *ops_require(const OperationEngine *engine, int64_t need_energy,
                               int64_t need_supplies) {
    if (engine->days < 1) return "EXHAUSTED";
    if (engine->energy < need_energy || engine->supplies < need_supplies) {
        return "INSUFFICIENT";
    }
    return NULL;
}

void ops_engine_init(OperationEngine *engine) {
    engine->initialized = false;
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->energy = 0;
    engine->supplies = 0;
    engine->days = 0;
    engine->turn = 0;
    engine->credits = 0;
    engine->conservation = 0;
    engine->photos_total = 0;
}

void ops_engine_free(OperationEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

const char *ops_start(OperationEngine *engine, const LexLine *line, LineList *out) {
    const char *error = ALLOWED_KEYS(line, ALLOWED_START, 3);
    if (error != NULL) return error;
    int64_t energy = 0;
    int64_t supplies = 0;
    int64_t days = 0;
    error = lex_int_arg(line, "energy", false, 120, 1, SAFARI_MAX_RESOURCE, &energy);
    if (error != NULL) return error;
    error = lex_int_arg(line, "supplies", false, 40, 1, SAFARI_MAX_RESOURCE, &supplies);
    if (error != NULL) return error;
    error = lex_int_arg(line, "days", false, 8, 1, SAFARI_MAX_RESOURCE, &days);
    if (error != NULL) return error;
    engine->initialized = true;
    reg_clear(&engine->registry);
    jrn_clear(&engine->journal);
    engine->energy = energy;
    engine->supplies = supplies;
    engine->days = days;
    engine->turn = 0;
    engine->credits = 0;
    engine->conservation = 0;
    engine->photos_total = 0;
    char text[160];
    snprintf(text, sizeof(text), "OK INIT turn=0 energy=%" PRId64 " supplies=%" PRId64
             " days=%" PRId64, energy, supplies, days);
    ll_add(out, text);
    return NULL;
}

const char *ops_register(OperationEngine *engine, const LexLine *line, LineList *out) {
    if (!engine->initialized) return "NO_INIT";
    const char *error = ALLOWED_KEYS(line, ALLOWED_REGISTER, 5);
    if (error != NULL) return error;
    int64_t ident = 0;
    int64_t count = 0;
    int64_t distance = 0;
    char species[16];
    char zone[8];
    error = lex_int_arg(line, "id", true, 0, 1, SAFARI_MAX_ID, &ident);
    if (error != NULL) return error;
    error = lex_int_arg(line, "count", true, 0, 1, SAFARI_MAX_COUNT, &count);
    if (error != NULL) return error;
    error = lex_int_arg(line, "distance", true, 0, 0, SAFARI_MAX_DISTANCE, &distance);
    if (error != NULL) return error;
    error = lex_token_arg(line, "species", true, "", species, sizeof(species));
    if (error != NULL) return error;
    error = lex_token_arg(line, "zone", true, "", zone, sizeof(zone));
    if (error != NULL) return error;
    Sighting item;
    error = dom_create_sighting(ident, species, zone, count, distance, &item, &error);
    if (error != NULL) return error;
    if (reg_has(&engine->registry, ident)) return "DUPLICATE";
    int64_t energy_cost = 1 + distance / 10;
    error = ops_require(engine, energy_cost, 1);
    if (error != NULL) return error;
    ops_commit(engine);
    reg_add(&engine->registry, &item);
    engine->energy -= energy_cost;
    engine->supplies -= 1;
    engine->days -= 1;
    ++engine->turn;
    char text[200];
    snprintf(text, sizeof(text), "OK REGISTER id=%" PRId64 " value=%" PRId64
             " energy=%" PRId64 " supplies=%" PRId64,
             ident, dom_value(&item), engine->energy, engine->supplies);
    ll_add(out, text);
    return NULL;
}

static const char *ops_photo(OperationEngine *engine, const LexLine *line, LineList *out) {
    const char *error = ALLOWED_KEYS(line, ALLOWED_PHOTO, 2);
    if (error != NULL) return error;
    int64_t ident = 0;
    int64_t shots = 0;
    error = lex_int_arg(line, "id", true, 0, 1, SAFARI_MAX_ID, &ident);
    if (error != NULL) return error;
    error = lex_int_arg(line, "shots", true, 0, 1, 5, &shots);
    if (error != NULL) return error;
    Sighting *item = reg_get(&engine->registry, ident);
    if (item == NULL) return "NOT_FOUND";
    if (item->photos + shots > dom_max_shots(item)) return "BAD_VALUE";
    error = ops_require(engine, shots, shots * 2);
    if (error != NULL) return error;
    ops_commit(engine);
    item->photos += shots;
    engine->energy -= shots;
    engine->supplies -= shots * 2;
    engine->days -= 1;
    engine->photos_total += shots;
    ++engine->turn;
    int64_t gain = shots * (1 > dom_value(item) / 8 ? 1 : dom_value(item) / 8);
    engine->credits += gain;
    char text[220];
    snprintf(text, sizeof(text), "OK PHOTO id=%" PRId64 " shots=%" PRId64
             " credits=%" PRId64 " total_credits=%" PRId64 " energy=%" PRId64
             " supplies=%" PRId64, ident, shots, gain, engine->credits,
             engine->energy, engine->supplies);
    ll_add(out, text);
    return NULL;
}

static const char *ops_conserve(OperationEngine *engine, const LexLine *line, LineList *out) {
    const char *error = ALLOWED_KEYS(line, ALLOWED_CONSERVE, 2);
    if (error != NULL) return error;
    int64_t ident = 0;
    int64_t effort = 0;
    error = lex_int_arg(line, "id", true, 0, 1, SAFARI_MAX_ID, &ident);
    if (error != NULL) return error;
    error = lex_int_arg(line, "effort", true, 0, 1, 5, &effort);
    if (error != NULL) return error;
    Sighting *item = reg_get(&engine->registry, ident);
    if (item == NULL) return "NOT_FOUND";
    error = ops_require(engine, effort, effort * 2);
    if (error != NULL) return error;
    int64_t gain = effort * (3 + item->count / 2);
    if (item->distance <= 20) gain += 2;
    ops_commit(engine);
    item->conservation += gain;
    engine->conservation += gain;
    engine->energy -= effort;
    engine->supplies -= effort * 2;
    engine->days -= 1;
    ++engine->turn;
    char text[240];
    snprintf(text, sizeof(text), "OK CONSERVE id=%" PRId64 " effort=%" PRId64
             " gain=%" PRId64 " total_conservation=%" PRId64 " energy=%" PRId64
             " supplies=%" PRId64, ident, effort, gain, engine->conservation,
             engine->energy, engine->supplies);
    ll_add(out, text);
    return NULL;
}

const char *ops_act(OperationEngine *engine, const LexLine *line, LineList *out) {
    if (!engine->initialized) return "NO_INIT";
    if (line->positional_count != 1) return "BAD_ARG";
    if (strcmp(line->positionals[0], "PHOTO") == 0) return ops_photo(engine, line, out);
    if (strcmp(line->positionals[0], "CONSERVE") == 0) {
        return ops_conserve(engine, line, out);
    }
    return "BAD_ARG";
}

const char *ops_query(OperationEngine *engine, const LexLine *line, LineList *out) {
    if (!engine->initialized) return "NO_INIT";
    const char *error = ALLOWED_KEYS(line, ALLOWED_QUERY, 8);
    if (error != NULL) return error;
    SearchCriteria criteria;
    memset(&criteria, 0, sizeof(criteria));
    char species[16];
    char zone[8];
    char mode[16];
    char sort_key[16];
    char order[8];
    if (lex_has_arg(line, "species")) {
        error = lex_token_arg(line, "species", true, "", species, sizeof(species));
        if (error != NULL) return error;
        const char *ignored = NULL;
        dom_species_base(species, &ignored);
        if (ignored != NULL) return ignored;
        criteria.has_species = true;
        strcpy(criteria.species, species);
    }
    if (lex_has_arg(line, "zone")) {
        error = lex_token_arg(line, "zone", true, "", zone, sizeof(zone));
        if (error != NULL) return error;
        const char *ignored = NULL;
        dom_zone_code(zone, &ignored);
        if (ignored != NULL) return ignored;
        criteria.has_zone = true;
        strcpy(criteria.zone, zone);
    }
    error = lex_token_arg(line, "mode", false, "list", mode, sizeof(mode));
    if (error != NULL) return error;
    for (char *scan = mode; *scan != '\0'; ++scan) *scan = (char)tolower((unsigned char)*scan);
    if (strcmp(mode, "list") != 0 && strcmp(mode, "leaderboard") != 0) return "BAD_ARG";
    const char *default_sort = strcmp(mode, "leaderboard") == 0 ? "value" : "id";
    const char *default_order = strcmp(mode, "leaderboard") == 0 ? "desc" : "asc";
    error = lex_token_arg(line, "sort", false, default_sort, sort_key, sizeof(sort_key));
    if (error != NULL) return error;
    lower_copy(sort_key, sort_key, sizeof(sort_key));
    error = lex_token_arg(line, "order", false, default_order, order, sizeof(order));
    if (error != NULL) return error;
    lower_copy(order, order, sizeof(order));
    if ((strcmp(sort_key, "id") != 0 && strcmp(sort_key, "value") != 0 &&
         strcmp(sort_key, "count") != 0 && strcmp(sort_key, "species") != 0) ||
        (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0)) {
        return "BAD_ARG";
    }
    if (lex_has_arg(line, "limit")) {
        int64_t limit = 0;
        error = lex_int_arg(line, "limit", true, 0, 1, 1000, &limit);
        if (error != NULL) return error;
        criteria.has_limit = true;
        criteria.limit = limit;
    }
    error = lex_int_arg(line, "min_count", false, 0, 0, SAFARI_MAX_COUNT,
                        &criteria.min_count);
    if (error != NULL) return error;
    error = lex_int_arg(line, "min_value", false, 0, 0, 100000, &criteria.min_value);
    if (error != NULL) return error;
    strcpy(criteria.sort_key, sort_key);
    strcpy(criteria.order, order);
    Sighting *selected = NULL;
    if (engine->registry.count > 0) {
        selected = (Sighting *)malloc((size_t)engine->registry.count * sizeof(Sighting));
    }
    int count = srch_select(engine->registry.items, engine->registry.count,
                            &criteria, selected);
    met_format_query(selected, count, out);
    free(selected);
    return NULL;
}

const char *ops_rollback(OperationEngine *engine, const LexLine *line, LineList *out) {
    if (!engine->initialized) return "NO_INIT";
    const char *error = ALLOWED_KEYS(line, ALLOWED_ROLLBACK, 1);
    if (error != NULL) return error;
    int64_t steps = 0;
    error = lex_int_arg(line, "steps", false, 1, 1, 100, &steps);
    if (error != NULL) return error;
    Frame frame;
    if (jrn_take(&engine->journal, steps, &frame) != ST_OK) return "EMPTY";
    ops_restore(engine, &frame);
    frame_free(&frame);
    char text[120];
    snprintf(text, sizeof(text), "OK ROLLBACK steps=%" PRId64 " turn=%" PRId64,
             steps, engine->turn);
    ll_add(out, text);
    return NULL;
}

const char *ops_report(OperationEngine *engine, const LexLine *line, LineList *out) {
    if (!engine->initialized) return "NO_INIT";
    if (line->arg_count != 0) return "BAD_ARG";
    met_render_report(engine, out);
    return NULL;
}
