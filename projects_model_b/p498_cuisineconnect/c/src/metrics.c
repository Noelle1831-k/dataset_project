#include "common.h"

typedef struct { char rest[ID_CAP]; int64_t revenue, count; } RankRow;

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left, b = *(const int64_t *)right;
    return a < b ? -1 : a > b;
}

static int64_t median_of(const int64_t *values, int count) {
    int64_t copy[ORDER_CAP]; if (count == 0) return 0;
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) return copy[count / 2];
    return (copy[count / 2 - 1] + copy[count / 2]) / 2;
}

static int64_t percentile_of(const int64_t *values, int count, int percent) {
    int64_t copy[ORDER_CAP]; if (count == 0) return 0;
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t rank = (percent * (int64_t)count + 99) / 100;
    if (rank < 1) rank = 1;
    return copy[rank - 1];
}

void met_render_dish(const Dish *dish, char line[LINE_CAP]) {
    char tags[64] = "-";
    if (dish->tag_count > 0) {
        strcpy(tags, dish->tags[0]);
        for (int index = 1; index < dish->tag_count; ++index) {
            strcat(tags, ","); strncat(tags, dish->tags[index], sizeof(tags) - strlen(tags) - 1);
        }
    }
    snprintf(line, LINE_CAP, "DISH id=%s rest=%s price=%" PRId64 " prep=%" PRId64 " tags=%s",
             dish->did, dish->rest, dish->price, dish->prep, tags);
}

void met_render_order(const OrderHit *hit, const Dish *dish, char line[LINE_CAP]) {
    snprintf(line, LINE_CAP, "ORDER id=%s dish=%s rest=%s qty=%" PRId64 " mode=%s slot=%" PRId64
             " total=%" PRId64 " status=%s", hit->order.oid, hit->order.did, dish->rest,
             hit->order.qty, hit->order.mode, hit->order.slot, hit->total, dom_status(hit->order.status));
}

int met_report(Registry *registry, int64_t top, Lines *out) {
    int64_t tickets[ORDER_CAP]; int active_count = 0; int64_t revenue = 0;
    RankRow ranks[DISH_CAP]; int rank_count = 0; char line[LINE_CAP];
    for (int index = 0; index < registry->order_count; ++index) {
        Order *order = &registry->orders[index];
        Dish *dish = NULL;
        for (int scan = 0; scan < registry->dish_count; ++scan) if (strcmp(registry->dishes[scan].did, order->did) == 0) dish = &registry->dishes[scan];
        if (dish == NULL || order->status != ORDER_ACTIVE) continue;
        int64_t value = dom_total(order, dish);
        tickets[active_count++] = value; revenue += value;
        int found = -1;
        for (int scan = 0; scan < rank_count; ++scan) if (strcmp(ranks[scan].rest, dish->rest) == 0) found = scan;
        if (found < 0) { found = rank_count++; strcpy(ranks[found].rest, dish->rest); ranks[found].revenue = 0; ranks[found].count = 0; }
        ranks[found].revenue += dish->price * order->qty; ranks[found].count++;
    }
    int64_t mean = active_count == 0 ? 0 : revenue / active_count;
    int64_t outliers = 0;
    for (int index = 0; index < active_count; ++index) if (tickets[index] > mean * 2) outliers++;
    int64_t cancelled = 0;
    for (int index = 0; index < registry->order_count; ++index) if (registry->orders[index].status == ORDER_CANCELLED) cancelled++;
    snprintf(line, sizeof line, "REPORT dishes=%d orders=%d active=%d cancelled=%" PRId64 " revenue=%" PRId64
             " avg_ticket=%" PRId64 " median_ticket=%" PRId64 " p90_ticket=%" PRId64 " outliers=%" PRId64,
             registry->dish_count, registry->order_count, active_count, cancelled, revenue, mean,
             median_of(tickets, active_count), percentile_of(tickets, active_count, 90), outliers);
    if (out->count < MAX_LINES) strcpy(out->lines[out->count++], line);
    for (int left = 1; left < rank_count; ++left) {
        RankRow value = ranks[left]; int cursor = left - 1;
        while (cursor >= 0 && (ranks[cursor].revenue < value.revenue ||
               (ranks[cursor].revenue == value.revenue && ranks[cursor].count < value.count) ||
               (ranks[cursor].revenue == value.revenue && ranks[cursor].count == value.count && strcmp(ranks[cursor].rest, value.rest) > 0))) {
            ranks[cursor + 1] = ranks[cursor]; cursor--;
        }
        ranks[cursor + 1] = value;
    }
    for (int index = 0; index < rank_count && index < (int)top && out->count < MAX_LINES; ++index) {
        snprintf(line, sizeof line, "RANK rank=%d rest=%s orders=%" PRId64 " revenue=%" PRId64,
                 index + 1, ranks[index].rest, ranks[index].count, ranks[index].revenue);
        strcpy(out->lines[out->count++], line);
    }
    return 1;
}
