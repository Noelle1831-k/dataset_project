#include "common.h"

static void copy_text(char *dst, size_t cap, const char *src) {
  size_t length = strlen(src);
  if (length >= cap) {
    length = cap - 1;
  }
  memcpy(dst, src, length);
  dst[length] = '\0';
}

StatusCode dom_classify(const char *raw, char *out) {
  char low[8];
  size_t length = strlen(raw);
  size_t index;
  if (length == 0 || length >= sizeof(low)) {
    return ST_BAD_ARG;
  }
  for (index = 0; index < length; index += 1) {
    low[index] = (char)tolower((unsigned char)raw[index]);
  }
  low[length] = '\0';
  if (strcmp(low, "gt") != 0 && strcmp(low, "formula") != 0 && strcmp(low, "rally") != 0) {
    return ST_BAD_ARG;
  }
  copy_text(out, 8, low);
  return ST_OK;
}

Car dom_make_car(const char *id, const char *klass, int64_t power, int64_t grip) {
  Car car;
  copy_text(car.id, sizeof(car.id), id);
  copy_text(car.klass, sizeof(car.klass), klass);
  car.power = power;
  car.grip = grip;
  return car;
}

Track dom_make_track(const char *id, int64_t length, int64_t corners, int64_t par) {
  Track track;
  copy_text(track.id, sizeof(track.id), id);
  track.length = length;
  track.corners = corners;
  track.par = par;
  return track;
}

Lap dom_make_lap(const char *car, const char *track, int64_t time, int64_t boost,
                 int64_t clean) {
  Lap lap;
  copy_text(lap.car, sizeof(lap.car), car);
  copy_text(lap.track, sizeof(lap.track), track);
  lap.time = time;
  lap.boost = boost;
  lap.clean = clean;
  return lap;
}

const char *dom_tier_for(int64_t score) {
  if (score >= 20000) {
    return "S";
  }
  if (score >= 14000) {
    return "A";
  }
  if (score >= 7000) {
    return "B";
  }
  return "C";
}

int64_t dom_form_score(const Car *car, int64_t clean_laps, int64_t boost_total) {
  int64_t base = car->power * 12 + car->grip / 50 + clean_laps * 8;
  int64_t total = base - boost_total * 3;
  if (total < 0) {
    return 0;
  }
  return total;
}
