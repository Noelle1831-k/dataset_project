#include "common.h"

static const char *STAGE_NAMES[DOM_STAGE_COUNT] = {"gravel", "mud", "rock", "sand",
                                                   "snow"};
static const int STAGE_POWER[DOM_STAGE_COUNT] = {10000, 8500, 9000, 9500, 8000};
static const int STAGE_GRIP[DOM_STAGE_COUNT] = {9000, 7000, 7500, 6500, 6000};

typedef struct {
  const char *name;
  int power_bonus;
  int grip_bonus;
} ClassMod;

static const ClassMod CLASS_MODS[3] = {
    {"buggy", 0, 8}, {"truck", 6, 0}, {"rally", 3, 3}};

static int stage_index(const char *stage) {
  for (int i = 0; i < DOM_STAGE_COUNT; i++) {
    if (strcmp(STAGE_NAMES[i], stage) == 0) {
      return i;
    }
  }
  return -1;
}

static const ClassMod *class_mod(const char *cls) {
  for (int i = 0; i < 3; i++) {
    if (strcmp(CLASS_MODS[i].name, cls) == 0) {
      return &CLASS_MODS[i];
    }
  }
  return NULL;
}

bool dom_known_class(const char *cls) {
  return class_mod(cls) != NULL;
}

bool dom_known_stage(const char *stage) {
  return stage_index(stage) >= 0;
}

const char *dom_stage_at(int index) {
  if (index < 0 || index >= DOM_STAGE_COUNT) {
    return NULL;
  }
  return STAGE_NAMES[index];
}

int dom_clamp_attr(int value) {
  if (value < 0) {
    return 0;
  }
  if (value > 100) {
    return 100;
  }
  return value;
}

StatusCode dom_build(const char *vid, const char *cls, int power, int grip,
                     int durability, Vehicle *out) {
  if (!dom_known_class(cls)) {
    return ST_BAD_ARG;
  }
  if (power < 0 || power > 100 || grip < 0 || grip > 100 || durability < 0 ||
      durability > 100) {
    return ST_BAD_ARG;
  }
  memset(out, 0, sizeof(*out));
  snprintf(out->vid, sizeof(out->vid), "%s", vid);
  snprintf(out->cls, sizeof(out->cls), "%s", cls);
  out->power = power;
  out->grip = grip;
  out->durability = durability;
  return ST_OK;
}

StatusCode dom_effective(const Vehicle *vehicle, const char *stage, int *power,
                         int *grip) {
  int index = stage_index(stage);
  const ClassMod *mods = class_mod(vehicle->cls);
  if (index < 0 || mods == NULL) {
    return ST_BAD_ARG;
  }
  int raw_power = dom_clamp_attr(vehicle->power + mods->power_bonus);
  int raw_grip = dom_clamp_attr(vehicle->grip + mods->grip_bonus);
  *power = raw_power * STAGE_POWER[index] / 10000;
  *grip = raw_grip * STAGE_GRIP[index] / 10000;
  return ST_OK;
}

int64_t dom_race_time(const Vehicle *vehicle, const char *stage) {
  int power = 0;
  int grip = 0;
  if (dom_effective(vehicle, stage, &power, &grip) != ST_OK) {
    return -1;
  }
  int64_t score = 2LL * power + grip + vehicle->durability / 5;
  int64_t total = 1000000LL / (score + 100) + 100;
  if (vehicle->durability < 40) {
    total += 50;
  }
  return total;
}

void dom_render_vehicle(const Vehicle *vehicle, char *out, size_t cap) {
  snprintf(out, cap, "VEHICLE vid=%s class=%s power=%d grip=%d durability=%d",
           vehicle->vid, vehicle->cls, vehicle->power, vehicle->grip,
           vehicle->durability);
}
