#include "app.hpp"

using namespace std;

void Engine::init() {
    events.clear();
    rules.clear();
    alerts.clear();
    history.clear();
    next_alert = 1;
}

size_t Engine::find_event(const string &event_id) const {
    for (size_t index = 0; index < events.size(); index += 1) {
        if (events[index].id == event_id) {
            return index;
        }
    }
    return events.size();
}

size_t Engine::find_rule(const string &rule_id) const {
    for (size_t index = 0; index < rules.size(); index += 1) {
        if (rules[index].id == rule_id) {
            return index;
        }
    }
    return rules.size();
}

size_t Engine::find_alert(const string &alert_id) const {
    for (size_t index = 0; index < alerts.size(); index += 1) {
        if (alerts[index].id == alert_id) {
            return index;
        }
    }
    return alerts.size();
}

void Engine::remove_event(size_t index) {
    events.erase(events.begin() + static_cast<long>(index));
}

void Engine::remove_rule(size_t index) {
    rules.erase(rules.begin() + static_cast<long>(index));
}

bool Engine::event_capacity() const {
    return events.size() < MAX_EVENTS;
}

bool Engine::rule_capacity() const {
    return rules.size() < MAX_RULES;
}

bool Engine::alert_capacity() const {
    return alerts.size() < MAX_ALERTS;
}

bool Engine::history_capacity() const {
    return history.size() < MAX_HISTORY;
}
