#include "app.h"

static const long long GOOD_BASE[] = {3, 4, 5, 6, 9, 7};
static const long long SEASON_BASIS[4][6] = {
    {10000, 9000, 11000, 10000, 9500, 10500},
    {9500, 10500, 10000, 9500, 9000, 11000},
    {11000, 10000, 9000, 10500, 10000, 9500},
    {12000, 11500, 10500, 11000, 12000, 10000},
};
static const long long WEATHER_BASIS[] = {10000, 10000, 9500, 11500};

long long market_price(const Farm *farm, int good) {
    long long weather_index = farm->day % NUM_WEATHERS;
    long long total = GOOD_BASE[good] * SEASON_BASIS[farm->season][good];
    total = total * WEATHER_BASIS[weather_index];
    long long price = total / 100000000LL;
    return price > 0 ? price : 1;
}

long long demand_basis(const Farm *farm, int good) {
    return SEASON_BASIS[farm->season][good];
}

long long crop_value(const Farm *farm, const Crop *crop) {
    return crop->qty * CROP_YIELD[crop->kind] * market_price(farm, crop->kind);
}

long long stock_value(const Farm *farm) {
    long long total = 0;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        total += farm->stock[good] * market_price(farm, good);
    }
    return total;
}

long long animal_value(const Farm *farm) {
    long long total = 0;
    for (int i = 0; i < farm->animal_count; i += 1) {
        total += ANIMAL_COST[farm->animals[i].kind] * farm->animals[i].qty;
    }
    return total;
}

long long net_worth(const Farm *farm) {
    return farm->cash + stock_value(farm) + animal_value(farm);
}

const char *growth_label(const Crop *crop) {
    if (crop->age >= CROP_GROW[crop->kind]) {
        return "READY";
    }
    return "GROWING";
}

int stats_text(const Farm *farm, char lines[][160], int max_lines) {
    if (max_lines < 3) {
        return 0;
    }
    long long stock_units = 0;
    long long animal_units = 0;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        stock_units += farm->stock[good];
    }
    for (int i = 0; i < farm->animal_count; i += 1) {
        animal_units += farm->animals[i].qty;
    }
    snprintf(lines[0], 160,
        "STATS day=%lld cash=%lld energy=%lld xp=%lld level=%lld",
        farm->day, farm->cash, farm->energy, farm->xp, farm_level(farm));
    snprintf(lines[1], 160,
        "FARM crops=%d animals=%lld stock_units=%lld net_worth=%lld",
        farm->crop_count, animal_units, stock_units, net_worth(farm));
    snprintf(lines[2], 160,
        "TOTALS harvested=%lld sold=%lld earned=%lld",
        farm->total_harvested, farm->total_sold, farm->total_earned);
    return 3;
}
