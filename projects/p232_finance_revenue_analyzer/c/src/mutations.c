#include "app.h"

static void rec_base(UndoRec *rec, const char *kind, const char *op, const char *id) {
    memset(rec, 0, sizeof(*rec));
    copy_text(rec->kind, sizeof(rec->kind), kind);
    copy_text(rec->op, sizeof(rec->op), op);
    copy_text(rec->id, sizeof(rec->id), id);
}

const char *apply_source(Store *st, const char *id, const char *category, const char *target_text) {
    if (!valid_id(id)) {
        return "ERR ID";
    }
    if (!valid_category(category)) {
        return "ERR CAT";
    }
    long long target = 0;
    if (!parse_non_negative(target_text, &target)) {
        return "ERR RANGE";
    }
    Source *existing = store_find(st, id);
    if (existing != NULL) {
        UndoRec rec;
        rec_base(&rec, "update", "SOURCE", id);
        copy_text(rec.category, sizeof(rec.category), existing->category);
        rec.target = existing->target;
        store_push(st, &rec);
        copy_text(existing->category, sizeof(existing->category), category);
        existing->target = target;
        return NULL;
    }
    if (store_size(st) >= MAX_SOURCES) {
        return "ERR STATE";
    }
    store_create(st, id, category);
    store_find(st, id)->target = target;
    UndoRec rec;
    rec_base(&rec, "create", "SOURCE", id);
    store_push(st, &rec);
    return NULL;
}

const char *apply_target(Store *st, const char *id, const char *target_text) {
    if (!valid_id(id)) {
        return "ERR ID";
    }
    long long target = 0;
    if (!parse_non_negative(target_text, &target)) {
        return "ERR RANGE";
    }
    Source *source = store_find(st, id);
    if (source == NULL) {
        return "ERR MISS";
    }
    UndoRec rec;
    rec_base(&rec, "target", "TARGET", id);
    rec.target = source->target;
    store_push(st, &rec);
    source->target = target;
    return NULL;
}

const char *apply_book(Store *st, const char *id, const char *amount_text) {
    if (!valid_id(id)) {
        return "ERR ID";
    }
    long long amount = 0;
    if (!parse_positive(amount_text, &amount)) {
        return "ERR RANGE";
    }
    Source *source = store_find(st, id);
    if (source == NULL) {
        return "ERR MISS";
    }
    if (source->total + amount > MAX_MAGNITUDE) {
        return "ERR RANGE";
    }
    UndoRec rec;
    rec_base(&rec, "book", "BOOK", id);
    rec.amount = amount;
    rec.count = 1;
    store_push(st, &rec);
    source->total += amount;
    source->count += 1;
    return NULL;
}

const char *apply_unbook(Store *st, const char *id, const char *amount_text) {
    if (!valid_id(id)) {
        return "ERR ID";
    }
    long long amount = 0;
    if (!parse_positive(amount_text, &amount)) {
        return "ERR RANGE";
    }
    Source *source = store_find(st, id);
    if (source == NULL) {
        return "ERR MISS";
    }
    if (amount > source->total) {
        return "ERR STATE";
    }
    long long delta = source->count > 0 ? 1 : 0;
    UndoRec rec;
    rec_base(&rec, "unbook", "UNBOOK", id);
    rec.amount = amount;
    rec.count = delta;
    store_push(st, &rec);
    source->total -= amount;
    source->count -= delta;
    return NULL;
}
