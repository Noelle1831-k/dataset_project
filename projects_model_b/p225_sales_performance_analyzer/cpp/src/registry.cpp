#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::init() {
    index_.clear();
    deals_.clear();
    revenue_ = 0;
    units_ = 0;
}

void engine::reg_init(Registry &reg) {
    reg.init();
}

void Registry::add(const Deal &deal) {
    if (index_.count(deal.id) != 0) {
        throw Err("ERR DUP_ID");
    }
    if (deals_.size() >= static_cast<size_t>(kMaxDeals)) {
        throw Err("ERR LIMIT");
    }
    index_[deal.id] = deals_.size();
    deals_.push_back(dom_clone(deal));
}

Deal &Registry::get(const string &deal_id) {
    auto found = index_.find(deal_id);
    if (found == index_.end()) {
        throw Err("ERR NOT_FOUND");
    }
    return deals_[found->second];
}

Deal *Registry::find(const string &deal_id) {
    auto found = index_.find(deal_id);
    if (found == index_.end()) {
        return nullptr;
    }
    return &deals_[found->second];
}

const vector<Deal> &Registry::all() const {
    return deals_;
}

int Registry::size() const {
    return static_cast<int>(deals_.size());
}

int Registry::count_status(const string &status) const {
    int total = 0;
    for (const Deal &deal : deals_) {
        if (deal.status == status) {
            total += 1;
        }
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.deals = deals_;
    state.revenue = revenue_;
    state.units = units_;
    return state;
}

void Registry::restore(const Snapshot &state) {
    deals_.clear();
    index_.clear();
    for (const Deal &stored : state.deals) {
        Deal copy = dom_clone(stored);
        index_[copy.id] = deals_.size();
        deals_.push_back(copy);
    }
    revenue_ = state.revenue;
    units_ = state.units;
}

void Registry::credit(const Deal &deal) {
    revenue_ += deal.amount;
    units_ += deal.units;
}

void Registry::debit(const Deal &deal) {
    revenue_ -= deal.amount;
    units_ -= deal.units;
}

i64 Registry::revenue() const {
    return revenue_;
}

i64 Registry::units() const {
    return units_;
}
