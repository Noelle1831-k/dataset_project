#include "app.h"

void CmdAdd(Store *st, Tokens *toks) {
    int minutes = 0;
    int intensity = 0;
    if (toks->count != 7) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!IsToken(toks->item[1], ID_LIMIT)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!IsToken(toks->item[2], NAME_LIMIT)) {
        printf("ERR BAD_NAME\n");
        return;
    }
    if (!ParseInt(toks->item[5], &minutes) || !ParseInt(toks->item[6], &intensity)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (ParseChoice(toks->item[3], MUSCLES, 5) < 0) {
        printf("ERR BAD_MUSCLE\n");
        return;
    }
    if (ParseChoice(toks->item[4], EQUIPS, 4) < 0) {
        printf("ERR BAD_EQUIP\n");
        return;
    }
    if (!InRange(minutes, 5, 90) || !InRange(intensity, 1, 5)) {
        printf("ERR RANGE\n");
        return;
    }
    if (FindExercise(st, toks->item[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (st->exercise_count >= MAX_EXERCISES) {
        printf("ERR FULL\n");
        return;
    }
    st->exercises[st->exercise_count] = MakeExercise(
        st, toks->item[1], toks->item[2],
        ParseChoice(toks->item[3], MUSCLES, 5),
        ParseChoice(toks->item[4], EQUIPS, 4), minutes, intensity);
    st->exercise_count += 1;
    PushUndoExercise(st, UNDO_ADD, &st->exercises[st->exercise_count - 1]);
    printf("OK ADD %s\n", toks->item[1]);
}

void CmdDel(Store *st, Tokens *toks) {
    int slot = -1;
    Exercise copy;
    if (toks->count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!IsToken(toks->item[1], ID_LIMIT)) {
        printf("ERR BAD_ID\n");
        return;
    }
    for (int i = 0; i < st->exercise_count; i += 1) {
        if (strcmp(st->exercises[i].id, toks->item[1]) == 0) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        printf("ERR NO_EXERCISE\n");
        return;
    }
    if (CountReferences(st, toks->item[1]) > 0) {
        printf("ERR IN_USE\n");
        return;
    }
    copy = st->exercises[slot];
    for (int i = slot; i + 1 < st->exercise_count; i += 1) {
        st->exercises[i] = st->exercises[i + 1];
    }
    st->exercise_count -= 1;
    PushUndoExercise(st, UNDO_DEL, &copy);
    printf("OK DEL %s\n", toks->item[1]);
}

void CmdUser(Store *st, Tokens *toks) {
    int level = 0;
    unsigned mask = 0;
    if (toks->count != 6) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!IsToken(toks->item[1], ID_LIMIT)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!IsToken(toks->item[2], NAME_LIMIT)) {
        printf("ERR BAD_NAME\n");
        return;
    }
    if (ParseChoice(toks->item[3], GOALS, 4) < 0) {
        printf("ERR BAD_GOAL\n");
        return;
    }
    if (!ParseInt(toks->item[4], &level)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!InRange(level, 1, 5)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!ParseEquipList(toks->item[5], &mask)) {
        printf("ERR BAD_EQUIP\n");
        return;
    }
    if (FindMember(st, toks->item[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (st->member_count >= MAX_MEMBERS) {
        printf("ERR FULL\n");
        return;
    }
    st->members[st->member_count] = MakeMember(
        st, toks->item[1], toks->item[2],
        ParseChoice(toks->item[3], GOALS, 4), level, mask);
    st->member_count += 1;
    PushUndoMember(st, UNDO_USER, &st->members[st->member_count - 1], 0, 0);
    printf("OK USER %s\n", toks->item[1]);
}

void CmdAvail(Store *st, Tokens *toks) {
    int minutes = 0;
    Member *member = NULL;
    int old_budget = 0;
    int old_has = 0;
    if (toks->count != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!IsToken(toks->item[1], ID_LIMIT)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!ParseInt(toks->item[2], &minutes)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!InRange(minutes, 5, 240)) {
        printf("ERR RANGE\n");
        return;
    }
    member = FindMember(st, toks->item[1]);
    if (member == NULL) {
        printf("ERR NO_MEMBER\n");
        return;
    }
    old_budget = member->budget;
    old_has = member->has_budget;
    member->budget = minutes;
    member->has_budget = 1;
    PushUndoMember(st, UNDO_AVAIL, member, old_budget, old_has);
    printf("OK AVAIL %s %d\n", toks->item[1], minutes);
}

void CmdLog(Store *st, Tokens *toks) {
    int minutes = 0;
    int rpe = 0;
    Session session;
    if (toks->count != 5) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!IsToken(toks->item[1], ID_LIMIT) || !IsToken(toks->item[2], ID_LIMIT)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!ParseInt(toks->item[3], &minutes) || !ParseInt(toks->item[4], &rpe)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!InRange(minutes, 1, 180) || !InRange(rpe, 1, 10)) {
        printf("ERR RANGE\n");
        return;
    }
    if (FindMember(st, toks->item[1]) == NULL) {
        printf("ERR NO_MEMBER\n");
        return;
    }
    if (FindExercise(st, toks->item[2]) == NULL) {
        printf("ERR NO_EXERCISE\n");
        return;
    }
    if (st->session_count >= MAX_SESSIONS) {
        printf("ERR FULL\n");
        return;
    }
    memset(&session, 0, sizeof(session));
    CopyStr(session.member, sizeof(session.member), toks->item[1]);
    CopyStr(session.exercise, sizeof(session.exercise), toks->item[2]);
    session.minutes = minutes;
    session.rpe = rpe;
    session.index = st->session_count;
    st->sessions[st->session_count] = session;
    st->session_count += 1;
    PushUndoSession(st, UNDO_LOG, &session);
    printf("OK LOG %s %s\n", toks->item[1], toks->item[2]);
}
