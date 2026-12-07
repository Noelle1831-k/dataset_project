#include "app.hpp"

std::string doAdd(Store &store, History &history, int iid, int sev, int risk,
                  const std::string &asset, const std::string &state) {
    if (store.find(iid) >= 0) {
        return "ERR DUP";
    }
    Item item{iid, sev, risk, asset, state};
    std::string code = store.insert(item);
    if (code != "") {
        return code;
    }
    history.record(false, nullptr, iid);
    return "OK ADD " + std::to_string(iid);
}

std::string doUpdate(Store &store, History &history, int iid, int sev, int risk,
                     const std::string &state) {
    int idx = store.find(iid);
    if (idx < 0) {
        return "ERR NOTFOUND";
    }
    Item &old = store.items[static_cast<std::size_t>(idx)];
    history.record(true, &old, iid);
    old.sev = sev;
    old.risk = risk;
    old.state = state;
    return "OK UPDATE " + std::to_string(iid);
}

std::string doDelete(Store &store, History &history, int iid) {
    int idx = store.find(iid);
    if (idx < 0) {
        return "ERR NOTFOUND";
    }
    Item old;
    if (!store.removeAt(idx, old)) {
        return "ERR NOTFOUND";
    }
    history.record(true, &old, iid);
    return "OK DEL " + std::to_string(iid);
}
