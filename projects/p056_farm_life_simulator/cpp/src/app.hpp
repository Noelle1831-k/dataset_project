#ifndef FARM_APP_HPP
#define FARM_APP_HPP

#include <cstdint>
#include <string>
#include <vector>

extern const char *SEASON_NAMES[];
extern const char *WEATHER_NAMES[];
extern const char *CROP_NAMES[];
extern const char *ANIMAL_NAMES[];
extern const char *GOOD_NAMES[];
extern const int NUM_SEASONS;
extern const int NUM_WEATHERS;
extern const int NUM_CROPS;
extern const int NUM_ANIMALS;
extern const int NUM_GOODS;

extern const long long CROP_COST[];
extern const long long CROP_GROW[];
extern const long long CROP_YIELD[];
extern const long long ANIMAL_COST[];
extern const long long ANIMAL_MATURE[];
extern const long long ANIMAL_INTERVAL[];
extern const long long ANIMAL_RATE[];
extern const long long ANIMAL_PRODUCT[];
extern const long long MAX_CROPS;
extern const long long MAX_ANIMALS;
extern const long long MAX_ENERGY;

struct Crop {
    int id;
    int kind;
    long long qty;
    long long age;
};

struct Animal {
    int id;
    int kind;
    long long qty;
    long long age;
};

struct Farm {
    long long cash;
    long long energy;
    long long day;
    int season;
    long long xp;
    std::vector<Crop> crops;
    std::vector<Animal> animals;
    std::vector<long long> stock;
    long long nextCropId;
    long long nextAnimalId;
    long long totalHarvested;
    long long totalSold;
    long long totalEarned;
    Farm();
    Farm(long long c, long long e, int s);
};

struct History {
    std::vector<Farm> items;
};

struct CropView {
    int id;
    int kind;
    long long qty;
    long long age;
    long long grow;
    long long value;
    std::string status;
};

struct GoodView {
    std::string name;
    long long qty;
    long long price;
    long long value;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &out);
std::string upperText(const std::string &text);
int indexIn(const char *const *names, int count, const std::string &token);
bool validName(const char *const *names, int count, const std::string &token);

bool cropCapacity(const Farm &farm);
bool animalCapacity(const Farm &farm);
long long farmLevel(const Farm &farm);

long long marketPrice(const Farm &farm, int good);
long long demandBasis(const Farm &farm, int good);
long long cropValue(const Farm &farm, const Crop &crop);
long long stockValue(const Farm &farm);
long long animalValue(const Farm &farm);
long long netWorth(const Farm &farm);
std::string growthLabel(const Crop &crop);
std::vector<std::string> statsText(const Farm &farm);
std::vector<CropView> sortCrops(std::vector<CropView> items);
std::vector<GoodView> sortGoods(std::vector<GoodView> items);
const Crop *bestCrop(const Farm &farm, long long &value);
int topGood(const Farm &farm, long long &qty, long long &value);
std::vector<std::string> rankLines(const Farm &farm);

bool plant(Farm &farm, int kind, long long qty, std::string &message);
bool step(Farm &farm, long long days, std::string &message);
bool harvest(Farm &farm, long long cropId, std::string &message);
bool buy(Farm &farm, int kind, long long qty, std::string &message);
bool sell(Farm &farm, int good, long long qty, std::string &message);

void historyPush(History &history, const Farm &farm);
bool historyUndo(History &history, Farm &farm);
void historyClear(History &history);
int historyDepth(const History &history);

std::vector<std::string> queryCrops(const Farm &farm, const std::string &mode);
std::vector<std::string> queryAnimals(const Farm &farm, const std::string &mode);
std::vector<std::string> queryInventory(const Farm &farm);
std::vector<std::string> queryMarket(const Farm &farm);

#endif
