#include "app.h"

void catalog_init(Catalog *cat) {
    cat->count = 0;
    memset(cat->items, 0, sizeof(cat->items));
}

int catalog_count(const Catalog *cat) {
    return cat->count;
}

int catalog_full(const Catalog *cat) {
    return cat->count >= MAX_OBJECTS;
}

int catalog_find(Catalog *cat, int id) {
    int i = 0;
    while (i < cat->count) {
        if (cat->items[i].id == id) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int catalog_insert(Catalog *cat, const Object *obj) {
    if (catalog_find(cat, obj->id) >= 0) {
        return 0;
    }
    if (catalog_full(cat)) {
        return 0;
    }
    cat->items[cat->count] = *obj;
    cat->count += 1;
    return 1;
}

int catalog_remove(Catalog *cat, int id) {
    int idx = catalog_find(cat, id);
    int last = 0;
    if (idx < 0) {
        return 0;
    }
    last = cat->count - 1;
    if (idx != last) {
        cat->items[idx] = cat->items[last];
    }
    cat->count -= 1;
    return 1;
}

int catalog_ids(const Catalog *cat, int *out, int cap) {
    int n = cat->count;
    int i = 0;
    if (n > cap) {
        n = cap;
    }
    while (i < n) {
        out[i] = cat->items[i].id;
        i += 1;
    }
    i = 1;
    while (i < n) {
        int key = out[i];
        int j = i - 1;
        while (j >= 0 && out[j] > key) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
        i += 1;
    }
    return n;
}

void observer_init(Observer *obs) {
    obs->lat = 0;
    obs->lon = 0;
    obs->utc = 0;
    obs->active = 0;
}

void observer_configure(Observer *obs, int lat, int lon, int utc) {
    obs->lat = lat;
    obs->lon = lon;
    obs->utc = utc;
    obs->active = 1;
}

int normalize_deg(int value, int span) {
    int r = value % span;
    if (r < 0) {
        r += span;
    }
    return r;
}

int observer_lst(const Observer *obs) {
    return normalize_deg(obs->utc * 250 + obs->lon, 360000);
}

int idiv(int num, int den) {
    int neg = 0;
    int q = 0;
    if (den == 0) {
        return 0;
    }
    neg = (num < 0) != (den < 0);
    q = abs(num) / abs(den);
    if (neg) {
        return -q;
    }
    return q;
}
