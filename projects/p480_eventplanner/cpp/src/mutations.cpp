#include "app.hpp"

using namespace std;

vector<string> cmd_event(Store &store, History &hist, const vector<string> &toks) {
    if (toks.size() != 7) {
        return {"ERR SYNTAX"};
    }
    int eid = 0;
    int guests = 0;
    int budget = 0;
    int date = 0;
    string etype;
    vector<string> reqs;
    if (!parse_int(toks[1], 1, 9999, eid)
            || !parse_event_type(toks[2], etype)
            || !parse_int(toks[3], 1, 100000, guests)
            || !parse_int(toks[4], 1, 100000000, budget)
            || !parse_int(toks[5], 20000101, 20991231, date)
            || !parse_requirements(toks[6], reqs)) {
        return {"ERR ARG"};
    }
    if (find_event(store, eid) != NULL) {
        return {"ERR DUP_ID"};
    }
    if (store.events.size() >= 128u) {
        return {"ERR LIMIT"};
    }
    hist_push(hist, store);
    Event event;
    event.eid = eid;
    event.etype = etype;
    event.guests = guests;
    event.budget = budget;
    event.date = date;
    event.reqs = reqs;
    add_event(store, event);
    return {"OK EVENT " + to_string(eid)};
}

vector<string> cmd_vendor(Store &store, History &hist, const vector<string> &toks) {
    if (toks.size() != 8) {
        return {"ERR SYNTAX"};
    }
    int vid = 0;
    int price = 0;
    int capacity = 0;
    int rating = 0;
    string category;
    string name;
    string tags;
    if (!parse_int(toks[1], 1, 9999, vid)
            || !parse_category(toks[2], category)
            || !parse_name(toks[3], name)
            || !parse_int(toks[4], 1, 100000000, price)
            || !parse_int(toks[5], 1, 100000, capacity)
            || !parse_int(toks[6], 0, 10000, rating)
            || !parse_tags(toks[7], tags)) {
        return {"ERR ARG"};
    }
    if (find_vendor(store, vid) != NULL) {
        return {"ERR DUP_ID"};
    }
    if (store.vendors.size() >= 256u) {
        return {"ERR LIMIT"};
    }
    hist_push(hist, store);
    Vendor vendor;
    vendor.vid = vid;
    vendor.category = category;
    vendor.name = name;
    vendor.price = price;
    vendor.capacity = capacity;
    vendor.rating = rating;
    vendor.tags = tags;
    add_vendor(store, vendor);
    return {"OK VENDOR " + to_string(vid) + " " + category};
}

vector<string> cmd_update(Store &store, History &hist, const vector<string> &toks) {
    if (toks.size() != 5) {
        return {"ERR SYNTAX"};
    }
    int vid = 0;
    int price = 0;
    int capacity = 0;
    int rating = 0;
    if (!parse_int(toks[1], 1, 9999, vid)
            || !parse_int(toks[2], 1, 100000000, price)
            || !parse_int(toks[3], 1, 100000, capacity)
            || !parse_int(toks[4], 0, 10000, rating)) {
        return {"ERR ARG"};
    }
    Vendor *vendor = find_vendor(store, vid);
    if (vendor == NULL) {
        return {"ERR NOT_FOUND"};
    }
    hist_push(hist, store);
    vendor->price = price;
    vendor->capacity = capacity;
    vendor->rating = rating;
    return {"OK UPDATE " + to_string(vid)};
}

vector<string> cmd_remove(Store &store, History &hist, const vector<string> &toks) {
    if (toks.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int vid = 0;
    if (!parse_int(toks[1], 1, 9999, vid)) {
        return {"ERR ARG"};
    }
    if (find_vendor(store, vid) == NULL) {
        return {"ERR NOT_FOUND"};
    }
    hist_push(hist, store);
    for (size_t i = 0; i < store.vendors.size(); i += 1) {
        if (store.vendors[i].vid == vid) {
            store.vendors.erase(store.vendors.begin() + static_cast<long>(i));
            break;
        }
    }
    return {"OK REMOVE " + to_string(vid)};
}
