#include "app.hpp"

Event::Event() : sev(0), conf(0), count(0) {
}

Event::Event(const std::string &id, const std::string &source, int severity, int confidence)
    : eid(id), src(source), sev(severity), conf(confidence), count(1) {
}

Event Event::copy() const {
    Event clone(eid, src, sev, conf);
    clone.count = count;
    clone.tags = tags;
    return clone;
}

int Event::bump() {
    if (count < 9) {
        count += 1;
    }
    return count;
}

Store::Store() : limit(400) {
}

Event *Store::get(const std::string &eid) {
    for (size_t i = 0; i < events.size(); i += 1) {
        if (events[i].eid == eid) {
            return &events[i];
        }
    }
    return NULL;
}

void Store::add(const Event &ev) {
    events.push_back(ev);
}

bool Store::remove(const std::string &eid) {
    for (size_t i = 0; i < events.size(); i += 1) {
        if (events[i].eid == eid) {
            events.erase(events.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

int Store::total() const {
    return static_cast<int>(events.size());
}
