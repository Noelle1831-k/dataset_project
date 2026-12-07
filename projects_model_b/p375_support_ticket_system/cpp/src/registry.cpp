#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Ticket& ticket) {
    items_[ticket.ticket_id] = ticket;
    ++revision_;
}

void Registry::put(const Ticket& ticket) {
    items_[ticket.ticket_id] = ticket;
    ++revision_;
}

bool Registry::has(const string& ticket_id) const {
    return items_.count(ticket_id) != 0;
}

const Ticket* Registry::find(const string& ticket_id) const {
    auto it = items_.find(ticket_id);
    return it == items_.end() ? nullptr : &it->second;
}

Ticket* Registry::find_mut(const string& ticket_id) {
    auto it = items_.find(ticket_id);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::erase(const string& ticket_id) {
    return items_.erase(ticket_id) != 0;
}

vector<Ticket> Registry::all() const {
    vector<Ticket> tickets;
    tickets.reserve(items_.size());
    for (const auto& entry : items_) {
        tickets.push_back(entry.second);
    }
    sort(tickets.begin(), tickets.end(), [](const Ticket& left, const Ticket& right) {
        return left.ticket_id < right.ticket_id;
    });
    return tickets;
}

size_t Registry::count() const {
    return items_.size();
}

i64 Registry::revision() const {
    return revision_;
}
