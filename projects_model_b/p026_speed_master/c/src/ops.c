#include "common.h"

static const char *const REGISTER_KEYS[] = {"car", "class", "power", "grip"};
static const char *const TRACK_KEYS[] = {"track", "length", "corners", "par"};
static const char *const LAP_KEYS[] = {"car", "track", "time", "boost", "clean"};
static const char *const FORM_KEYS[] = {"car"};

StatusCode ops_register(Registry *reg, Journal *journal, const Pair *pairs, int pair_count,
                        LineBuf *out) {
  const char *values[4];
  char ident[SM_ID_MAX + 1];
  char klass[8];
  char line[128];
  int64_t raw;
  int64_t power;
  int64_t grip;
  StatusCode status = lex_require(pairs, pair_count, REGISTER_KEYS, 4, values);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_id(values[0], ident);
  if (status != ST_OK) {
    return status;
  }
  status = dom_classify(values[1], klass);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[2], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_POWER_LOW, SM_POWER_HIGH, &power);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[3], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_GRIP_LOW, SM_GRIP_HIGH, &grip);
  if (status != ST_OK) {
    return status;
  }
  if (reg_has_car(reg, ident)) {
    return ST_DUPLICATE;
  }
  status = jrn_capture(journal, reg);
  if (status != ST_OK) {
    return status;
  }
  {
    Car car = dom_make_car(ident, klass, power, grip);
    status = reg_add_car(reg, &car);
    if (status != ST_OK) {
      return status;
    }
  }
  snprintf(line, sizeof(line), "OK REGISTER car=%s class=%s", ident, klass);
  lb_push(out, line);
  return ST_OK;
}

StatusCode ops_track(Registry *reg, Journal *journal, const Pair *pairs, int pair_count,
                     LineBuf *out) {
  const char *values[4];
  char ident[SM_ID_MAX + 1];
  char line[128];
  int64_t raw;
  int64_t length;
  int64_t corners;
  int64_t par;
  StatusCode status = lex_require(pairs, pair_count, TRACK_KEYS, 4, values);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_id(values[0], ident);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[1], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_LENGTH_LOW, SM_LENGTH_HIGH, &length);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[2], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_CORNERS_LOW, SM_CORNERS_HIGH, &corners);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[3], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_PAR_LOW, SM_PAR_HIGH, &par);
  if (status != ST_OK) {
    return status;
  }
  if (reg_has_track(reg, ident)) {
    return ST_DUPLICATE;
  }
  status = jrn_capture(journal, reg);
  if (status != ST_OK) {
    return status;
  }
  {
    Track track = dom_make_track(ident, length, corners, par);
    status = reg_add_track(reg, &track);
    if (status != ST_OK) {
      return status;
    }
  }
  snprintf(line, sizeof(line), "OK TRACK track=%s par=%" PRId64, ident, par);
  lb_push(out, line);
  return ST_OK;
}

StatusCode ops_lap(Registry *reg, Journal *journal, const Pair *pairs, int pair_count,
                   LineBuf *out) {
  const char *values[5];
  char car_id[SM_ID_MAX + 1];
  char track_id[SM_ID_MAX + 1];
  char line[160];
  int64_t raw;
  int64_t time;
  int64_t boost;
  int64_t clean;
  int64_t best = -1;
  int index;
  StatusCode status = lex_require(pairs, pair_count, LAP_KEYS, 5, values);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_id(values[0], car_id);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_id(values[1], track_id);
  if (status != ST_OK) {
    return status;
  }
  if (!reg_has_car(reg, car_id)) {
    return ST_NOT_FOUND;
  }
  if (!reg_has_track(reg, track_id)) {
    return ST_NOT_FOUND;
  }
  status = lex_parse_int(values[2], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_TIME_LOW, SM_TIME_HIGH, &time);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[3], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_BOOST_LOW, SM_BOOST_HIGH, &boost);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[4], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, 0, 1, &clean);
  if (status != ST_OK) {
    return status;
  }
  for (index = 0; index < reg->lap_count; index += 1) {
    if (strcmp(reg->laps[index].car, car_id) == 0 &&
        strcmp(reg->laps[index].track, track_id) == 0) {
      if (best < 0 || reg->laps[index].time < best) {
        best = reg->laps[index].time;
      }
    }
  }
  status = jrn_capture(journal, reg);
  if (status != ST_OK) {
    return status;
  }
  {
    Lap lap = dom_make_lap(car_id, track_id, time, boost, clean);
    status = reg_add_lap(reg, &lap);
    if (status != ST_OK) {
      return status;
    }
  }
  snprintf(line, sizeof(line), "OK LAP car=%s track=%s time=%" PRId64, car_id, track_id, time);
  lb_push(out, line);
  if (best >= 0 && time < best) {
    snprintf(line, sizeof(line), "PB car=%s track=%s best=%" PRId64, car_id, track_id, time);
    lb_push(out, line);
  }
  return ST_OK;
}

StatusCode ops_form(const Registry *reg, const Pair *pairs, int pair_count, LineBuf *out) {
  const char *values[1];
  char car_id[SM_ID_MAX + 1];
  char line[128];
  const Car *car;
  int index;
  int64_t clean_laps = 0;
  int64_t boost_total = 0;
  int64_t score;
  StatusCode status = lex_require(pairs, pair_count, FORM_KEYS, 1, values);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_id(values[0], car_id);
  if (status != ST_OK) {
    return status;
  }
  car = reg_find_car(reg, car_id);
  if (car == NULL) {
    return ST_NOT_FOUND;
  }
  for (index = 0; index < reg->lap_count; index += 1) {
    if (strcmp(reg->laps[index].car, car_id) == 0) {
      if (reg->laps[index].clean == 1) {
        clean_laps += 1;
      }
      boost_total += reg->laps[index].boost;
    }
  }
  score = dom_form_score(car, clean_laps, boost_total);
  met_format_form(line, sizeof(line), car_id, score, dom_tier_for(score),
                  (int64_t)reg_car_lap_count(reg, car_id));
  lb_push(out, line);
  return ST_OK;
}
