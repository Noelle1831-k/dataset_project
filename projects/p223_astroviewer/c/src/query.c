#include "app.h"

int sin_scaled(int angle_mdeg) {
    int x = normalize_deg(angle_mdeg, 360000);
    int sign = 1;
    int deg = 0;
    long long f = 0;
    long long num = 0;
    long long den = 0;
    if (x >= 180000) {
        x -= 180000;
        sign = -1;
    }
    deg = x / 1000;
    f = (long long)deg * (180 - deg);
    num = 4LL * f * SCALE;
    den = 40500LL - f;
    return sign * (int)(num / den);
}

int cos_scaled(int angle_mdeg) {
    return sin_scaled(angle_mdeg + 90000);
}

int hour_angle(int lst_mdeg, int ra_mdeg) {
    int diff = normalize_deg(lst_mdeg - ra_mdeg, 360000);
    if (diff > 180000) {
        diff -= 360000;
    }
    return diff;
}

int altitude_mdeg(const Observer *obs, const Object *obj) {
    int ha = hour_angle(observer_lst(obs), obj->ra);
    long long term_a = (long long)sin_scaled(obj->dec) * sin_scaled(obs->lat) / SCALE;
    long long term_b = (long long)cos_scaled(obj->dec) * cos_scaled(obs->lat) / SCALE;
    long long sin_alt = 0;
    term_b = term_b * cos_scaled(ha) / SCALE;
    sin_alt = term_a + term_b;
    return (int)(sin_alt * 57296LL / SCALE);
}

int object_matches(const Object *obj, const char *needle) {
    char low[TOKEN_MAX];
    lower_copy(obj->name, low, TOKEN_MAX);
    if (starts_with(low, needle)) {
        return 1;
    }
    lower_copy(obj->cons, low, TOKEN_MAX);
    if (starts_with(low, needle)) {
        return 1;
    }
    lower_copy(obj->kind, low, TOKEN_MAX);
    if (strcmp(low, needle) == 0) {
        return 1;
    }
    return 0;
}

int search_catalog(Catalog *cat, const char *token, int *out, int cap) {
    char needle[TOKEN_MAX];
    int ids[MAX_OBJECTS];
    int n = 0;
    int hits = 0;
    int i = 0;
    lower_copy(token, needle, TOKEN_MAX);
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    while (i < n) {
        int idx = catalog_find(cat, ids[i]);
        if (idx >= 0 && object_matches(&cat->items[idx], needle) && hits < cap) {
            out[hits] = ids[i];
            hits += 1;
        }
        i += 1;
    }
    return hits;
}

int visible_catalog(Catalog *cat, const Observer *obs, int min_alt,
                    int max_mag, int *out, int cap) {
    int ids[MAX_OBJECTS];
    int alts[MAX_OBJECTS];
    int n = 0;
    int hits = 0;
    int i = 0;
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    while (i < n) {
        int idx = catalog_find(cat, ids[i]);
        if (idx >= 0) {
            int alt = 0;
            if (cat->items[idx].mag > max_mag) {
                i += 1;
                continue;
            }
            alt = altitude_mdeg(obs, &cat->items[idx]);
            if (alt < min_alt) {
                i += 1;
                continue;
            }
            ids[hits] = ids[i];
            alts[hits] = alt;
            hits += 1;
        }
        i += 1;
    }
    i = 1;
    while (i < hits) {
        int key_id = ids[i];
        int key_alt = alts[i];
        int j = i - 1;
        while (j >= 0 && (alts[j] < key_alt || (alts[j] == key_alt && ids[j] > key_id))) {
            ids[j + 1] = ids[j];
            alts[j + 1] = alts[j];
            j -= 1;
        }
        ids[j + 1] = key_id;
        alts[j + 1] = key_alt;
        i += 1;
    }
    i = 0;
    while (i < hits && i < cap) {
        out[i] = ids[i];
        i += 1;
    }
    return i;
}
