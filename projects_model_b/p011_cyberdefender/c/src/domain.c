#include "common.h"

int64_t dom_risk(const Threat *threat) {
  return (int64_t)threat->severity * 10000 + (int64_t)threat->confidence;
}

StatusCode dom_make_threat(const char *id, int severity, int confidence,
                           const char *source, Threat *out) {
  if (severity < 1 || severity > 5) {
    return ST_BAD_ARG;
  }
  if (confidence < 0 || confidence > 10000) {
    return ST_BAD_ARG;
  }
  memset(out, 0, sizeof *out);
  snprintf(out->id, sizeof out->id, "%s", id);
  out->severity = severity;
  out->confidence = confidence;
  snprintf(out->source, sizeof out->source, "%s", source);
  snprintf(out->status, sizeof out->status, "%s", "OPEN");
  out->revision = 0;
  return ST_OK;
}

StatusCode dom_parse_status(const char *token, char *out) {
  if (token == NULL) {
    return ST_BAD_ARG;
  }
  char buffer[MAX_TOKEN_LEN];
  snprintf(buffer, sizeof buffer, "%s", token);
  for (size_t index = 0; buffer[index] != '\0'; index++) {
    buffer[index] = (char)toupper((unsigned char)buffer[index]);
  }
  if (strcmp(buffer, "OPEN") != 0 && strcmp(buffer, "MITIGATED") != 0 &&
      strcmp(buffer, "IGNORED") != 0) {
    return ST_BAD_ARG;
  }
  snprintf(out, 10, "%s", buffer);
  return ST_OK;
}

StatusCode dom_parse_filter_status(const char *token, char *out) {
  if (token == NULL) {
    return ST_BAD_ARG;
  }
  char buffer[MAX_TOKEN_LEN];
  snprintf(buffer, sizeof buffer, "%s", token);
  for (size_t index = 0; buffer[index] != '\0'; index++) {
    buffer[index] = (char)toupper((unsigned char)buffer[index]);
  }
  if (strcmp(buffer, "ANY") == 0) {
    snprintf(out, 10, "%s", buffer);
    return ST_OK;
  }
  return dom_parse_status(token, out);
}

bool dom_transition_allowed(const char *old_status, const char *new_status) {
  if (strcmp(old_status, new_status) == 0) {
    return true;
  }
  if (strcmp(old_status, "OPEN") == 0) {
    return strcmp(new_status, "MITIGATED") == 0 || strcmp(new_status, "IGNORED") == 0;
  }
  if (strcmp(old_status, "MITIGATED") == 0 || strcmp(old_status, "IGNORED") == 0) {
    return strcmp(new_status, "OPEN") == 0;
  }
  return false;
}

bool dom_should_alert(const Threat *threat) {
  return strcmp(threat->status, "OPEN") == 0 && threat->severity >= 4 &&
         threat->confidence >= 8500;
}

void dom_alert_line(const Threat *threat, char *out) {
  snprintf(out, MAX_LINE,
           "ALERT CRITICAL id=%s severity=%d confidence=%d risk=%" PRId64,
           threat->id, threat->severity, threat->confidence, dom_risk(threat));
}
