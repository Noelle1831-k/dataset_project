#include "app.hpp"

#include <string>

namespace history {

History::History() {}

void History::push(const HistoryRecord &record) {
    records.push_back(record);
    while (records.size() > 256) {
        records.erase(records.begin());
    }
}

int History::size() const {
    return static_cast<int>(records.size());
}

bool History::pop(HistoryRecord &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}

bool History::revertLog(Store &store, const HistoryRecord &record, std::string &sid) {
    Session *session = store.get(record.sid);
    if (session == nullptr) {
        return false;
    }
    session->logged -= record.delta;
    if (session->logged < 0) {
        session->logged = 0;
    }
    sid = record.sid;
    return true;
}

bool History::revertUpd(Store &store, const HistoryRecord &record, std::string &sid) {
    Session *session = store.get(record.sid);
    if (session == nullptr) {
        return false;
    }
    session->minutes = record.minutes;
    session->priority = record.priority;
    sid = record.sid;
    return true;
}

bool History::revert(Store &store, const HistoryRecord &record, std::string &sid) {
    if (record.op == "ADD") {
        store.drop(record.sid);
        sid = record.sid;
        return true;
    }
    if (record.op == "LOG") {
        return revertLog(store, record, sid);
    }
    if (record.op == "UPD") {
        return revertUpd(store, record, sid);
    }
    store.put(record.session);
    sid = record.sid;
    return true;
}

std::string History::undo(Store &store) {
    HistoryRecord record;
    if (!pop(record)) {
        return "ERR NO_UNDO";
    }
    std::string sid;
    if (!revert(store, record, sid)) {
        return "ERR NOTFOUND";
    }
    return "OK UNDO " + sid;
}

}
