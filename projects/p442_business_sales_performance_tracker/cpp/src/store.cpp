#include "app.hpp"

Sale *find_sale(Ledger &ledger, const std::string &sid) {
    for (std::size_t i = 0; i < ledger.sales.size(); ++i) {
        if (ledger.sales[i].id == sid) {
            return &ledger.sales[i];
        }
    }
    return NULL;
}

bool insert_sale(Ledger &ledger, const Sale &rec) {
    if (find_sale(ledger, rec.id) != NULL) {
        return false;
    }
    ledger.sales.push_back(rec);
    return true;
}

bool erase_sale(Ledger &ledger, const std::string &sid, Sale &out) {
    for (std::size_t i = 0; i < ledger.sales.size(); ++i) {
        if (ledger.sales[i].id == sid) {
            out = ledger.sales[i];
            ledger.sales.erase(ledger.sales.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

int sale_count(const Ledger &ledger) {
    return static_cast<int>(ledger.sales.size());
}

bool get_goal(const Ledger &ledger, const std::string &rep, long long &target) {
    for (std::size_t i = 0; i < ledger.goals.size(); ++i) {
        if (ledger.goals[i].rep == rep) {
            target = ledger.goals[i].target;
            return true;
        }
    }
    return false;
}

bool has_goal(const Ledger &ledger, const std::string &rep) {
    long long target = 0;
    return get_goal(ledger, rep, target);
}

void set_goal(Ledger &ledger, const std::string &rep, long long target) {
    for (std::size_t i = 0; i < ledger.goals.size(); ++i) {
        if (ledger.goals[i].rep == rep) {
            ledger.goals[i].target = target;
            return;
        }
    }
    Goal goal;
    goal.rep = rep;
    goal.target = target;
    ledger.goals.push_back(goal);
}

void drop_goal(Ledger &ledger, const std::string &rep) {
    for (std::size_t i = 0; i < ledger.goals.size(); ++i) {
        if (ledger.goals[i].rep == rep) {
            ledger.goals.erase(ledger.goals.begin() + static_cast<long>(i));
            return;
        }
    }
}

int next_seq(Ledger &ledger) {
    ledger.seq += 1;
    return ledger.seq;
}
