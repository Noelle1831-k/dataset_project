#include "app.hpp"

#include <iostream>

using namespace std;

static void fail(const string &code) {
    cout << "ERR " << code << '\n';
}

void cmd_add(Store &store, History &history,
             const vector<string> &args) {
    if (args.size() != 5) {
        fail("ARG");
        return;
    }
    const string &kind = args[0];
    const string &habitat = args[1];
    const string &name = args[4];
    long long rarity = 0;
    long long count = 0;
    if (!parse_integer(args[2], rarity) || !parse_integer(args[3], count) ||
        !valid_name(name)) {
        fail("ARG");
        return;
    }
    if (!is_kind(kind) || !is_habitat(habitat)) {
        fail("DOMAIN");
        return;
    }
    if (rarity < 1 || rarity > 100 || count < 1 || count > 999) {
        fail("DOMAIN");
        return;
    }
    Entity *entity = add_entity(store, kind, habitat,
        static_cast<int>(rarity), static_cast<int>(count), name);
    if (entity == nullptr) {
        fail("LIMIT");
        return;
    }
    record_add(history, entity->id);
    cout << "OK " << entity->id << '\n';
}

void cmd_update(Store &store, History &history,
                const vector<string> &args) {
    if (args.size() != 3) {
        fail("ARG");
        return;
    }
    int ident = 0;
    if (!parse_id(args[0], ident)) {
        fail("ARG");
        return;
    }
    int index = find_index(store, ident);
    if (index < 0) {
        fail("MISSING");
        return;
    }
    const string &field = args[1];
    const string &value = args[2];
    if (!is_field(field)) {
        fail("DOMAIN");
        return;
    }
    Entity before = store.items[index];
    Entity updated = before;
    if (field == "kind") {
        if (!is_kind(value)) {
            fail("DOMAIN");
            return;
        }
        updated.kind = value;
    } else if (field == "habitat") {
        if (!is_habitat(value)) {
            fail("DOMAIN");
            return;
        }
        updated.habitat = value;
    } else if (field == "rarity") {
        long long number = 0;
        if (!parse_integer(value, number)) {
            fail("ARG");
            return;
        }
        if (number < 1 || number > 100) {
            fail("DOMAIN");
            return;
        }
        updated.rarity = static_cast<int>(number);
    } else if (field == "count") {
        long long number = 0;
        if (!parse_integer(value, number)) {
            fail("ARG");
            return;
        }
        if (number < 1 || number > 999) {
            fail("DOMAIN");
            return;
        }
        updated.count = static_cast<int>(number);
    } else {
        if (!valid_name(value)) {
            fail("ARG");
            return;
        }
        updated.name = value;
    }
    record_update(history, index, before);
    replace_index(store, index, updated);
    cout << "OK " << ident << '\n';
}

void cmd_delete(Store &store, History &history,
                const vector<string> &args) {
    if (args.size() != 1) {
        fail("ARG");
        return;
    }
    int ident = 0;
    if (!parse_id(args[0], ident)) {
        fail("ARG");
        return;
    }
    int index = find_index(store, ident);
    if (index < 0) {
        fail("MISSING");
        return;
    }
    Entity removed;
    if (!remove_index(store, index, removed)) {
        fail("MISSING");
        return;
    }
    record_delete(history, index, removed);
    cout << "OK " << ident << '\n';
}
