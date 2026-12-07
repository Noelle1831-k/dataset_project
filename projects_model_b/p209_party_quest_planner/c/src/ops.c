#include "common.h"

void ops_result_ok(OpResult *out)
{
    memset(out, 0, sizeof(*out));
    out->ok = true;
    out->code[0] = '\0';
    out->line_count = 0;
}

void ops_result_error(OpResult *out, const char *code)
{
    memset(out, 0, sizeof(*out));
    out->ok = false;
    strncpy(out->code, code, sizeof(out->code) - 1);
    out->code[sizeof(out->code) - 1] = '\0';
}

void ops_add_line(OpResult *out, const char *line)
{
    if (out->line_count >= MAX_OP_LINES) {
        return;
    }
    strncpy(out->lines[out->line_count], line, LINE_CAP - 1);
    out->lines[out->line_count][LINE_CAP - 1] = '\0';
    out->line_count += 1;
}

void ops_init(Engine *engine)
{
    dom_reset(&engine->state);
    jrn_reset(&engine->journal, &engine->state);
}

void ops_init_party(Engine *engine, const char *party, int capacity, OpResult *out)
{
    char note[NOTE_CAP];
    char line[LINE_CAP];
    if (engine->state.initialized) {
        ops_result_error(out, "DUP_INIT");
        return;
    }
    engine->state.initialized = true;
    strcpy(engine->state.party, party);
    engine->state.capacity = capacity;
    engine->state.tick = 0;
    snprintf(note, sizeof(note), "party=%s capacity=%d", party, capacity);
    jrn_record(&engine->journal, &engine->state, "INIT", note);
    ops_result_ok(out);
    snprintf(line, sizeof(line), "OK INIT party=%s capacity=%d", party, capacity);
    ops_add_line(out, line);
}

void ops_register_member(Engine *engine, const char *id, const char *name,
                         const char *role, OpResult *out)
{
    char note[NOTE_CAP];
    char line[LINE_CAP];
    if (!engine->state.initialized) {
        ops_result_error(out, "NOT_INIT");
        return;
    }
    if (reg_member(&engine->state, id) != NULL) {
        ops_result_error(out, "DUP_ID");
        return;
    }
    if (engine->state.member_count >= engine->state.capacity) {
        ops_result_error(out, "CAPACITY");
        return;
    }
    if (!dom_add_member(&engine->state, id, name, role, engine->state.next_slot)) {
        ops_result_error(out, "CAPACITY");
        return;
    }
    snprintf(note, sizeof(note), "member=%s role=%s", id, role);
    jrn_record(&engine->journal, &engine->state, "REGISTER", note);
    ops_result_ok(out);
    snprintf(line, sizeof(line), "OK REGISTER member=%s name=%s role=%s slot=%d",
             id, name, role, engine->state.members[engine->state.member_count - 1].slot);
    ops_add_line(out, line);
}

void ops_create_quest(Engine *engine, const char *id, const char *title,
                      int difficulty, int64_t reward, OpResult *out)
{
    Quest *quest;
    char note[NOTE_CAP];
    char line[LINE_CAP];
    if (!engine->state.initialized) {
        ops_result_error(out, "NOT_INIT");
        return;
    }
    if (reg_quest(&engine->state, id) != NULL) {
        ops_result_error(out, "DUP_ID");
        return;
    }
    if (!dom_add_quest(&engine->state, id, title, difficulty, reward)) {
        ops_result_error(out, "CAPACITY");
        return;
    }
    quest = &engine->state.quests[engine->state.quest_count - 1];
    snprintf(note, sizeof(note), "quest=%s difficulty=%d", id, difficulty);
    jrn_record(&engine->journal, &engine->state, "QUEST", note);
    ops_result_ok(out);
    snprintf(line, sizeof(line),
             "OK QUEST quest=%s difficulty=%d required=%" PRId64 " reward=%" PRId64,
             id, difficulty, quest->required, reward);
    ops_add_line(out, line);
}

