#include "app.h"

bool plant(Farm *farm, int kind, long long qty, char *message, size_t size) {
    if (qty <= 0) {
        snprintf(message, size, "ERR ARGS");
        return false;
    }
    if (!crop_capacity(farm)) {
        snprintf(message, size, "ERR CAPACITY");
        return false;
    }
    long long cost = CROP_COST[kind] * qty;
    if (farm->cash < cost) {
        snprintf(message, size, "ERR CASH");
        return false;
    }
    if (farm->energy < qty) {
        snprintf(message, size, "ERR ENERGY");
        return false;
    }
    farm->cash -= cost;
    farm->energy -= qty;
    Crop crop;
    crop.id = farm->next_crop_id;
    crop.kind = kind;
    crop.qty = qty;
    crop.age = 0;
    farm->next_crop_id += 1;
    farm->crops[farm->crop_count] = crop;
    farm->crop_count += 1;
    snprintf(message, size, "OK PLANT id=%d kind=%s qty=%lld age=0",
             crop.id, CROP_NAMES[kind], qty);
    return true;
}

bool step(Farm *farm, long long days, char *message, size_t size) {
    if (days <= 0 || days > 60) {
        snprintf(message, size, "ERR ARGS");
        return false;
    }
    long long produced[3] = {0, 0, 0};
    for (long long d = 0; d < days; d += 1) {
        farm->day += 1;
        farm->energy += 3;
        if (farm->energy > 200) {
            farm->energy = 200;
        }
        if (farm->day % 30 == 0) {
            farm->season = (farm->season + 1) % NUM_SEASONS;
        }
        int weather_index = (int)(farm->day % NUM_WEATHERS);
        long long growth = 0;
        if (weather_index == 0 || weather_index == 1) {
            growth = 1;
        } else if (weather_index == 2) {
            growth = 2;
        }
        for (int i = 0; i < farm->crop_count; i += 1) {
            Crop *crop = &farm->crops[i];
            crop->age += growth;
            if (crop->age > CROP_GROW[crop->kind]) {
                crop->age = CROP_GROW[crop->kind];
            }
        }
        for (int i = 0; i < farm->animal_count; i += 1) {
            Animal *animal = &farm->animals[i];
            animal->age += 1;
            int kind = animal->kind;
            if (animal->age >= ANIMAL_MATURE[kind] &&
                animal->age % ANIMAL_INTERVAL[kind] == 0) {
                long long units = ANIMAL_RATE[kind] * animal->qty;
                int good = (int)ANIMAL_PRODUCT[kind];
                farm->stock[good] += units;
                produced[good - 3] += units;
            }
        }
    }
    long long matured = 0;
    for (int i = 0; i < farm->crop_count; i += 1) {
        if (farm->crops[i].age >= CROP_GROW[farm->crops[i].kind]) {
            matured += 1;
        }
    }
    snprintf(message, size,
             "OK STEP days=%lld day=%lld weather=%s season=%s\n"
             "GROWTH crops=%d matured=%lld\n"
             "PRODUCE EGG=%lld MILK=%lld WOOL=%lld",
             days, farm->day, WEATHER_NAMES[farm->day % NUM_WEATHERS],
             SEASON_NAMES[farm->season], farm->crop_count, matured,
             produced[0], produced[1], produced[2]);
    return true;
}

bool harvest(Farm *farm, long long crop_id, char *message, size_t size) {
    int found = -1;
    for (int i = 0; i < farm->crop_count; i += 1) {
        if (farm->crops[i].id == crop_id) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        snprintf(message, size, "ERR NOT_FOUND");
        return false;
    }
    Crop crop = farm->crops[found];
    if (crop.age < CROP_GROW[crop.kind]) {
        snprintf(message, size, "ERR NOT_READY");
        return false;
    }
    long long units = crop.qty * CROP_YIELD[crop.kind];
    farm->stock[crop.kind] += units;
    farm->total_harvested += units;
    long long gain = crop.qty * 2;
    farm->xp += gain;
    for (int i = found; i + 1 < farm->crop_count; i += 1) {
        farm->crops[i] = farm->crops[i + 1];
    }
    farm->crop_count -= 1;
    snprintf(message, size, "OK HARVEST id=%lld %s=%lld xp=%lld",
             crop_id, GOOD_NAMES[crop.kind], units, gain);
    return true;
}

bool buy(Farm *farm, int kind, long long qty, char *message, size_t size) {
    if (qty <= 0) {
        snprintf(message, size, "ERR ARGS");
        return false;
    }
    if (!animal_capacity(farm)) {
        snprintf(message, size, "ERR CAPACITY");
        return false;
    }
    long long cost = ANIMAL_COST[kind] * qty;
    if (farm->cash < cost) {
        snprintf(message, size, "ERR CASH");
        return false;
    }
    farm->cash -= cost;
    Animal animal;
    animal.id = farm->next_animal_id;
    animal.kind = kind;
    animal.qty = qty;
    animal.age = 0;
    farm->next_animal_id += 1;
    farm->animals[farm->animal_count] = animal;
    farm->animal_count += 1;
    snprintf(message, size, "OK BUY id=%d kind=%s qty=%lld",
             animal.id, ANIMAL_NAMES[kind], qty);
    return true;
}

bool sell(Farm *farm, int good, long long qty, char *message, size_t size) {
    if (qty <= 0) {
        snprintf(message, size, "ERR ARGS");
        return false;
    }
    if (farm->stock[good] < qty) {
        snprintf(message, size, "ERR STOCK");
        return false;
    }
    long long unit = market_price(farm, good);
    long long total = unit * qty;
    farm->stock[good] -= qty;
    farm->cash += total;
    farm->total_sold += qty;
    farm->total_earned += total;
    farm->xp += total / 10;
    snprintf(message, size, "OK SELL %s qty=%lld price=%lld total=%lld cash=%lld",
             GOOD_NAMES[good], qty, unit, total, farm->cash);
    return true;
}
