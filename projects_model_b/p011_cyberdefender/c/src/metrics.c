#include "common.h"

static int compare_risk(const void *left, const void *right) {
  int64_t first = *(const int64_t *)left;
  int64_t second = *(const int64_t *)right;
  if (first < second) {
    return -1;
  }
  if (first > second) {
    return 1;
  }
  return 0;
}

void met_compute(const Threat *records, int count, ReportStats *stats) {
  memset(stats, 0, sizeof *stats);
  stats->total = (int64_t)count;
  if (count == 0) {
    return;
  }
  int64_t risks[MAX_RECORDS];
  int64_t total_risk = 0;
  for (int index = 0; index < count; index++) {
    int64_t risk = dom_risk(&records[index]);
    risks[index] = risk;
    total_risk += risk;
    if (strcmp(records[index].status, "OPEN") == 0) {
      stats->open++;
    } else if (strcmp(records[index].status, "MITIGATED") == 0) {
      stats->mitigated++;
    } else {
      stats->ignored++;
    }
    if (strcmp(records[index].status, "OPEN") == 0 &&
        records[index].severity >= 4 && records[index].confidence >= 8500) {
      stats->critical++;
    }
  }
  qsort(risks, (size_t)count, sizeof(int64_t), compare_risk);
  int64_t middle = stats->total / 2;
  if (stats->total % 2 == 1) {
    stats->median = risks[middle];
  } else {
    stats->median = (risks[middle - 1] + risks[middle]) / 2;
  }
  stats->mean = total_risk / stats->total;
  stats->max_risk = risks[count - 1];
}

void met_format_record(const Threat *threat, char *out) {
  snprintf(out, MAX_LINE,
           "THREAT id=%s severity=%d confidence=%d status=%s source=%s risk=%" PRId64
           " revision=%" PRId64,
           threat->id, threat->severity, threat->confidence, threat->status,
           threat->source, dom_risk(threat), threat->revision);
}

void met_format_rank(int rank, const Threat *threat, char *out) {
  snprintf(out, MAX_LINE,
           "RANK %d id=%s risk=%" PRId64 " severity=%d confidence=%d",
           rank, threat->id, dom_risk(threat), threat->severity, threat->confidence);
}

void met_format_report(const ReportStats *stats, char *out) {
  snprintf(out, MAX_LINE,
           "OK REPORT total=%" PRId64 " open=%" PRId64 " mitigated=%" PRId64
           " ignored=%" PRId64 " critical=%" PRId64 " mean_risk=%" PRId64
           " median_risk=%" PRId64 " max_risk=%" PRId64,
           stats->total, stats->open, stats->mitigated, stats->ignored,
           stats->critical, stats->mean, stats->median, stats->max_risk);
}
