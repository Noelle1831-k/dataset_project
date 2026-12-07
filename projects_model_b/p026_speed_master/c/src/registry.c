#include "common.h"

static StatusCode grow_cars(Registry *reg) {
  int capacity;
  Car *grown;
  if (reg->car_count < reg->car_cap) {
    return ST_OK;
  }
  capacity = reg->car_cap == 0 ? 16 : reg->car_cap * 2;
  grown = (Car *)realloc(reg->cars, sizeof(Car) * (size_t)capacity);
  if (grown == NULL) {
    return ST_STATE;
  }
  reg->cars = grown;
  reg->car_cap = capacity;
  return ST_OK;
}

static StatusCode grow_tracks(Registry *reg) {
  int capacity;
  Track *grown;
  if (reg->track_count < reg->track_cap) {
    return ST_OK;
  }
  capacity = reg->track_cap == 0 ? 16 : reg->track_cap * 2;
  grown = (Track *)realloc(reg->tracks, sizeof(Track) * (size_t)capacity);
  if (grown == NULL) {
    return ST_STATE;
  }
  reg->tracks = grown;
  reg->track_cap = capacity;
  return ST_OK;
}

static StatusCode grow_laps(Registry *reg) {
  int capacity;
  Lap *grown;
  if (reg->lap_count < reg->lap_cap) {
    return ST_OK;
  }
  capacity = reg->lap_cap == 0 ? 32 : reg->lap_cap * 2;
  grown = (Lap *)realloc(reg->laps, sizeof(Lap) * (size_t)capacity);
  if (grown == NULL) {
    return ST_STATE;
  }
  reg->laps = grown;
  reg->lap_cap = capacity;
  return ST_OK;
}

void reg_init(Registry *reg) {
  reg->cars = NULL;
  reg->car_count = 0;
  reg->car_cap = 0;
  reg->tracks = NULL;
  reg->track_count = 0;
  reg->track_cap = 0;
  reg->laps = NULL;
  reg->lap_count = 0;
  reg->lap_cap = 0;
}

void reg_free(Registry *reg) {
  free(reg->cars);
  free(reg->tracks);
  free(reg->laps);
  reg_init(reg);
}

bool reg_has_car(const Registry *reg, const char *id) {
  int index;
  for (index = 0; index < reg->car_count; index += 1) {
    if (strcmp(reg->cars[index].id, id) == 0) {
      return true;
    }
  }
  return false;
}

bool reg_has_track(const Registry *reg, const char *id) {
  int index;
  for (index = 0; index < reg->track_count; index += 1) {
    if (strcmp(reg->tracks[index].id, id) == 0) {
      return true;
    }
  }
  return false;
}

StatusCode reg_add_car(Registry *reg, const Car *car) {
  StatusCode status = grow_cars(reg);
  if (status != ST_OK) {
    return status;
  }
  reg->cars[reg->car_count] = *car;
  reg->car_count += 1;
  return ST_OK;
}

StatusCode reg_add_track(Registry *reg, const Track *track) {
  StatusCode status = grow_tracks(reg);
  if (status != ST_OK) {
    return status;
  }
  reg->tracks[reg->track_count] = *track;
  reg->track_count += 1;
  return ST_OK;
}

StatusCode reg_add_lap(Registry *reg, const Lap *lap) {
  StatusCode status = grow_laps(reg);
  if (status != ST_OK) {
    return status;
  }
  reg->laps[reg->lap_count] = *lap;
  reg->lap_count += 1;
  return ST_OK;
}

const Car *reg_find_car(const Registry *reg, const char *id) {
  int index;
  for (index = 0; index < reg->car_count; index += 1) {
    if (strcmp(reg->cars[index].id, id) == 0) {
      return &reg->cars[index];
    }
  }
  return NULL;
}

const Track *reg_find_track(const Registry *reg, const char *id) {
  int index;
  for (index = 0; index < reg->track_count; index += 1) {
    if (strcmp(reg->tracks[index].id, id) == 0) {
      return &reg->tracks[index];
    }
  }
  return NULL;
}

int reg_count_laps_of_car(const Registry *reg, const char *car_id, const char *track_id) {
  int index;
  int total = 0;
  for (index = 0; index < reg->lap_count; index += 1) {
    if (strcmp(reg->laps[index].car, car_id) == 0 &&
        strcmp(reg->laps[index].track, track_id) == 0) {
      total += 1;
    }
  }
  return total;
}

int reg_car_lap_count(const Registry *reg, const char *car_id) {
  int index;
  int total = 0;
  for (index = 0; index < reg->lap_count; index += 1) {
    if (strcmp(reg->laps[index].car, car_id) == 0) {
      total += 1;
    }
  }
  return total;
}

void reg_counts(const Registry *reg, Counts *out) {
  int index;
  out->cars = (int64_t)reg->car_count;
  out->tracks = (int64_t)reg->track_count;
  out->laps = (int64_t)reg->lap_count;
  out->clean = 0;
  for (index = 0; index < reg->lap_count; index += 1) {
    if (reg->laps[index].clean == 1) {
      out->clean += 1;
    }
  }
}

StatusCode reg_copy(Registry *dst, const Registry *src) {
  reg_init(dst);
  if (src->car_count > 0) {
    dst->cars = (Car *)malloc(sizeof(Car) * (size_t)src->car_count);
    if (dst->cars == NULL) {
      return ST_STATE;
    }
    memcpy(dst->cars, src->cars, sizeof(Car) * (size_t)src->car_count);
    dst->car_count = src->car_count;
    dst->car_cap = src->car_count;
  }
  if (src->track_count > 0) {
    dst->tracks = (Track *)malloc(sizeof(Track) * (size_t)src->track_count);
    if (dst->tracks == NULL) {
      return ST_STATE;
    }
    memcpy(dst->tracks, src->tracks, sizeof(Track) * (size_t)src->track_count);
    dst->track_count = src->track_count;
    dst->track_cap = src->track_count;
  }
  if (src->lap_count > 0) {
    dst->laps = (Lap *)malloc(sizeof(Lap) * (size_t)src->lap_count);
    if (dst->laps == NULL) {
      return ST_STATE;
    }
    memcpy(dst->laps, src->laps, sizeof(Lap) * (size_t)src->lap_count);
    dst->lap_count = src->lap_count;
    dst->lap_cap = src->lap_count;
  }
  return ST_OK;
}

void reg_restore(Registry *reg, const Registry *snap) {
  Registry copy;
  if (reg_copy(&copy, snap) != ST_OK) {
    return;
  }
  reg_free(reg);
  *reg = copy;
}
