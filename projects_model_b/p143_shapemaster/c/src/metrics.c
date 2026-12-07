#include "common.h"

void txt_init(Text *text) {
  text->len = 0;
  text->data[0] = '\0';
}

void txt_reset(Text *text) { txt_init(text); }

void txt_append(Text *text, const char *value) {
  size_t value_length = strlen(value);
  size_t room = TEXT_CAP - text->len - 1;
  size_t take = value_length < room ? value_length : room;
  if (take == 0) return;
  memcpy(text->data + text->len, value, take);
  text->len += take;
  text->data[text->len] = '\0';
}

void txt_appendf(Text *text, const char *format, ...) {
  va_list args;
  int written;
  size_t room = TEXT_CAP - text->len - 1;
  if (room == 0) return;
  va_start(args, format);
  written = vsnprintf(text->data + text->len, room, format, args);
  va_end(args);
  if (written < 0) return;
  if ((size_t)written >= room) {
    text->len = TEXT_CAP - 1;
  } else {
    text->len += (size_t)written;
  }
}

static int compare_areas(const void *left_ptr, const void *right_ptr) {
  i64 left = *(const i64 *)left_ptr;
  i64 right = *(const i64 *)right_ptr;
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

StatusCode met_report(const Registry *registry, Text *out) {
  i64 *areas;
  i64 total = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 minimum = 0;
  i64 maximum = 0;
  i64 p90 = 0;
  i64 layer_max = 0;
  int count = registry->count;
  int index;
  size_t half;
  if (count > 0) {
    areas = (i64 *)malloc((size_t)count * sizeof(i64));
    if (areas == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
    for (index = 0; index < count; ++index) areas[index] = dom_area(&registry->items[index]);
    qsort(areas, (size_t)count, sizeof(i64), compare_areas);
    for (index = 0; index < count; ++index) total += areas[index];
    half = (size_t)count / 2;
    median = count % 2 == 1 ? areas[half] : (areas[half - 1] + areas[half]) / 2;
    mean = total / count;
    minimum = areas[0];
    maximum = areas[count - 1];
    p90 = areas[(size_t)((9 * (i64)count + 9) / 10 - 1)];
    for (index = 0; index < count; ++index) {
      if (registry->items[index].layer > layer_max) layer_max = registry->items[index].layer;
    }
    free(areas);
  }
  txt_appendf(out,
              "OK REPORT count=%d area_total=%lld area_mean=%lld area_median=%lld "
              "area_min=%lld area_max=%lld area_p90=%lld layer_max=%lld",
              count, (long long)total, (long long)mean, (long long)median,
              (long long)minimum, (long long)maximum, (long long)p90,
              (long long)layer_max);
  return ST_OK;
}
