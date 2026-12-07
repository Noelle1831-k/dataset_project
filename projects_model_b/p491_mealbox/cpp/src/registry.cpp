#include "common.hpp"

namespace engine {

void Registry::add_user(const Subscriber& user) {
    if (!users.emplace(user.uid, user).second) {
        throw DomainError{Status::Exists};
    }
}

Subscriber& Registry::get_user(const string& uid) {
    auto found = users.find(uid);
    if (found == users.end()) {
        throw DomainError{Status::NotFound};
    }
    return found->second;
}

void Registry::add_item(const Item& item) {
    if (!menu.emplace(item.item_id, item).second) {
        throw DomainError{Status::Exists};
    }
}

const Item& Registry::get_item(const string& item_id) const {
    auto found = menu.find(item_id);
    if (found == menu.end()) {
        throw DomainError{Status::NotFound};
    }
    return found->second;
}

Totals Registry::basket(const Subscriber& user) const {
    return basket_totals(user.selections, menu);
}

size_t Registry::subscriber_count() const {
    return users.size();
}

}  // namespace engine
