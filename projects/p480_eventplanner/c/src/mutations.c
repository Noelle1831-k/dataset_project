#include "app.h"

void cmd_event(Store *store, History *hist, char *toks[], int count) {
    int eid = 0;
    int guests = 0;
    int budget = 0;
    int date = 0;
    char etype[16];
    Event event;
    memset(&event, 0, sizeof(event));
    if (count != 7) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &eid)
            || !parse_event_type(toks[2], etype)
            || !parse_int(toks[3], 1, 100000, &guests)
            || !parse_int(toks[4], 1, 100000000, &budget)
            || !parse_int(toks[5], 20000101, 20991231, &date)
            || !parse_requirements(toks[6], &event)) {
        printf("ERR ARG\n");
        return;
    }
    if (find_event(store, eid) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (store->event_count >= MAX_EVENTS) {
        printf("ERR LIMIT\n");
        return;
    }
    hist_push(hist, store);
    event.eid = eid;
    strcpy(event.etype, etype);
    event.guests = guests;
    event.budget = budget;
    event.date = date;
    add_event(store, &event);
    printf("OK EVENT %d\n", eid);
}

void cmd_vendor(Store *store, History *hist, char *toks[], int count) {
    int vid = 0;
    int price = 0;
    int capacity = 0;
    int rating = 0;
    char category[16];
    char name[32];
    char tags[32];
    Vendor vendor;
    memset(&vendor, 0, sizeof(vendor));
    if (count != 8) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &vid)
            || !parse_category(toks[2], category)
            || !parse_name(toks[3], name)
            || !parse_int(toks[4], 1, 100000000, &price)
            || !parse_int(toks[5], 1, 100000, &capacity)
            || !parse_int(toks[6], 0, 10000, &rating)
            || !parse_tags(toks[7], tags)) {
        printf("ERR ARG\n");
        return;
    }
    if (find_vendor(store, vid) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (store->vendor_count >= MAX_VENDORS) {
        printf("ERR LIMIT\n");
        return;
    }
    hist_push(hist, store);
    vendor.vid = vid;
    strcpy(vendor.category, category);
    strcpy(vendor.name, name);
    strcpy(vendor.tags, tags);
    vendor.price = price;
    vendor.capacity = capacity;
    vendor.rating = rating;
    add_vendor(store, &vendor);
    printf("OK VENDOR %d %s\n", vid, category);
}

void cmd_update(Store *store, History *hist, char *toks[], int count) {
    int vid = 0;
    int price = 0;
    int capacity = 0;
    int rating = 0;
    Vendor *vendor = NULL;
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &vid)
            || !parse_int(toks[2], 1, 100000000, &price)
            || !parse_int(toks[3], 1, 100000, &capacity)
            || !parse_int(toks[4], 0, 10000, &rating)) {
        printf("ERR ARG\n");
        return;
    }
    vendor = find_vendor(store, vid);
    if (vendor == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    hist_push(hist, store);
    vendor->price = price;
    vendor->capacity = capacity;
    vendor->rating = rating;
    printf("OK UPDATE %d\n", vid);
}

void cmd_remove(Store *store, History *hist, char *toks[], int count) {
    int vid = 0;
    int i = 0;
    int slot = -1;
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &vid)) {
        printf("ERR ARG\n");
        return;
    }
    for (i = 0; i < store->vendor_count; i += 1) {
        if (store->vendors[i].vid == vid) {
            slot = i;
        }
    }
    if (slot < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    hist_push(hist, store);
    for (i = slot; i + 1 < store->vendor_count; i += 1) {
        store->vendors[i] = store->vendors[i + 1];
    }
    store->vendor_count -= 1;
    printf("OK REMOVE %d\n", vid);
}
