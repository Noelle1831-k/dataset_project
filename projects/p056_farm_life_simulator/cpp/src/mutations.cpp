#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

bool plant(Farm &farm, int kind, long long qty, string &message) {
    if (qty <= 0) {
        message = "ERR ARGS";
        return false;
    }
    if (!cropCapacity(farm)) {
        message = "ERR CAPACITY";
        return false;
    }
    long long cost = CROP_COST[kind] * qty;
    if (farm.cash < cost) {
        message = "ERR CASH";
        return false;
    }
    if (farm.energy < qty) {
        message = "ERR ENERGY";
        return false;
    }
    farm.cash -= cost;
    farm.energy -= qty;
    Crop crop;
    crop.id = static_cast<int>(farm.nextCropId);
    crop.kind = kind;
    crop.qty = qty;
    crop.age = 0;
    farm.nextCropId += 1;
    farm.crops.push_back(crop);
    ostringstream out;
    out << "OK PLANT id=" << crop.id << " kind=" << CROP_NAMES[kind]
        << " qty=" << qty << " age=0";
    message = out.str();
    return true;
}

bool step(Farm &farm, long long days, string &message) {
    if (days <= 0 || days > 60) {
        message = "ERR ARGS";
        return false;
    }
    long long produced[3] = {0, 0, 0};
    for (long long d = 0; d < days; d += 1) {
        farm.day += 1;
        farm.energy = min(MAX_ENERGY, farm.energy + 3);
        if (farm.day % 30 == 0) {
            farm.season = (farm.season + 1) % NUM_SEASONS;
        }
        int weatherIdx = static_cast<int>(farm.day % NUM_WEATHERS);
        long long growth = 0;
        if (weatherIdx == 0 || weatherIdx == 1) {
            growth = 1;
        } else if (weatherIdx == 2) {
            growth = 2;
        }
        for (size_t i = 0; i < farm.crops.size(); i += 1) {
            Crop &crop = farm.crops[i];
            crop.age = min(CROP_GROW[crop.kind], crop.age + growth);
        }
        for (size_t i = 0; i < farm.animals.size(); i += 1) {
            Animal &animal = farm.animals[i];
            animal.age += 1;
            int kind = animal.kind;
            if (animal.age >= ANIMAL_MATURE[kind] && animal.age % ANIMAL_INTERVAL[kind] == 0) {
                long long units = ANIMAL_RATE[kind] * animal.qty;
                int good = static_cast<int>(ANIMAL_PRODUCT[kind]);
                farm.stock[good] += units;
                produced[good - 3] += units;
            }
        }
    }
    long long matured = 0;
    for (size_t i = 0; i < farm.crops.size(); i += 1) {
        if (farm.crops[i].age >= CROP_GROW[farm.crops[i].kind]) {
            matured += 1;
        }
    }
    ostringstream out;
    out << "OK STEP days=" << days << " day=" << farm.day
        << " weather=" << WEATHER_NAMES[farm.day % NUM_WEATHERS]
        << " season=" << SEASON_NAMES[farm.season] << "\n";
    out << "GROWTH crops=" << farm.crops.size() << " matured=" << matured << "\n";
    out << "PRODUCE EGG=" << produced[0] << " MILK=" << produced[1]
        << " WOOL=" << produced[2];
    message = out.str();
    return true;
}

bool harvest(Farm &farm, long long cropId, string &message) {
    int found = -1;
    for (size_t i = 0; i < farm.crops.size(); i += 1) {
        if (farm.crops[i].id == cropId) {
            found = static_cast<int>(i);
            break;
        }
    }
    if (found < 0) {
        message = "ERR NOT_FOUND";
        return false;
    }
    Crop crop = farm.crops[found];
    if (crop.age < CROP_GROW[crop.kind]) {
        message = "ERR NOT_READY";
        return false;
    }
    long long units = crop.qty * CROP_YIELD[crop.kind];
    farm.stock[crop.kind] += units;
    farm.totalHarvested += units;
    long long gain = crop.qty * 2;
    farm.xp += gain;
    farm.crops.erase(farm.crops.begin() + found);
    ostringstream out;
    out << "OK HARVEST id=" << cropId << " " << GOOD_NAMES[crop.kind]
        << "=" << units << " xp=" << gain;
    message = out.str();
    return true;
}

bool buy(Farm &farm, int kind, long long qty, string &message) {
    if (qty <= 0) {
        message = "ERR ARGS";
        return false;
    }
    if (!animalCapacity(farm)) {
        message = "ERR CAPACITY";
        return false;
    }
    long long cost = ANIMAL_COST[kind] * qty;
    if (farm.cash < cost) {
        message = "ERR CASH";
        return false;
    }
    farm.cash -= cost;
    Animal animal;
    animal.id = static_cast<int>(farm.nextAnimalId);
    animal.kind = kind;
    animal.qty = qty;
    animal.age = 0;
    farm.nextAnimalId += 1;
    farm.animals.push_back(animal);
    ostringstream out;
    out << "OK BUY id=" << animal.id << " kind=" << ANIMAL_NAMES[kind]
        << " qty=" << qty;
    message = out.str();
    return true;
}

bool sell(Farm &farm, int good, long long qty, string &message) {
    if (qty <= 0) {
        message = "ERR ARGS";
        return false;
    }
    if (farm.stock[good] < qty) {
        message = "ERR STOCK";
        return false;
    }
    long long unit = marketPrice(farm, good);
    long long total = unit * qty;
    farm.stock[good] -= qty;
    farm.cash += total;
    farm.totalSold += qty;
    farm.totalEarned += total;
    farm.xp += total / 10;
    ostringstream out;
    out << "OK SELL " << GOOD_NAMES[good] << " qty=" << qty
        << " price=" << unit << " total=" << total << " cash=" << farm.cash;
    message = out.str();
    return true;
}
