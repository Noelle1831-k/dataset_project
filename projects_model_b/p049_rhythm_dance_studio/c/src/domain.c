#include "common.h"

int64_t dom_score(const DomClass *item) {
  return ((item->enrolled * 100 + item->rating) * item->level) / 100;
}

const char *dom_status(const DomClass *item) {
  if (item->enrolled >= 20 && item->rating >= 8000) {
    return "HOT";
  }
  if (item->rating >= 6000) {
    return "STEADY";
  }
  return "COLD";
}

void dom_init(DomClass *item, const char *cid, const char *style,
              int64_t level, int64_t fee) {
  memset(item, 0, sizeof *item);
  snprintf(item->id, sizeof item->id, "%s", cid);
  snprintf(item->style, sizeof item->style, "%s", style);
  item->level = level;
  item->fee = fee;
  item->enrolled = 0;
  item->rating = 0;
}

bool dom_style_ok(const char *style) {
  static const char *const styles[] = {"JAZZ", "HIPHOP", "BALLET", "SALSA", "TAP"};
  size_t i;
  for (i = 0; i < sizeof styles / sizeof styles[0]; ++i) {
    if (strcmp(style, styles[i]) == 0) {
      return true;
    }
  }
  return false;
}

bool dom_field_ok(const char *field) {
  return strcmp(field, "LEVEL") == 0 || strcmp(field, "FEE") == 0 ||
         strcmp(field, "ENROLLED") == 0 || strcmp(field, "RATING") == 0;
}

bool dom_bounds(const char *field, int64_t *low, int64_t *high) {
  if (strcmp(field, "LEVEL") == 0) {
    *low = 1;
    *high = 5;
    return true;
  }
  if (strcmp(field, "FEE") == 0) {
    *low = 0;
    *high = 1000000;
    return true;
  }
  if (strcmp(field, "ENROLLED") == 0) {
    *low = 0;
    *high = 10000;
    return true;
  }
  if (strcmp(field, "RATING") == 0) {
    *low = 0;
    *high = 10000;
    return true;
  }
  return false;
}
