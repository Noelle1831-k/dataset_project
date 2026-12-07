#include "app.hpp"

using namespace std;

Record::Record() {
    kind = "";
    id = "";
    has_before = false;
}

Record make_record(const string &kind, const Offer &offer, bool has_before) {
    Record rec;
    rec.kind = kind;
    rec.id = offer.oid;
    rec.has_before = has_before;
    if (has_before) {
        rec.before = offer;
    }
    return rec;
}

static bool field_limits(const string &field, long long *low, long long *high) {
    if (field == "base") {
        *low = 1;
        *high = 99999999;
        return true;
    }
    if (field == "ship") {
        *low = 0;
        *high = 9999999;
        return true;
    }
    if (field == "coupon") {
        *low = 0;
        *high = 9000;
        return true;
    }
    if (field == "stock") {
        *low = 0;
        *high = 100000;
        return true;
    }
    if (field == "rating") {
        *low = 0;
        *high = 500;
        return true;
    }
    return false;
}

static bool numeric_fields(const vector<string> &args, size_t offset, long long *slot) {
    long long base = 0;
    long long ship = 0;
    long long coupon = 0;
    long long stock = 0;
    long long rating = 0;
    if (!parse_int(args[offset], &base)) {
        return false;
    }
    if (!parse_int(args[offset + 1], &ship)) {
        return false;
    }
    if (!parse_int(args[offset + 2], &coupon)) {
        return false;
    }
    if (!parse_int(args[offset + 3], &stock)) {
        return false;
    }
    if (!parse_int(args[offset + 4], &rating)) {
        return false;
    }
    if (base < 1 || base > 99999999) {
        return false;
    }
    if (ship < 0 || ship > 9999999) {
        return false;
    }
    if (coupon < 0 || coupon > 9000) {
        return false;
    }
    if (stock < 0 || stock > 100000) {
        return false;
    }
    if (rating < 0 || rating > 500) {
        return false;
    }
    slot[0] = base;
    slot[1] = ship;
    slot[2] = coupon;
    slot[3] = stock;
    slot[4] = rating;
    return true;
}

bool create_offer(Store &store, const vector<string> &args, Record *rec, string *err) {
    if (args.size() != 8) {
        *err = "BAD_ARG";
        return false;
    }
    if (!is_ident(args[0]) || !is_ident(args[1]) || !is_ident(args[2])) {
        *err = "BAD_ARG";
        return false;
    }
    long long slot[5];
    if (!numeric_fields(args, 3, slot)) {
        *err = "BAD_ARG";
        return false;
    }
    if (store.get(args[0]) != NULL) {
        *err = "DUP_ID";
        return false;
    }
    if (store.full()) {
        *err = "TOO_MANY";
        return false;
    }
    Offer offer(args[0], args[1], args[2], slot[0], slot[1], slot[2], slot[3], slot[4]);
    store.put(offer);
    *rec = make_record("add", offer, false);
    return true;
}

bool set_field(Store &store, const vector<string> &args, Record *rec, string *err) {
    if (args.size() != 3) {
        *err = "BAD_ARG";
        return false;
    }
    Offer *offer = store.get(args[0]);
    if (offer == NULL) {
        *err = "NO_ID";
        return false;
    }
    long long low = 0;
    long long high = 0;
    if (!field_limits(args[1], &low, &high)) {
        *err = "BAD_FIELD";
        return false;
    }
    long long value = 0;
    if (!parse_int(args[2], &value)) {
        *err = "BAD_ARG";
        return false;
    }
    if (value < low || value > high) {
        *err = "BAD_ARG";
        return false;
    }
    Offer before = *offer;
    if (args[1] == "base") {
        offer->base = value;
    } else if (args[1] == "ship") {
        offer->ship = value;
    } else if (args[1] == "coupon") {
        offer->coupon = value;
    } else if (args[1] == "stock") {
        offer->stock = value;
    } else {
        offer->rating = value;
    }
    *rec = make_record("update", before, true);
    return true;
}

bool replace_fields(Store &store, const vector<string> &args, Record *rec, string *err) {
    if (args.size() != 6) {
        *err = "BAD_ARG";
        return false;
    }
    Offer *offer = store.get(args[0]);
    if (offer == NULL) {
        *err = "NO_ID";
        return false;
    }
    long long slot[5];
    if (!numeric_fields(args, 1, slot)) {
        *err = "BAD_ARG";
        return false;
    }
    Offer before = *offer;
    offer->base = slot[0];
    offer->ship = slot[1];
    offer->coupon = slot[2];
    offer->stock = slot[3];
    offer->rating = slot[4];
    *rec = make_record("update", before, true);
    return true;
}

bool delete_offer(Store &store, const vector<string> &args, Record *rec, string *err) {
    if (args.size() != 1) {
        *err = "BAD_ARG";
        return false;
    }
    Offer removed;
    if (!store.remove(args[0], &removed)) {
        *err = "NO_ID";
        return false;
    }
    *rec = make_record("delete", removed, true);
    return true;
}
