#include "app.h"

static void TrimUndo(Store *st) {
    if (st->undo_count >= MAX_UNDO) {
        for (int i = 0; i + 1 < st->undo_count; i += 1) {
            st->undo[i] = st->undo[i + 1];
        }
        st->undo_count -= 1;
    }
}

void PushUndoExercise(Store *st, int kind, const Exercise *ex) {
    TrimUndo(st);
    memset(&st->undo[st->undo_count], 0, sizeof(UndoEntry));
    st->undo[st->undo_count].kind = kind;
    st->undo[st->undo_count].exercise = *ex;
    st->undo_count += 1;
}

void PushUndoMember(Store *st, int kind, const Member *member, int old_budget, int old_has_budget) {
    TrimUndo(st);
    memset(&st->undo[st->undo_count], 0, sizeof(UndoEntry));
    st->undo[st->undo_count].kind = kind;
    st->undo[st->undo_count].member = *member;
    st->undo[st->undo_count].old_budget = old_budget;
    st->undo[st->undo_count].old_has_budget = old_has_budget;
    st->undo_count += 1;
}

void PushUndoSession(Store *st, int kind, const Session *session) {
    TrimUndo(st);
    memset(&st->undo[st->undo_count], 0, sizeof(UndoEntry));
    st->undo[st->undo_count].kind = kind;
    st->undo[st->undo_count].session = *session;
    st->undo_count += 1;
}

int HasUndo(const Store *st) {
    return st->undo_count > 0;
}

static int DropSession(Store *st, int index, const char *member_id) {
    if (index >= 0 && index < st->session_count) {
        if (strcmp(st->sessions[index].member, member_id) == 0) {
            for (int i = index; i + 1 < st->session_count; i += 1) {
                st->sessions[i] = st->sessions[i + 1];
            }
            st->session_count -= 1;
            return 1;
        }
    }
    for (int i = st->session_count - 1; i >= 0; i -= 1) {
        if (strcmp(st->sessions[i].member, member_id) == 0) {
            for (int j = i; j + 1 < st->session_count; j += 1) {
                st->sessions[j] = st->sessions[j + 1];
            }
            st->session_count -= 1;
            return 1;
        }
    }
    return 0;
}

static int DropSessions(Store *st, const char *member_id) {
    int kept = 0;
    int removed = 0;
    for (int i = 0; i < st->session_count; i += 1) {
        if (strcmp(st->sessions[i].member, member_id) == 0) {
            removed += 1;
        } else {
            st->sessions[kept] = st->sessions[i];
            kept += 1;
        }
    }
    st->session_count = kept;
    for (int i = 0; i < kept; i += 1) {
        st->sessions[i].index = i;
    }
    return removed;
}

static int RemoveExercise(Store *st, const char *ex_id) {
    for (int i = 0; i < st->exercise_count; i += 1) {
        if (strcmp(st->exercises[i].id, ex_id) == 0) {
            for (int j = i; j + 1 < st->exercise_count; j += 1) {
                st->exercises[j] = st->exercises[j + 1];
            }
            st->exercise_count -= 1;
            return 1;
        }
    }
    return 0;
}

static int RemoveMember(Store *st, const char *member_id) {
    for (int i = 0; i < st->member_count; i += 1) {
        if (strcmp(st->members[i].id, member_id) == 0) {
            for (int j = i; j + 1 < st->member_count; j += 1) {
                st->members[j] = st->members[j + 1];
            }
            st->member_count -= 1;
            return 1;
        }
    }
    return 0;
}

int UndoLast(Store *st) {
    UndoEntry entry;
    int kind = -1;
    if (st->undo_count == 0) {
        return -1;
    }
    entry = st->undo[st->undo_count - 1];
    st->undo_count -= 1;
    kind = entry.kind;
    if (kind == UNDO_ADD) {
        RemoveExercise(st, entry.exercise.id);
        return UNDO_ADD;
    }
    if (kind == UNDO_DEL) {
        if (st->exercise_count < MAX_EXERCISES) {
            st->exercises[st->exercise_count] = entry.exercise;
            st->exercise_count += 1;
        }
        return UNDO_DEL;
    }
    if (kind == UNDO_USER) {
        RemoveMember(st, entry.member.id);
        DropSessions(st, entry.member.id);
        return UNDO_USER;
    }
    if (kind == UNDO_AVAIL) {
        Member *member = FindMember(st, entry.member.id);
        if (member != NULL) {
            member->budget = entry.old_budget;
            member->has_budget = entry.old_has_budget;
        }
        return UNDO_AVAIL;
    }
    if (kind == UNDO_LOG) {
        DropSession(st, entry.session.index, entry.session.member);
        return UNDO_LOG;
    }
    return -1;
}
