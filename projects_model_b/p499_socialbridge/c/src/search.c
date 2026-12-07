#include "common.h"

typedef struct {
    Profile profile;
    int64_t accepted;
    int64_t declined;
    int64_t score;
} SearchRow;

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const SearchRow *left = left_ptr;
    const SearchRow *right = right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->profile.yoe != right->profile.yoe) {
        return left->profile.yoe > right->profile.yoe ? -1 : 1;
    }
    return strcmp(left->profile.id, right->profile.id);
}

void srch_run(const Registry *registry, const ParsedLine *line, OutputBlock *out) {
    const char *required[] = {NULL};
    const char *optional[] = {"role", "field", "city", "minyoe", "top"};
    const char *roles[] = {ROLE_STUDENT, ROLE_PRO};
    StatusCode status;
    char role[8];
    char field[SB_TOKEN_CAP] = "";
    char city[SB_TOKEN_CAP] = "";
    bool has_field = lex_arg(line, "field") != NULL;
    bool has_city = lex_arg(line, "city") != NULL;
    int64_t minimum_yoe = 0;
    int64_t top = 5;
    SearchRow matched[SB_MAX_USERS];
    int matched_count = 0;
    int visible_count;
    int64_t scores[SB_MAX_USERS];
    int64_t yoe[SB_MAX_USERS];
    out->count = 0;
    status = lex_require_keys(line, required, 0, optional, 5);
    if (status != ST_OK) {
        snprintf(out->lines[0], SB_OUT_CAP, "ERR %s", lex_status_name(status));
        out->count = 1;
        return;
    }
    status = lex_decode_enum(lex_arg(line, "role") == NULL ? ROLE_PRO : lex_arg(line, "role"),
                             roles, 2, role, sizeof(role));
    if (status != ST_OK) {
        snprintf(out->lines[0], SB_OUT_CAP, "ERR %s", lex_status_name(status));
        out->count = 1;
        return;
    }
    if (has_field) {
        status = lex_decode_word(lex_arg(line, "field"), 16, field, sizeof(field));
    }
    if (status == ST_OK && has_city) {
        status = lex_decode_word(lex_arg(line, "city"), 16, city, sizeof(city));
    }
    if (status == ST_OK) {
        status = lex_parse_int(lex_arg(line, "minyoe") == NULL ? "0" : lex_arg(line, "minyoe"),
                               0, SB_MAX_YOE, &minimum_yoe);
    }
    if (status == ST_OK) {
        status = lex_parse_int(lex_arg(line, "top") == NULL ? "5" : lex_arg(line, "top"),
                               1, 20, &top);
    }
    if (status != ST_OK) {
        snprintf(out->lines[0], SB_OUT_CAP, "ERR %s", lex_status_name(status));
        out->count = 1;
        return;
    }
    for (int i = 0; i < registry->user_count; ++i) {
        const Profile *profile = &registry->users[i];
        int64_t accepted;
        int64_t declined;
        if (!profile->active || strcmp(profile->role, role) != 0) continue;
        if (has_field && strcmp(profile->field, field) != 0) continue;
        if (has_city && strcmp(profile->city, city) != 0) continue;
        if (profile->yoe < minimum_yoe) continue;
        accepted = reg_accepted_for(registry, profile->id);
        declined = reg_declined_for(registry, profile->id);
        matched[matched_count].profile = *profile;
        matched[matched_count].accepted = accepted;
        matched[matched_count].declined = declined;
        matched[matched_count].score = dom_profile_score(profile, accepted, declined);
        matched_count += 1;
    }
    qsort(matched, (size_t)matched_count, sizeof(SearchRow), srch_compare);
    visible_count = matched_count;
    if (visible_count > (int)top) {
        visible_count = (int)top;
    }
    for (int i = 0; i < visible_count; ++i) {
        char row[SB_OUT_CAP];
        dom_profile_row(&matched[i].profile, matched[i].accepted, matched[i].declined,
                        row, sizeof(row));
        snprintf(out->lines[out->count], SB_OUT_CAP, "ROW %s", row);
        out->count += 1;
        scores[i] = matched[i].score;
        yoe[i] = matched[i].profile.yoe;
    }
    met_search_summary(matched_count, visible_count, scores, visible_count,
                       yoe, visible_count, out->lines[out->count], SB_OUT_CAP);
    out->count += 1;
}
