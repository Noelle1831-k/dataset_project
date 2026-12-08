#include "common.h"

static const CropSpec CROPS[] = {
    {"barley", 40, 2, 80, 6},
    {"wheat", 60, 3, 120, 5},
    {"corn", 110, 5, 220, 8},
    {"pumpkin", 180, 7, 400, 4},
};

static const AnimalSpec ANIMALS[] = {
    {"chicken", 120, 1, 90, 3, "egg"},
    {"goat", 240, 1, 160, 4, "goatmilk"},
    {"cow", 360, 2, 250, 5, "milk"},
};

#define CROP_COUNT ((int)(sizeof(CROPS) / sizeof(CROPS[0])))
#define ANIMAL_COUNT ((int)(sizeof(ANIMALS) / sizeof(ANIMALS[0])))

static NameList crop_names;
static NameList animal_names;
static bool names_ready = false;

static void build_names(void) {
    if (names_ready) {
        return;
    }
    crop_names.count = CROP_COUNT;
    for (int slot = 0; slot < CROP_COUNT; slot += 1) {
        crop_names.names[slot] = CROPS[slot].name;
    }
    animal_names.count = ANIMAL_COUNT;
    for (int slot = 0; slot < ANIMAL_COUNT; slot += 1) {
        animal_names.names[slot] = ANIMALS[slot].name;
    }
    names_ready = true;
}

const CropSpec *dom_crop(const char *name) {
    build_names();
    for (int slot = 0; slot < CROP_COUNT; slot += 1) {
        if (strcmp(CROPS[slot].name, name) == 0) {
            return &CROPS[slot];
        }
    }
    return NULL;
}

const AnimalSpec *dom_animal(const char *name) {
    build_names();
    for (int slot = 0; slot < ANIMAL_COUNT; slot += 1) {
        if (strcmp(ANIMALS[slot].name, name) == 0) {
            return &ANIMALS[slot];
        }
    }
    return NULL;
}

const NameList *dom_crop_names(void) {
    build_names();
    return &crop_names;
}

const NameList *dom_animal_names(void) {
    build_names();
    return &animal_names;
}

int64_t dom_item_base(const char *item) {
    build_names();
    const CropSpec *crop = dom_crop(item);
    if (crop != NULL) {
        return crop->base;
    }
    const AnimalSpec *animal = dom_animal(item);
    if (animal != NULL) {
        return animal->base;
    }
    for (int slot = 0; slot < ANIMAL_COUNT; slot += 1) {
        if (strcmp(ANIMALS[slot].product, item) == 0) {
            return ANIMALS[slot].base;
        }
    }
    return -1;
}

bool dom_is_item(const char *item) {
    return dom_item_base(item) >= 0;
}

static int weather_index(int64_t tick) {
    int64_t raw = ((tick * 7) + 5) % 10;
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

const char *dom_season(int64_t tick) {
    static const char *NAMES[4] = {"spring", "summer", "autumn", "winter"};
    return NAMES[(int)((tick / 12) % 4)];
}

int64_t dom_season_bps(int64_t tick) {
    static const int64_t BPS[4] = {100, 92, 118, 130};
    return BPS[(int)((tick / 12) % 4)];
}

const char *dom_weather(int64_t tick) {
    static const char *NAMES[4] = {"sunny", "cloudy", "rain", "storm"};
    return NAMES[weather_index(tick)];
}

int64_t dom_weather_bps(int64_t tick) {
    static const int64_t BPS[4] = {105, 100, 88, 75};
    return BPS[weather_index(tick)];
}

int64_t dom_weather_step(int64_t tick) {
    static const int64_t STEPS[4] = {2, 1, 1, 0};
    return STEPS[weather_index(tick)];
}

int64_t dom_price(const char *item, int64_t tick) {
    int64_t base = dom_item_base(item);
    if (base < 0) {
        return -1;
    }
    int64_t price = (base * dom_season_bps(tick)) / 100;
    price = (price * dom_weather_bps(tick)) / 100;
    return price >= 1 ? price : 1;
}
