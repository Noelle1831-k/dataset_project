#include "app.hpp"

Item::Item(const std::string &newIdent, const std::string &newTitle,
           const std::string &newCategory, int newYear, int newRating)
    : ident(newIdent), title(newTitle), category(newCategory),
      year(newYear), rating(newRating), bookmark(0), highlight(0), notes() {
}

Item Item::clone() const {
    Item copied(ident, title, category, year, rating);
    copied.bookmark = bookmark;
    copied.highlight = highlight;
    copied.notes = notes;
    return copied;
}

int Item::noteCount() const {
    return static_cast<int>(notes.size());
}

Store::Store(int newCapacity) : capacity(newCapacity), items() {
}

int Store::count() const {
    return static_cast<int>(items.size());
}

Item *Store::find(const std::string &ident) {
    std::map<std::string, Item>::iterator found = items.find(ident);
    if (found == items.end()) {
        return NULL;
    }
    return &found->second;
}

const Item *Store::find(const std::string &ident) const {
    std::map<std::string, Item>::const_iterator found = items.find(ident);
    if (found == items.end()) {
        return NULL;
    }
    return &found->second;
}

bool Store::exists(const std::string &ident) const {
    return items.find(ident) != items.end();
}

bool Store::insert(const Item &item) {
    if (static_cast<int>(items.size()) >= capacity) {
        return false;
    }
    items.insert(std::pair<std::string, Item>(item.ident, item.clone()));
    return true;
}

bool Store::remove(const std::string &ident) {
    return items.erase(ident) > 0;
}

std::map<std::string, Item> Store::cloneData() const {
    std::map<std::string, Item> data;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        data.insert(std::pair<std::string, Item>(it->first, it->second.clone()));
    }
    return data;
}

void Store::restoreData(const std::map<std::string, Item> &data) {
    items.clear();
    for (std::map<std::string, Item>::const_iterator it = data.begin();
         it != data.end(); ++it) {
        items.insert(std::pair<std::string, Item>(it->first, it->second.clone()));
    }
}

std::vector<Item> Store::allItems() const {
    std::vector<Item> result;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        result.push_back(it->second.clone());
    }
    return result;
}


