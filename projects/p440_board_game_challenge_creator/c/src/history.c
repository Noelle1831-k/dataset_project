#include "app.h"

int history_available(const Challenge *challenge) {
    return challenge->history_count < MAX_HISTORY;
}

void record_action(Challenge *challenge, ActionKind kind, const char *mid,
    const char *pid, int old_budget) {
    if (!history_available(challenge)) {
        return;
    }
    Action *action = &challenge->history[challenge->history_count];
    action->kind = kind;
    action->old_budget = old_budget;
    snprintf(action->mid, ID_MAX, "%s", mid == NULL ? "" : mid);
    snprintf(action->pid, ID_MAX, "%s", pid == NULL ? "" : pid);
    challenge->history_count += 1;
}

const char *action_name(ActionKind kind) {
    switch (kind) {
        case ACT_CREATE: return "CREATE";
        case ACT_MISSION: return "MISSION";
        case ACT_LIMIT: return "LIMIT";
        case ACT_PLAY: return "PLAY";
        default: return "UNKNOWN";
    }
}

ErrorCode undo_last(State *state, const char *cid, ActionKind *kind) {
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == NULL || challenge->history_count == 0) {
        return ERR_NO_UNDO;
    }
    challenge->history_count -= 1;
    Action action = challenge->history[challenge->history_count];
    *kind = action.kind;
    if (action.kind == ACT_CREATE) {
        remove_challenge(state, cid);
        return ERR_NONE;
    }
    if (action.kind == ACT_MISSION) {
        remove_mission(challenge, action.mid);
    } else if (action.kind == ACT_LIMIT) {
        challenge->budget = action.old_budget;
    } else if (action.kind == ACT_PLAY) {
        remove_play(challenge, action.pid);
    } else {
        return ERR_INTERNAL;
    }
    return ERR_NONE;
}
