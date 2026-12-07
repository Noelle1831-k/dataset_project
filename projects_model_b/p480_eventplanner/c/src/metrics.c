#include "common.h"

static int64_t met_median(const int64_t *values, int count) {
    if (count == 0) return 0;
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t met_p90(const int64_t *values, int count) {
    if (count == 0) return 0;
    return values[(9 * (count - 1)) / 10];
}

void met_render_vendor(const Vendor *vendor) {
    printf("V %s %s fee=%" PRId64 " cap=%d rating=%d\n",
           vendor->id, CAT_NAMES[vendor->cat], vendor->fee, vendor->capacity, vendor->rating);
}

void met_render_rec(int cat, const Vendor *vendor, int score) {
    if (vendor == NULL) printf("REC %s NONE\n", CAT_NAMES[cat]);
    else printf("REC %s %s score=%d fee=%" PRId64 "\n", CAT_NAMES[cat], vendor->id, score, vendor->fee);
}

const char *met_report(Registry *reg, const Event *event) {
    int64_t fees[MAX_BOOKINGS];
    int booked = 0;
    for (int i = 0; i < reg->nbookings; i++) {
        if (strcmp(reg->bookings[i].eid, event->id) == 0) fees[booked++] = reg->bookings[i].fee;
    }
    for (int i = 1; i < booked; i++) {
        int64_t key = fees[i];
        int j = i - 1;
        while (j >= 0 && fees[j] > key) { fees[j + 1] = fees[j]; j--; }
        fees[j + 1] = key;
    }
    int64_t spent = reg_spent(reg, event->id);
    int64_t remain = event->budget - spent;
    int64_t util = (spent * 10000) / event->budget;
    int64_t mean = booked > 0 ? spent / booked : 0;
    printf("REPORT %s booked=%d spent=%" PRId64 " remain=%" PRId64 " util=%" PRId64
           " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 "\n",
           event->id, booked, spent, remain, util, mean, met_median(fees, booked), met_p90(fees, booked));
    return NULL;
}
