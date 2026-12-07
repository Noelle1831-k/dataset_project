#include "app.h"

void create_ticket(Store *store, char **args, int argc, Outcome *out) {
    int priority = 0;
    int minutes = 0;
    Ticket item;
    if (argc < 4) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (!valid_code(args[0], MAX_ID_LEN)) {
        outcome_fail(out, "ERR ID");
        return;
    }
    if (!parse_priority(args[1], &priority)) {
        outcome_fail(out, "ERR PRIORITY");
        return;
    }
    if (!parse_minutes(args[2], &minutes)) {
        outcome_fail(out, "ERR MINUTES");
        return;
    }
    if (!valid_code(args[3], MAX_AGENT_LEN)) {
        outcome_fail(out, "ERR AGENT");
        return;
    }
    if (store_find(store, args[0]) != NULL) {
        outcome_fail(out, "ERR DUP_ID");
        return;
    }
    if (store_count(store) >= store->capacity) {
        outcome_fail(out, "ERR CAPACITY");
        return;
    }
    memset(&item, 0, sizeof item);
    snprintf(item.tid, sizeof item.tid, "%s", args[0]);
    item.priority = priority;
    item.minutes = minutes;
    snprintf(item.agent, sizeof item.agent, "%s", args[3]);
    make_subject(args, argc, 4, item.subject);
    strcpy(item.state, "OPEN");
    item.escalated = 0;
    store_add(store, &item);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof line, "OK CREATE %s %d", item.tid, score(&item));
    outcome_init(out, 1);
    outcome_add(out, line);
}

void update_ticket(Store *store, char **args, int argc, Outcome *out) {
    int priority = 0;
    int minutes = 0;
    Ticket *item;
    if (argc != 4) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (!valid_code(args[0], MAX_ID_LEN)) {
        outcome_fail(out, "ERR ID");
        return;
    }
    if (!parse_priority(args[1], &priority)) {
        outcome_fail(out, "ERR PRIORITY");
        return;
    }
    if (!parse_minutes(args[2], &minutes)) {
        outcome_fail(out, "ERR MINUTES");
        return;
    }
    if (!valid_state(args[3])) {
        outcome_fail(out, "ERR STATE");
        return;
    }
    item = store_find(store, args[0]);
    if (item == NULL) {
        outcome_fail(out, "ERR NOT_FOUND");
        return;
    }
    item->priority = priority;
    item->minutes = minutes;
    snprintf(item->state, sizeof item->state, "%s", args[3]);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof line, "OK UPDATE %s %d", item->tid, score(item));
    outcome_init(out, 1);
    outcome_add(out, line);
}

void assign_ticket(Store *store, char **args, int argc, Outcome *out) {
    Ticket *item;
    if (argc != 2) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (!valid_code(args[0], MAX_ID_LEN)) {
        outcome_fail(out, "ERR ID");
        return;
    }
    if (!valid_code(args[1], MAX_AGENT_LEN)) {
        outcome_fail(out, "ERR AGENT");
        return;
    }
    item = store_find(store, args[0]);
    if (item == NULL) {
        outcome_fail(out, "ERR NOT_FOUND");
        return;
    }
    snprintf(item->agent, sizeof item->agent, "%s", args[1]);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof line, "OK ASSIGN %s %s", item->tid, item->agent);
    outcome_init(out, 1);
    outcome_add(out, line);
}

void escalate_ticket(Store *store, char **args, int argc, Outcome *out) {
    Ticket *item;
    if (argc != 1) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (!valid_code(args[0], MAX_ID_LEN)) {
        outcome_fail(out, "ERR ID");
        return;
    }
    item = store_find(store, args[0]);
    if (item == NULL) {
        outcome_fail(out, "ERR NOT_FOUND");
        return;
    }
    if (strcmp(item->state, "CLOSED") == 0) {
        outcome_fail(out, "ERR STATE");
        return;
    }
    if (item->priority < 5) {
        item->priority += 1;
    }
    item->escalated += 1;
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof line, "OK ESCALATE %s %d %d", item->tid, item->priority, score(item));
    outcome_init(out, 1);
    outcome_add(out, line);
}

void purge_tickets(Store *store, char **args, int argc, Outcome *out) {
    int removed;
    char line[MAX_LINE_LEN];
    if (argc != 1) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (!valid_state(args[0])) {
        outcome_fail(out, "ERR STATE");
        return;
    }
    removed = store_remove_state(store, args[0]);
    snprintf(line, sizeof line, "OK PURGE %s %d", args[0], removed);
    outcome_init(out, 1);
    outcome_add(out, line);
}
