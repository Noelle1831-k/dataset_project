#include "common.hpp"
using namespace std;
using namespace engine;

void Repository::add_restaurant(const Restaurant &restaurant) {
    restaurants_[restaurant.rid] = restaurant;
    rid_dishes_[restaurant.rid];
}

bool Repository::has_restaurant(const string &rid) const {
    return restaurants_.count(rid) != 0;
}

const Restaurant *Repository::get_restaurant(const string &rid) const {
    auto found = restaurants_.find(rid);
    return found == restaurants_.end() ? nullptr : &found->second;
}

void Repository::add_dish(const Dish &dish) {
    dishes_[dish.did] = dish;
    rid_dishes_[dish.rid].push_back(dish.did);
}

bool Repository::has_dish(const string &did) const {
    return dishes_.count(did) != 0;
}

const Dish *Repository::get_dish(const string &did) const {
    auto found = dishes_.find(did);
    return found == dishes_.end() ? nullptr : &found->second;
}

size_t Repository::dish_count(const string &rid) const {
    auto found = rid_dishes_.find(rid);
    return found == rid_dishes_.end() ? 0 : found->second.size();
}

void Repository::add_menu(const Menu &menu) {
    menus_[menu.mid] = menu;
}

bool Repository::has_menu(const string &mid) const {
    return menus_.count(mid) != 0;
}

Menu *Repository::get_menu(const string &mid) {
    auto found = menus_.find(mid);
    return found == menus_.end() ? nullptr : &found->second;
}

const Menu *Repository::get_menu(const string &mid) const {
    auto found = menus_.find(mid);
    return found == menus_.end() ? nullptr : &found->second;
}

void Repository::remove_restaurant(const string &rid) {
    auto index = rid_dishes_.find(rid);
    if (index != rid_dishes_.end()) {
        for (const string &did : index->second) {
            dishes_.erase(did);
        }
        rid_dishes_.erase(index);
    }
    restaurants_.erase(rid);
}

void Repository::remove_dish(const string &did) {
    auto found = dishes_.find(did);
    if (found == dishes_.end()) {
        return;
    }
    string rid = found->second.rid;
    dishes_.erase(found);
    auto index = rid_dishes_.find(rid);
    if (index != rid_dishes_.end()) {
        auto &ids = index->second;
        ids.erase(remove(ids.begin(), ids.end(), did), ids.end());
    }
}

void Repository::remove_menu(const string &mid) {
    menus_.erase(mid);
}

void Repository::restore_menu(const Menu &menu) {
    menus_[menu.mid] = menu;
}

vector<Menu> Repository::all_menus() const {
    vector<Menu> result;
    for (const auto &entry : menus_) {
        result.push_back(entry.second);
    }
    return result;
}

Summary Repository::counts() const {
    Summary summary;
    summary.restaurants = static_cast<i64>(restaurants_.size());
    summary.dishes = static_cast<i64>(dishes_.size());
    summary.menus = static_cast<i64>(menus_.size());
    return summary;
}
