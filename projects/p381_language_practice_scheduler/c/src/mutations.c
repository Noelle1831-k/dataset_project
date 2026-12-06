#include "app.h"

static MutationResult result_blank(void) {
    MutationResult result;
    memset(&result, 0, sizeof(result));
    result.error = NULL;
    return result;
}

MutationResult apply_add(Store *store, const Command *cmd) {
    MutationResult result = result_blank();
    if (store_has(store, cmd->sid)) {
        result.error = "ERR DUP";
        return result;
    }
    Session session;
    memset(&session, 0, sizeof(session));
    set_text(session.sid, sizeof(session.sid), cmd->sid);
    set_text(session.skill, sizeof(session.skill), cmd->skill);
    session.minutes = cmd->minutes;
    session.priority = cmd->priority;
    session.logged = 0;
    if (!store_put(store, &session)) {
        result.error = "ERR RANGE";
        return result;
    }
    snprintf(result.message, sizeof(result.message), "OK ADD %s", cmd->sid);
    result.record.op = 0;
    set_text(result.record.sid, sizeof(result.record.sid), cmd->sid);
    result.has_record = 1;
    return result;
}

MutationResult apply_log(Store *store, const Command *cmd) {
    MutationResult result = result_blank();
    Session *session = store_get(store, cmd->sid);
    if (session == NULL) {
        result.error = "ERR NOTFOUND";
        return result;
    }
    int room = MAX_LOGGED - session->logged;
    int delta = cmd->minutes < room ? cmd->minutes : room;
    session->logged += delta;
    snprintf(result.message, sizeof(result.message), "OK LOG %s %d", cmd->sid, session->logged);
    result.record.op = 1;
    set_text(result.record.sid, sizeof(result.record.sid), cmd->sid);
    result.record.delta = delta;
    result.has_record = 1;
    return result;
}

MutationResult apply_upd(Store *store, const Command *cmd) {
    MutationResult result = result_blank();
    Session *session = store_get(store, cmd->sid);
    if (session == NULL) {
        result.error = "ERR NOTFOUND";
        return result;
    }
    result.record.op = 2;
    set_text(result.record.sid, sizeof(result.record.sid), cmd->sid);
    result.record.minutes = session->minutes;
    result.record.priority = session->priority;
    result.has_record = 1;
    session->minutes = cmd->minutes;
    session->priority = cmd->priority;
    snprintf(result.message, sizeof(result.message), "OK UPD %s %d %d", cmd->sid, cmd->minutes,
             cmd->priority);
    return result;
}

MutationResult apply_del(Store *store, const Command *cmd) {
    MutationResult result = result_blank();
    Session *session = store_get(store, cmd->sid);
    if (session == NULL) {
        result.error = "ERR NOTFOUND";
        return result;
    }
    result.record.op = 3;
    set_text(result.record.sid, sizeof(result.record.sid), cmd->sid);
    result.record.session = *session;
    result.record.has_session = 1;
    result.has_record = 1;
    store_drop(store, cmd->sid);
    snprintf(result.message, sizeof(result.message), "OK DEL %s", cmd->sid);
    return result;
}

MutationResult dispatch_mutation(Store *store, const char *command, const Command *cmd) {
    if (strcmp(command, "ADD") == 0) {
        return apply_add(store, cmd);
    }
    if (strcmp(command, "LOG") == 0) {
        return apply_log(store, cmd);
    }
    if (strcmp(command, "UPD") == 0) {
        return apply_upd(store, cmd);
    }
    return apply_del(store, cmd);
}
