#include "app.hpp"

using namespace std;

Reply::Reply() {
    err = "";
    recorded = false;
}

Item buildItem(long long item_id, const string &name, const string &cat,
               long long qty, long long value, long long expires, bool &ok) {
    Item item;
    ok = false;
    if (!inRange(item_id, 1, 999999)) {
        return item;
    }
    if (!isToken(name) || !isToken(cat)) {
        return item;
    }
    if (!inRange(qty, 0, MAX_QTY)) {
        return item;
    }
    if (!inRange(value, 0, MAX_VALUE)) {
        return item;
    }
    if (!inRange(expires, 0, MAX_EXPIRES)) {
        return item;
    }
    item.id = (int)item_id;
    item.name = name;
    item.cat = cat;
    item.qty = (int)qty;
    item.value = (int)value;
    item.expires = (int)expires;
    ok = true;
    return item;
}

Reply addItem(Store &store, const vector<string> &tokens) {
    Reply reply;
    if (tokens.size() != 6) {
        reply.err = "ARG";
        return reply;
    }
    long long item_id = 0;
    long long qty = 0;
    long long value = 0;
    long long expires = 0;
    if (!parseIntStrict(tokens[0], item_id) || !parseIntStrict(tokens[3], qty) ||
        !parseIntStrict(tokens[4], value) || !parseIntStrict(tokens[5], expires)) {
        reply.err = "ARG";
        return reply;
    }
    bool ok = false;
    Item item = buildItem(item_id, tokens[1], tokens[2], qty, value, expires, ok);
    if (!ok) {
        reply.err = "ARG";
        return reply;
    }
    if (store.has(item.id)) {
        reply.err = "DUP_ID";
        return reply;
    }
    if (store.atCapacity()) {
        reply.err = "ARG";
        return reply;
    }
    store.put(item);
    reply.lines.push_back("OK ADD " + to_string(item.id) + " " + to_string(item.total()));
    reply.entry.kind = "ADD";
    reply.entry.id = item.id;
    reply.recorded = true;
    return reply;
}

Reply updateItem(Store &store, const vector<string> &tokens) {
    Reply reply;
    vector<long long> nums;
    if (!parseFields(tokens, 4, nums)) {
        reply.err = "ARG";
        return reply;
    }
    Item *current = store.get((int)nums[0]);
    if (current == NULL) {
        reply.err = "NO_ID";
        return reply;
    }
    if (!inRange(nums[1], 0, MAX_QTY) || !inRange(nums[2], 0, MAX_VALUE) ||
        !inRange(nums[3], 0, MAX_EXPIRES)) {
        reply.err = "ARG";
        return reply;
    }
    Item before = *current;
    current->qty = (int)nums[1];
    current->value = (int)nums[2];
    current->expires = (int)nums[3];
    store.revision += 1;
    reply.lines.push_back("OK UPDATE " + to_string(before.id) + " " + to_string(current->total()));
    reply.entry.kind = "UPDATE";
    reply.entry.item = before;
    reply.entry.id = before.id;
    reply.recorded = true;
    return reply;
}

Reply removeItem(Store &store, const vector<string> &tokens) {
    Reply reply;
    if (tokens.size() != 1) {
        reply.err = "ARG";
        return reply;
    }
    long long item_id = 0;
    if (!parseIntStrict(tokens[0], item_id)) {
        reply.err = "ARG";
        return reply;
    }
    Item *current = store.get((int)item_id);
    if (current == NULL) {
        reply.err = "NO_ID";
        return reply;
    }
    Item snapshot = *current;
    store.drop(snapshot.id);
    reply.lines.push_back("OK REMOVE " + to_string(snapshot.id));
    reply.entry.kind = "REMOVE";
    reply.entry.item = snapshot;
    reply.entry.id = snapshot.id;
    reply.recorded = true;
    return reply;
}

Reply tickItems(Store &store, const vector<string> &tokens) {
    Reply reply;
    if (tokens.size() != 1) {
        reply.err = "ARG";
        return reply;
    }
    long long steps = 0;
    if (!parseIntStrict(tokens[0], steps) || !inRange(steps, 1, 10000)) {
        reply.err = "ARG";
        return reply;
    }
    vector<int> expired_ids;
    for (int i = 0; i < (int)store.items.size(); i++) {
        Item &item = store.items[i];
        reply.entry.touched.push_back(make_pair(item.id, item.expires));
        if (item.expires == 0) {
            continue;
        }
        if (item.expires <= (int)steps) {
            item.expires = 0;
            expired_ids.push_back(item.id);
        } else {
            item.expires = item.expires - (int)steps;
        }
    }
    store.revision += 1;
    reply.lines.push_back("OK TICK " + to_string((long long)steps) + " " +
                          to_string((long long)expired_ids.size()));
    for (int i = 0; i < (int)expired_ids.size(); i++) {
        reply.lines.push_back("EXPIRE " + to_string(expired_ids[i]));
    }
    vector<pair<int, int> > warnings;
    for (int i = 0; i < (int)store.items.size(); i++) {
        const Item &item = store.items[i];
        if (item.expires > 0 && item.expires <= 3) {
            warnings.push_back(make_pair(item.expires, item.id));
        }
    }
    sort(warnings.begin(), warnings.end());
    for (int i = 0; i < (int)warnings.size(); i++) {
        reply.lines.push_back("WARN " + to_string(warnings[i].second) + " " +
                              to_string(warnings[i].first));
    }
    reply.entry.kind = "TICK";
    reply.recorded = true;
    return reply;
}
