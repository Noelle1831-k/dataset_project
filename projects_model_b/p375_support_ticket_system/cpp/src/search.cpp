#include "common.hpp"
using namespace std;
using namespace engine;

static bool matches(const Ticket& ticket, bool has_status, const string& status,
                    bool has_agent, const string& agent, bool has_priority, int priority,
                    bool has_category, const string& category) {
    if (has_status && ticket.status != status) return false;
    if (has_agent && ticket.agent != agent) return false;
    if (has_priority && ticket.priority != priority) return false;
    if (has_category && ticket.category != category) return false;
    return true;
}

static bool compare_mode(const Ticket& left, const Ticket& right, const string& mode) {
    if (mode == "agent") {
        if (left.agent != right.agent) return left.agent < right.agent;
    } else if (mode == "priority") {
        if (left.priority != right.priority) return left.priority > right.priority;
        if (dom_score(left) != dom_score(right)) return dom_score(left) > dom_score(right);
    } else if (mode == "score") {
        if (dom_score(left) != dom_score(right)) return dom_score(left) > dom_score(right);
        if (left.priority != right.priority) return left.priority > right.priority;
    }
    return left.ticket_id < right.ticket_id;
}

vector<string> engine::search_filter(const Registry& registry,
                                     const unordered_map<string, string>& pairs) {
    for (const auto& entry : pairs) {
        const string& key = entry.first;
        if (key != "status" && key != "agent" && key != "priority" &&
            key != "category" && key != "sort" && key != "limit") {
            return ops_fail(Status::Syntax);
        }
    }
    bool has_status = pairs.count("status") != 0;
    bool has_agent = pairs.count("agent") != 0;
    bool has_priority = pairs.count("priority") != 0;
    bool has_category = pairs.count("category") != 0;
    string status = has_status ? pairs.at("status") : "";
    string agent = has_agent ? pairs.at("agent") : "";
    string category = has_category ? pairs.at("category") : "";
    int priority = 0;
    if ((has_status && !lex_status(status)) || (has_agent && !lex_agent(agent)) ||
        (has_priority && !lex_priority(pairs.at("priority"), priority)) ||
        (has_category && !lex_category(category))) {
        return ops_fail(Status::BadArg);
    }
    string mode = pairs.count("sort") != 0 ? pairs.at("sort") : "id";
    if (mode != "id" && mode != "agent" && mode != "priority" && mode != "score") {
        return ops_fail(Status::BadArg);
    }
    i64 limit = 0;
    string raw_limit = pairs.count("limit") != 0 ? pairs.at("limit") : "50";
    if (!lex_int(raw_limit, limit) || limit < 1 || limit > 50) {
        return ops_fail(Status::BadArg);
    }
    vector<Ticket> found;
    for (const Ticket& ticket : registry.all()) {
        if (matches(ticket, has_status, status, has_agent, agent,
                    has_priority, priority, has_category, category)) {
            found.push_back(ticket);
        }
    }
    sort(found.begin(), found.end(), [&mode](const Ticket& left, const Ticket& right) {
        return compare_mode(left, right, mode);
    });
    return met_filter(found, limit);
}

vector<string> engine::search_leaderboard(const Registry& registry,
                                          const unordered_map<string, string>& pairs) {
    for (const auto& entry : pairs) {
        if (entry.first != "limit") return ops_fail(Status::Syntax);
    }
    i64 limit = 0;
    string raw_limit = pairs.count("limit") != 0 ? pairs.at("limit") : "5";
    if (!lex_int(raw_limit, limit) || limit < 1 || limit > 50) {
        return ops_fail(Status::BadArg);
    }
    unordered_map<string, RankRow> groups;
    for (const Ticket& ticket : registry.all()) {
        RankRow& row = groups[ticket.agent];
        row.agent = ticket.agent;
        row.tickets += 1;
        row.score += dom_score(ticket);
        if (ticket.status == "RESOLVED") row.resolved += 1;
        if (ticket.status == "ESCALATED") row.escalated += 1;
    }
    vector<RankRow> rows;
    for (const auto& entry : groups) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const RankRow& left, const RankRow& right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.resolved != right.resolved) return left.resolved > right.resolved;
        if (left.tickets != right.tickets) return left.tickets > right.tickets;
        return left.agent < right.agent;
    });
    return met_leaderboard(rows, limit);
}
