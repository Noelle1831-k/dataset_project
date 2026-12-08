#include "common.h"

static Result ops_fail(StatusCode status, const char *code, const char *detail) {
    Result result;
    result.ok = false;
    result.status = status;
    snprintf(result.line, sizeof(result.line), "ERR %s %s", code, detail);
    return result;
}

static Result ops_pass(const char *line) {
    Result result;
    result.ok = true;
    result.status = ST_OK;
    snprintf(result.line, sizeof(result.line), "%s", line);
    return result;
}

static int64_t ops_abs_diff(int64_t left, int64_t right) {
    return left >= right ? left - right : right - left;
}

Result ops_register(OpEngine *eng, const ParsedLine *line) {
    static const char *const keys[] = {"cid", "role", "power", "synergy", "tier"};
    const char *extra = NULL;
    char detail[96];
    if (!lex_check_keys(line, keys, 5, &extra)) {
        snprintf(detail, sizeof(detail), "key=%s", extra);
        return ops_fail(ST_BAD_ARG, "SYNTAX", detail);
    }
    const char *cid = lex_arg(line, "cid");
    if (!lex_valid_id(cid)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "cid");
    }
    char role[ROLE_BUF];
    if (!lex_role_arg(line, role, sizeof(role))) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "role");
    }
    int64_t power = 0;
    if (!lex_int_arg(line, "power", &power) || !dom_stat_in_range(power)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "power");
    }
    int64_t synergy = 0;
    if (!lex_int_arg(line, "synergy", &synergy) || !dom_stat_in_range(synergy)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "synergy");
    }
    int64_t tier = 0;
    if (!lex_int_arg(line, "tier", &tier) || !dom_tier_in_range(tier)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "tier");
    }
    if (reg_find_char(eng->reg, cid) != NULL) {
        snprintf(detail, sizeof(detail), "cid=%s", cid);
        return ops_fail(ST_BAD_ARG, "DUP_ID", detail);
    }
    if (eng->reg->char_count >= MAX_CHARS && reg_slot_for(eng->reg, cid) < 0) {
        return ops_fail(ST_BAD_ARG, "FULL", "roster");
    }
    Character ch;
    if (!dom_build_character(cid, role, power, synergy, tier, &ch)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "record");
    }
    jrn_record(eng->journal, eng->reg);
    reg_add_char(eng->reg, &ch);
    char output[RESULT_BUF];
    snprintf(output, sizeof(output), "OK REGISTER cid=%s role=%s total=%d", cid, role, reg_count_chars(eng->reg));
    return ops_pass(output);
}

Result ops_update(OpEngine *eng, const ParsedLine *line) {
    static const char *const keys[] = {"cid", "field", "value"};
    const char *extra = NULL;
    char detail[96];
    if (!lex_check_keys(line, keys, 3, &extra)) {
        snprintf(detail, sizeof(detail), "key=%s", extra);
        return ops_fail(ST_BAD_ARG, "SYNTAX", detail);
    }
    const char *cid = lex_arg(line, "cid");
    if (!lex_valid_id(cid)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "cid");
    }
    const char *field = lex_arg(line, "field");
    if (field == NULL) {
        field = "-";
    }
    if (strcmp(field, "power") != 0 && strcmp(field, "synergy") != 0 && strcmp(field, "tier") != 0) {
        snprintf(detail, sizeof(detail), "field=%s", field);
        return ops_fail(ST_BAD_ARG, "BAD_FIELD", detail);
    }
    int64_t value = 0;
    if (!lex_int_arg(line, "value", &value)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "value");
    }
    if (strcmp(field, "tier") == 0) {
        if (!dom_tier_in_range(value)) {
            return ops_fail(ST_BAD_ARG, "BAD_ARG", "tier_range");
        }
    } else if (!dom_stat_in_range(value)) {
        snprintf(detail, sizeof(detail), "%s_range", field);
        return ops_fail(ST_BAD_ARG, "BAD_ARG", detail);
    }
    Character *ch = reg_find_char(eng->reg, cid);
    if (ch == NULL) {
        snprintf(detail, sizeof(detail), "cid=%s", cid);
        return ops_fail(ST_NOT_FOUND, "NOT_FOUND", detail);
    }
    jrn_record(eng->journal, eng->reg);
    if (strcmp(field, "power") == 0) {
        ch->power = value;
    } else if (strcmp(field, "synergy") == 0) {
        ch->synergy = value;
    } else {
        ch->tier = value;
    }
    char output[RESULT_BUF];
    snprintf(output, sizeof(output), "OK UPDATE cid=%s field=%s value=%" PRId64, cid, field, value);
    return ops_pass(output);
}

Result ops_remove(OpEngine *eng, const ParsedLine *line) {
    static const char *const keys[] = {"cid"};
    const char *extra = NULL;
    char detail[96];
    if (!lex_check_keys(line, keys, 1, &extra)) {
        snprintf(detail, sizeof(detail), "key=%s", extra);
        return ops_fail(ST_BAD_ARG, "SYNTAX", detail);
    }
    const char *cid = lex_arg(line, "cid");
    if (!lex_valid_id(cid)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "cid");
    }
    if (reg_find_char(eng->reg, cid) == NULL) {
        snprintf(detail, sizeof(detail), "cid=%s", cid);
        return ops_fail(ST_NOT_FOUND, "NOT_FOUND", detail);
    }
    jrn_record(eng->journal, eng->reg);
    int touched = reg_drop_char(eng->reg, cid);
    char output[RESULT_BUF];
    snprintf(output, sizeof(output), "OK REMOVE cid=%s parties_touched=%d total=%d", cid, touched,
             reg_count_chars(eng->reg));
    return ops_pass(output);
}

