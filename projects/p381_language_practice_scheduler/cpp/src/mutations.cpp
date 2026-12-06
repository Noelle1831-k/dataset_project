#include "app.hpp"

#include <string>

namespace mutations {

MutationResult applyAdd(Store &store, const Command &cmd) {
    MutationResult result;
    if (store.has(cmd.sid)) {
        result.error = "ERR DUP";
        return result;
    }
    Session session(cmd.sid, cmd.skill, cmd.minutes, cmd.priority, 0);
    store.put(session);
    result.message = "OK ADD " + cmd.sid;
    result.record.op = "ADD";
    result.record.sid = cmd.sid;
    result.hasRecord = true;
    return result;
}

MutationResult applyLog(Store &store, const Command &cmd) {
    MutationResult result;
    Session *session = store.get(cmd.sid);
    if (session == nullptr) {
        result.error = "ERR NOTFOUND";
        return result;
    }
    int room = 100000 - session->logged;
    int delta = cmd.minutes < room ? cmd.minutes : room;
    session->logged += delta;
    result.message = "OK LOG " + cmd.sid + " " + std::to_string(session->logged);
    result.record.op = "LOG";
    result.record.sid = cmd.sid;
    result.record.delta = delta;
    result.hasRecord = true;
    return result;
}

MutationResult applyUpd(Store &store, const Command &cmd) {
    MutationResult result;
    Session *session = store.get(cmd.sid);
    if (session == nullptr) {
        result.error = "ERR NOTFOUND";
        return result;
    }
    result.record.op = "UPD";
    result.record.sid = cmd.sid;
    result.record.minutes = session->minutes;
    result.record.priority = session->priority;
    result.hasRecord = true;
    session->minutes = cmd.minutes;
    session->priority = cmd.priority;
    result.message = "OK UPD " + cmd.sid + " " + std::to_string(cmd.minutes) + " " +
                     std::to_string(cmd.priority);
    return result;
}

MutationResult applyDel(Store &store, const Command &cmd) {
    MutationResult result;
    Session *session = store.get(cmd.sid);
    if (session == nullptr) {
        result.error = "ERR NOTFOUND";
        return result;
    }
    result.record.op = "DEL";
    result.record.sid = cmd.sid;
    result.record.session = *session;
    result.record.hasSession = true;
    result.hasRecord = true;
    store.drop(cmd.sid);
    result.message = "OK DEL " + cmd.sid;
    return result;
}

MutationResult dispatchMutation(Store &store, const std::string &command, const Command &cmd) {
    if (command == "ADD") {
        return applyAdd(store, cmd);
    }
    if (command == "LOG") {
        return applyLog(store, cmd);
    }
    if (command == "UPD") {
        return applyUpd(store, cmd);
    }
    return applyDel(store, cmd);
}

}
