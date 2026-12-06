#include "app.hpp"

void record_undo(std::vector<UndoEntry> &stack, int kind,
                 const std::string &uid, int prev) {
    UndoEntry entry;
    entry.kind = kind;
    entry.uid = uid;
    entry.prev = prev;
    stack.push_back(entry);
    if (static_cast<int>(stack.size()) > MAX_UNDO) {
        stack.erase(stack.begin());
    }
}

static bool revert_log(State &st, const std::string &uid) {
    LogRecord rec;
    if (!drop_last_log(st, rec)) {
        return false;
    }
    User *user = find_user(st, uid);
    if (user == NULL) {
        return true;
    }
    user->attempts -= 1;
    user->points -= rec.awarded;
    user->score_sum -= rec.score;
    SkillSlot &slot = user->skills[rec.skill];
    slot.attempts -= 1;
    slot.points -= static_cast<int>(rec.awarded);
    slot.score_sum -= rec.score;
    user->best = recompute_best(st, uid);
    return true;
}

int undo_last(State &st, std::vector<UndoEntry> &stack) {
    if (stack.size() == 0) {
        return UNDO_NONE;
    }
    UndoEntry entry = stack.back();
    stack.pop_back();
    if (entry.kind == UNDO_USER) {
        drop_last_user(st);
    } else if (entry.kind == UNDO_EXERCISE) {
        drop_last_exercise(st);
    } else if (entry.kind == UNDO_LOG) {
        revert_log(st, entry.uid);
    } else if (entry.kind == UNDO_GOAL) {
        User *user = find_user(st, entry.uid);
        if (user != NULL) {
            user->goal = entry.prev;
        }
    }
    return entry.kind;
}
