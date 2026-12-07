#include "app.h"

void cmd_list(Engine *engine, const Tokens *tokens) {
    if (tokens->count < 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens->text[1], "events") == 0) {
        list_events(engine, tokens);
    } else if (strcmp(tokens->text[1], "alerts") == 0) {
        list_alerts(engine, tokens);
    } else {
        printf("ERR SYNTAX\n");
    }
}

void list_events(Engine *engine, const Tokens *tokens) {
    long long low = 0;
    long long high = 0;
    int deny = 0;
    int has_action = 0;
    int count = 0;
    int index = 0;
    if (tokens->count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_long_long(tokens->text[2], 0, 1000000000, &low) ||
        !parse_long_long(tokens->text[3], 0, 1000000000, &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    if (strcmp(tokens->text[4], "*") != 0) {
        if (!parse_action(tokens->text[4], &deny)) {
            printf("ERR ARG\n");
            return;
        }
        has_action = 1;
    }
    for (index = 0; index < engine->event_count; index += 1) {
        Event *event = &engine->events[index];
        if (event->bytes < low || event->bytes > high) {
            continue;
        }
        if (has_action && event->deny != deny) {
            continue;
        }
        count += 1;
    }
    printf("OK EVENTS %d\n", count);
    for (index = 0; index < engine->event_count; index += 1) {
        Event *event = &engine->events[index];
        if (event->bytes < low || event->bytes > high) {
            continue;
        }
        if (has_action && event->deny != deny) {
            continue;
        }
        printf("E %s %s %s %lld %lld %s\n", event->id, event->src,
               event->dst, event->port, event->bytes,
               event->deny ? "deny" : "allow");
    }
}

void list_alerts(Engine *engine, const Tokens *tokens) {
    int pending_only = 0;
    int count = 0;
    int index = 0;
    if (tokens->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens->text[2], "all") == 0) {
        pending_only = 0;
    } else if (strcmp(tokens->text[2], "pending") == 0) {
        pending_only = 1;
    } else {
        printf("ERR ARG\n");
        return;
    }
    for (index = 0; index < engine->alert_count; index += 1) {
        if (pending_only && engine->alerts[index].acked) {
            continue;
        }
        count += 1;
    }
    printf("OK ALERTS %d\n", count);
    for (index = 0; index < engine->alert_count; index += 1) {
        Alert *alert = &engine->alerts[index];
        if (pending_only && alert->acked) {
            continue;
        }
        printf("A %s %s %s %d %lld %s\n", alert->id, alert->event_id,
               alert->rule_id, alert->severity, alert->bytes,
               alert->acked ? "acked" : "pending");
    }
}
