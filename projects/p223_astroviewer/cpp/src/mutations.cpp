#include "app.hpp"

using namespace std;

string addObject(Catalog &cat, History &hist, const Object &obj) {
    if (catalogFind(cat, obj.id) != NULL) {
        return "EXISTS";
    }
    if (catalogFull(cat)) {
        return "FULL";
    }
    Object empty = Object();
    historyRecord(hist, obj.id, false, empty);
    if (!catalogInsert(cat, obj)) {
        return "FULL";
    }
    return "";
}

string deleteObject(Catalog &cat, History &hist, int id) {
    Object *target = catalogFind(cat, id);
    if (target == NULL) {
        return "NOT_FOUND";
    }
    historyRecord(hist, id, true, *target);
    catalogRemove(cat, id);
    return "";
}

string updateObject(Catalog &cat, History &hist, int id,
                    const string &field, const string &text,
                    bool hasInt, int ival) {
    Object *target = catalogFind(cat, id);
    if (target == NULL) {
        return "NOT_FOUND";
    }
    if (field != "ra" && field != "dec" && field != "mag" &&
        field != "name" && field != "kind" && field != "cons") {
        return "ARG";
    }
    int low = 0;
    int high = 0;
    bool numeric = true;
    if (field == "ra") {
        low = 0;
        high = RA_MAX;
    } else if (field == "dec") {
        low = LAT_MIN;
        high = LAT_MAX;
    } else if (field == "mag") {
        low = MAG_MIN;
        high = MAG_MAX;
    } else {
        numeric = false;
    }
    if (numeric) {
        if (!hasInt) {
            return "ARG";
        }
        if (ival < low || ival > high) {
            return "RANGE";
        }
    } else if (text.empty()) {
        return "ARG";
    }
    historyRecord(hist, id, true, *target);
    if (numeric) {
        if (field == "ra") {
            target->ra = ival;
        } else if (field == "dec") {
            target->dec = ival;
        } else {
            target->mag = ival;
        }
    } else if (field == "name") {
        target->name = text;
    } else if (field == "kind") {
        target->kind = text;
    } else {
        target->cons = text;
    }
    return "";
}

string configureObserver(Observer &obs, int lat, int lon, int utc) {
    if (lat < LAT_MIN || lat > LAT_MAX) {
        return "RANGE";
    }
    if (lon < LON_MIN || lon > LON_MAX) {
        return "RANGE";
    }
    if (utc < 0 || utc > UTC_MAX) {
        return "RANGE";
    }
    observerConfigure(obs, lat, lon, utc);
    return "";
}
