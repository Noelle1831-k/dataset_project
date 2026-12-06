#include "app.h"

const char *add_object(Catalog *cat, History *hist, const Object *obj) {
    Object empty;
    if (catalog_find(cat, obj->id) >= 0) {
        return "EXISTS";
    }
    if (catalog_full(cat)) {
        return "FULL";
    }
    memset(&empty, 0, sizeof(Object));
    history_record(hist, obj->id, 0, &empty);
    if (!catalog_insert(cat, obj)) {
        return "FULL";
    }
    return NULL;
}

const char *delete_object(Catalog *cat, History *hist, int id) {
    int idx = catalog_find(cat, id);
    if (idx < 0) {
        return "NOT_FOUND";
    }
    history_record(hist, id, 1, &cat->items[idx]);
    catalog_remove(cat, id);
    return NULL;
}

const char *update_object(Catalog *cat, History *hist, int id,
                          const char *field, const char *text,
                          int has_int, int ival) {
    int idx = catalog_find(cat, id);
    int low = 0;
    int high = 0;
    int numeric = 1;
    Object *target = NULL;
    if (idx < 0) {
        return "NOT_FOUND";
    }
    if (strcmp(field, "ra") == 0) {
        low = 0;
        high = RA_MAX;
    } else if (strcmp(field, "dec") == 0) {
        low = DEC_MIN;
        high = DEC_MAX;
    } else if (strcmp(field, "mag") == 0) {
        low = MAG_MIN;
        high = MAG_MAX;
    } else if (strcmp(field, "name") == 0 || strcmp(field, "kind") == 0 ||
               strcmp(field, "cons") == 0) {
        numeric = 0;
    } else {
        return "ARG";
    }
    if (numeric) {
        if (!has_int) {
            return "ARG";
        }
        if (ival < low || ival > high) {
            return "RANGE";
        }
    } else if (text == NULL || text[0] == '\0') {
        return "ARG";
    }
    target = &cat->items[idx];
    history_record(hist, id, 1, target);
    if (numeric) {
        if (strcmp(field, "ra") == 0) {
            target->ra = ival;
        } else if (strcmp(field, "dec") == 0) {
            target->dec = ival;
        } else {
            target->mag = ival;
        }
    } else if (strcmp(field, "name") == 0) {
        strncpy(target->name, text, sizeof(target->name) - 1);
        target->name[sizeof(target->name) - 1] = '\0';
    } else if (strcmp(field, "kind") == 0) {
        strncpy(target->kind, text, sizeof(target->kind) - 1);
        target->kind[sizeof(target->kind) - 1] = '\0';
    } else {
        strncpy(target->cons, text, sizeof(target->cons) - 1);
        target->cons[sizeof(target->cons) - 1] = '\0';
    }
    return NULL;
}

const char *configure_observer(Observer *obs, int lat, int lon, int utc) {
    if (lat < LAT_MIN || lat > LAT_MAX) {
        return "RANGE";
    }
    if (lon < LON_MIN || lon > LON_MAX) {
        return "RANGE";
    }
    if (utc < 0 || utc > UTC_MAX) {
        return "RANGE";
    }
    observer_configure(obs, lat, lon, utc);
    return NULL;
}
