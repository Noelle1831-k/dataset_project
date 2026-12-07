#include "common.h"

static StatusCode ops_identity(const Command *cmd, char id[17]) {
    StatusCode status = lex_arg_text(cmd, "id", id, 17);
    if (status != ST_OK || !lex_valid_id(id)) return ST_BAD_ARG;
    return ST_OK;
}

static StatusCode ops_lower(const char *raw, char *out, size_t cap) {
    if (strlen(raw) >= cap) return ST_BAD_ARG;
    for (size_t i = 0; raw[i] != '\0'; ++i) {
        out[i] = (char)tolower((unsigned char)raw[i]);
    }
    out[strlen(raw)] = '\0';
    return ST_OK;
}

StatusCode ops_load(Registry *reg, Journal *journal, const Command *cmd) {
    char id[17], name[33];
    Photo fresh;
    StatusCode status = ops_identity(cmd, id);
    if (status != ST_OK) return status;
    status = lex_arg_text(cmd, "name", name, sizeof(name));
    if (status != ST_OK || !lex_valid_name(name)) return ST_BAD_ARG;
    Photo *before = reg_find(reg, id);
    if (before == NULL && reg_size(reg) >= MAX_PHOTOS) return ST_LIMIT;
    jrn_record(journal, id, before);
    dom_init_photo(&fresh, id, name);
    status = reg_put(reg, &fresh);
    if (status != ST_OK) return status;
    printf("OK LOAD id=%s name=%s\n", id, name);
    return ST_OK;
}

StatusCode ops_pixel(Registry *reg, Journal *journal, const Command *cmd) {
    char id[17], code[7];
    Photo *photo;
    int64_t amount;
    StatusCode status = ops_identity(cmd, id);
    if (status != ST_OK) return status;
    status = reg_require(reg, id, &photo);
    if (status != ST_OK) return status;
    status = lex_parse_hex(lex_arg(cmd, "hex"), code);
    if (status != ST_OK) return status;
    status = lex_arg_int(cmd, "count", 1, 100000, true, 1, &amount);
    if (status != ST_OK) return status;
    if (dom_color_index(photo, code) < 0 && photo->ncolors >= MAX_COLORS) return ST_LIMIT;
    if (photo->total + amount > INT64_C(1000000000)) return ST_LIMIT;
    jrn_record(journal, id, photo);
    dom_add_samples(photo, code, amount);
    const char *alert = photo->ncolors >= MAX_COLORS ? "capacity" : "none";
    printf("OK PIXEL id=%s hex=#%s added=%" PRId64 " total=%" PRId64
           " colors=%d alert=%s\n",
           id, code, amount, photo->total, photo->ncolors, alert);
    return ST_OK;
}

StatusCode ops_generate(Registry *reg, const Command *cmd) {
    char id[17], mode[16];
    const char *raw;
    Photo *photo;
    int64_t top;
    ColorRow rows[MAX_COLORS];
    StatusCode status = ops_identity(cmd, id);
    if (status != ST_OK) return status;
    status = reg_require(reg, id, &photo);
    if (status != ST_OK) return status;
    status = lex_arg_int(cmd, "top", 1, 32, true, 5, &top);
    if (status != ST_OK) return status;
    raw = lex_arg(cmd, "mode");
    if (raw == NULL) strcpy(mode, "dominant");
    else {
        status = ops_lower(raw, mode, sizeof(mode));
        if (status != ST_OK) return status;
    }
    if (!dom_valid_mode(mode)) return ST_BAD_ARG;
    if (photo->ncolors == 0) return ST_EMPTY;
    int count = srch_top_colors(photo, (int)top, rows);
    met_print_palette(photo, rows, count, mode);
    return ST_OK;
}

StatusCode ops_filter(Registry *reg, const Command *cmd) {
    char id[17], order[16];
    const char *raw;
    Photo *photo;
    int64_t low, high, top;
    FilterResult result;
    StatusCode status = ops_identity(cmd, id);
    if (status != ST_OK) return status;
    status = reg_require(reg, id, &photo);
    if (status != ST_OK) return status;
    status = lex_arg_int(cmd, "min_lum", 0, 255, true, 0, &low);
    if (status != ST_OK) return status;
    status = lex_arg_int(cmd, "max_lum", 0, 255, true, 255, &high);
    if (status != ST_OK || low > high) return ST_BAD_ARG;
    raw = lex_arg(cmd, "sort");
    if (raw == NULL) strcpy(order, "hex");
    else {
        status = ops_lower(raw, order, sizeof(order));
        if (status != ST_OK) return status;
    }
    if (strcmp(order, "count") && strcmp(order, "lum") &&
        strcmp(order, "hue") && strcmp(order, "hex")) return ST_BAD_ARG;
    status = lex_arg_int(cmd, "top", 1, 64, true, 10, &top);
    if (status != ST_OK) return status;
    srch_filter(photo, (int)low, (int)high, order, (int)top, &result);
    met_print_filter(photo, &result, order);
    return ST_OK;
}

StatusCode ops_inspect(Registry *reg, const Command *cmd) {
    char id[17];
    Photo *photo;
    StatusCode status = ops_identity(cmd, id);
    if (status != ST_OK) return status;
    status = reg_require(reg, id, &photo);
    if (status != ST_OK) return status;
    met_print_inspect(photo);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Command *cmd) {
    char id[17];
    int64_t steps;
    int applied, remaining;
    StatusCode status = ops_identity(cmd, id);
    if (status != ST_OK) return status;
    status = lex_arg_int(cmd, "steps", 1, 64, true, 1, &steps);
    if (status != ST_OK) return status;
    if (jrn_pending(journal, id) == 0) return ST_EMPTY;
    status = jrn_rollback(journal, id, (int)steps, reg, &applied, &remaining);
    if (status != ST_OK) return status;
    const char *active = reg_find(reg, id) != NULL ? "yes" : "no";
    printf("OK ROLLBACK id=%s applied=%d remaining=%d active=%s\n",
           id, applied, remaining, active);
    return ST_OK;
}

StatusCode ops_leaderboard(Registry *reg, const Command *cmd) {
    int64_t top;
    RankRow rows[MAX_PHOTOS];
    StatusCode status = lex_arg_int(cmd, "top", 1, 64, true, 5, &top);
    if (status != ST_OK) return status;
    int count = srch_leaderboard(reg, (int)top, rows);
    met_print_leaderboard(rows, count);
    return ST_OK;
}
