#include "app.hpp"

using namespace std;

const char *SEASON_NAMES[] = {"SPRING", "SUMMER", "AUTUMN", "WINTER"};
const char *WEATHER_NAMES[] = {"SUNNY", "CLOUDY", "RAIN", "STORM"};
const char *CROP_NAMES[] = {"WHEAT", "CARROT", "CORN"};
const char *ANIMAL_NAMES[] = {"CHICKEN", "COW", "SHEEP"};
const char *GOOD_NAMES[] = {"WHEAT", "CARROT", "CORN", "EGG", "MILK", "WOOL"};
const int NUM_SEASONS = 4;
const int NUM_WEATHERS = 4;
const int NUM_CROPS = 3;
const int NUM_ANIMALS = 3;
const int NUM_GOODS = 6;

const long long CROP_COST[] = {2, 3, 5};
const long long CROP_GROW[] = {3, 4, 5};
const long long CROP_YIELD[] = {4, 5, 8};
const long long ANIMAL_COST[] = {8, 20, 15};
const long long ANIMAL_MATURE[] = {2, 3, 4};
const long long ANIMAL_INTERVAL[] = {2, 3, 4};
const long long ANIMAL_RATE[] = {1, 2, 1};
const long long ANIMAL_PRODUCT[] = {3, 4, 5};
const long long MAX_CROPS = 200;
const long long MAX_ANIMALS = 100;
const long long MAX_ENERGY = 200;

Farm::Farm() : cash(0), energy(0), day(0), season(0), xp(0), stock(6, 0),
    nextCropId(1), nextAnimalId(1), totalHarvested(0), totalSold(0), totalEarned(0) {
}

Farm::Farm(long long c, long long e, int s) : cash(c), energy(e), day(0), season(s), xp(0),
    stock(6, 0), nextCropId(1), nextAnimalId(1), totalHarvested(0), totalSold(0), totalEarned(0) {
}

bool cropCapacity(const Farm &farm) {
    return static_cast<long long>(farm.crops.size()) < MAX_CROPS;
}

bool animalCapacity(const Farm &farm) {
    return static_cast<long long>(farm.animals.size()) < MAX_ANIMALS;
}

long long farmLevel(const Farm &farm) {
    return 1 + farm.xp / 50;
}
