#include "common.h"

void reply_fail(Reply *reply, const char *code) {
    reply->ok = false;
    reply->line_count = 0;
    snprintf(reply->lines[reply->line_count], MAX_LINE_LEN, "ERR %s", code);
    reply->line_count++;
}

void reply_add(Reply *reply, const char *text) {
    if (reply->line_count >= MAX_REPLY_LINES) {
        return;
    }
    snprintf(reply->lines[reply->line_count], MAX_LINE_LEN, "%s", text);
    reply->line_count++;
}

void ops_reset(Reply *reply) {
    memset(reply, 0, sizeof(*reply));
    reply->ok = true;
}

static bool fields_allowed(const ParsedLine *line, const char *const *names, size_t count) {
    if (line->field_count == 0) {
        return false;
    }
    for (int field = 0; field < line->field_count; field++) {
        bool found = false;
        for (size_t index = 0; index < count; index++) {
            if (strcmp(line->keys[field], names[index]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

static const char *number_arg(const ParsedLine *line, const char *key,
                              bool required, int64_t fallback, int64_t *out) {
    const char *raw = lex_arg(line, key);
    if (raw == NULL) {
        if (required) {
            return "SYNTAX";
        }
        *out = fallback;
        return "";
    }
    if (lex_parse_int(raw, out) != ST_OK) {
        return "BAD_ARG";
    }
    return "";
}

static Asset *resolve_target(Registry *reg, const ParsedLine *line, const char **error) {
    const char *raw = lex_arg(line, "id");
    char id[MAX_ID_LEN + 1];
    if (raw == NULL) {
        *error = "SYNTAX";
        return NULL;
    }
    if (lex_decode_id(raw, id) != ST_OK) {
        *error = "BAD_ARG";
        return NULL;
    }
    Asset *asset = reg_find(reg, id);
    if (asset == NULL) {
        *error = "NOT_FOUND";
    }
    return asset;
}

static void op_register(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"id", "w", "h", "base", "intensity"};
    if (!fields_allowed(line, allowed, 5)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *raw = lex_arg(line, "id");
    char id[MAX_ID_LEN + 1];
    if (raw == NULL || lex_decode_id(raw, id) != ST_OK) {
        reply_fail(reply, "BAD_ARG");
        return;
    }
    int64_t width = 0;
    int64_t height = 0;
    int64_t base = 0;
    int64_t intensity = DEFAULT_STRENGTH;
    const char *error = number_arg(line, "w", true, 0, &width);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    error = number_arg(line, "h", true, 0, &height);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    error = number_arg(line, "base", true, 0, &base);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    error = number_arg(line, "intensity", false, DEFAULT_STRENGTH, &intensity);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    if (!dom_between(width, MIN_DIM, MAX_DIM) || !dom_between(height, MIN_DIM, MAX_DIM)) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    if (!dom_between(base, 0, MAX_BASE)) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    if (!dom_between(intensity, 0, MAX_STRENGTH)) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    Asset *asset = reg_create(reg, id, width, height, base, intensity);
    if (asset == NULL) {
        reply_fail(reply, "DUP_ID");
        return;
    }
    char text[MAX_LINE_LEN];
    snprintf(text, sizeof(text), "OK REGISTER id=%s", asset->id);
    reply_add(reply, text);
}

static void op_feed(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"id", "v"};
    if (!fields_allowed(line, allowed, 2)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *error = "";
    Asset *asset = resolve_target(reg, line, &error);
    if (asset == NULL) {
        reply_fail(reply, error);
        return;
    }
    const char *payload = lex_arg(line, "v");
    if (payload == NULL) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    int64_t values[MAX_SAMPLES];
    int count = 0;
    const char *cursor = payload;
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        char piece[32];
        if (count >= MAX_SAMPLES) {
            reply_fail(reply, "OUT_OF_RANGE");
            return;
        }
        if (length == 0 || length >= sizeof(piece)) {
            reply_fail(reply, "BAD_ARG");
            return;
        }
        memcpy(piece, cursor, length);
        piece[length] = '\0';
        int64_t value = 0;
        if (lex_parse_int(piece, &value) != ST_OK) {
            reply_fail(reply, "BAD_ARG");
            return;
        }
        if (!dom_between(value, -MAX_SAMPLE_VALUE, MAX_SAMPLE_VALUE)) {
            reply_fail(reply, "OUT_OF_RANGE");
            return;
        }
        values[count] = value;
        count++;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    asset->current.count = count;
    for (int index = 0; index < count; index++) {
        asset->current.samples[index] = values[index];
    }
    char text[MAX_LINE_LEN];
    snprintf(text, sizeof(text), "OK FEED id=%s n=%d", asset->id, count);
    reply_add(reply, text);
}

static void op_enhance(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"id", "strength"};
    if (!fields_allowed(line, allowed, 2)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *error = "";
    Asset *asset = resolve_target(reg, line, &error);
    if (asset == NULL) {
        reply_fail(reply, error);
        return;
    }
    if (asset->current.count == 0) {
        reply_fail(reply, "NO_SAMPLES");
        return;
    }
    int64_t strength = asset->intensity;
    error = number_arg(line, "strength", false, asset->intensity, &strength);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    if (!dom_between(strength, 0, MAX_STRENGTH)) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    jrn_record(asset);
    Track next;
    next.count = asset->current.count;
    for (int index = 0; index < next.count; index++) {
        int64_t current = asset->current.samples[index];
        int64_t left = index > 0 ? asset->current.samples[index - 1] : current;
        int64_t right = index + 1 < next.count ? asset->current.samples[index + 1] : current;
        int64_t diff = 2 * current - left - right;
        next.samples[index] = dom_clamp(current + dom_div(diff * strength, 100),
                                        -MAX_SAMPLE_VALUE, MAX_SAMPLE_VALUE);
    }
    asset->current = next;
    asset->intensity = strength;
    Metrics stats;
    met_evaluate(&asset->current, asset->base, asset->intensity, &stats);
    char text[MAX_LINE_LEN];
    snprintf(text, sizeof(text),
             "OK ENHANCE id=%s strength=%" PRId64 " score=%" PRId64 " mean=%" PRId64,
             asset->id, strength, stats.score, stats.mean);
    reply_add(reply, text);
}

static void op_metrics(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"id"};
    if (!fields_allowed(line, allowed, 1)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *error = "";
    Asset *asset = resolve_target(reg, line, &error);
    if (asset == NULL) {
        reply_fail(reply, error);
        return;
    }
    if (asset->current.count == 0) {
        reply_fail(reply, "NO_SAMPLES");
        return;
    }
    Metrics stats;
    met_evaluate(&asset->current, asset->base, asset->intensity, &stats);
    char text[MAX_LINE_LEN];
    met_render_metrics(asset->id, &stats, text, sizeof(text));
    reply_add(reply, text);
}

static void op_filter(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"key", "min", "max", "order", "limit"};
    if (!fields_allowed(line, allowed, 5)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *key = lex_arg(line, "key");
    if (key == NULL || (strcmp(key, "score") != 0 && strcmp(key, "mean") != 0
                        && strcmp(key, "contrast") != 0)) {
        reply_fail(reply, "BAD_ARG");
        return;
    }
    int64_t low = 0;
    int64_t high = MAX_FILTER_BOUND;
    int64_t limit = 0;
    const char *error = number_arg(line, "min", true, 0, &low);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    error = number_arg(line, "max", false, MAX_FILTER_BOUND, &high);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    if (high < low) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    const char *order = lex_arg(line, "order");
    bool descending = false;
    if (order != NULL) {
        if (strcmp(order, "desc") == 0) {
            descending = true;
        } else if (strcmp(order, "asc") != 0) {
            reply_fail(reply, "BAD_ARG");
            return;
        }
    }
    error = number_arg(line, "limit", false, 0, &limit);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    if (!dom_between(limit, 0, MAX_LIMIT)) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    Row rows[MAX_ROW_COUNT];
    int count = srch_collect(reg, key, low, high, rows);
    srch_order(rows, count, descending);
    count = srch_top_k(rows, count, limit);
    char text[MAX_LINE_LEN];
    snprintf(text, sizeof(text), "OK FILTER count=%d", count);
    reply_add(reply, text);
    for (int index = 0; index < count; index++) {
        met_render_row(rows[index].asset, &rows[index].stats, text, sizeof(text));
        reply_add(reply, text);
    }
}

static void op_rollback(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"id", "steps"};
    if (!fields_allowed(line, allowed, 2)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *error = "";
    Asset *asset = resolve_target(reg, line, &error);
    if (asset == NULL) {
        reply_fail(reply, error);
        return;
    }
    int64_t steps = 1;
    error = number_arg(line, "steps", false, 1, &steps);
    if (error[0] != '\0') {
        reply_fail(reply, error);
        return;
    }
    if (steps < 1 || steps > 16) {
        reply_fail(reply, "OUT_OF_RANGE");
        return;
    }
    if (!jrn_undo(asset, steps)) {
        reply_fail(reply, "NO_HISTORY");
        return;
    }
    Metrics stats;
    met_evaluate(&asset->current, asset->base, asset->intensity, &stats);
    char text[MAX_LINE_LEN];
    snprintf(text, sizeof(text), "OK ROLLBACK id=%s steps=%" PRId64 " score=%" PRId64,
             asset->id, steps, stats.score);
    reply_add(reply, text);
}

static void op_inspect(Registry *reg, const ParsedLine *line, Reply *reply) {
    static const char *const allowed[] = {"id"};
    if (!fields_allowed(line, allowed, 1)) {
        reply_fail(reply, "SYNTAX");
        return;
    }
    const char *error = "";
    Asset *asset = resolve_target(reg, line, &error);
    if (asset == NULL) {
        reply_fail(reply, error);
        return;
    }
    int history = jrn_depth(asset);
    const char *verdict = "NONE";
    int64_t score = 0;
    if (asset->current.count > 0) {
        Metrics stats;
        met_evaluate(&asset->current, asset->base, asset->intensity, &stats);
        verdict = dom_verdict(stats.score);
        score = stats.score;
    }
    char text[MAX_LINE_LEN];
    met_render_asset(asset, score, verdict, history, text, sizeof(text));
    reply_add(reply, text);
}

void ops_dispatch(Registry *reg, const ParsedLine *line, Reply *reply) {
    const char *command = line->command;
    if (strcmp(command, "REGISTER") == 0) {
        op_register(reg, line, reply);
    } else if (strcmp(command, "FEED") == 0) {
        op_feed(reg, line, reply);
    } else if (strcmp(command, "ENHANCE") == 0) {
        op_enhance(reg, line, reply);
    } else if (strcmp(command, "METRICS") == 0) {
        op_metrics(reg, line, reply);
    } else if (strcmp(command, "FILTER") == 0) {
        op_filter(reg, line, reply);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        op_rollback(reg, line, reply);
    } else if (strcmp(command, "INSPECT") == 0) {
        op_inspect(reg, line, reply);
    } else {
        reply_fail(reply, "UNKNOWN_CMD");
    }
}
