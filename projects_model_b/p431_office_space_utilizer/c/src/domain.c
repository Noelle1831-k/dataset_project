#include "common.h"

static int64_t basis_points(void) {
    return 10000;
}

StatusCode dom_create(const char *wid, const char *zone, int seats, int occupied,
                      Workspace *out) {
    if (seats < 1 || seats > 1000) {
        return ST_BAD_INT;
    }
    if (occupied < 0 || occupied > seats || occupied > 1000) {
        return ST_BAD_INT;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->wid, sizeof(out->wid), "%s", wid);
    snprintf(out->zone, sizeof(out->zone), "%s", zone);
    out->seats = seats;
    out->occupied = occupied;
    return ST_OK;
}

StatusCode dom_checked_seats(int64_t value, int *out) {
    if (value < 1 || value > 1000) {
        return ST_BAD_INT;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode dom_checked_occupied(int64_t value, int seats, int *out) {
    if (value < 0 || value > seats || value > 1000) {
        return ST_BAD_INT;
    }
    *out = (int)value;
    return ST_OK;
}

int64_t dom_utilization_bps(const Workspace *workspace) {
    int64_t occupied = (int64_t)workspace->occupied;
    int64_t seats = (int64_t)workspace->seats;
    return occupied * basis_points() / seats;
}

void dom_render(const Workspace *workspace, char *buffer, size_t size) {
    snprintf(buffer, size,
             "WS id=%s zone=%s seats=%d occupied=%d utilization_bps=%" PRId64,
             workspace->wid, workspace->zone, workspace->seats, workspace->occupied,
             dom_utilization_bps(workspace));
}
