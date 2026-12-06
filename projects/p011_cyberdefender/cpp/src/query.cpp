#include "app.hpp"

std::vector<Event *> query_collect(Store &store) {
    std::vector<Event *> out;
    for (size_t i = 0; i < store.events.size(); i += 1) {
        out.push_back(&store.events[i]);
    }
    return out;
}

std::vector<Event *> query_by_severity(Store &store, int min_sev) {
    std::vector<Event *> out;
    for (size_t i = 0; i < store.events.size(); i += 1) {
        Event *ev = &store.events[i];
        if (ev->sev >= min_sev) {
            out.push_back(ev);
        }
    }
    return out;
}

std::vector<Event *> query_by_source(Store &store, const std::string &src) {
    std::vector<Event *> out;
    for (size_t i = 0; i < store.events.size(); i += 1) {
        Event *ev = &store.events[i];
        if (ev->src == src) {
            out.push_back(ev);
        }
    }
    return out;
}

std::vector<std::string> query_source_names(const std::vector<Event *> &events) {
    std::vector<std::string> names;
    for (size_t i = 0; i < events.size(); i += 1) {
        const std::string &name = events[i]->src;
        bool present = false;
        for (size_t j = 0; j < names.size(); j += 1) {
            if (names[j] == name) {
                present = true;
                break;
            }
        }
        if (!present) {
            names.push_back(name);
        }
    }
    return names;
}
