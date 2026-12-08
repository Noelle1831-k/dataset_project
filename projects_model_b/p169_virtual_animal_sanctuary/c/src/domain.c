#include "common.h"

const char *const K_SPECIES[5] = {"owl", "fox", "otter", "turtle", "bear"};
const int K_SPECIES_COUNT = 5;
const char *const K_HABITATS[4] = {"aviary", "wetland", "forest", "burrow"};
const int K_HABITATS_COUNT = 4;
const char *const K_CARE_KINDS[3] = {"feed", "heal", "enrich"};
const int K_CARE_KINDS_COUNT = 3;
const char *const K_STATUSES[2] = {"active", "released"};
const int K_STATUSES_COUNT = 2;

Animal dom_build_animal(const char *ident, const char *species, const char *habitat,
                        int64_t health)
{
    Animal animal;
    memset(&animal, 0, sizeof(animal));
    strcpy(animal.ident, ident);
    strcpy(animal.species, species);
    strcpy(animal.habitat, habitat);
    animal.health = health;
    animal.wellness = (health * 3) / 5;
    animal.care_units = 0;
    animal.status = STATUS_ACTIVE;
    return animal;
}

int64_t dom_score(const Animal *animal)
{
    return animal->wellness * 10 + animal->health;
}

void dom_care_gains(const char *kind, int64_t *wellness, int64_t *health)
{
    if (strcmp(kind, "feed") == 0) {
        *wellness = 4;
        *health = 1;
    } else if (strcmp(kind, "heal") == 0) {
        *wellness = 2;
        *health = 6;
    } else {
        *wellness = 7;
        *health = 0;
    }
}

void dom_apply_care(Animal *animal, const char *kind, int64_t units)
{
    int64_t wellness_gain;
    int64_t health_gain;
    dom_care_gains(kind, &wellness_gain, &health_gain);
    animal->wellness += wellness_gain * units;
    if (animal->wellness > WELLBEING_CAP) {
        animal->wellness = WELLBEING_CAP;
    }
    animal->health += health_gain * units;
    if (animal->health > WELLBEING_CAP) {
        animal->health = WELLBEING_CAP;
    }
    animal->care_units += units;
}

bool dom_can_release(const Animal *animal)
{
    return animal->status == STATUS_ACTIVE && animal->wellness >= RELEASE_FLOOR;
}

bool dom_is_outlier(int64_t wellness, int64_t mean)
{
    int64_t delta = wellness >= mean ? wellness - mean : mean - wellness;
    return delta >= OUTLIER_BAND;
}

int dom_habitat_index(const char *habitat)
{
    int index;
    for (index = 0; index < K_HABITATS_COUNT; index++) {
        if (strcmp(habitat, K_HABITATS[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int64_t dom_capacity(const char *habitat)
{
    int index = dom_habitat_index(habitat);
    if (index == 0) {
        return 4;
    }
    if (index == 1) {
        return 6;
    }
    if (index == 2) {
        return 5;
    }
    if (index == 3) {
        return 3;
    }
    return 0;
}
