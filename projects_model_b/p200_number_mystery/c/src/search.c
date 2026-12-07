#include "common.h"

static bool srch_before(const Entry *left, const Entry *right, const char *order)
{
  if (left->value != right->value) {
    if (strcmp(order, "desc") == 0) {
      return left->value > right->value;
    }
    return left->value < right->value;
  }
  return left->ident < right->ident;
}

bool srch_matches(const Entry *entry, int64_t minimum, int64_t maximum, const char *parity)
{
  if (entry->value < minimum || entry->value > maximum) {
    return false;
  }
  if (strcmp(parity, "any") == 0) {
    return true;
  }
  bool even = entry->value % 2 == 0;
  if (strcmp(parity, "even") == 0) {
    return even;
  }
  return !even;
}

void srch_filter(const Registry *reg, int64_t minimum, int64_t maximum, const char *parity,
                 const char *order, int64_t top, SearchResult *out)
{
  out->count = 0;
  out->sum = 0;
  out->top = top > 0 ? top : 0;
  for (int i = 0; i < reg->count; i++) {
    if (srch_matches(&reg->entries[i], minimum, maximum, parity)) {
      out->entries[out->count++] = reg->entries[i];
    }
  }
  for (int i = 1; i < out->count; i++) {
    Entry key = out->entries[i];
    int j = i - 1;
    while (j >= 0 && srch_before(&key, &out->entries[j], order)) {
      out->entries[j + 1] = out->entries[j];
      j--;
    }
    out->entries[j + 1] = key;
  }
  if (top > 0 && out->count > (int)top) {
    out->count = (int)top;
  }
  for (int i = 0; i < out->count; i++) {
    out->sum += out->entries[i].value;
  }
}
