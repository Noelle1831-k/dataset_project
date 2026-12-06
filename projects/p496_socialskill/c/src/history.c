#include "app.h"

void push_undo(UndoStack *stack, int kind, const char *uid, int prev) {
    if (stack->count >= MAX_UNDO) {
        for (int i = 1; i < stack->count; i++) {
            stack->items[i - 1] = stack->items[i];
        }
        stack->count -= 1;
    }
    UndoEntry *entry = &stack->items[stack->count];
    memset(entry, 0, sizeof(UndoEntry));
    entry->kind = kind;
    copy_text(entry->uid, uid, MAX_IDENT + 1);
    entry->prev = prev;
    stack->count += 1;
}

static void revert_log(State *st) {
    LogRecord rec;
    if (!drop_last_log(st, &rec)) {
        return;
    }
    User *user = find_user(st, rec.uid);
    if (user == NULL) {
        return;
    }
    user->attempts -= 1;
    user->points -= rec.awarded;
    user->score_sum -= rec.score;
    SkillSlot *slot = &user->skills[rec.skill];
    slot->attempts -= 1;
    slot->points -= (int)rec.awarded;
    slot->score_sum -= rec.score;
    user->best = recompute_best(st, rec.uid);
}

int undo_last(State *st, UndoStack *stack) {
    if (stack->count == 0) {
        return UNDO_NONE;
    }
    stack->count -= 1;
    UndoEntry entry = stack->items[stack->count];
    if (entry.kind == UNDO_USER) {
        drop_last_user(st);
    } else if (entry.kind == UNDO_EXERCISE) {
        drop_last_exercise(st);
    } else if (entry.kind == UNDO_LOG) {
        revert_log(st);
    } else if (entry.kind == UNDO_GOAL) {
        User *user = find_user(st, entry.uid);
        if (user != NULL) {
            user->goal = entry.prev;
        }
    }
    return entry.kind;
}
