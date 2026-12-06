#include "app.h"

#define VISIBLE_ALT_MIN (-90000)
#define VISIBLE_ALT_MAX 90000
#define MAG_CAP_MIN (-30000)
#define MAG_CAP_MAX 30000
#define RANK_MAX 512

int dispatch_line(const char *line, AppState *state, char *out, size_t cap);

static void render(const char *prefix, const int *ids, int n, char *out, size_t cap) {
    int i = 0;
    if (n <= 0) {
        snprintf(out, cap, "%s 0", prefix);
        return;
    }
    snprintf(out, cap, "%s %d", prefix, n);
    while (i < n) {
        size_t used = strlen(out);
        if (used + 16 >= cap) {
            break;
        }
        snprintf(out + used, cap - used, " %d", ids[i]);
        i += 1;
    }
}

static int word_ok(const char *tok) {
    char low[TOKEN_MAX];
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    lower_copy(tok, low, TOKEN_MAX);
    return is_lower_word(low, 32);
}

static int cmd_loc(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int lat = 0;
    int lon = 0;
    int utc = 0;
    const char *err = NULL;
    if (ntok != 4) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!parse_int(tokens[1], &lat) || !parse_int(tokens[2], &lon) || !parse_int(tokens[3], &utc)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    err = configure_observer(&state->observer, lat, lon, utc);
    if (err != NULL) {
        snprintf(out, cap, "ERR %s", err);
        return 1;
    }
    snprintf(out, cap, "OK LOC %d", observer_lst(&state->observer));
    return 1;
}

static int cmd_add(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int oid = 0;
    int ra = 0;
    int dec = 0;
    int mag = 0;
    char kind[TOKEN_MAX];
    Object obj;
    const char *err = NULL;
    if (ntok != 8) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!parse_int(tokens[1], &oid) || !parse_int(tokens[4], &ra) ||
        !parse_int(tokens[5], &dec) || !parse_int(tokens[6], &mag)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    if (!parse_kind(tokens[3], kind) || !word_ok(tokens[2]) || !word_ok(tokens[7])) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    if (!in_range(oid, 1, MAX_ID)) {
        snprintf(out, cap, "ERR RANGE");
        return 1;
    }
    if (!in_range(ra, 0, RA_MAX) || !in_range(dec, DEC_MIN, DEC_MAX)) {
        snprintf(out, cap, "ERR RANGE");
        return 1;
    }
    if (!in_range(mag, MAG_CAP_MIN, MAG_CAP_MAX)) {
        snprintf(out, cap, "ERR RANGE");
        return 1;
    }
    memset(&obj, 0, sizeof(Object));
    obj.id = oid;
    strncpy(obj.name, tokens[2], sizeof(obj.name) - 1);
    strncpy(obj.kind, kind, sizeof(obj.kind) - 1);
    obj.ra = ra;
    obj.dec = dec;
    obj.mag = mag;
    strncpy(obj.cons, tokens[7], sizeof(obj.cons) - 1);
    err = add_object(&state->catalog, &state->history, &obj);
    if (err != NULL) {
        snprintf(out, cap, "ERR %s", err);
        return 1;
    }
    snprintf(out, cap, "OK ADD %d", oid);
    return 1;
}

