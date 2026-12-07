#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::push(UndoKind kind, const string &key, const Menu &previous) {
    sequence_ += 1;
    UndoRecord record;
    record.kind = kind;
    record.key = key;
    record.previous = previous;
    entries_.push_back(record);
}

void Journal::record_register(const string &rid) {
    push(UndoKind::Restaurant, rid, Menu());
}

void Journal::record_dish(const string &did) {
    push(UndoKind::Dish, did, Menu());
}

void Journal::record_build(const string &mid) {
    push(UndoKind::Menu, mid, Menu());
}

void Journal::record_update(const Menu &menu) {
    push(UndoKind::MenuUpdate, menu.mid, clone_menu(menu));
}

size_t Journal::depth() const {
    return entries_.size();
}

i64 Journal::sequence() const {
    return sequence_;
}

int Journal::rollback(int steps, Repository &repository) {
    int applied = 0;
    while (applied < steps && !entries_.empty()) {
        UndoRecord record = entries_.back();
        entries_.pop_back();
        switch (record.kind) {
            case UndoKind::Restaurant:
                repository.remove_restaurant(record.key);
                break;
            case UndoKind::Dish:
                repository.remove_dish(record.key);
                break;
            case UndoKind::Menu:
                repository.remove_menu(record.key);
                break;
            case UndoKind::MenuUpdate:
                repository.restore_menu(record.previous);
                break;
        }
        applied += 1;
    }
    return applied;
}
