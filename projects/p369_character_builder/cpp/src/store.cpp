#include "app.hpp"

Character::Character() {
    level = 1;
    strv = 10;
    dexv = 10;
    intv = 10;
    vitv = 10;
}

Character::Character(const std::string &c, const std::string &n,
                     const std::string &r, const std::string &k) {
    cid = c;
    name = n;
    race = r;
    klass = k;
    level = 1;
    strv = 10;
    dexv = 10;
    intv = 10;
    vitv = 10;
}

Store::Store() {
    points = 10;
    total_created = 0;
    total_deleted = 0;
}

static void rebuild_index(Store &store) {
    store.index.clear();
    for (size_t i = 0; i < store.items.size(); i += 1) {
        store.index[store.items[i].cid] = (int)i;
    }
}

void Store::reset(long long budget) {
    points = budget;
    total_created = 0;
    total_deleted = 0;
    items.clear();
    index.clear();
}

Character *Store::lookup(const std::string &cid) {
    std::map<std::string, int>::iterator it = index.find(cid);
    if (it == index.end()) {
        return NULL;
    }
    int pos = it->second;
    if (pos < 0 || pos >= (int)items.size()) {
        return NULL;
    }
    if (items[pos].cid != cid) {
        return NULL;
    }
    return &items[pos];
}

bool Store::has(const std::string &cid) const {
    std::map<std::string, int>::const_iterator it = index.find(cid);
    if (it == index.end()) {
        return false;
    }
    int pos = it->second;
    if (pos < 0 || pos >= (int)items.size()) {
        return false;
    }
    return items[pos].cid == cid;
}

void Store::add(const Character &ch) {
    index[ch.cid] = (int)items.size();
    items.push_back(ch);
    total_created += 1;
}

bool Store::remove(const std::string &cid, Character *out) {
    std::map<std::string, int>::iterator it = index.find(cid);
    if (it == index.end()) {
        return false;
    }
    int pos = it->second;
    if (pos < 0 || pos >= (int)items.size()) {
        return false;
    }
    if (out != NULL) {
        *out = items[pos];
    }
    items.erase(items.begin() + pos);
    rebuild_index(*this);
    total_deleted += 1;
    return true;
}

void Store::insert_at(int pos, const Character &ch) {
    int slot = pos;
    if (slot < 0) {
        slot = 0;
    }
    if (slot > (int)items.size()) {
        slot = (int)items.size();
    }
    items.insert(items.begin() + slot, ch);
    rebuild_index(*this);
}

int Store::count() const {
    return (int)items.size();
}
