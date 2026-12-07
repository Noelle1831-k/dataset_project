#include "common.h"

int64_t dom_score(const Ticket *ticket) {
    int64_t category = 0;
    int64_t status = 0;
    if (strcmp(ticket->category, "billing") == 0) category = 20;
    else if (strcmp(ticket->category, "technical") == 0) category = 30;
    else if (strcmp(ticket->category, "account") == 0) category = 10;
    else if (strcmp(ticket->category, "feature") == 0) category = 15;
    if (strcmp(ticket->status, "WORKING") == 0) status = 10;
    else if (strcmp(ticket->status, "ESCALATED") == 0) status = 25;
    else if (strcmp(ticket->status, "RESOLVED") == 0) status = 40;
    else if (strcmp(ticket->status, "CLOSED") == 0) status = 50;
    return (int64_t)ticket->priority * 20 + category + status;
}

Ticket dom_make(const char *ticket_id, const char *agent, int priority, const char *category) {
    Ticket ticket;
    memset(&ticket, 0, sizeof(ticket));
    strncpy(ticket.ticket_id, ticket_id, sizeof(ticket.ticket_id) - 1);
    strncpy(ticket.agent, agent, sizeof(ticket.agent) - 1);
    ticket.priority = priority;
    strncpy(ticket.category, category, sizeof(ticket.category) - 1);
    strcpy(ticket.status, "OPEN");
    ticket.updates = 0;
    return ticket;
}

int dom_threshold(const Ticket *ticket) {
    if (ticket->priority >= 5) return 3;
    if (ticket->priority == 4) return 4;
    return 0;
}

bool dom_should_escalate(const Ticket *ticket) {
    int threshold = dom_threshold(ticket);
    bool active = strcmp(ticket->status, "OPEN") == 0 || strcmp(ticket->status, "WORKING") == 0;
    return threshold > 0 && active && ticket->updates >= threshold;
}

bool dom_status_allowed(const char *current, const char *target) {
    if (strcmp(current, "CLOSED") == 0) return false;
    if (strcmp(current, target) == 0) return true;
    if (strcmp(target, "OPEN") == 0) {
        return strcmp(current, "WORKING") == 0 || strcmp(current, "RESOLVED") == 0;
    }
    if (strcmp(target, "WORKING") == 0) {
        return strcmp(current, "OPEN") == 0 || strcmp(current, "ESCALATED") == 0 ||
               strcmp(current, "RESOLVED") == 0;
    }
    if (strcmp(target, "ESCALATED") == 0) {
        return strcmp(current, "OPEN") == 0 || strcmp(current, "WORKING") == 0;
    }
    if (strcmp(target, "RESOLVED") == 0) {
        return strcmp(current, "WORKING") == 0 || strcmp(current, "ESCALATED") == 0;
    }
    if (strcmp(target, "CLOSED") == 0) return strcmp(current, "RESOLVED") == 0;
    return false;
}

Ticket dom_copy(const Ticket *ticket) {
    return *ticket;
}