Result ops_form(OpEngine *eng, const ParsedLine *line) {
    static const char *const keys[] = {"pid", "members"};
    const char *extra = NULL;
    char detail[96];
    if (!lex_check_keys(line, keys, 2, &extra)) {
        snprintf(detail, sizeof(detail), "key=%s", extra);
        return ops_fail(ST_BAD_ARG, "SYNTAX", detail);
    }
    const char *pid = lex_arg(line, "pid");
    if (!lex_valid_id(pid)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "pid");
    }
    char *blob = (char *)lex_arg(line, "members");
    if (blob == NULL || blob[0] == '\0') {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "members");
    }
    char *parts[MAX_MEMBERS + 1];
    int part_count = 0;
    parts[part_count] = blob;
    part_count += 1;
    for (char *cursor = blob; *cursor != '\0'; ++cursor) {
        if (*cursor != ',') {
            continue;
        }
        *cursor = '\0';
        if (part_count < MAX_MEMBERS + 1) {
            parts[part_count] = cursor + 1;
            part_count += 1;
        }
    }
    for (int i = 0; i < part_count; ++i) {
        if (!lex_valid_id(parts[i])) {
            snprintf(detail, sizeof(detail), "member=%s", parts[i]);
            return ops_fail(ST_BAD_ARG, "BAD_ARG", detail);
        }
    }
    if (part_count < 1 || part_count > MAX_MEMBERS) {
        snprintf(detail, sizeof(detail), "members=%d", part_count);
        return ops_fail(ST_BAD_ARG, "RANGE", detail);
    }
    for (int i = 0; i < part_count; ++i) {
        for (int j = 0; j < i; ++j) {
            if (strcmp(parts[i], parts[j]) == 0) {
                snprintf(detail, sizeof(detail), "cid=%s", parts[i]);
                return ops_fail(ST_BAD_ARG, "DUP_MEMBER", detail);
            }
        }
        if (reg_find_char(eng->reg, parts[i]) == NULL) {
            snprintf(detail, sizeof(detail), "cid=%s", parts[i]);
            return ops_fail(ST_NOT_FOUND, "BAD_MEMBER", detail);
        }
    }
    if (reg_find_party(eng->reg, pid) != NULL) {
        snprintf(detail, sizeof(detail), "pid=%s", pid);
        return ops_fail(ST_BAD_ARG, "DUP_PARTY", detail);
    }
    if (eng->reg->party_count >= MAX_PARTIES) {
        return ops_fail(ST_BAD_ARG, "FULL", "parties");
    }
    char members[MAX_MEMBERS][ID_BUF];
    for (int i = 0; i < part_count; ++i) {
        snprintf(members[i], sizeof(members[i]), "%s", parts[i]);
    }
    Party party;
    if (!dom_build_party(pid, members, part_count, &party)) {
        return ops_fail(ST_BAD_ARG, "BAD_ARG", "party");
    }
    jrn_record(eng->journal, eng->reg);
    reg_add_party(eng->reg, &party);
    char output[RESULT_BUF];
    snprintf(output, sizeof(output), "OK FORM pid=%s members=%d", pid, part_count);
    return ops_pass(output);
}

Entry ops_score(const Party *party, const Character *members, int count) {
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.pid, sizeof(entry.pid), "%s", party->pid);
    entry.members = (int64_t)count;
    int64_t total_power = 0;
    int64_t total_sync = 0;
    for (int i = 0; i < count; ++i) {
        total_power += members[i].power;
        total_sync += members[i].synergy;
    }
    entry.avg_power = total_power / entry.members;
    entry.avg_sync = total_sync / entry.members;
    int64_t roles = 0;
    for (int i = 0; i < count; ++i) {
        bool known = false;
        for (int j = 0; j < i; ++j) {
            if (strcmp(members[i].role, members[j].role) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            ++roles;
        }
    }
    entry.roles = roles;
    int64_t harmony = 0;
    for (int i = 0; i < count; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (ops_abs_diff(members[i].synergy, members[j].synergy) <= 200) {
                ++harmony;
            }
        }
    }
    entry.harmony = harmony;
    entry.score = entry.avg_power * 2 + entry.avg_sync + entry.roles * 150 + entry.harmony * 40;
    return entry;
}

void ops_alerts(const Entry *entry, char *buf, size_t cap) {
    bool low_power = entry->avg_power < 300;
    bool imbalance = entry->roles < 3;
    bool no_synergy = entry->harmony == 0 && entry->members >= 2;
    if (!low_power && !imbalance && !no_synergy) {
        snprintf(buf, cap, "NONE");
        return;
    }
    char tags[64];
    tags[0] = '\0';
    if (low_power) {
        snprintf(tags + strlen(tags), sizeof(tags) - strlen(tags), "LOW_POWER");
    }
    if (imbalance) {
        snprintf(tags + strlen(tags), sizeof(tags) - strlen(tags), "%sROLE_IMBALANCE", tags[0] ? "+" : "");
    }
    if (no_synergy) {
        snprintf(tags + strlen(tags), sizeof(tags) - strlen(tags), "%sNO_SYNERGY", tags[0] ? "+" : "");
    }
    snprintf(buf, cap, "%s", tags);
}

void ops_render_eval(const Entry *entry, char *buf, size_t cap) {
    char alerts[64];
    ops_alerts(entry, alerts, sizeof(alerts));
    snprintf(buf, cap,
             "OK EVAL pid=%s score=%" PRId64 " avg_power=%" PRId64 " avg_sync=%" PRId64
             " roles=%" PRId64 " harmony=%" PRId64 " members=%" PRId64 " alerts=%s",
             entry->pid, entry->score, entry->avg_power, entry->avg_sync, entry->roles,
             entry->harmony, entry->members, alerts);
}
