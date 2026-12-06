#include "app.h"

void InitStore(Store *st) {
    st->exercise_count = 0;
    st->member_count = 0;
    st->session_count = 0;
    st->undo_count = 0;
    st->sequence = 0;
}

Exercise MakeExercise(Store *st, const char *id, const char *name, int muscle,
                      int equip, int minutes, int intensity) {
    Exercise record;
    memset(&record, 0, sizeof(record));
    CopyStr(record.id, sizeof(record.id), id);
    CopyStr(record.name, sizeof(record.name), name);
    record.muscle = muscle;
    record.equip = equip;
    record.minutes = minutes;
    record.intensity = intensity;
    st->sequence += 1;
    record.seq = st->sequence;
    return record;
}

Member MakeMember(Store *st, const char *id, const char *name, int goal,
                  int level, unsigned equip_mask) {
    Member record;
    memset(&record, 0, sizeof(record));
    CopyStr(record.id, sizeof(record.id), id);
    CopyStr(record.name, sizeof(record.name), name);
    record.goal = goal;
    record.level = level;
    record.equip_mask = equip_mask;
    record.budget = 0;
    record.has_budget = 0;
    st->sequence += 1;
    record.seq = st->sequence;
    return record;
}

Exercise *FindExercise(Store *st, const char *id) {
    for (int i = 0; i < st->exercise_count; i += 1) {
        if (strcmp(st->exercises[i].id, id) == 0) {
            return &st->exercises[i];
        }
    }
    return NULL;
}

Member *FindMember(Store *st, const char *id) {
    for (int i = 0; i < st->member_count; i += 1) {
        if (strcmp(st->members[i].id, id) == 0) {
            return &st->members[i];
        }
    }
    return NULL;
}

int CountReferences(const Store *st, const char *ex_id) {
    int total = 0;
    for (int i = 0; i < st->session_count; i += 1) {
        if (strcmp(st->sessions[i].exercise, ex_id) == 0) {
            total += 1;
        }
    }
    return total;
}

int ExerciseCount(const Store *st) {
    return st->exercise_count;
}

int MemberCount(const Store *st) {
    return st->member_count;
}
