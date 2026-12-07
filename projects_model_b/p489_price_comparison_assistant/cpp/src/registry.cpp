#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::has(const string &offerId) const {
    return offers_.find(offerId) != offers_.end();
}

const Offer *Registry::find(const string &offerId) const {
    auto found = offers_.find(offerId);
    return found == offers_.end() ? nullptr : &found->second;
}

void Registry::add(const Offer &offer) {
    offers_[offer.offerId] = offer;
}

void Registry::save(const Offer &offer) {
    offers_[offer.offerId] = offer;
}

bool Registry::remove(const string &offerId) {
    return offers_.erase(offerId) > 0;
}

size_t Registry::size() const {
    return offers_.size();
}

vector<Offer> Registry::all() const {
    vector<Offer> result;
    result.reserve(offers_.size());
    for (const auto &entry : offers_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Offer &left, const Offer &right) {
        return left.offerId < right.offerId;
    });
    return result;
}

vector<Offer> Registry::forProduct(const string &productId) const {
    vector<Offer> result;
    for (const Offer &offer : all()) {
        if (offer.productId == productId) {
            result.push_back(offer);
        }
    }
    return result;
}

Snapshot Registry::snapshot() const {
    return all();
}

void Registry::restore(const Snapshot &snapshot) {
    offers_.clear();
    for (const Offer &offer : snapshot) {
        offers_[offer.offerId] = offer;
    }
}

pair<size_t, size_t> Registry::counts(const vector<Offer> &offers) const {
    set<string> products;
    set<string> retailers;
    for (const Offer &offer : offers) {
        products.insert(offer.productId);
        retailers.insert(offer.retailer);
    }
    return {products.size(), retailers.size()};
}

}  // namespace engine
