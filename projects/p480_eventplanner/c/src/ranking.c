#include "app.h"

long long vendor_score(const Vendor *vendor, const Event *event) {
    long long fit = (long long)vendor->capacity * 10000LL / (event->guests * 2);
    long long raw_price = 0;
    long long price_bp = 0;
    if (fit > 10000LL) {
        fit = 10000LL;
    }
    raw_price = (long long)vendor->price * 10000LL / event->budget;
    if (raw_price > 10000LL) {
        raw_price = 10000LL;
    }
    price_bp = 10000LL - raw_price;
    return ((long long)vendor->rating * 5LL + fit * 3LL + price_bp * 2LL) / 10LL;
}

bool eligible(const Vendor *vendor, const Event *event) {
    return vendor->capacity >= event->guests && vendor->price <= event->budget;
}

bool better(const Vendor *candidate, const Vendor *current, const Event *event) {
    long long left = vendor_score(candidate, event);
    long long right = vendor_score(current, event);
    if (left != right) {
        return left > right;
    }
    if (candidate->price != current->price) {
        return candidate->price < current->price;
    }
    return candidate->vid < current->vid;
}

Plan plan_event(Store *store, const Event *event) {
    Plan plan;
    int used[MAX_VENDORS];
    int used_count = 0;
    int i = 0;
    int j = 0;
    memset(&plan, 0, sizeof(plan));
    plan.remaining = event->budget;
    for (i = 0; i < event->req_count; i += 1) {
        const Vendor *best = NULL;
        const char *category = event->reqs[i];
        for (j = 0; j < store->vendor_count; j += 1) {
            const Vendor *vendor = &store->vendors[j];
            int seen = 0;
            int k = 0;
            if (strcmp(vendor->category, category) != 0) {
                continue;
            }
            for (k = 0; k < used_count; k += 1) {
                if (used[k] == vendor->vid) {
                    seen = 1;
                }
            }
            if (seen) {
                continue;
            }
            if (!eligible(vendor, event)) {
                continue;
            }
            if ((long long)vendor->price > plan.remaining) {
                continue;
            }
            if (best == NULL || better(vendor, best, event)) {
                best = vendor;
            }
        }
        if (best == NULL) {
            strcpy(plan.missed[plan.missed_count], category);
            plan.missed_count += 1;
            continue;
        }
        used[used_count] = best->vid;
        used_count += 1;
        plan.remaining -= best->price;
        plan.assigned_vendor[plan.assigned_count] = best;
        strcpy(plan.assigned_cat[plan.assigned_count], category);
        plan.assigned_count += 1;
    }
    return plan;
}

void cmd_plan(Store *store, char *toks[], int count) {
    int eid = 0;
    int i = 0;
    long long spent = 0;
    Event *event = NULL;
    Plan plan;
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &eid)) {
        printf("ERR ARG\n");
        return;
    }
    event = find_event(store, eid);
    if (event == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    plan = plan_event(store, event);
    spent = (long long)event->budget - plan.remaining;
    printf("PLAN %d\n", eid);
    for (i = 0; i < plan.assigned_count; i += 1) {
        const Vendor *vendor = plan.assigned_vendor[i];
        printf("ASSIGN %s %d %s %d\n", plan.assigned_cat[i], vendor->vid,
               vendor->name, vendor->price);
    }
    for (i = 0; i < plan.missed_count; i += 1) {
        printf("MISS %s\n", plan.missed[i]);
    }
    printf("TOTAL %lld %lld\n", spent, plan.remaining);
}

static bool rec_better(const Vendor *a, const Vendor *b, const Event *event) {
    long long sa = vendor_score(a, event);
    long long sb = vendor_score(b, event);
    if (sa != sb) {
        return sa > sb;
    }
    if (a->price != b->price) {
        return a->price < b->price;
    }
    return a->vid < b->vid;
}

void cmd_recommend(Store *store, char *toks[], int count) {
    const Vendor *picked[MAX_VENDORS];
    int n = 0;
    int i = 0;
    int j = 0;
    int limit = 0;
    int eid = 0;
    int shown = 0;
    char category[16];
    Event *event = NULL;
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &eid)
            || !parse_category(toks[2], category)
            || !parse_int(toks[3], 1, 20, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    event = find_event(store, eid);
    if (event == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    for (i = 0; i < store->vendor_count; i += 1) {
        const Vendor *vendor = &store->vendors[i];
        if (strcmp(vendor->category, category) == 0 && eligible(vendor, event)) {
            picked[n] = vendor;
            n += 1;
        }
    }
    for (i = 0; i < n; i += 1) {
        int best = i;
        for (j = i + 1; j < n; j += 1) {
            if (rec_better(picked[j], picked[best], event)) {
                best = j;
            }
        }
        if (best != i) {
            const Vendor *swap = picked[i];
            picked[i] = picked[best];
            picked[best] = swap;
        }
    }
    shown = (limit < n) ? limit : n;
    for (i = 0; i < shown; i += 1) {
        printf("REC %d %d %s %lld\n", i + 1, picked[i]->vid, picked[i]->name,
               vendor_score(picked[i], event));
    }
    printf("END %d\n", shown);
}
