#include "common.h"

const char *const k_channels[3] = {"NET", "PROC", "FILE"};
const char *const k_statuses[4] = {"ACTIVE", "BLOCKED", "QUARANTINED", "CLEARED"};
const char *const k_modes[3] = {"BLOCK", "QUARANTINE", "CLEAR"};
const char *const k_sorts[3] = {"SCORE", "ID", "BYTES"};

const int64_t k_auto_block_score = 85;
const int64_t k_block_floor = 40;
const int64_t k_quarantine_floor = 20;
const int64_t k_outlier_delta = 25;

bool dom_channel_ok(const char *channel) {
  for (int i = 0; i < 3; ++i) {
    if (strcmp(channel, k_channels[i]) == 0) {
      return true;
    }
  }
  return false;
}

int64_t dom_score(const Entity *entity) {
  return (entity->severity * entity->confidence) / 10000;
}

StatusCode dom_make(const char *id, const char *channel, int64_t severity,
                    int64_t confidence, int64_t nbytes, Entity *out) {
  if (!dom_channel_ok(channel)) {
    return ST_BAD_ARG;
  }
  if (severity < 0 || severity > 100) {
    return ST_BAD_ARG;
  }
  if (confidence < 0 || confidence > 10000) {
    return ST_BAD_ARG;
  }
  if (nbytes < 0 || nbytes > 1000000000) {
    return ST_BAD_ARG;
  }
  memset(out, 0, sizeof(*out));
  snprintf(out->id, sizeof(out->id), "%s", id);
  snprintf(out->channel, sizeof(out->channel), "%s", channel);
  snprintf(out->status, sizeof(out->status), "ACTIVE");
  out->severity = severity;
  out->confidence = confidence;
  out->nbytes = nbytes;
  return ST_OK;
}

const char *dom_target(const char *mode) {
  if (strcmp(mode, "BLOCK") == 0) {
    return "BLOCKED";
  }
  if (strcmp(mode, "QUARANTINE") == 0) {
    return "QUARANTINED";
  }
  if (strcmp(mode, "CLEAR") == 0) {
    return "CLEARED";
  }
  return NULL;
}

int64_t dom_floor(const char *status) {
  if (strcmp(status, "BLOCKED") == 0) {
    return k_block_floor;
  }
  if (strcmp(status, "QUARANTINED") == 0) {
    return k_quarantine_floor;
  }
  return 0;
}

void dom_auto(int64_t score, Entity *entity, int *auto_flag) {
  *auto_flag = 0;
  if (score >= k_auto_block_score &&
      (strcmp(entity->status, "ACTIVE") == 0 || strcmp(entity->status, "QUARANTINED") == 0)) {
    snprintf(entity->status, sizeof(entity->status), "BLOCKED");
    *auto_flag = 1;
  }
}
