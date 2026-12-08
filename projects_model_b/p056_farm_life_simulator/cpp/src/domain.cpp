#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const CropSpec kCrops[] = {
    {"barley", 40, 2, 80, 6},
    {"wheat", 60, 3, 120, 5},
    {"corn", 110, 5, 220, 8},
    {"pumpkin", 180, 7, 400, 4},
};

const AnimalSpec kAnimals[] = {
    {"chicken", 120, 1, 90, 3, "egg"},
    {"goat", 240, 1, 160, 4, "goatmilk"},
    {"cow", 360, 2, 250, 5, "milk"},
};

const char *kSeasons[] = {"spring", "summer", "autumn", "winter"};
const i64 kSeasonBps[] = {100, 92, 118, 130};
const char *kWeathers[] = {"sunny", "cloudy", "rain", "storm"};
const i64 kWeatherBps[] = {105, 100, 88, 75};
const i64 kWeatherStep[] = {2, 1, 1, 0};

int weatherIndex(i64 tick) {
    i64 raw = ((tick * 7) + 5) % 10;
    if (raw <= 3) {
        return 0;
    }
    if (raw <= 6) {
        return 1;
    }
    if (raw <= 8) {
        return 2;
    }
    return 3;
}

}  // namespace

const CropSpec *engine::dom_crop(const string &name) {
    for (const CropSpec &spec : kCrops) {
        if (name == spec.name) {
            return &spec;
        }
    }
    return nullptr;
}

const AnimalSpec *engine::dom_animal(const string &name) {
    for (const AnimalSpec &spec : kAnimals) {
        if (name == spec.name) {
            return &spec;
        }
    }
    return nullptr;
}

const vector<string> &engine::dom_cropNames() {
    static const vector<string> names = []() {
        vector<string> out;
        for (const CropSpec &spec : kCrops) {
            out.push_back(spec.name);
        }
        return out;
    }();
    return names;
}

const vector<string> &engine::dom_animalNames() {
    static const vector<string> names = []() {
        vector<string> out;
        for (const AnimalSpec &spec : kAnimals) {
            out.push_back(spec.name);
        }
        return out;
    }();
    return names;
}

i64 engine::dom_itemBase(const string &name) {
    const CropSpec *crop = dom_crop(name);
    if (crop != nullptr) {
        return crop->base;
    }
    const AnimalSpec *animal = dom_animal(name);
    if (animal != nullptr) {
        return animal->base;
    }
    for (const AnimalSpec &spec : kAnimals) {
        if (name == spec.product) {
            return spec.base;
        }
    }
    return -1;
}

bool engine::dom_isItem(const string &name) {
    return dom_itemBase(name) >= 0;
}

const char *engine::dom_season(i64 tick) {
    return kSeasons[static_cast<int>((tick / 12) % 4)];
}

i64 engine::dom_seasonBps(i64 tick) {
    return kSeasonBps[static_cast<int>((tick / 12) % 4)];
}

const char *engine::dom_weather(i64 tick) {
    return kWeathers[weatherIndex(tick)];
}

i64 engine::dom_weatherBps(i64 tick) {
    return kWeatherBps[weatherIndex(tick)];
}

i64 engine::dom_weatherStep(i64 tick) {
    return kWeatherStep[weatherIndex(tick)];
}

i64 engine::dom_price(const string &item, i64 tick) {
    i64 base = dom_itemBase(item);
    if (base < 0) {
        return -1;
    }
    i64 price = (base * dom_seasonBps(tick)) / 100;
    price = (price * dom_weatherBps(tick)) / 100;
    return price >= 1 ? price : 1;
}
