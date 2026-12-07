#include "common.h"

void met_report(const Registry *registry, const Empire *empire, LineBuffer *out) {
  int owned = reg_owned_count(registry);
  int64_t value = reg_total_value(registry, 1);
  int64_t power = reg_total_power(registry, 1);
  int64_t average = owned > 0 ? value / owned : 0;
  char line[LINE_LEN];
  snprintf(line, sizeof(line),
           "REPORT TURN=%" PRId64 " GOLD=%" PRId64 " TROOPS=%" PRId64
           " CAPACITY=%" PRId64 " OWNED=%d CAPTURED=%" PRId64
           " VALUE=%" PRId64 " POWER=%" PRId64 " AVERAGE=%" PRId64,
           empire->turn, empire->gold, empire->troops, empire->capacity, owned,
           empire->captured, value, power, average);
  lb_add(out, line);
  Territory rows[MAX_REGIONS];
  int ranked = srch_leaderboard(registry, 3, rows);
  for (int i = 0; i < ranked; ++i) {
    snprintf(line, sizeof(line), "RANK id=%d value=%" PRId64 " defense=%" PRId64
             " terrain=%s", rows[i].tid, rows[i].value, rows[i].defense, rows[i].terrain);
    lb_add(out, line);
  }
}

const char *met_status(StatusCode status) {
  switch (status) {
    case ST_OK: return "";
    case ST_NOT_FOUND: return "ERR NOT_FOUND";
    case ST_EMPTY: return "ERR EMPTY_JOURNAL";
    case ST_RANGE: return "ERR ARG_RANGE";
    case ST_TYPE: return "ERR ARG_TYPE";
    case ST_VALUE: return "ERR ARG_VALUE";
    case ST_KEY: return "ERR ARG_KEY";
    case ST_MISSING: return "ERR ARG_MISSING";
    case ST_SYNTAX: return "ERR SYNTAX";
    case ST_DUP: return "ERR ARG_DUP";
    case ST_TROOPS: return "ERR TROOPS";
    case ST_GOLD: return "ERR GOLD";
    case ST_CAPACITY: return "ERR CAPACITY";
    case ST_OWNED: return "ERR OWNED";
    case ST_CMD: return "ERR CMD";
    case ST_NO_INIT: return "ERR NO_INIT";
    default: return "ERR INTERNAL";
  }
}
