#include "app.h"

const char *const SEASON_NAMES[] = {"SPRING", "SUMMER", "AUTUMN", "WINTER"};
const char *const WEATHER_NAMES[] = {"SUNNY", "CLOUDY", "RAIN", "STORM"};
const char *const CROP_NAMES[] = {"WHEAT", "CARROT", "CORN"};
const char *const ANIMAL_NAMES[] = {"CHICKEN", "COW", "SHEEP"};
const char *const GOOD_NAMES[] = {"WHEAT", "CARROT", "CORN", "EGG", "MILK", "WOOL"};
const int NUM_SEASONS = 4;
const int NUM_WEATHERS = 4;
const int NUM_CROP_KINDS = 3;
const int NUM_ANIMAL_KINDS = 3;
const int NUM_GOODS = 6;
const long long CROP_COST[] = {2, 3, 5};
const long long CROP_GROW[] = {3, 4, 5};
const long long CROP_YIELD[] = {4, 5, 8};
const long long ANIMAL_COST[] = {8, 20, 15};
const long long ANIMAL_MATURE[] = {2, 3, 4};
const long long ANIMAL_INTERVAL[] = {2, 3, 4};
const long long ANIMAL_RATE[] = {1, 2, 1};
const long long ANIMAL_PRODUCT[] = {3, 4, 5};

void init_farm(Farm *farm, long long cash, long long energy, int season) {
    memset(farm, 0, sizeof(Farm));
    farm->cash = cash;
    farm->energy = energy;
    farm->day = 0;
    farm->season = season;
    farm->next_crop_id = 1;
    farm->next_animal_id = 1;
}

bool crop_capacity(const Farm *farm) {
    return farm->crop_count < MAX_CROPS;
}

bool animal_capacity(const Farm *farm) {
    return farm->animal_count < MAX_ANIMALS;
}

long long farm_level(const Farm *farm) {
    return 1 + farm->xp / 50;
}
