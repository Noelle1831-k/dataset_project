#include "common.h"

int64_t srch_manhattan(const int64_t *feats, int nfeat, const DomRow *row) {
  int64_t total = 0;
  for (int pos = 0; pos < nfeat; pos += 1) {
    int64_t delta = feats[pos] - row->feats[pos];
    total += delta < 0 ? -delta : delta;
  }
  return total;
}

static int compare_neighbor(const void *left, const void *right) {
  const Neighbor *a = (const Neighbor *)left;
  const Neighbor *b = (const Neighbor *)right;
  if (a->dist != b->dist) return a->dist < b->dist ? -1 : 1;
  if (a->label != b->label) return a->label < b->label ? -1 : 1;
  if (a->index != b->index) return a->index < b->index ? -1 : 1;
  return 0;
}

int srch_rank(const int64_t *feats, int nfeat, const DomDataset *dataset,
              int limit, int exclude_index, Neighbor *out, int cap) {
  int count = 0;
  for (int idx = 0; idx < dataset->nrows && count < cap; idx += 1) {
    const DomRow *row = &dataset->rows[idx];
    if (row->index == exclude_index) continue;
    out[count].dist = srch_manhattan(feats, nfeat, row);
    out[count].label = row->label;
    out[count].index = row->index;
    count += 1;
  }
  qsort(out, (size_t)count, sizeof(Neighbor), compare_neighbor);
  if (limit < 0) limit = 0;
  return count < limit ? count : limit;
}

int srch_compare_dataset_ptrs(const void *left, const void *right) {
  const DomDataset *a = *(const DomDataset * const *)left;
  const DomDataset *b = *(const DomDataset * const *)right;
  if (a->mae_bp != b->mae_bp) return a->mae_bp < b->mae_bp ? -1 : 1;
  return strcmp(a->ident, b->ident);
}
