#include "common.h"

static const char *const ROLE_VALUES[] = {ROLE_STUDENT, ROLE_PRO};
static const char *const ACTION_VALUES[] = {"request", "accept", "decline"};

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static StatusCode ops_commit(OperationEngine *engine, const char *label) {
    Snapshot snapshot;
    StatusCode status = reg_snapshot(engine->registry, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, &snapshot, label);
    if (status != ST_OK) {
        snap_free(&snapshot);
    }
    return status;
}

StatusCode ops_register(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *required[] = {"id", "name", "role", "field", "city"};
    const char *optional[] = {"yoe", "capacity"};
    const char *raw_id;
    const char *raw_name;
    const char *raw_role;
    const char *raw_field;
    const char *raw_city;
    const char *raw_yoe;
    const char *raw_capacity;
    char uid[SB_ID_CAP], name[SB_NAME_CAP], role[8], field[SB_TOKEN_CAP], city[SB_TOKEN_CAP];
    char role_value[8];
    int64_t yoe = 0;
    int64_t capacity = 0;
    StatusCode status;
    Profile profile;
    status = lex_require_keys(line, required, 5, optional, 2);
    if (status != ST_OK) return status;
    raw_id = lex_arg(line, "id");
    raw_name = lex_arg(line, "name");
    raw_role = lex_arg(line, "role");
    raw_field = lex_arg(line, "field");
    raw_city = lex_arg(line, "city");
    status = lex_decode_word(raw_id, 16, uid, sizeof(uid));
    if (status != ST_OK) return status;
    status = lex_decode_word(raw_name, 24, name, sizeof(name));
    if (status != ST_OK) return status;
    status = lex_decode_enum(raw_role, ROLE_VALUES, 2, role_value, sizeof(role_value));
    if (status != ST_OK) return status;
    status = lex_decode_word(raw_field, 16, field, sizeof(field));
    if (status != ST_OK) return status;
    status = lex_decode_word(raw_city, 16, city, sizeof(city));
    if (status != ST_OK) return status;
    snprintf(role, sizeof(role), "%s", role_value);
    raw_yoe = lex_arg(line, "yoe");
    raw_capacity = lex_arg(line, "capacity");
    if (strcmp(role, ROLE_PRO) == 0) {
        status = lex_parse_int(raw_yoe == NULL ? "0" : raw_yoe, 0, SB_MAX_YOE, &yoe);
        if (status != ST_OK) return status;
        status = lex_parse_int(raw_capacity == NULL ? "1" : raw_capacity,
                               0, SB_MAX_CAPACITY, &capacity);
        if (status != ST_OK) return status;
    } else {
        if (raw_yoe != NULL) {
            status = lex_parse_int(raw_yoe, 0, 0, &yoe);
            if (status != ST_OK) return status;
        }
        if (raw_capacity != NULL) {
            status = lex_parse_int(raw_capacity, 0, 0, &capacity);
            if (status != ST_OK) return status;
        }
    }
    if (reg_find_user(engine->registry, uid) != NULL) return ST_EXISTS;
    if (engine->registry->user_count >= SB_MAX_USERS) return ST_RANGE;
    status = dom_build_profile(uid, name, role, field, city, yoe, capacity, &profile);
    if (status != ST_OK) return status;
    status = ops_commit(engine, "REGISTER");
    if (status != ST_OK) return status;
    status = reg_add_user(engine->registry, &profile);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK REGISTER id=%s role=%s yoe=%" PRId64 " capacity=%" PRId64,
             uid, role, yoe, capacity);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *required[] = {"id"};
    const char *optional[] = {"field", "city", "yoe", "capacity"};
    char uid[SB_ID_CAP];
    char text[SB_TOKEN_CAP];
    Profile *current;
    Profile candidate;
    StatusCode status = lex_require_keys(line, required, 1, optional, 4);
    if (status != ST_OK) return status;
    status = lex_decode_word(lex_arg(line, "id"), 16, uid, sizeof(uid));
    if (status != ST_OK) return status;
    current = reg_find_user(engine->registry, uid);
    if (current == NULL) return ST_NOT_FOUND;
    if (lex_arg(line, "field") == NULL && lex_arg(line, "city") == NULL &&
        lex_arg(line, "yoe") == NULL && lex_arg(line, "capacity") == NULL) {
        return ST_BAD_ARG;
    }
    candidate = *current;
    if (lex_arg(line, "field") != NULL) {
        status = lex_decode_word(lex_arg(line, "field"), 16, text, sizeof(text));
        if (status != ST_OK) return status;
        snprintf(candidate.field, sizeof(candidate.field), "%s", text);
    }
    if (lex_arg(line, "city") != NULL) {
        status = lex_decode_word(lex_arg(line, "city"), 16, text, sizeof(text));
        if (status != ST_OK) return status;
        snprintf(candidate.city, sizeof(candidate.city), "%s", text);
    }
    if (lex_arg(line, "yoe") != NULL) {
        status = lex_parse_int(lex_arg(line, "yoe"), 0, SB_MAX_YOE, &candidate.yoe);
        if (status != ST_OK) return status;
    }
    if (lex_arg(line, "capacity") != NULL) {
        status = lex_parse_int(lex_arg(line, "capacity"), 0, SB_MAX_CAPACITY,
                               &candidate.capacity);
        if (status != ST_OK) return status;
    }
    if (strcmp(candidate.role, ROLE_STUDENT) == 0 &&
        (candidate.yoe != 0 || candidate.capacity != 0)) {
        return ST_BAD_ARG;
    }
    status = ops_commit(engine, "UPDATE");
    if (status != ST_OK) return status;
    status = reg_replace_user(engine->registry, &candidate);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK UPDATE id=%s field=%s city=%s yoe=%" PRId64
             " capacity=%" PRId64, uid, candidate.field, candidate.city,
             candidate.yoe, candidate.capacity);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *required[] = {"id"};
    char uid[SB_ID_CAP];
    int dropped;
    StatusCode status = lex_require_keys(line, required, 1, NULL, 0);
    if (status != ST_OK) return status;
    status = lex_decode_word(lex_arg(line, "id"), 16, uid, sizeof(uid));
    if (status != ST_OK) return status;
    if (reg_find_user(engine->registry, uid) == NULL) return ST_NOT_FOUND;
    status = ops_commit(engine, "REMOVE");
    if (status != ST_OK) return status;
    dropped = reg_remove_user(engine->registry, uid);
    snprintf(out, cap, "OK REMOVE id=%s requests=%d", uid, dropped);
    return ST_OK;
}

