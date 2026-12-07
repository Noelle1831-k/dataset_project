#include "common.h"

bool srch_matches(const Threat *threat, const char *status, int min_severity,
                  int min_confidence, const char *source, bool has_source) {
  if (strcmp(status, "ANY") != 0 && strcmp(threat->status, status) != 0) {
    return false;
  }
  if (threat->severity < min_severity) {
    return false;
  }
  if (threat->confidence < min_confidence) {
    return false;
  }
  if (has_source && strcmp(threat->source, source) != 0) {
    return false;
  }
  return true;
}

static int compare_rank(const void *left, const void *right) {
  const Threat *first = (const Threat *)left;
  const Threat *second = (const Threat *)right;
  int64_t first_risk = dom_risk(first);
  int64_t second_risk = dom_risk(second);
  if (first_risk != second_risk) {
    return first_risk > second_risk ? -1 : 1;
  }
  return strcmp(first->id, second->id);
}

int srch_filter(const Threat *records, int count, const char *status,
                int min_severity, int min_confidence, const char *source,
                bool has_source, int limit, Threat *out) {
  int written = 0;
  for (int index = 0; index < count; index++) {
    if (srch_matches(&records[index], status, min_severity, min_confidence,
                     source, has_source)) {
      out[written] = records[index];
      written++;
    }
  }
  qsort(out, (size_t)written, sizeof(Threat), compare_rank);
  if (written > limit) {
    written = limit;
  }
  return written;
}

int srch_top_open(const Threat *records, int count, int limit, Threat *out) {
  int written = 0;
  for (int index = 0; index < count; index++) {
    if (strcmp(records[index].status, "OPEN") == 0) {
      out[written] = records[index];
      written++;
    }
  }
  qsort(out, (size_t)written, sizeof(Threat), compare_rank);
  if (written > limit) {
    written = limit;
  }
  return written;
}