static int cmd_del(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int oid = 0;
    const char *err = NULL;
    if (ntok != 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!parse_int(tokens[1], &oid)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    err = delete_object(&state->catalog, &state->history, oid);
    if (err != NULL) {
        snprintf(out, cap, "ERR %s", err);
        return 1;
    }
    snprintf(out, cap, "OK DEL %d", oid);
    return 1;
}

static int cmd_upd(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int oid = 0;
    int has_int = 0;
    int ival = 0;
    char field[TOKEN_MAX];
    char text[TOKEN_MAX];
    char kind[TOKEN_MAX];
    const char *err = NULL;
    if (ntok != 4) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!parse_int(tokens[1], &oid)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    lower_copy(tokens[2], field, TOKEN_MAX);
    lower_copy(tokens[3], text, TOKEN_MAX);
    if (strcmp(field, "ra") == 0 || strcmp(field, "dec") == 0 || strcmp(field, "mag") == 0) {
        if (!parse_int(text, &ival)) {
            snprintf(out, cap, "ERR ARG");
            return 1;
        }
        has_int = 1;
    } else if (strcmp(field, "name") == 0 || strcmp(field, "const") == 0) {
        if (!word_ok(text)) {
            snprintf(out, cap, "ERR ARG");
            return 1;
        }
    } else if (strcmp(field, "kind") == 0) {
        if (!parse_kind(text, kind)) {
            snprintf(out, cap, "ERR ARG");
            return 1;
        }
        strncpy(text, kind, TOKEN_MAX - 1);
        text[TOKEN_MAX - 1] = '\0';
    } else {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    if (strcmp(field, "const") == 0) {
        strncpy(field, "cons", TOKEN_MAX - 1);
        field[TOKEN_MAX - 1] = '\0';
    }
    err = update_object(&state->catalog, &state->history, oid, field, text, has_int, ival);
    if (err != NULL) {
        snprintf(out, cap, "ERR %s", err);
        return 1;
    }
    snprintf(out, cap, "OK UPD %d", oid);
    return 1;
}

static int cmd_search(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int ids[MAX_OBJECTS];
    int n = 0;
    if (ntok != 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!word_ok(tokens[1])) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    n = search_catalog(&state->catalog, tokens[1], ids, MAX_OBJECTS);
    render("RESULT", ids, n, out, cap);
    return 1;
}

static int cmd_visible(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int min_alt = 0;
    int max_mag = 0;
    int ids[MAX_OBJECTS];
    int n = 0;
    if (ntok != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!parse_int(tokens[1], &min_alt) || !parse_int(tokens[2], &max_mag)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    if (!in_range(min_alt, VISIBLE_ALT_MIN, VISIBLE_ALT_MAX)) {
        snprintf(out, cap, "ERR RANGE");
        return 1;
    }
    if (!in_range(max_mag, MAG_CAP_MIN, MAG_CAP_MAX)) {
        snprintf(out, cap, "ERR RANGE");
        return 1;
    }
    n = visible_catalog(&state->catalog, &state->observer, min_alt, max_mag, ids, MAX_OBJECTS);
    render("VISIBLE", ids, n, out, cap);
    return 1;
}

static int cmd_rank(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    int k = 0;
    int ids[MAX_OBJECTS];
    int n = 0;
    if (ntok != 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!parse_int(tokens[1], &k)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    if (!in_range(k, 0, RANK_MAX)) {
        snprintf(out, cap, "ERR RANGE");
        return 1;
    }
    n = rank_catalog(&state->catalog, k, ids, MAX_OBJECTS);
    render("RANK", ids, n, out, cap);
    return 1;
}

static int cmd_stats(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    (void)tokens;
    if (ntok != 1) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    stats_line(&state->catalog, out, cap);
    return 1;
}

static int cmd_undo(char tokens[][TOKEN_MAX], int ntok, AppState *state, char *out, size_t cap) {
    (void)tokens;
    if (ntok != 1) {
        snprintf(out, cap, "ERR SYNTAX");
        return 1;
    }
    if (!history_undo(&state->history, &state->catalog)) {
        snprintf(out, cap, "ERR NO_UNDO");
        return 1;
    }
    snprintf(out, cap, "OK UNDO");
    return 1;
}

int dispatch_line(const char *line, AppState *state, char *out, size_t cap) {
    char tokens[MAX_TOKENS][TOKEN_MAX];
    char cmd[TOKEN_MAX];
    int ntok = split_tokens(line, tokens, MAX_TOKENS);
    if (ntok == 0) {
        return 0;
    }
    lower_copy(tokens[0], cmd, TOKEN_MAX);
    if (strcmp(cmd, "quit") == 0) {
        return 2;
    }
    if (strcmp(cmd, "loc") == 0) {
        return cmd_loc(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "add") == 0) {
        return cmd_add(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "del") == 0) {
        return cmd_del(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "upd") == 0) {
        return cmd_upd(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "search") == 0) {
        return cmd_search(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "visible") == 0) {
        return cmd_visible(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "rank") == 0) {
        return cmd_rank(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "stats") == 0) {
        return cmd_stats(tokens, ntok, state, out, cap);
    }
    if (strcmp(cmd, "undo") == 0) {
        return cmd_undo(tokens, ntok, state, out, cap);
    }
    snprintf(out, cap, "ERR UNKNOWN");
    return 1;
}

int main(void) {
    AppState state;
    char line[LINE_MAX];
    char out[1024];
    catalog_init(&state.catalog);
    observer_init(&state.observer);
    history_init(&state.history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int result = dispatch_line(line, &state, out, sizeof(out));
        if (result == 0) {
            continue;
        }
        if (result == 2) {
            break;
        }
        printf("%s\n", out);
    }
    return 0;
}
