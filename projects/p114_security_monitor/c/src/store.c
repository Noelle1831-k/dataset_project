#include "app.h"

void engine_init(Engine *engine) {
    memset(engine, 0, sizeof(Engine));
    engine->event_count = 0;
    engine->rule_count = 0;
    engine->alert_count = 0;
    engine->history_count = 0;
    engine->next_alert = 1;
}

int find_event(const Engine *engine, const char *event_id) {
    int index = 0;
    for (index = 0; index < engine->event_count; index += 1) {
        if (strcmp(engine->events[index].id, event_id) == 0) {
            return index;
        }
    }
    return -1;
}

int find_rule(const Engine *engine, const char *rule_id) {
    int index = 0;
    for (index = 0; index < engine->rule_count; index += 1) {
        if (strcmp(engine->rules[index].id, rule_id) == 0) {
            return index;
        }
    }
    return -1;
}

int find_alert(const Engine *engine, const char *alert_id) {
    int index = 0;
    for (index = 0; index < engine->alert_count; index += 1) {
        if (strcmp(engine->alerts[index].id, alert_id) == 0) {
            return index;
        }
    }
    return -1;
}

void remove_event(Engine *engine, int index) {
    int move_count = engine->event_count - index - 1;
    if (move_count > 0) {
        memmove(&engine->events[index], &engine->events[index + 1],
                (size_t)move_count * sizeof(Event));
    }
    engine->event_count -= 1;
}

void remove_rule(Engine *engine, int index) {
    int move_count = engine->rule_count - index - 1;
    if (move_count > 0) {
        memmove(&engine->rules[index], &engine->rules[index + 1],
                (size_t)move_count * sizeof(Rule));
    }
    engine->rule_count -= 1;
}

int event_capacity(const Engine *engine) {
    return engine->event_count < MAX_EVENTS;
}

int rule_capacity(const Engine *engine) {
    return engine->rule_count < MAX_RULES;
}

int alert_capacity(const Engine *engine) {
    return engine->alert_count < MAX_ALERTS;
}

int history_capacity(const Engine *engine) {
    return engine->history_count < MAX_HISTORY;
}
