#include "common.h"

/* Statistical rollups and canonical output formatting. */

void out_init(Out *out) {
  /* Reset an output block to its empty state. */
  out->count = 0;
}

void out_add(Out *out, const char *fmt, ...) {
  /* Append one formatted line, silently ignoring overflow past capacity. */
  va_list args;
  if (out->count >= MAX_LINES) {
    return;
  }
  va_start(args, fmt);
  vsnprintf(out->rows[out->count], LINE_LEN, fmt, args);
  va_end(args);
  out->count++;
}

int64_t met_mean(const int64_t *values, int count) {
  /* Floor mean over non-negative integers, zero for an empty slice. */
  int64_t total = 0;
  int i;
  if (count <= 0) {
    return 0;
  }
  for (i = 0; i < count; i++) {
    total += values[i];
  }
  return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
  /* Floor median; even counts average the two middle samples. */
  int64_t copy[MAX_FILTERS];
  int i;
  int mid;
  if (count <= 0) {
    return 0;
  }
  for (i = 0; i < count; i++) {
    copy[i] = values[i];
  }
  for (i = 1; i < count; i++) {
    int64_t held = copy[i];
    int j = i;
    while (j > 0 && copy[j - 1] > held) {
      copy[j] = copy[j - 1];
      j--;
    }
    copy[j] = held;
  }
  mid = count / 2;
  if (count % 2 == 1) {
    return copy[mid];
  }
  return (copy[mid - 1] + copy[mid]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int64_t numerator,
                       int64_t denominator) {
  /* Sample index floor(numerator*(n-1)/denominator) of the sorted values. */
  int64_t copy[MAX_FILTERS];
  int i;
  int64_t index;
  if (count <= 0) {
    return 0;
  }
  for (i = 0; i < count; i++) {
    copy[i] = values[i];
  }
  for (i = 1; i < count; i++) {
    int64_t held = copy[i];
    int j = i;
    while (j > 0 && copy[j - 1] > held) {
      copy[j] = copy[j - 1];
      j--;
    }
    copy[j] = held;
  }
  index = numerator * ((int64_t)count - 1) / denominator;
  if (index < 0) {
    index = 0;
  }
  if (index >= (int64_t)count) {
    index = (int64_t)count - 1;
  }
  return copy[index];
}

StatusCode met_report(const Registry *reg, Out *out) {
  /* Deterministic metrics block for the current repository state. */
  char names[MAX_FILTERS][TEXT_LEN];
  char styles[MAX_FILTERS][STYLE_LEN];
  int64_t counts[MAX_FILTERS];
  int64_t ratings[MAX_FILTERS];
  int64_t uses[MAX_FILTERS];
  int category_count;
  int style_count;
  int live = reg->count;
  int i;
  int64_t total_uses = 0;
  int64_t minimum;
  int64_t maximum;
  const Filter *top = NULL;
  int cold = 0;

  out_add(out, "OK REPORT %d", live);
  category_count = reg_category_counts(reg, names, counts, MAX_FILTERS);
  out_add(out, "CATEGORIES %d", category_count);
  for (i = 0; i < category_count; i++) {
    out_add(out, "%s %" PRId64, names[i], counts[i]);
  }
  style_count = reg_style_counts(reg, styles, counts, MAX_FILTERS);
  out_add(out, "STYLES %d", style_count);
  for (i = 0; i < style_count; i++) {
    out_add(out, "%s %" PRId64, styles[i], counts[i]);
  }
  for (i = 0; i < live; i++) {
    ratings[i] = reg->items[i].rating;
    uses[i] = reg->items[i].uses;
    total_uses += uses[i];
    if (reg->items[i].rating < 60) {
      cold++;
    }
    if (top == NULL || reg->items[i].uses > top->uses ||
        (reg->items[i].uses == top->uses &&
         strcmp(reg->items[i].id, top->id) < 0)) {
      top = &reg->items[i];
    }
  }
  minimum = live > 0 ? ratings[0] : 0;
  maximum = live > 0 ? ratings[0] : 0;
  for (i = 1; i < live; i++) {
    if (ratings[i] < minimum) {
      minimum = ratings[i];
    }
    if (ratings[i] > maximum) {
      maximum = ratings[i];
    }
  }
  out_add(out, "RATING mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
               " min=%" PRId64 " max=%" PRId64,
          met_mean(ratings, live), met_median(ratings, live),
          met_percentile(ratings, live, 9, 10), minimum, maximum);
  out_add(out, "USES total=%" PRId64 " mean=%" PRId64 " top=%s", total_uses,
          met_mean(uses, live), top == NULL ? "-" : top->id);
  out_add(out, "OUTLIERS %d", cold);
  {
    const Filter *colds[MAX_FILTERS];
    int found = 0;
    int j;
    for (i = 0; i < live; i++) {
      if (reg->items[i].rating < 60) {
        colds[found++] = &reg->items[i];
      }
    }
    for (j = 1; j < found; j++) {
      const Filter *held = colds[j];
      int k = j;
      while (k > 0 && strcmp(held->id, colds[k - 1]->id) < 0) {
        colds[k] = colds[k - 1];
        k--;
      }
      colds[k] = held;
    }
    for (j = 0; j < found; j++) {
      out_add(out, "%s %" PRId64, colds[j]->id, colds[j]->rating);
    }
  }
  return ST_OK;
}

StatusCode met_inspect(const Filter *record, Out *out) {
  /* Detail block for a single record. */
  int t;
  char joined[TAG_LEN * MAX_TAGS];
  size_t used = 0;
  joined[0] = '\0';
  for (t = 0; t < record->tag_count; t++) {
    size_t span = strlen(record->tags[t]);
    if (t > 0) {
      joined[used++] = ',';
    }
    memcpy(joined + used, record->tags[t], span);
    used += span;
    joined[used] = '\0';
  }
  out_add(out, "OK INSPECT %s", record->id);
  out_add(out, "NAME %s", record->name[0] == '\0' ? "-" : record->name);
  out_add(out, "CATEGORY %s",
          record->category[0] == '\0' ? "-" : record->category);
  out_add(out, "STYLE %s", record->style);
  out_add(out, "RATING %" PRId64, record->rating);
  out_add(out, "USES %" PRId64, record->uses);
  out_add(out, "TAGS %d %s", record->tag_count,
          record->tag_count == 0 ? "-" : joined);
  return ST_OK;
}
