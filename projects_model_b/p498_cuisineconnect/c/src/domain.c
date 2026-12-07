#include "common.h"

static const char *valid_tags[] = {"vegan", "glutenfree", "spicy", "dairy", "nutfree", "keto", NULL};

static int tag_valid(const char *tag) {
    for (int index = 0; valid_tags[index] != NULL; ++index) if (strcmp(tag, valid_tags[index]) == 0) return 1;
    return 0;
}

int dom_validate_id(const char *value, char out[ID_CAP], char err[ERR_CAP]) {
    size_t length = strlen(value);
    if (length == 0 || length >= ID_CAP) { strcpy(err, "BAD_ID"); return 0; }
    for (size_t index = 0; index < length; ++index) {
        unsigned char item = (unsigned char)value[index];
        if (!isalnum(item) && item != '_' && item != '-') { strcpy(err, "BAD_ID"); return 0; }
    }
    strcpy(out, value);
    return 1;
}

int dom_make_dish(const char *did, const char *rest, int64_t price, int64_t prep,
                  char tags[MAX_TAGS][TAG_CAP], int tag_count, Dish *out, char err[ERR_CAP]) {
    if (price < 0 || price > 1000000 || prep < 0 || prep > 240) { strcpy(err, "BAD_RANGE"); return 0; }
    if (!dom_validate_id(did, out->did, err) || !dom_validate_id(rest, out->rest, err)) return 0;
    out->price = price; out->prep = prep; out->tag_count = 0;
    for (int index = 0; index < tag_count; ++index) {
        lex_lower(tags[index]);
        if (!tag_valid(tags[index])) { strcpy(err, "BAD_TAG"); return 0; }
        int duplicate = 0;
        for (int prior = 0; prior < out->tag_count; ++prior) if (strcmp(tags[index], out->tags[prior]) == 0) duplicate = 1;
        if (duplicate) continue;
        strcpy(out->tags[out->tag_count], tags[index]); out->tag_count++;
    }
    for (int left = 0; left < out->tag_count; ++left) {
        for (int right = left + 1; right < out->tag_count; ++right) {
            if (strcmp(out->tags[left], out->tags[right]) > 0) {
                char temp[TAG_CAP]; strcpy(temp, out->tags[left]);
                strcpy(out->tags[left], out->tags[right]); strcpy(out->tags[right], temp);
            }
        }
    }
    return 1;
}

static int check_slot(const Dish *dish, const char *mode, int64_t slot, char err[ERR_CAP]) {
    if (strcmp(mode, "delivery") != 0 && strcmp(mode, "pickup") != 0) { strcpy(err, "BAD_CHOICE"); return 0; }
    if (slot < 0 || slot > 1440) { strcpy(err, "BAD_RANGE"); return 0; }
    int64_t lead = strcmp(mode, "delivery") == 0 ? 15 : 10;
    if (slot < dish->prep + lead) { strcpy(err, "SLOT_WINDOW"); return 0; }
    return 1;
}

static int check_note(const char *note, char out[NOTE_CAP], char err[ERR_CAP]) {
    size_t length = strlen(note);
    if (length == 0 || length >= NOTE_CAP) { strcpy(err, "BAD_NOTE"); return 0; }
    for (size_t index = 0; index < length; ++index) {
        unsigned char item = (unsigned char)note[index];
        if (!isalnum(item) && item != '_' && item != '-') { strcpy(err, "BAD_NOTE"); return 0; }
    }
    strcpy(out, note);
    return 1;
}

int dom_make_order(const char *oid, const Dish *dish, int64_t qty, const char *mode,
                   int64_t slot, const char *note, Order *out, char err[ERR_CAP]) {
    if (qty < 1 || qty > 9) { strcpy(err, "BAD_QTY"); return 0; }
    if (!check_slot(dish, mode, slot, err)) return 0;
    if (!dom_validate_id(oid, out->oid, err)) return 0;
    out->qty = qty; out->slot = slot;
    strcpy(out->did, dish->did); strcpy(out->mode, mode);
    if (!check_note(note, out->note, err)) return 0;
    out->status = ORDER_ACTIVE;
    return 1;
}

int dom_modify_order(const Order *order, const Dish *dish, int64_t qty, const char *mode,
                     int64_t slot, const char *note, Order *out, char err[ERR_CAP]) {
    if (order->status != ORDER_ACTIVE) { strcpy(err, "NOT_ACTIVE"); return 0; }
    return dom_make_order(order->oid, dish, qty, mode, slot, note, out, err);
}

int64_t dom_total(const Order *order, const Dish *dish) {
    return dish->price * order->qty + (strcmp(order->mode, "delivery") == 0 ? 299 : 0);
}

const char *dom_status(OrderStatus status) { return status == ORDER_ACTIVE ? "active" : "cancelled"; }
