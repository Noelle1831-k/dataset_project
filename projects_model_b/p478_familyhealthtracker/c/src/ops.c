#include "common.h"

static void set_error(char *out, size_t cap, const char *code)
{
    snprintf(out, cap, "%s", code);
}

static bool record_state(OperationEngine *engine, const char *label)
{
    Snapshot snapshot;
    reg_snapshot(engine->registry, &snapshot);
    return jrn_record(engine->journal, label, &snapshot);
}

void ops_register(OperationEngine *engine, const ArgList *args, char *out, size_t cap)
{
    static const char *required[] = {"id", "name", "age", "role", "weight", "height", NULL};
    static const char *optional[] = {"goal", NULL};
    if (!lex_exact(args, required, optional)) {
        set_error(out, cap, "ERR SYNTAX");
        return;
    }
    const char *id = lex_get(args, "id");
    const char *name = lex_get(args, "name");
    const char *age_text = lex_get(args, "age");
    const char *role_text = lex_get(args, "role");
    const char *weight_text = lex_get(args, "weight");
    const char *height_text = lex_get(args, "height");
    const char *goal_text = lex_get(args, "goal");
    int age, height, goal = 8000;
    int64_t weight10;
    int role;
    if (!lex_valid_id(id) || !lex_valid_name(name) ||
        !lex_parse_int(age_text, 0, 120, &age) ||
        (role = dom_role_from_text(role_text)) < 0 ||
        !lex_parse_decimal10(weight_text, 100, 5000, &weight10) ||
        !lex_parse_int(height_text, 30, 250, &height) ||
        (goal_text != NULL && !lex_parse_int(goal_text, 0, 50000, &goal))) {
        set_error(out, cap, "ERR BAD_ARG");
        return;
    }
    if (reg_find(engine->registry, id) != NULL) {
        set_error(out, cap, "ERR DUPLICATE");
        return;
    }
    if (reg_member_count(engine->registry) >= MAX_MEMBERS) {
        set_error(out, cap, "ERR FULL");
        return;
    }
    if (!record_state(engine, "REGISTER")) {
        set_error(out, cap, "ERR FULL");
        return;
    }
    Member member;
    memset(&member, 0, sizeof(member));
    snprintf(member.id, sizeof(member.id), "%s", id);
    snprintf(member.name, sizeof(member.name), "%s", name);
    member.age = age;
    member.role = role;
    member.weight10 = weight10;
    member.height_cm = height;
    member.goal = goal;
    member.bp_sys = -1;
    member.bp_dia = -1;
    member.steps = -1;
    reg_add(engine->registry, &member);
    snprintf(out, cap, "OK REGISTERED id=%s role=%s", id, role_text);
}

