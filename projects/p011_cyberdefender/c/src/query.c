#include "app.h"

int query_collect(Store *store, Event **out, int max_events) {
    int i = 0;
    int n = 0;
    for (i = 0; i < store->n && n < max_events; i += 1) {
        out[n] = &store->events[i];
        n += 1;
    }
    return n;
}

int query_by_severity(Store *store, Event **out, int max_events, int min_sev) {
    int i = 0;
    int n = 0;
    for (i = 0; i < store->n && n < max_events; i += 1) {
        Event *ev = &store->events[i];
        if (ev->sev >= min_sev) {
            out[n] = ev;
            n += 1;
        }
    }
    return n;
}

int query_by_source(Store *store, Event **out, int max_events, const char *src) {
    int i = 0;
    int n = 0;
    for (i = 0; i < store->n && n < max_events; i += 1) {
        Event *ev = &store->events[i];
        if (strcmp(ev->src, src) == 0) {
            out[n] = ev;
            n += 1;
        }
    }
    return n;
}

int query_source_names(Event **events, int n, char names[][MAX_ID], int max_names) {
    int i = 0;
    int uniq = 0;
    for (i = 0; i < n; i += 1) {
        int j = 0;
        bool found = false;
        for (j = 0; j < uniq; j += 1) {
            if (strcmp(names[j], events[i]->src) == 0) {
                found = true;
                break;
            }
        }
        if (!found && uniq < max_names) {
            snprintf(names[uniq], MAX_ID, "%s", events[i]->src);
            uniq += 1;
        }
    }
    return uniq;
}
