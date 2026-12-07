#include "app.h"

long long mean_level(const Kingdom *kingdom) {
    if (kingdom->count == 0) {
        return 0;
    }
    return level_total(kingdom) / kingdom->count;
}

void print_stats(const Kingdom *kingdom) {
    long long score = kingdom_score(kingdom, score_building);
    long long total_levels = level_total(kingdom);
    long long average = mean_level(kingdom);
    const Building *top = find_top(kingdom, score_building);
    const char *label = top != NULL ? top->name : "-";
    printf("STATS tick=%lld buildings=%d score=%lld\n", kingdom->tick, kingdom->count, score);
    printf("RES gold=%lld food=%lld stone=%lld prestige=%lld defense=%lld army=%lld\n",
           kingdom->gold, kingdom->food, kingdom->stone, kingdom->prestige,
           kingdom->defense, kingdom->army);
    printf("AGG levels=%lld mean_level=%lld top=%s\n", total_levels, average, label);
    print_types(kingdom);
    printf("END\n");
}
