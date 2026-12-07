#include "common.h"

void reg_init(Registry *reg) {
  memset(reg, 0, sizeof(*reg));
  reg->vehicle_count = 0;
  reg->result_count = 0;
  reg->seq = 0;
}

int reg_find(const Registry *reg, const char *vid) {
  for (int i = 0; i < reg->vehicle_count; i++) {
    if (strcmp(reg->vehicles[i].vid, vid) == 0) {
      return i;
    }
  }
  return -1;
}

bool reg_at_limit(const Registry *reg) {
  return reg->vehicle_count >= MAX_RIGS;
}

bool reg_result_limit(const Registry *reg) {
  return reg->result_count >= MAX_RESULTS;
}

StatusCode reg_add(Registry *reg, const Vehicle *vehicle) {
  if (reg->vehicle_count >= MAX_RIGS) {
    return ST_LIMIT;
  }
  if (reg_find(reg, vehicle->vid) >= 0) {
    return ST_DUP;
  }
  reg->vehicles[reg->vehicle_count] = *vehicle;
  reg->vehicle_count++;
  return ST_OK;
}

bool reg_retune(Registry *reg, const char *vid, int power, int grip) {
  int index = reg_find(reg, vid);
  if (index < 0) {
    return false;
  }
  reg->vehicles[index].power = power;
  reg->vehicles[index].grip = grip;
  return true;
}

int64_t reg_next_seq(Registry *reg) {
  reg->seq += 1;
  return reg->seq;
}

StatusCode reg_add_result(Registry *reg, const char *vid, const char *stage,
                          int64_t time) {
  if (reg->result_count >= MAX_RESULTS) {
    return ST_LIMIT;
  }
  RunRecord *record = &reg->results[reg->result_count];
  memset(record, 0, sizeof(*record));
  snprintf(record->vid, sizeof(record->vid), "%s", vid);
  snprintf(record->stage, sizeof(record->stage), "%s", stage);
  record->time = time;
  record->seq = reg_next_seq(reg);
  reg->result_count++;
  return ST_OK;
}

bool reg_best_time(const Registry *reg, const char *vid, const char *stage,
                   int64_t *out) {
  bool found = false;
  int64_t best = 0;
  for (int i = 0; i < reg->result_count; i++) {
    const RunRecord *record = &reg->results[i];
    if (strcmp(record->vid, vid) != 0 || strcmp(record->stage, stage) != 0) {
      continue;
    }
    if (!found || record->time < best) {
      best = record->time;
      found = true;
    }
  }
  if (found) {
    *out = best;
  }
  return found;
}

int reg_rig_stages(const Registry *reg, const char *vid, const char **out, int cap) {
  int produced = 0;
  for (int s = 0; s < DOM_STAGE_COUNT && produced < cap; s++) {
    const char *stage = dom_stage_at(s);
    bool hit = false;
    for (int i = 0; i < reg->result_count; i++) {
      const RunRecord *record = &reg->results[i];
      if (strcmp(record->vid, vid) == 0 && strcmp(record->stage, stage) == 0) {
        hit = true;
        break;
      }
    }
    if (hit) {
      out[produced] = stage;
      produced++;
    }
  }
  return produced;
}

void reg_snapshot(const Registry *reg, Snapshot *out) {
  memcpy(out->vehicles, reg->vehicles, sizeof(Vehicle) * (size_t)reg->vehicle_count);
  out->vehicle_count = reg->vehicle_count;
  out->result_count = reg->result_count;
  out->seq = reg->seq;
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
  memcpy(reg->vehicles, snapshot->vehicles,
         sizeof(Vehicle) * (size_t)snapshot->vehicle_count);
  reg->vehicle_count = snapshot->vehicle_count;
  reg->result_count = snapshot->result_count;
  reg->seq = snapshot->seq;
}
