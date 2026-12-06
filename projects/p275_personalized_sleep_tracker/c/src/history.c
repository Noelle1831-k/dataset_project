#include "app.h"

static const char *OP_NAMES[3] = {"CREATE", "DELETE", "UPDATE"};

void record_action(User *user, const Action *action) {
    int move = 0;
    if (user->nhist >= MAX_HIST) {
        move = 0;
        while (move + 1 < user->nhist) {
            user->hist[move] = user->hist[move + 1];
            move += 1;
        }
        user->nhist -= 1;
    }
    user->hist[user->nhist] = *action;
    user->nhist += 1;
}

int revert_action(User *user, const Action *action) {
    int index = 0;
    int move = 0;
    Log *log = NULL;
    if (action->kind == KIND_CREATE) {
        index = index_of(user, action->lid);
        if (index >= 0) {
            move = index;
            while (move + 1 < user->nlogs) {
                user->logs[move] = user->logs[move + 1];
                move += 1;
            }
            user->nlogs -= 1;
        }
        return 1;
    }
    if (action->kind == KIND_DELETE) {
        if (!action->has_snap) {
            return 0;
        }
        if (user->nlogs >= MAX_LOGS) {
            return 0;
        }
        user->logs[user->nlogs] = action->snap;
        user->nlogs += 1;
        return 1;
    }
    log = find_log(user, action->lid);
    if (log == NULL || !action->has_snap) {
        return 0;
    }
    if (action->field == FIELD_DATE) {
        snprintf(log->date, DATE_LEN, "%s", action->snap.date);
    } else {
        write_field(log, action->field, read_field(&action->snap, action->field));
    }
    return 1;
}

void handle_undo(World *world, char **toks, int ntok) {
    User *user = NULL;
    Action action;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (user->nhist <= 0) {
        printf("ERR EMPTY\n");
        return;
    }
    action = user->hist[user->nhist - 1];
    user->nhist -= 1;
    if (!revert_action(user, &action)) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK UNDO %s\n", OP_NAMES[action.kind - 1]);
}