void ops_assign_member(Engine *engine, const char *quest_id,
                       const char *member_id, OpResult *out)
{
    Quest *quest;
    char note[NOTE_CAP];
    char line[LINE_CAP];
    int i;
    if (!engine->state.initialized) {
        ops_result_error(out, "NOT_INIT");
        return;
    }
    quest = reg_quest(&engine->state, quest_id);
    if (quest == NULL || reg_member(&engine->state, member_id) == NULL) {
        ops_result_error(out, "NOT_FOUND");
        return;
    }
    if (strcmp(quest->status, "done") == 0) {
        ops_result_error(out, "QUEST_STATE");
        return;
    }
    for (i = 0; i < quest->team_count; i += 1) {
        if (strcmp(quest->team[i], member_id) == 0) {
            ops_result_error(out, "DUP_ASSIGN");
            return;
        }
    }
    if (quest->team_count >= MAX_TEAM) {
        ops_result_error(out, "TEAM_FULL");
        return;
    }
    strcpy(quest->team[quest->team_count], member_id);
    quest->team_count += 1;
    strcpy(quest->status, "active");
    snprintf(note, sizeof(note), "quest=%s member=%s", quest_id, member_id);
    jrn_record(&engine->journal, &engine->state, "ASSIGN", note);
    ops_result_ok(out);
    snprintf(line, sizeof(line), "OK ASSIGN quest=%s member=%s team=%d state=%s",
             quest_id, member_id, quest->team_count, quest->status);
    ops_add_line(out, line);
}

void ops_advance_quest(Engine *engine, const char *quest_id, int64_t points,
                       OpResult *out)
{
    Quest *quest = reg_quest(&engine->state, quest_id);
    char note[NOTE_CAP];
    char line[LINE_CAP];
    const char *roles[MAX_TEAM];
    int role_count = 0;
    int thresholds[4] = {25, 50, 75, 100};
    int64_t effective;
    int64_t before;
    int64_t after;
    int i;
    int t;
    if (quest == NULL) {
        ops_result_error(out, "NOT_FOUND");
        return;
    }
    if (strcmp(quest->status, "active") != 0) {
        ops_result_error(out, "QUEST_STATE");
        return;
    }
    for (i = 0; i < quest->team_count; i += 1) {
        Member *member = reg_member(&engine->state, quest->team[i]);
        bool seen = false;
        int j;
        if (member == NULL) {
            continue;
        }
        for (j = 0; j < role_count; j += 1) {
            if (strcmp(roles[j], member->role) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            roles[role_count] = member->role;
            role_count += 1;
        }
    }
    effective = points + (int64_t)quest->team_count * 3 + (int64_t)role_count * 2;
    before = dom_quest_pct(quest);
    quest->progress += effective;
    if (quest->progress > quest->required) {
        quest->progress = quest->required;
    }
    after = dom_quest_pct(quest);
    if (quest->progress >= quest->required) {
        strcpy(quest->status, "done");
        for (i = 0; i < quest->team_count; i += 1) {
            Member *member = reg_member(&engine->state, quest->team[i]);
            if (member != NULL) {
                member->points += quest->reward;
                member->completed += 1;
            }
        }
    }
    engine->state.tick += 1;
    ops_result_ok(out);
    snprintf(line, sizeof(line),
             "OK ADVANCE quest=%s applied=%" PRId64 " progress=%" PRId64 "/%" PRId64
             " state=%s tick=%" PRId64,
             quest_id, effective, quest->progress, quest->required,
             quest->status, engine->state.tick);
    ops_add_line(out, line);
    for (t = 0; t < 4; t += 1) {
        if (before < thresholds[t] && thresholds[t] <= after) {
            snprintf(line, sizeof(line), "ALERT quest=%s threshold=%d",
                     quest_id, thresholds[t]);
            ops_add_line(out, line);
        }
    }
    snprintf(note, sizeof(note), "quest=%s applied=%" PRId64 " state=%s",
             quest_id, effective, quest->status);
    jrn_record(&engine->journal, &engine->state, "ADVANCE", note);
}

void ops_rollback(Engine *engine, int steps, OpResult *out)
{
    State restored;
    char error[24];
    char line[LINE_CAP];
    if (!jrn_rollback(&engine->journal, steps, &restored, error)) {
        ops_result_error(out, error);
        return;
    }
    engine->state = restored;
    ops_result_ok(out);
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%d tick=%" PRId64,
             steps, engine->state.tick);
    ops_add_line(out, line);
}
