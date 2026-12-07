#include "common.hpp"
using namespace std;
using namespace engine;

static i64 category_weight(const string& category) {
    if (category == "billing") return 20;
    if (category == "technical") return 30;
    if (category == "account") return 10;
    if (category == "feature") return 15;
    return 0;
}

static i64 status_weight(const string& status) {
    if (status == "WORKING") return 10;
    if (status == "ESCALATED") return 25;
    if (status == "RESOLVED") return 40;
    if (status == "CLOSED") return 50;
    return 0;
}

Ticket engine::dom_make(const string& ticket_id, const string& agent, int priority,
                        const string& category) {
    Ticket ticket;
    ticket.ticket_id = ticket_id;
    ticket.agent = agent;
    ticket.priority = priority;
    ticket.category = category;
    return ticket;
}

i64 engine::dom_score(const Ticket& ticket) {
    return static_cast<i64>(ticket.priority) * 20 + category_weight(ticket.category) +
           status_weight(ticket.status);
}

int engine::dom_threshold(const Ticket& ticket) {
    if (ticket.priority >= 5) return 3;
    if (ticket.priority == 4) return 4;
    return 0;
}

bool engine::dom_should_escalate(const Ticket& ticket) {
    int threshold = dom_threshold(ticket);
    bool active = ticket.status == "OPEN" || ticket.status == "WORKING";
    return threshold > 0 && active && ticket.updates >= threshold;
}

bool engine::dom_status_allowed(const string& current, const string& target) {
    if (current == "CLOSED") return false;
    if (current == target) return true;
    if (target == "OPEN") return current == "WORKING" || current == "RESOLVED";
    if (target == "WORKING") {
        return current == "OPEN" || current == "ESCALATED" || current == "RESOLVED";
    }
    if (target == "ESCALATED") return current == "OPEN" || current == "WORKING";
    if (target == "RESOLVED") return current == "WORKING" || current == "ESCALATED";
    if (target == "CLOSED") return current == "RESOLVED";
    return false;
}

Ticket engine::dom_copy(const Ticket& ticket) {
    return ticket;
}
