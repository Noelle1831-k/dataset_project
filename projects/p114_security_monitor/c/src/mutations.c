#include "app.h"

static void copy_ident(char *destination, const char *source) {
    size_t length = strlen(source);
    if (length >= ID_LEN) {
        length = ID_LEN - 1;
    }
    memcpy(destination, source, length);
    destination[length] = '\0';
}

int rule_matches(const Rule *rule, const Event *event) {
    if (strcmp(rule->pattern, "*") == 0) {
        return 1;
    }
    return strstr(event->src, rule->pattern) != NULL;
}

void cmd_event(Engine *engine, const Tokens *tokens) {
    Event event;
    long long port = 0;
    long long bytes = 0;
    int deny = 0;
    int ok = 1;
    int index = 0;
    if (tokens->count != 7) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_ident(tokens->text[1]) || !valid_ident(tokens->text[2]) ||
        !valid_ident(tokens->text[3])) {
        ok = 0;
    }
    if (!parse_long_long(tokens->text[4], 0, 65535, &port)) {
        ok = 0;
    }
    if (!parse_long_long(tokens->text[5], 1, 1000000000, &bytes)) {
        ok = 0;
    }
    if (!parse_action(tokens->text[6], &deny)) {
        ok = 0;
    }
    if (!ok) {
        printf("ERR ARG\n");
        return;
    }
    memset(&event, 0, sizeof(Event));
    copy_ident(event.id, tokens->text[1]);
    copy_ident(event.src, tokens->text[2]);
    copy_ident(event.dst, tokens->text[3]);
    event.port = port;
    event.bytes = bytes;
    event.deny = deny;
    index = find_event(engine, event.id);
    if (index >= 0) {
        if (!record_event_update(engine, index, &engine->events[index])) {
            printf("ERR CAPACITY\n");
            return;
        }
        engine->events[index] = event;
    } else {
        if (!event_capacity(engine)) {
            printf("ERR CAPACITY\n");
            return;
        }
        if (!record_event_add(engine, engine->event_count)) {
            printf("ERR CAPACITY\n");
            return;
        }
        engine->events[engine->event_count] = event;
        engine->event_count += 1;
    }
    printf("OK EVENT %s\n", event.id);
}

void cmd_rule(Engine *engine, const Tokens *tokens) {
    Rule rule;
    long long severity = 0;
    long long threshold = 0;
    int ok = 1;
    if (tokens->count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_ident(tokens->text[1]) || !valid_ident(tokens->text[2])) {
        ok = 0;
    }
    if (!parse_long_long(tokens->text[3], 1, 5, &severity)) {
        ok = 0;
    }
    if (!parse_long_long(tokens->text[4], 1, 1000000000, &threshold)) {
        ok = 0;
    }
    if (!ok) {
        printf("ERR ARG\n");
        return;
    }
    if (find_rule(engine, tokens->text[1]) >= 0) {
        printf("ERR DUPLICATE\n");
        return;
    }
    if (!rule_capacity(engine)) {
        printf("ERR CAPACITY\n");
        return;
    }
    if (!record_rule_add(engine, engine->rule_count)) {
        printf("ERR CAPACITY\n");
        return;
    }
    memset(&rule, 0, sizeof(Rule));
    copy_ident(rule.id, tokens->text[1]);
    copy_ident(rule.pattern, tokens->text[2]);
    rule.severity = (int)severity;
    rule.threshold = threshold;
    engine->rules[engine->rule_count] = rule;
    engine->rule_count += 1;
    printf("OK RULE %s\n", rule.id);
}

void cmd_scan(Engine *engine, const Tokens *tokens) {
    char *seen = NULL;
    size_t total = 0;
    int new_count = 0;
    int added = 0;
    int event_index = 0;
    int rule_index = 0;
    int index = 0;
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    total = (size_t)engine->event_count * (size_t)engine->rule_count;
    if (total == 0) {
        total = 1;
    }
    seen = (char *)calloc(total, sizeof(char));
    if (seen == NULL) {
        printf("ERR CAPACITY\n");
        return;
    }
    for (index = 0; index < engine->alert_count; index += 1) {
        event_index = find_event(engine, engine->alerts[index].event_id);
        rule_index = find_rule(engine, engine->alerts[index].rule_id);
        if (event_index >= 0 && rule_index >= 0) {
            seen[(size_t)event_index * (size_t)engine->rule_count +
                 (size_t)rule_index] = 1;
        }
    }
    for (event_index = 0; event_index < engine->event_count;
         event_index += 1) {
        for (rule_index = 0; rule_index < engine->rule_count;
             rule_index += 1) {
            if (seen[(size_t)event_index * (size_t)engine->rule_count +
                     (size_t)rule_index]) {
                continue;
            }
            if (rule_matches(&engine->rules[rule_index],
                             &engine->events[event_index]) &&
                engine->events[event_index].bytes >=
                    engine->rules[rule_index].threshold) {
                new_count += 1;
            }
        }
    }
    if ((long long)engine->alert_count + new_count > MAX_ALERTS) {
        printf("ERR CAPACITY\n");
        free(seen);
        return;
    }
    if (!record_scan(engine, engine->alert_count)) {
        printf("ERR CAPACITY\n");
        free(seen);
        return;
    }
    for (event_index = 0; event_index < engine->event_count;
         event_index += 1) {
        for (rule_index = 0; rule_index < engine->rule_count;
             rule_index += 1) {
            Alert alert;
            size_t slot = (size_t)event_index * (size_t)engine->rule_count +
                          (size_t)rule_index;
            if (seen[slot]) {
                continue;
            }
            if (!rule_matches(&engine->rules[rule_index],
                              &engine->events[event_index])) {
                continue;
            }
            if (engine->events[event_index].bytes <
                engine->rules[rule_index].threshold) {
                continue;
            }
            seen[slot] = 1;
            memset(&alert, 0, sizeof(Alert));
            snprintf(alert.id, ID_LEN, "A%lld", engine->next_alert);
            copy_ident(alert.event_id, engine->events[event_index].id);
            copy_ident(alert.rule_id, engine->rules[rule_index].id);
            alert.severity = engine->rules[rule_index].severity;
            alert.bytes = engine->events[event_index].bytes;
            alert.acked = 0;
            engine->alerts[engine->alert_count] = alert;
            engine->alert_count += 1;
            engine->next_alert += 1;
            added += 1;
        }
    }
    free(seen);
    printf("OK SCAN %d\n", added);
}

void cmd_ack(Engine *engine, const Tokens *tokens) {
    int index = 0;
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_ident(tokens->text[1])) {
        printf("ERR ARG\n");
        return;
    }
    index = find_alert(engine, tokens->text[1]);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (engine->alerts[index].acked) {
        printf("ERR ALREADY_ACKED\n");
        return;
    }
    if (!record_ack(engine, index)) {
        printf("ERR CAPACITY\n");
        return;
    }
    engine->alerts[index].acked = 1;
    printf("OK ACK %s\n", engine->alerts[index].id);
}
