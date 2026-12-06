#include "app.hpp"

std::string do_add(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 5) {
        return "ERR SYNTAX";
    }
    const std::string &eid = parts[1];
    const std::string &src = parts[2];
    if (!valid_id(eid) || !valid_id(src)) {
        return "ERR ARG";
    }
    int sev = 0;
    int conf = 0;
    if (!parse_sev_conf(parts[3], parts[4], sev, conf)) {
        return "ERR ARG";
    }
    if (store.get(eid) != NULL) {
        return "ERR EXISTS";
    }
    if (store.total() >= store.limit) {
        return "ERR LIMIT";
    }
    store.add(Event(eid, src, sev, conf));
    return "OK " + eid;
}

std::string do_del(Store &store, History &history, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    if (store.get(parts[1]) == NULL) {
        return "ERR NOENT";
    }
    history.push(store);
    store.remove(parts[1]);
    return "OK " + parts[1];
}

std::string do_update(Store &store, History &history, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    Event *ev = store.get(parts[1]);
    if (ev == NULL) {
        return "ERR NOENT";
    }
    int sev = 0;
    int conf = 0;
    if (!parse_sev_conf(parts[2], parts[3], sev, conf)) {
        return "ERR ARG";
    }
    history.push(store);
    ev->sev = sev;
    ev->conf = conf;
    ev->bump();
    return "OK " + ev->eid;
}

std::string do_tag(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 3) {
        return "ERR SYNTAX";
    }
    Event *ev = store.get(parts[1]);
    if (ev == NULL) {
        return "ERR NOENT";
    }
    const std::string &tag = parts[2];
    if (!valid_tag(tag)) {
        return "ERR ARG";
    }
    bool found = false;
    for (size_t i = 0; i < ev->tags.size(); i += 1) {
        if (ev->tags[i] == tag) {
            found = true;
            break;
        }
    }
    if (!found) {
        ev->tags.push_back(tag);
    }
    char buf[32];
    std::snprintf(buf, sizeof(buf), "OK tags=%d", static_cast<int>(ev->tags.size()));
    return std::string(buf);
}

std::string do_batch(Store &store, History &history, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &mode = parts[1];
    const std::string &src = parts[2];
    if (mode != "rise" && mode != "fall") {
        return "ERR ARG";
    }
    int k = 0;
    if (!parse_integer(parts[3], k) || k <= 0) {
        return "ERR ARG";
    }
    if (!valid_id(src)) {
        return "ERR ARG";
    }
    history.push(store);
    std::vector<Event *> matched = query_by_source(store, src);
    int changed = 0;
    for (size_t i = 0; i < matched.size(); i += 1) {
        Event *ev = matched[i];
        int conf = mode == "rise" ? ev->conf + k : ev->conf - k;
        if (conf < 0) {
            conf = 0;
        }
        if (conf > 100) {
            conf = 100;
        }
        if (conf != ev->conf) {
            ev->conf = conf;
        }
        ev->bump();
        changed += 1;
    }
    char buf[32];
    std::snprintf(buf, sizeof(buf), "OK %d", changed);
    return std::string(buf);
}
