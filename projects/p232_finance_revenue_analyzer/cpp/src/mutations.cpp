#include "app.hpp"

using namespace std;

string applySource(Store &store, const string &id, const string &category, const string &targetText) {
    if (!validId(id)) {
        return "ERR ID";
    }
    if (!validCategory(category)) {
        return "ERR CAT";
    }
    long long target = 0;
    if (!parseNonNegative(targetText, target)) {
        return "ERR RANGE";
    }
    Source *existing = storeFind(store, id);
    if (existing != nullptr) {
        UndoRec rec = {"update", "SOURCE", id, existing->category, 0, 0, existing->target};
        storePush(store, rec);
        existing->category = category;
        existing->target = target;
        return "";
    }
    if (storeSize(store) >= MAX_SOURCES) {
        return "ERR STATE";
    }
    storeCreate(store, id, category);
    storeFind(store, id)->target = target;
    UndoRec rec = {"create", "SOURCE", id, "", 0, 0, 0};
    storePush(store, rec);
    return "";
}

string applyTarget(Store &store, const string &id, const string &targetText) {
    if (!validId(id)) {
        return "ERR ID";
    }
    long long target = 0;
    if (!parseNonNegative(targetText, target)) {
        return "ERR RANGE";
    }
    Source *source = storeFind(store, id);
    if (source == nullptr) {
        return "ERR MISS";
    }
    UndoRec rec = {"target", "TARGET", id, "", 0, 0, source->target};
    storePush(store, rec);
    source->target = target;
    return "";
}

string applyBook(Store &store, const string &id, const string &amountText) {
    if (!validId(id)) {
        return "ERR ID";
    }
    long long amount = 0;
    if (!parsePositive(amountText, amount)) {
        return "ERR RANGE";
    }
    Source *source = storeFind(store, id);
    if (source == nullptr) {
        return "ERR MISS";
    }
    if (source->total + amount > MAX_MAGNITUDE) {
        return "ERR RANGE";
    }
    UndoRec rec = {"book", "BOOK", id, "", amount, 1, 0};
    storePush(store, rec);
    source->total += amount;
    source->count += 1;
    return "";
}

string applyUnbook(Store &store, const string &id, const string &amountText) {
    if (!validId(id)) {
        return "ERR ID";
    }
    long long amount = 0;
    if (!parsePositive(amountText, amount)) {
        return "ERR RANGE";
    }
    Source *source = storeFind(store, id);
    if (source == nullptr) {
        return "ERR MISS";
    }
    if (amount > source->total) {
        return "ERR STATE";
    }
    long long delta = source->count > 0 ? 1 : 0;
    UndoRec rec = {"unbook", "UNBOOK", id, "", amount, delta, 0};
    storePush(store, rec);
    source->total -= amount;
    source->count -= delta;
    return "";
}
