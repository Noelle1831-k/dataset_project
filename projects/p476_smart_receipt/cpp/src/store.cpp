#include "app.hpp"

Receipt::Receipt() : rid(""), date(0), merchant(""), amount(0), category("") {}

Receipt::Receipt(const std::string &id, long long day, const std::string &shop,
                 long long cents, const std::string &cat)
    : rid(id), date(day), merchant(shop), amount(cents), category(cat) {}

bool Store::has(const std::string &rid) const {
    return items.find(rid) != items.end();
}

Receipt *Store::get(const std::string &rid) {
    std::map<std::string, Receipt>::iterator it = items.find(rid);
    if (it == items.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::full() const {
    return (int)items.size() >= CAPACITY;
}

Receipt *Store::insert_new(const std::string &rid, long long date,
                           const std::string &merchant, long long amount,
                           const std::string &category) {
    if (full() || has(rid)) {
        return NULL;
    }
    items[rid] = Receipt(rid, date, merchant, amount, category);
    return &items[rid];
}

bool Store::restore(const Receipt &snapshot) {
    if (has(snapshot.rid) || full()) {
        return false;
    }
    items[snapshot.rid] = snapshot;
    return true;
}

bool Store::remove(const std::string &rid) {
    std::map<std::string, Receipt>::iterator it = items.find(rid);
    if (it == items.end()) {
        return false;
    }
    items.erase(it);
    return true;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> out;
    std::map<std::string, Receipt>::const_iterator it = items.begin();
    while (it != items.end()) {
        out.push_back(it->first);
        ++it;
    }
    return out;
}

std::vector<Receipt> Store::all_items() const {
    std::vector<Receipt> out;
    std::map<std::string, Receipt>::const_iterator it = items.begin();
    while (it != items.end()) {
        out.push_back(it->second);
        ++it;
    }
    return out;
}
