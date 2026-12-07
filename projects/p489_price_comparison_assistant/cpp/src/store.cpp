#include "app.hpp"

using namespace std;

Offer::Offer() {
    base = 0;
    ship = 0;
    coupon = 0;
    stock = 0;
    rating = 0;
}

Offer::Offer(const string &o, const string &p, const string &r,
             long long b, long long s, long long c, long long st, long long ra) {
    oid = o;
    product = p;
    retailer = r;
    base = b;
    ship = s;
    coupon = c;
    stock = st;
    rating = ra;
}

long long Offer::discounted() const {
    long long cut = (base * coupon) / 10000;
    return base - cut;
}

long long Offer::total() const {
    return discounted() + ship;
}

bool Offer::buyable() const {
    return stock > 0;
}

Store::Store() {
    capacity = 4096;
}

size_t Store::size() const {
    return order.size();
}

bool Store::full() const {
    return order.size() >= capacity;
}

Offer *Store::get(const string &oid) {
    map<string, Offer>::iterator it = items.find(oid);
    if (it == items.end()) {
        return NULL;
    }
    return &it->second;
}

const Offer *Store::find(const string &oid) const {
    map<string, Offer>::const_iterator it = items.find(oid);
    if (it == items.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::put(const Offer &offer) {
    if (items.find(offer.oid) != items.end()) {
        return false;
    }
    if (full()) {
        return false;
    }
    items[offer.oid] = offer;
    order.push_back(offer.oid);
    return true;
}

bool Store::remove(const string &oid, Offer *out) {
    map<string, Offer>::iterator it = items.find(oid);
    if (it == items.end()) {
        return false;
    }
    if (out != NULL) {
        *out = it->second;
    }
    items.erase(it);
    vector<string> trimmed;
    for (size_t i = 0; i < order.size(); i += 1) {
        if (order[i] != oid) {
            trimmed.push_back(order[i]);
        }
    }
    order = trimmed;
    return true;
}

vector<Offer> Store::all() const {
    vector<Offer> rows;
    for (size_t i = 0; i < order.size(); i += 1) {
        const Offer *offer = find(order[i]);
        if (offer != NULL) {
            rows.push_back(*offer);
        }
    }
    return rows;
}

vector<Offer> Store::by_product(const string &product) const {
    vector<Offer> rows;
    vector<Offer> everything = all();
    for (size_t i = 0; i < everything.size(); i += 1) {
        if (everything[i].product == product) {
            rows.push_back(everything[i]);
        }
    }
    return rows;
}

vector<Offer> Store::buyable_by_product(const string &product) const {
    vector<Offer> rows;
    vector<Offer> everything = all();
    for (size_t i = 0; i < everything.size(); i += 1) {
        if (everything[i].product != product) {
            continue;
        }
        if (!everything[i].buyable()) {
            continue;
        }
        rows.push_back(everything[i]);
    }
    return rows;
}
