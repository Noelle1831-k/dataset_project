#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "host", "crit"};
static const char *const FINDING_KEYS[] = {"asset", "cve", "sev", "cvss"};
static const char *const PATCH_KEYS[] = {"asset", "cve"};
static const char *const SEVERITIES[] = {"LOW", "MED", "HIGH", "CRIT"};

StatusCode ops_register(Registry *reg, Journal *jrn, const Command *cmd, Output *out) {
    if (lex_has_extra(cmd, REGISTER_KEYS, 3)) {
        return ST_SYNTAX;
    }
    char id[ID_LEN];
    char host[ID_LEN];
    if (!lex_decode_word(lex_field(cmd, "id"), 64, id, sizeof(id))) {
        return ST_BAD_ARG;
    }
    if (!lex_decode_word(lex_field(cmd, "host"), 64, host, sizeof(host))) {
        return ST_BAD_ARG;
    }
    int64_t crit = 50;
    const char *raw = lex_field(cmd, "crit");
    if (raw != NULL && !lex_decode_int(raw, &crit)) {
        return ST_BAD_ARG;
    }
    if (!lex_in_range(crit, 0, 100)) {
        return ST_RANGE;
    }
    if (reg_find(reg, id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->count >= MAX_ASSETS) {
        return ST_FULL;
    }
    Asset asset;
    dom_asset_init(&asset, id, host, crit);
    if (!reg_add(reg, &asset)) {
        dom_asset_free(&asset);
        return ST_FULL;
    }
    jrn_record_register(jrn, id);
    char line[96];
    snprintf(line, sizeof(line), "OK asset=%s crit=%" PRId64, id, crit);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_finding(Registry *reg, Journal *jrn, const Command *cmd, Output *out) {
    if (lex_has_extra(cmd, FINDING_KEYS, 4)) {
        return ST_SYNTAX;
    }
    char asset_id[ID_LEN];
    char cve[CVE_LEN];
    char sev[SEV_LEN];
    if (!lex_decode_word(lex_field(cmd, "asset"), 64, asset_id, sizeof(asset_id))) {
        return ST_BAD_ARG;
    }
    if (!lex_decode_word(lex_field(cmd, "cve"), 32, cve, sizeof(cve))) {
        return ST_BAD_ARG;
    }
    if (!lex_decode_upper(lex_field(cmd, "sev"), SEVERITIES, 4, sev, sizeof(sev))) {
        return ST_BAD_ARG;
    }
    int64_t cvss = 0;
    if (!lex_decode_int(lex_field(cmd, "cvss"), &cvss)) {
        return ST_BAD_ARG;
    }
    if (!lex_in_range(cvss, 0, 100)) {
        return ST_RANGE;
    }
    Asset *asset = reg_find(reg, asset_id);
    if (asset == NULL) {
        return ST_NOT_FOUND;
    }
    if (dom_asset_find(asset, cve) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg_count_findings(reg) >= MAX_FINDINGS) {
        return ST_FULL;
    }
    Finding probe;
    memset(&probe, 0, sizeof(probe));
    memcpy(probe.asset_id, asset_id, strlen(asset_id) + 1);
    memcpy(probe.cve, cve, strlen(cve) + 1);
    memcpy(probe.sev, sev, strlen(sev) + 1);
    probe.cvss = cvss;
    probe.open = true;
    if (!dom_asset_insert(asset, cve, sev, cvss)) {
        return ST_FULL;
    }
    jrn_record_finding(jrn, asset_id, cve);
    char line[96];
    snprintf(line, sizeof(line), "OK finding=%s risk=%" PRId64, cve, dom_finding_risk(&probe));
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_patch(Registry *reg, Journal *jrn, const Command *cmd, Output *out) {
    if (lex_has_extra(cmd, PATCH_KEYS, 2)) {
        return ST_SYNTAX;
    }
    char asset_id[ID_LEN];
    char cve[CVE_LEN];
    if (!lex_decode_word(lex_field(cmd, "asset"), 64, asset_id, sizeof(asset_id))) {
        return ST_BAD_ARG;
    }
    if (!lex_decode_word(lex_field(cmd, "cve"), 32, cve, sizeof(cve))) {
        return ST_BAD_ARG;
    }
    Asset *asset = reg_find(reg, asset_id);
    if (asset == NULL) {
        return ST_NOT_FOUND;
    }
    Finding *finding = dom_asset_find(asset, cve);
    if (finding == NULL) {
        return ST_NOT_FOUND;
    }
    if (!finding->open) {
        return ST_STATE;
    }
    finding->open = false;
    jrn_record_patch(jrn, asset_id, cve);
    char line[96];
    snprintf(line, sizeof(line), "OK closed=%s", cve);
    out_add(out, line);
    return ST_OK;
}