void ops_update(OperationEngine *engine, const ArgList *args, char *out, size_t cap)
{
    static const char *required[] = {"id", "field", "value", NULL};
    if (!lex_exact(args, required, NULL)) {
        set_error(out, cap, "ERR SYNTAX");
        return;
    }
    Member *member = reg_find(engine->registry, lex_get(args, "id"));
    if (member == NULL) {
        set_error(out, cap, "ERR NOT_FOUND");
        return;
    }
    const char *field = lex_get(args, "field");
    const char *text = lex_get(args, "value");
    int role = -1;
    int height = 0;
    int64_t number = 0;
    bool valid = false;
    if (strcmp(field, "name") == 0) {
        valid = lex_valid_name(text);
    } else if (strcmp(field, "role") == 0) {
        role = dom_role_from_text(text);
        valid = role >= 0;
    } else if (strcmp(field, "weight") == 0) {
        valid = lex_parse_decimal10(text, 100, 5000, &number);
    } else if (strcmp(field, "height") == 0) {
        valid = lex_parse_int(text, 30, 250, &height);
        number = height;
    } else if (strcmp(field, "goal") == 0) {
        valid = lex_parse_int(text, 0, 50000, &height);
        number = height;
    }
    if (!valid) {
        set_error(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!record_state(engine, "UPDATE")) {
        set_error(out, cap, "ERR FULL");
        return;
    }
    if (strcmp(field, "name") == 0) {
        snprintf(member->name, sizeof(member->name), "%s", text);
    } else if (strcmp(field, "role") == 0) {
        member->role = role;
    } else if (strcmp(field, "weight") == 0) {
        member->weight10 = number;
    } else if (strcmp(field, "height") == 0) {
        member->height_cm = (int)number;
    } else {
        member->goal = number;
    }
    snprintf(out, cap, "OK UPDATED id=%s field=%s", member->id, field);
}

void ops_remove(OperationEngine *engine, const ArgList *args, char *out, size_t cap)
{
    static const char *required[] = {"id", NULL};
    if (!lex_exact(args, required, NULL)) {
        set_error(out, cap, "ERR SYNTAX");
        return;
    }
    Member *member = reg_find(engine->registry, lex_get(args, "id"));
    if (member == NULL) {
        set_error(out, cap, "ERR NOT_FOUND");
        return;
    }
    if (!record_state(engine, "REMOVE")) {
        set_error(out, cap, "ERR FULL");
        return;
    }
    char id[17];
    snprintf(id, sizeof(id), "%s", member->id);
    reg_remove(engine->registry, id);
    snprintf(out, cap, "OK REMOVED id=%s", id);
}

static bool log_value(const char *metric, const char *text, int64_t *parsed)
{
    int integer_value = 0;
    if (strcmp(metric, "weight") == 0) {
        return lex_parse_decimal10(text, 100, 5000, parsed);
    }
    if (strcmp(metric, "height") == 0) {
        if (!lex_parse_int(text, 30, 250, &integer_value)) return false;
    } else if (strcmp(metric, "steps") == 0) {
        if (!lex_parse_int(text, 0, 50000, &integer_value)) return false;
    } else if (strcmp(metric, "bp_sys") == 0) {
        if (!lex_parse_int(text, 50, 250, &integer_value)) return false;
    } else if (strcmp(metric, "bp_dia") == 0) {
        if (!lex_parse_int(text, 30, 150, &integer_value)) return false;
    } else {
        return false;
    }
    *parsed = integer_value;
    return true;
}

void ops_log(OperationEngine *engine, const ArgList *args, char *out, size_t cap)
{
    static const char *required[] = {"id", "metric", "value", "day", NULL};
    if (!lex_exact(args, required, NULL)) {
        set_error(out, cap, "ERR SYNTAX");
        return;
    }
    Member *member = reg_find(engine->registry, lex_get(args, "id"));
    if (member == NULL) {
        set_error(out, cap, "ERR NOT_FOUND");
        return;
    }
    const char *metric = lex_get(args, "metric");
    const char *text = lex_get(args, "value");
    int day = 0;
    int64_t parsed = 0;
    if (!lex_parse_int(lex_get(args, "day"), 1, 365, &day) ||
        !log_value(metric, text, &parsed)) {
        set_error(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!record_state(engine, "LOG")) {
        set_error(out, cap, "ERR FULL");
        return;
    }
    if (strcmp(metric, "weight") == 0) {
        member->weight10 = parsed;
    } else if (strcmp(metric, "height") == 0) {
        member->height_cm = (int)parsed;
    } else if (strcmp(metric, "steps") == 0) {
        member->steps = (int)parsed;
    } else if (strcmp(metric, "bp_sys") == 0) {
        member->bp_sys = (int)parsed;
    } else {
        member->bp_dia = (int)parsed;
    }
    member->logs++;
    snprintf(out, cap, "OK LOG id=%s metric=%s value=%s day=%d",
             member->id, metric, text, day);
}

void ops_schedule(OperationEngine *engine, const ArgList *args, char *out, size_t cap)
{
    static const char *required[] = {"id", "kind", "day", "title", NULL};
    if (!lex_exact(args, required, NULL)) {
        set_error(out, cap, "ERR SYNTAX");
        return;
    }
    Member *member = reg_find(engine->registry, lex_get(args, "id"));
    if (member == NULL) {
        set_error(out, cap, "ERR NOT_FOUND");
        return;
    }
    const char *kind = lex_get(args, "kind");
    const char *title = lex_get(args, "title");
    int day = 0;
    if ((strcmp(kind, "appt") != 0 && strcmp(kind, "med") != 0) ||
        !lex_valid_name(title) || !lex_parse_int(lex_get(args, "day"), 1, 365, &day)) {
        set_error(out, cap, "ERR BAD_ARG");
        return;
    }
    Appointment existing[MAX_APPOINTMENTS];
    int count = reg_appointments_for(engine->registry, member->id, existing, MAX_APPOINTMENTS);
    for (int i = 0; i < count; i++) {
        if (strcmp(existing[i].kind, kind) == 0 && existing[i].day == day &&
            strcmp(existing[i].title, title) == 0) {
            set_error(out, cap, "ERR DUPLICATE");
            return;
        }
    }
    if (!record_state(engine, "SCHEDULE")) {
        set_error(out, cap, "ERR FULL");
        return;
    }
    Appointment row = reg_schedule(engine->registry, member->id, kind, day, title);
    snprintf(out, cap, "OK SCHEDULED seq=%d id=%s kind=%s day=%d title=%s",
             row.seq, member->id, kind, day, title);
}

void ops_rollback(OperationEngine *engine, const ArgList *args, char *out, size_t cap)
{
    static const char *required[] = {"steps", NULL};
    if (!lex_exact(args, required, NULL)) {
        set_error(out, cap, "ERR SYNTAX");
        return;
    }
    int steps = 0;
    if (!lex_parse_int(lex_get(args, "steps"), 1, 64, &steps)) {
        set_error(out, cap, "ERR BAD_ARG");
        return;
    }
    char label[16];
    Snapshot *restored = NULL;
    if (!jrn_undo(engine->journal, steps, label, &restored)) {
        set_error(out, cap, "ERR EMPTY");
        return;
    }
    reg_restore(engine->registry, restored);
    free(restored);
    snprintf(out, cap, "OK ROLLBACK steps=%d label=%s members=%d",
             steps, label, reg_member_count(engine->registry));
}
