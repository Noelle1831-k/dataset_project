#include "common.h"

static bool update_key_allowed(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "agent") == 0 ||
           strcmp(key, "priority") == 0 || strcmp(key, "status") == 0;
}

void ops_register(OperationEngine *engine, const ArgMap *args) {
    static const char *const required[] = {"id", "agent", "priority", "category"};
    const char *ticket_id;
    const char *agent;
    const char *category;
    int priority;
    Ticket ticket;
    if (!lex_exact(args, required, 4)) {
        met_error(ST_SYNTAX);
        return;
    }
    ticket_id = lex_get(args, "id");
    agent = lex_get(args, "agent");
    category = lex_get(args, "category");
    if (!lex_id(ticket_id) || !lex_agent(agent) ||
        !lex_priority(lex_get(args, "priority"), &priority) || !lex_category(category)) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (reg_find(engine->registry, ticket_id) != NULL) {
        met_error(ST_EXISTS);
        return;
    }
    ticket = dom_make(ticket_id, agent, priority, category);
    jrn_record(engine->journal, "CREATE", ticket.ticket_id, NULL);
    reg_add(engine->registry, &ticket);
    printf("OK REGISTER id=%s score=%" PRId64 " status=%s\n",
           ticket.ticket_id, dom_score(&ticket), ticket.status);
}

void ops_update(OperationEngine *engine, const ArgMap *args) {
    Ticket *ticket;
    Ticket before;
    char next_agent[11];
    char next_status[10];
    int next_priority;
    size_t index;
    for (index = 0; index < args->count; ++index) {
        if (!update_key_allowed(args->items[index].key)) {
            met_error(ST_SYNTAX);
            return;
        }
    }
    if (!lex_has(args, "id") || args->count == 1) {
        met_error(lex_has(args, "id") ? ST_BAD_ARG : ST_SYNTAX);
        return;
    }
    ticket = reg_find(engine->registry, lex_get(args, "id"));
    if (ticket == NULL) {
        met_error(ST_NOT_FOUND);
        return;
    }
    if (strcmp(ticket->status, "CLOSED") == 0) {
        met_error(ST_STATE);
        return;
    }
    strncpy(next_agent, ticket->agent, sizeof(next_agent) - 1);
    next_agent[sizeof(next_agent) - 1] = '\0';
    next_priority = ticket->priority;
    strncpy(next_status, ticket->status, sizeof(next_status) - 1);
    next_status[sizeof(next_status) - 1] = '\0';
    if (lex_has(args, "agent")) {
        if (!lex_agent(lex_get(args, "agent"))) {
            met_error(ST_BAD_ARG);
            return;
        }
        strncpy(next_agent, lex_get(args, "agent"), sizeof(next_agent) - 1);
        next_agent[sizeof(next_agent) - 1] = '\0';
    }
    if (lex_has(args, "priority")) {
        if (!lex_priority(lex_get(args, "priority"), &next_priority)) {
            met_error(ST_BAD_ARG);
            return;
        }
    }
    if (lex_has(args, "status")) {
        if (!lex_status(lex_get(args, "status"))) {
            met_error(ST_BAD_ARG);
            return;
        }
        if (!dom_status_allowed(ticket->status, lex_get(args, "status"))) {
            met_error(ST_STATE);
            return;
        }
        strncpy(next_status, lex_get(args, "status"), sizeof(next_status) - 1);
        next_status[sizeof(next_status) - 1] = '\0';
    }
    before = dom_copy(ticket);
    strcpy(ticket->agent, next_agent);
    ticket->priority = next_priority;
    strcpy(ticket->status, next_status);
    ticket->updates += 1;
    if (!lex_has(args, "status") && dom_should_escalate(ticket)) {
        strcpy(ticket->status, "ESCALATED");
    }
    jrn_record(engine->journal, "UPDATE", ticket->ticket_id, &before);
    printf("OK UPDATE id=%s score=%" PRId64 " status=%s updates=%d\n",
           ticket->ticket_id, dom_score(ticket), ticket->status, ticket->updates);
}

void ops_remove(OperationEngine *engine, const ArgMap *args) {
    static const char *const required[] = {"id"};
    Ticket *ticket;
    Ticket before;
    char ticket_id[13];
    if (!lex_exact(args, required, 1) || !lex_id(lex_get(args, "id"))) {
        met_error(ST_SYNTAX);
        return;
    }
    ticket = reg_find(engine->registry, lex_get(args, "id"));
    if (ticket == NULL) {
        met_error(ST_NOT_FOUND);
        return;
    }
    before = dom_copy(ticket);
    strncpy(ticket_id, ticket->ticket_id, sizeof(ticket_id) - 1);
    ticket_id[sizeof(ticket_id) - 1] = '\0';
    jrn_record(engine->journal, "REMOVE", ticket_id, &before);
    reg_erase(engine->registry, ticket_id);
    printf("OK REMOVE id=%s\n", ticket_id);
}

void ops_rollback(OperationEngine *engine, const ArgMap *args) {
    int64_t steps = 1;
    int64_t index;
    JournalEntry entry;
    size_t arg_index;
    for (arg_index = 0; arg_index < args->count; ++arg_index) {
        if (strcmp(args->items[arg_index].key, "steps") != 0) {
            met_error(ST_SYNTAX);
            return;
        }
    }
    if (lex_has(args, "steps") && !lex_int(lex_get(args, "steps"), &steps)) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (steps < 1 || steps > 50) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (jrn_size(engine->journal) == 0) {
        met_error(ST_EMPTY);
        return;
    }
    if (!jrn_can_rewind(engine->journal, steps)) {
        met_error(ST_RANGE);
        return;
    }
    for (index = 0; index < steps; ++index) {
        if (jrn_pop(engine->journal, &entry)) {
            if (strcmp(entry.action, "CREATE") == 0) {
                reg_erase(engine->registry, entry.ticket_id);
            } else if (entry.has_before) {
                reg_put(engine->registry, &entry.before);
            }
        }
    }
    printf("OK ROLLBACK steps=%" PRId64 "\n", steps);
}

void ops_inspect(OperationEngine *engine, const ArgMap *args) {
    static const char *const required[] = {"id"};
    const Ticket *ticket;
    if (!lex_exact(args, required, 1) || !lex_id(lex_get(args, "id"))) {
        met_error(ST_SYNTAX);
        return;
    }
    ticket = reg_find(engine->registry, lex_get(args, "id"));
    if (ticket == NULL) {
        met_error(ST_NOT_FOUND);
        return;
    }
    met_inspect(ticket, dom_threshold(ticket));
}
