#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::met_mean(const vector<i64>& values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

string engine::met_ticket(const Ticket& ticket) {
    return "TICKET id=" + ticket.ticket_id + " agent=" + ticket.agent +
           " priority=" + to_string(ticket.priority) + " category=" + ticket.category +
           " status=" + ticket.status + " updates=" + to_string(ticket.updates) +
           " score=" + to_string(dom_score(ticket));
}

string engine::met_inspect(const Ticket& ticket, int threshold) {
    return "OK INSPECT id=" + ticket.ticket_id + " agent=" + ticket.agent +
           " priority=" + to_string(ticket.priority) + " category=" + ticket.category +
           " status=" + ticket.status + " updates=" + to_string(ticket.updates) +
           " score=" + to_string(dom_score(ticket)) + " threshold=" + to_string(threshold);
}

vector<string> engine::met_filter(const vector<Ticket>& tickets, i64 limit) {
    vector<i64> values;
    for (const Ticket& ticket : tickets) values.push_back(dom_score(ticket));
    i64 maximum = 0;
    for (i64 value : values) maximum = max(maximum, value);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(tickets.size()) +
                    " avg=" + to_string(met_mean(values)) +
                    " max=" + to_string(maximum) +
                    " median=" + to_string(met_median(values)));
    i64 shown = 0;
    for (const Ticket& ticket : tickets) {
        if (shown >= limit) break;
        lines.push_back(met_ticket(ticket));
        ++shown;
    }
    return lines;
}

vector<string> engine::met_leaderboard(const vector<RankRow>& rows, i64 limit) {
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(rows.size()));
    i64 rank = 0;
    for (const RankRow& row : rows) {
        if (rank >= limit) break;
        ++rank;
        lines.push_back("RANK rank=" + to_string(rank) + " agent=" + row.agent +
                        " tickets=" + to_string(row.tickets) + " score=" + to_string(row.score) +
                        " escalated=" + to_string(row.escalated) +
                        " resolved=" + to_string(row.resolved));
    }
    return lines;
}