static StatusCode ops_request_mentor(OperationEngine *engine, const ParsedLine *line,
                                     char *out, size_t cap) {
    char mentor_id[SB_ID_CAP], mentee_id[SB_ID_CAP], rid[SB_ID_CAP];
    Profile *mentor;
    Profile *mentee;
    Request request;
    StatusCode status;
    status = lex_decode_word(lex_arg(line, "mentor"), 16, mentor_id, sizeof(mentor_id));
    if (status != ST_OK) return status;
    status = lex_decode_word(lex_arg(line, "mentee"), 16, mentee_id, sizeof(mentee_id));
    if (status != ST_OK) return status;
    mentor = reg_find_user(engine->registry, mentor_id);
    mentee = reg_find_user(engine->registry, mentee_id);
    if (mentor == NULL || mentee == NULL) return ST_NOT_FOUND;
    if (strcmp(mentor->role, ROLE_PRO) != 0 ||
        strcmp(mentee->role, ROLE_STUDENT) != 0) {
        return ST_BAD_ARG;
    }
    if (!mentor->active || !mentee->active) return ST_STATE;
    if (reg_pair_request(engine->registry, mentor_id, mentee_id) != NULL) return ST_EXISTS;
    if (reg_accepted_for(engine->registry, mentor_id) >= mentor->capacity) return ST_CAPACITY;
    if (engine->registry->request_count >= SB_MAX_REQUESTS) return ST_RANGE;
    reg_next_request_id(engine->registry, rid, sizeof(rid));
    status = ops_commit(engine, "REQUEST");
    if (status != ST_OK) return status;
    dom_build_request(rid, mentor_id, mentee_id, &request);
    status = reg_add_request(engine->registry, &request);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK REQUEST rid=%s status=pending mentor=%s mentee=%s",
             rid, mentor_id, mentee_id);
    return ST_OK;
}

