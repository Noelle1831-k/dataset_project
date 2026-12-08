#include "common.h"

static void print_territory_fields(const Territory *territory) {
    printf("id=%s owner=%s terrain=%s income=%" PRId64 " troops=%" PRId64
           " defense=%" PRId64 " fort=%" PRId64 " develop=%" PRId64
           " gold=%" PRId64 "\n", territory->id, territory->owner,
           dom_terrain_name(territory->terrain), territory->income,
           territory->troops, territory->defense, territory->fort,
           territory->develop, territory->gold);
}

void met_print_inspect(const Territory *territory) {
    printf("TERRITORY ");
    print_territory_fields(territory);
}

void met_print_filter(const Territory *rows, int count) {
    printf("OK REPORT mode=filter count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        printf("T ");
        print_territory_fields(&rows[index]);
    }
}

void met_print_leaderboard(const OwnerScore *rows, int count) {
    printf("OK REPORT mode=leaderboard count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        const OwnerScore *row = &rows[index];
        printf("R owner=%s territories=%" PRId64 " troops=%" PRId64
               " income=%" PRId64 " gold=%" PRId64 " score=%" PRId64 "\n",
               row->total.owner, row->total.territories, row->total.troops,
               row->total.income, row->total.gold, row->score);
    }
}

static int cmp_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : (left > right);
}

void met_print_stats(const Registry *registry, int owner_count) {
    int64_t incomes[MAX_TERRITORIES];
    int count = registry->count;
    int64_t total = 0;
    int64_t troops = 0;
    int64_t gold = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    for (int index = 0; index < count; ++index) {
        const Territory *territory = &registry->items[index];
        incomes[index] = territory->income;
        total += territory->income;
        troops += territory->troops;
        gold += territory->gold;
    }
    if (count > 0) {
        qsort(incomes, (size_t)count, sizeof(int64_t), cmp_i64);
        mean = total / count;
        if (count % 2 == 1) {
            median = incomes[count / 2];
        } else {
            median = (incomes[count / 2 - 1] + incomes[count / 2]) / 2;
        }
        int64_t rank = (90 * count + 99) / 100 - 1;
        if (rank < 0) rank = 0;
        if (rank >= count) rank = count - 1;
        p90 = incomes[rank];
        printf("OK REPORT mode=stats territories=%d owners=%d total_troops=%"
               PRId64 " total_income=%" PRId64 " total_gold=%" PRId64
               " mean_income=%" PRId64 " median_income=%" PRId64
               " p90_income=%" PRId64 " min_income=%" PRId64
               " max_income=%" PRId64 "\n", count, owner_count, troops, total,
               gold, mean, median, p90, incomes[0], incomes[count - 1]);
        return;
    }
    printf("OK REPORT mode=stats territories=0 owners=%d total_troops=0 "
           "total_income=0 total_gold=0 mean_income=0 median_income=0 "
           "p90_income=0 min_income=0 max_income=0\n", owner_count);
}
