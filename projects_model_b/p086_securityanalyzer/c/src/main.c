#include "common.h"

static const char *status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_STATE: return "STATE";
        case ST_FULL: return "FULL";
        default: return "OK";
    }
}

static bool ci_equal(const char *left, const char *right) {
    while (*left && *right) {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return false;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

static StatusCode cmd_filter(Registry *reg, const Command *cmd, Output *out) {
    static const char *const keys[] = {"sev", "asset", "status", "cvss_min"};
    static const char *const severities[] = {"LOW", "MED", "HIGH", "CRIT"};
    if (lex_has_extra(cmd, keys, 4)) {
        return ST_SYNTAX;
    }
    Query query;
    memset(&query, 0, sizeof(query));
    query.status = -1;
    const char *raw = lex_field(cmd, "sev");
    if (raw != NULL && !lex_decode_upper(raw, severities, 4, query.sev, sizeof(query.sev))) {
        return ST_BAD_ARG;
    }
    raw = lex_field(cmd, "asset");
    if (raw != NULL) {
        if (!lex_decode_word(raw, 64, query.asset_id, sizeof(query.asset_id))) {
            return ST_BAD_ARG;
        }
        if (reg_find(reg, query.asset_id) == NULL) {
            return ST_NOT_FOUND;
        }
    }
    raw = lex_field(cmd, "status");
    if (raw != NULL) {
        if (ci_equal(raw, "open")) {
            query.status = 0;
        } else if (ci_equal(raw, "closed")) {
            query.status = 1;
        } else {
            return ST_BAD_ARG;
        }
    }
    raw = lex_field(cmd, "cvss_min");
    if (raw != NULL) {
        if (!lex_decode_int(raw, &query.cvss_min)) {
            return ST_BAD_ARG;
        }
        if (!lex_in_range(query.cvss_min, 0, 100)) {
            return ST_RANGE;
        }
        query.has_cvss = true;
    }
    Finding *rows = NULL;
    int count = srch_filter(reg, &query, &rows);
    if (count == 0) {
        out_add(out, "NONE");
        return ST_OK;
    }
    for (int i = 0; i < count; i++) {
        char line[LINE_LEN];
        met_format_finding(&rows[i], line, sizeof(line));
        out_add(out, line);
    }
    int64_t opened = 0;
    int64_t risk_sum = 0;
    srch_totals(rows, count, &opened, &risk_sum);
    char summary[LINE_LEN];
    snprintf(summary, sizeof(summary), "FILTER count=%d open=%" PRId64 " risk=%" PRId64,
             count, opened, risk_sum);
    out_add(out, summary);
    free(rows);
    return ST_OK;
}

static int cmp_asset_ptr(const void *left, const void *right) {
    const Asset *a = *(const Asset *const *)left;
    const Asset *b = *(const Asset *const *)right;
    return strcmp(a->id, b->id);
}

static StatusCode cmd_report(Registry *reg, const Command *cmd, Output *out) {
    static const char *const keys[] = {"asset"};
    if (lex_has_extra(cmd, keys, 1)) {
        return ST_SYNTAX;
    }
    const char *raw = lex_field(cmd, "asset");
    if (raw == NULL) {
        Asset **ordered = NULL;
        if (reg->count > 0) {
            ordered = malloc(sizeof(Asset *) * (size_t)reg->count);
        }
        if (ordered != NULL) {
            for (int i = 0; i < reg->count; i++) {
                ordered[i] = &reg->assets[i];
            }
            qsort(ordered, (size_t)reg->count, sizeof(Asset *), cmp_asset_ptr);
            for (int i = 0; i < reg->count; i++) {
                char line[LINE_LEN];
                met_format_asset(ordered[i], line, sizeof(line));
                out_add(out, line);
            }
            free(ordered);
        }
        char summary[LINE_LEN];
        snprintf(summary, sizeof(summary),
                 "SUMMARY assets=%d findings=%d open=%d total_risk=%" PRId64, reg_count_assets(reg),
                 reg_count_findings(reg), reg_count_open(reg), reg_total_risk(reg));
        out_add(out, summary);
        return ST_OK;
    }
    char asset_id[ID_LEN];
    if (!lex_decode_word(raw, 64, asset_id, sizeof(asset_id))) {
        return ST_BAD_ARG;
    }
    Asset *asset = reg_find(reg, asset_id);
    if (asset == NULL) {
        return ST_NOT_FOUND;
    }
    char line[LINE_LEN];
    met_format_asset(asset, line, sizeof(line));
    out_add(out, line);
    for (int i = 0; i < asset->count; i++) {
        met_format_finding(&asset->findings[i], line, sizeof(line));
        out_add(out, line);
    }
    int64_t opened = 0;
    int64_t risk_sum = 0;
    for (int i = 0; i < asset->count; i++) {
        if (asset->findings[i].open) {
            opened++;
            risk_sum += dom_finding_risk(&asset->findings[i]);
        }
    }
    snprintf(line, sizeof(line), "SUMMARY findings=%d open=%" PRId64 " risk=%" PRId64, asset->count,
             opened, risk_sum);
    out_add(out, line);
    return ST_OK;
}

static StatusCode cmd_leaderboard(Registry *reg, const Command *cmd, Output *out) {
    static const char *const keys[] = {"n"};
    if (lex_has_extra(cmd, keys, 1)) {
        return ST_SYNTAX;
    }
    int64_t limit = 5;
    const char *raw = lex_field(cmd, "n");
    if (raw != NULL) {
        if (!lex_decode_int(raw, &limit)) {
            return ST_BAD_ARG;
        }
        if (!lex_in_range(limit, 1, 100)) {
            return ST_RANGE;
        }
    }
    RankRef *ranks = NULL;
    int count = 0;
    srch_leaderboard(reg, limit, &ranks, &count);
    int64_t *values = NULL;
    if (count > 0) {
        values = malloc(sizeof(int64_t) * (size_t)count);
    }
    for (int i = 0; i < count; i++) {
        char line[LINE_LEN];
        snprintf(line, sizeof(line),
                 "RANK pos=%d id=%s host=%s risk=%" PRId64 " open=%" PRId64 " posture=%" PRId64,
                 i + 1, ranks[i].asset->id, ranks[i].asset->host, ranks[i].risk, ranks[i].open,
                 dom_asset_posture(ranks[i].asset));
        out_add(out, line);
        if (values != NULL) {
            values[i] = ranks[i].risk;
        }
    }
    Stats stats;
    met_summarise(values, count, &stats);
    char line[LINE_LEN];
    met_format_stats(&stats, line, sizeof(line));
    out_add(out, line);
    free(values);
    free(ranks);
    return ST_OK;
}

static StatusCode cmd_rollback(Registry *reg, Journal *jrn, const Command *cmd, Output *out) {
    static const char *const keys[] = {"n"};
    if (lex_has_extra(cmd, keys, 1)) {
        return ST_SYNTAX;
    }
    int64_t count = 1;
    const char *raw = lex_field(cmd, "n");
    if (raw != NULL) {
        if (!lex_decode_int(raw, &count)) {
            return ST_BAD_ARG;
        }
        if (!lex_in_range(count, 1, 1000)) {
            return ST_RANGE;
        }
    }
    int available = jrn_size(jrn);
    if (available == 0) {
        return ST_EMPTY;
    }
    if (count > available) {
        return ST_RANGE;
    }
    int done = jrn_rollback(jrn, reg, (int)count);
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "ROLLBACK undone=%d remaining=%d", done, jrn_size(jrn));
    out_add(out, line);
    return ST_OK;
}

static void handle_line(Registry *reg, Journal *jrn, const char *line, Output *out, bool *stop,
                        StatusCode *status) {
    Command cmd;
    *stop = false;
    int parsed = lex_parse(line, &cmd);
    if (parsed <= 0) {
        *status = ST_SYNTAX;
        return;
    }
    if (strcmp(cmd.command, "EXIT") == 0 || strcmp(cmd.command, "QUIT") == 0) {
        if (cmd.field_count != 0) {
            *status = ST_SYNTAX;
            return;
        }
        *status = ST_OK;
        *stop = true;
        return;
    }
    if (strcmp(cmd.command, "REGISTER") == 0) {
        *status = ops_register(reg, jrn, &cmd, out);
    } else if (strcmp(cmd.command, "FINDING") == 0) {
        *status = ops_finding(reg, jrn, &cmd, out);
    } else if (strcmp(cmd.command, "PATCH") == 0) {
        *status = ops_patch(reg, jrn, &cmd, out);
    } else if (strcmp(cmd.command, "FILTER") == 0) {
        *status = cmd_filter(reg, &cmd, out);
    } else if (strcmp(cmd.command, "REPORT") == 0) {
        *status = cmd_report(reg, &cmd, out);
    } else if (strcmp(cmd.command, "LEADERBOARD") == 0) {
        *status = cmd_leaderboard(reg, &cmd, out);
    } else if (strcmp(cmd.command, "ROLLBACK") == 0) {
        *status = cmd_rollback(reg, jrn, &cmd, out);
    } else {
        *status = ST_SYNTAX;
    }
}

int main(void) {
    Registry reg;
    Journal jrn;
    reg_init(&reg);
    jrn_init(&jrn);
    char line[LINE_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = line;
        while (*text && isspace((unsigned char)*text)) {
            text++;
        }
        char *end = text + strlen(text);
        while (end > text && isspace((unsigned char)end[-1])) {
            end--;
        }
        *end = '\0';
        if (*text == '\0') {
            continue;
        }
        Output out;
        out_init(&out);
        bool stop = false;
        StatusCode status = ST_OK;
        handle_line(&reg, &jrn, text, &out, &stop, &status);
        if (status == ST_OK) {
            for (int i = 0; i < out.count; i++) {
                printf("%s\n", out.items[i]);
            }
        } else {
            printf("ERR %s\n", status_name(status));
        }
        out_free(&out);
        if (stop) {
            break;
        }
    }
    reg_free(&reg);
    jrn_free(&jrn);
    return 0;
}
