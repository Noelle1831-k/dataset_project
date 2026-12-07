#include "app.hpp"

#include <sstream>

using namespace std;

static const long long GOOD_BASE[] = {3, 4, 5, 6, 9, 7};
static const long long SEASON_BASIS[4][6] = {
    {10000, 9000, 11000, 10000, 9500, 10500},
    {9500, 10500, 10000, 9500, 9000, 11000},
    {11000, 10000, 9000, 10500, 10000, 9500},
    {12000, 11500, 10500, 11000, 12000, 10000},
};
static const long long WEATHER_BASIS[] = {10000, 10000, 9500, 11500};

long long marketPrice(const Farm &farm, int good) {
    long long weatherIdx = farm.day % NUM_WEATHERS;
    long long total = GOOD_BASE[good] * SEASON_BASIS[farm.season][good];
    total = total * WEATHER_BASIS[weatherIdx];
    long long price = total / 100000000;
    return price > 0 ? price : 1;
}

long long demandBasis(const Farm &farm, int good) {
    return SEASON_BASIS[farm.season][good];
}

long long cropValue(const Farm &farm, const Crop &crop) {
    return crop.qty * CROP_YIELD[crop.kind] * marketPrice(farm, crop.kind);
}

long long stockValue(const Farm &farm) {
    long long total = 0;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        total += farm.stock[good] * marketPrice(farm, good);
    }
    return total;
}

long long animalValue(const Farm &farm) {
    long long total = 0;
    for (size_t i = 0; i < farm.animals.size(); i += 1) {
        const Animal &animal = farm.animals[i];
        total += ANIMAL_COST[animal.kind] * animal.qty;
    }
    return total;
}

long long netWorth(const Farm &farm) {
    return farm.cash + stockValue(farm) + animalValue(farm);
}

string growthLabel(const Crop &crop) {
    if (crop.age >= CROP_GROW[crop.kind]) {
        return "READY";
    }
    return "GROWING";
}

vector<string> statsText(const Farm &farm) {
    long long stockUnits = 0;
    long long animalUnits = 0;
    for (size_t i = 0; i < farm.stock.size(); i += 1) {
        stockUnits += farm.stock[i];
    }
    for (size_t i = 0; i < farm.animals.size(); i += 1) {
        animalUnits += farm.animals[i].qty;
    }
    ostringstream first;
    first << "STATS day=" << farm.day << " cash=" << farm.cash
          << " energy=" << farm.energy << " xp=" << farm.xp
          << " level=" << farmLevel(farm);
    ostringstream second;
    second << "FARM crops=" << farm.crops.size() << " animals=" << animalUnits
           << " stock_units=" << stockUnits << " net_worth=" << netWorth(farm);
    ostringstream third;
    third << "TOTALS harvested=" << farm.totalHarvested << " sold=" << farm.totalSold
          << " earned=" << farm.totalEarned;
    return {first.str(), second.str(), third.str()};
}
