#include "common.hpp"
using namespace std;
namespace engine {
Staff *Repository::findStaff(const string &id) {
    for (Staff &item : game_.staff) if (item.id == id) return &item;
    return nullptr;
}

MenuItem *Repository::findMenu(const string &id) {
    for (MenuItem &item : game_.menu) if (item.id == id) return &item;
    return nullptr;
}

void Repository::addStaff(const string &id, i64 skill, i64 wage) {
    if (findStaff(id)) throw Error("DUPLICATE");
    game_.staff.push_back(makeStaff(id, skill, wage));
}

void Repository::addMenu(const string &id, i64 price, i64 cost, i64 quality) {
    if (findMenu(id)) throw Error("DUPLICATE");
    game_.menu.push_back(makeMenu(id, price, cost, quality));
}

void Repository::removeStaff(const string &id) {
    auto found = find_if(game_.staff.begin(), game_.staff.end(),
                         [&](const Staff &item) { return item.id == id; });
    if (found == game_.staff.end()) throw Error("NOT_FOUND");
    game_.staff.erase(found);
}

void Repository::removeMenu(const string &id) {
    auto found = find_if(game_.menu.begin(), game_.menu.end(),
                         [&](const MenuItem &item) { return item.id == id; });
    if (found == game_.menu.end()) throw Error("NOT_FOUND");
    game_.menu.erase(found);
}

i64 Repository::wages() const {
    i64 total = 0;
    for (const Staff &item : game_.staff) total += item.wage;
    return total;
}

i64 Repository::skillTotal() const {
    i64 total = 0;
    for (const Staff &item : game_.staff) total += item.skill;
    return total;
}
} // namespace engine
