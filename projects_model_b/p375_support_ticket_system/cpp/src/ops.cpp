#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::ops_fail(Status status) {
    switch (status) {
        case Status::BadArg: return {"ERR ARG"};
        case Status::NotFound: return {"ERR NOT_FOUND"};
        case Status::Empty: return {"ERR EMPTY"};
        case Status::Exists: return {"ERR EXISTS"};
        case Status::Range: return {"ERR RANGE"};
        case Status::State: return {"ERR STATE"};
        case Status::Syntax: return {"ERR SYNTAX"};
        case Status::Command: return {"ERR COMMAND"};
        default: return {"ERR SYNTAX"};
    }
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_ticket(const unordered_map<string, string>& pairs) {
    if (!lex_exact(pairs, {"id", "agent", "priority", "category"})) {
        return ops_fail(Status::Syntax);
    }
    int priority = 0;
    if (!lex_id(pairs.at("id")) || !lex_agent(pairs.at("agent")) ||
        !lex_priority(pairs.at("priority"), priority) || !lex_category(pairs.at("category"))) {
        return ops_fail(Status::BadArg);
    }
    if (registry_.has(pairs.at("id"))) {
        return ops_fail(Status::Exists);
    }
    Ticket ticket = dom_make(pairs.at("id"), pairs.at("agent"), priority, pairs.at("category"));
    journal_.record("CREATE", ticket.ticket_id, nullptr);
    registry_.add(ticket);
    return {"OK REGISTER id=" + ticket.ticket_id + " score=" + to_string(dom_score(ticket)) +
            " status=" + ticket.status};
}

vector<string> OperationEngine::update_ticket(const unordered_map<string, string>& pairs) {
    for (const auto& entry : pairs) {
        const string& key = entry.first;
        if (key != "id" && key != "agent" && key != "priority" && key != "status") {
            return ops_fail(Status::Syntax);
        }
    }
    if (pairs.count("id") == 0 || pairs.size() == 1) {
        return ops_fail(pairs.count("id") == 0 ? Status::Syntax : Status::BadArg);
    }
    Ticket* ticket = registry_.find_mut(pairs.at("id"));
    if (ticket == nullptr) {
        return ops_fail(Status::NotFound);
    }
    if (ticket->status == "CLOSED") {
        return ops_fail(Status::State);
    }
    string next_agent = ticket->agent;
    int next_priority = ticket->priority;
    string next_status = ticket->status;
    if (pairs.count("agent") != 0) {
        if (!lex_agent(pairs.at("agent"))) return ops_fail(Status::BadArg);
        next_agent = pairs.at("agent");
    }
    if (pairs.count("priority") != 0) {
        if (!lex_priority(pairs.at("priority"), next_priority)) return ops_fail(Status::BadArg);
    }
    if (pairs.count("status") != 0) {
        if (!lex_status(pairs.at("status"))) return ops_fail(Status::BadArg);
        if (!dom_status_allowed(ticket->status, pairs.at("status"))) {
            return ops_fail(Status::State);
        }
        next_status = pairs.at("status");
    }
    Ticket before = *ticket;
    ticket->agent = next_agent;
    ticket->priority = next_priority;
    ticket->status = next_status;
    ticket->updates += 1;
    if (pairs.count("status") == 0 && dom_should_escalate(*ticket)) {
        ticket->status = "ESCALATED";
    }
    journal_.record("UPDATE", ticket->ticket_id, &before);
    return {"OK UPDATE id=" + ticket->ticket_id + " score=" + to_string(dom_score(*ticket)) +
            " status=" + ticket->status + " updates=" + to_string(ticket->updates)};
}

vector<string> OperationEngine::remove_ticket(const unordered_map<string, string>& pairs) {
    if (!lex_exact(pairs, {"id"}) || !lex_id(pairs.at("id"))) {
        return ops_fail(Status::Syntax);
    }
    Ticket* ticket = registry_.find_mut(pairs.at("id"));
    if (ticket == nullptr) {
        return ops_fail(Status::NotFound);
    }
    string ticket_id = ticket->ticket_id;
    journal_.record("REMOVE", ticket_id, ticket);
    registry_.erase(ticket_id);
    return {"OK REMOVE id=" + ticket_id};
}

vector<string> OperationEngine::rollback(const unordered_map<string, string>& pairs) {
    for (const auto& entry : pairs) {
        if (entry.first != "steps") return ops_fail(Status::Syntax);
    }
    string raw = pairs.count("steps") != 0 ? pairs.at("steps") : "1";
    i64 steps = 0;
    if (!lex_int(raw, steps) || steps < 1 || steps > 50) return ops_fail(Status::BadArg);
    if (journal_.size() == 0) return ops_fail(Status::Empty);
    if (!journal_.can_rewind(steps)) return ops_fail(Status::Range);
    for (const JournalEntry& entry : journal_.rewind(steps)) {
        if (entry.action == "CREATE") {
            registry_.erase(entry.ticket_id);
        } else if (entry.has_before) {
            registry_.put(entry.before);
        }
    }
    return {"OK ROLLBACK steps=" + to_string(steps)};
}

vector<string> OperationEngine::inspect(const unordered_map<string, string>& pairs) {
    if (!lex_exact(pairs, {"id"}) || !lex_id(pairs.at("id"))) {
        return ops_fail(Status::Syntax);
    }
    const Ticket* ticket = registry_.find(pairs.at("id"));
    if (ticket == nullptr) return ops_fail(Status::NotFound);
    return {met_inspect(*ticket, dom_threshold(*ticket))};
}