static StatusCode ops_resolve_mentor(OperationEngine *engine, const ParsedLine *line,
                                     const char *action, char *out, size_t cap) {
    char rid[SB_ID_CAP];
    Request *request;
    Profile *mentor;
    Profile *mentee;
    const char *status_text;
    StatusCode status;
    status = lex_decode_word(lex_arg(line, "req"), 16, rid, sizeof(rid));
    if (status != ST_OK) return status;
    request = reg_find_request(engine->registry, rid);
    if (request == NULL) return ST_NOT_FOUND;
    if (strcmp(request->status, REQUEST_PENDING) != 0) return ST_STATE;
    mentor = reg_find_user(engine->registry, request->mentor);
    mentee = reg_find_user(engine->registry, request->mentee);
    if (mentor == NULL || mentee == NULL) return ST_STATE;
    status_text = REQUEST_DECLINED;
    if (strcmp(action, "accept") == 0) {
        if (!mentor->active || !mentee->active) return ST_STATE;
        if (reg_accepted_for(engine->registry, mentor->id) >= mentor->capacity) {
            return ST_CAPACITY;
        }
        status_text = REQUEST_ACCEPTED;
    }
    status = ops_commit(engine, "RESOLVE");
    if (status != ST_OK) return status;
    snprintf(request->status, sizeof(request->status), "%s", status_text);
    snprintf(out, cap, "OK RESOLVE rid=%s status=%s mentor=%s mentee=%s",
             rid, status_text, request->mentor, request->mentee);
    return ST_OK;
}

StatusCode ops_mentor(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *required[] = {"action"};
    const char *optional[] = {"mentor", "mentee", "req"};
    const char *request_required[] = {"action", "mentor", "mentee"};
    const char *resolve_required[] = {"action", "req"};
    char action[16];
    StatusCode status = lex_require_keys(line, required, 1, optional, 3);
    if (status != ST_OK) return status;
    status = lex_decode_enum(lex_arg(line, "action"), ACTION_VALUES, 3,
                             action, sizeof(action));
    if (status != ST_OK) return status;
    if (strcmp(action, "request") == 0) {
        status = lex_require_keys(line, request_required, 3, NULL, 0);
        if (status != ST_OK) return status;
        return ops_request_mentor(engine, line, out, cap);
    }
    status = lex_require_keys(line, resolve_required, 2, NULL, 0);
    if (status != ST_OK) return status;
    return ops_resolve_mentor(engine, line, action, out, cap);
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap) {
    const char *required[] = {"steps"};
    int64_t steps;
    Snapshot snapshot;
    StatusCode status = lex_require_keys(line, required, 1, NULL, 0);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_arg(line, "steps"), 1, 100000, &steps);
    if (status != ST_OK) return status;
    if (jrn_size(engine->journal) == 0) return ST_EMPTY;
    if (!jrn_can_rewind(engine->journal, steps)) return ST_RANGE;
    status = jrn_rewind(engine->journal, steps, &snapshot);
    if (status != ST_OK) return status;
    reg_restore(engine->registry, &snapshot);
    snap_free(&snapshot);
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " users=%d requests=%d",
             steps, engine->registry->user_count, engine->registry->request_count);
    return ST_OK;
}
