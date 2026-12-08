#include "common.h"

void ops_init(OpsEngine *engine, Registry *registry, JrnLog *journal) {
  engine->registry = registry;
  engine->journal = journal;
}

static void report_status(StatusCode status) {
  printf("%s\n", dom_status_text(status));
}

void ops_create(OpsEngine *engine, const char *ident, const char *target, int k) {
  StatusCode status = dom_check_new(true, reg_has(engine->registry, ident),
                                    reg_count(engine->registry));
  if (status != ST_OK) {
    report_status(status);
    return;
  }
  DomDataset dataset;
  dom_init(&dataset, ident, target, k);
  status = reg_put(engine->registry, &dataset);
  if (status != ST_OK) {
    report_status(status);
    return;
  }
  printf("OK DATASET id=%s rows=0 k=%d target=%s\n", ident, k, target);
}

void ops_add(OpsEngine *engine, const char *ident, bool row_ok, const int64_t *feats,
             int nfeat, bool label_ok, int64_t label) {
  DomDataset *dataset = reg_find(engine->registry, ident);
  if (dataset == NULL) {
    report_status(ST_NOT_FOUND);
    return;
  }
  StatusCode status = dom_check_row(dataset, row_ok, label_ok, nfeat);
  if (status != ST_OK) {
    report_status(status);
    return;
  }
  jrn_push(engine->journal, ident, "ADD", dataset);
  DomRow *row = &dataset->rows[dataset->nrows];
  row->nfeat = nfeat;
  for (int pos = 0; pos < nfeat; pos += 1) row->feats[pos] = feats[pos];
  row->label = label;
  row->index = dataset->nrows;
  dataset->nrows += 1;
  dom_invalidate(dataset);
  engine->registry->total_adds += 1;
  printf("OK ADD id=%s rows=%d nf=%d\n", ident, dataset->nrows, dom_width(dataset));
}

void ops_train(OpsEngine *engine, const char *ident) {
  DomDataset *dataset = reg_find(engine->registry, ident);
  if (dataset == NULL) {
    report_status(ST_NOT_FOUND);
    return;
  }
  if (dataset->nrows == 0 || dataset->nrows < dataset->k) {
    report_status(ST_EMPTY);
    return;
  }
  jrn_push(engine->journal, ident, "TRAIN", dataset);
  dataset->trained = 1;
  dataset->mae_bp = 0;
  dataset->exact = 0;
  dataset->has_eval = 0;
  printf("OK TRAIN id=%s rows=%d k=%d target=%s\n",
         ident, dataset->nrows, dataset->k, dataset->target);
}

void ops_predict(OpsEngine *engine, const char *ident, bool row_ok, const int64_t *feats, int nfeat) {
  DomDataset *dataset = reg_find(engine->registry, ident);
  if (dataset == NULL) {
    report_status(ST_NOT_FOUND);
    return;
  }
  if (!row_ok) {
    report_status(ST_BAD_ARG);
    return;
  }
  if (!dataset->trained) {
    report_status(ST_STATE);
    return;
  }
  if (nfeat != dom_width(dataset)) {
    report_status(ST_BAD_ARG);
    return;
  }
  int used = dataset->k < dataset->nrows ? dataset->k : dataset->nrows;
  Neighbor neighbors[MAX_ROWS];
  int take = srch_rank(feats, nfeat, dataset, used, -1, neighbors, MAX_ROWS);
  int64_t value = met_predict_value(neighbors, take);
  int64_t dist = met_total_distance(neighbors, take);
  printf("OK PREDICT id=%s value=%" PRId64 " used=%d dist=%" PRId64 "\n",
         ident, value, used, dist);
}

void ops_evaluate(OpsEngine *engine, const char *ident) {
  DomDataset *dataset = reg_find(engine->registry, ident);
  if (dataset == NULL) {
    report_status(ST_NOT_FOUND);
    return;
  }
  if (!dataset->trained) {
    report_status(ST_STATE);
    return;
  }
  if (dataset->nrows < 2) {
    report_status(ST_EMPTY);
    return;
  }
  int64_t total_error = 0;
  int exact = 0;
  int count = dataset->nrows;
  for (int idx = 0; idx < count; idx += 1) {
    DomRow *row = &dataset->rows[idx];
    int used = dataset->k < count - 1 ? dataset->k : count - 1;
    Neighbor neighbors[MAX_ROWS];
    int take = srch_rank(row->feats, row->nfeat, dataset, used, row->index, neighbors, MAX_ROWS);
    int64_t predicted = met_predict_value(neighbors, take);
    int64_t error = predicted - row->label;
    if (error < 0) error = -error;
    total_error += error;
    if (error == 0) exact += 1;
  }
  dataset->mae_bp = met_mae_bp(total_error, count);
  dataset->exact = exact;
  dataset->has_eval = 1;
  printf("OK EVAL id=%s mae_bp=%" PRId64 " exact=%d samples=%d\n",
         ident, dataset->mae_bp, exact, count);
}

void ops_undo(OpsEngine *engine, const char *ident) {
  DomDataset *dataset = reg_find(engine->registry, ident);
  if (dataset == NULL) {
    report_status(ST_NOT_FOUND);
    return;
  }
  JrnEntry entry;
  if (!jrn_pop(engine->journal, ident, &entry)) {
    report_status(ST_EMPTY);
    return;
  }
  dom_adopt(dataset, &entry.snapshot);
  printf("OK UNDO id=%s action=%s rows=%d\n", ident, entry.action, dataset->nrows);
}

void ops_report(OpsEngine *engine) {
  DomDataset *ranked[MAX_DATASETS];
  int count = reg_evaluated(engine->registry, ranked, MAX_DATASETS);
  qsort(ranked, (size_t)count, sizeof(DomDataset *), srch_compare_dataset_ptrs);
  char buffer[256];
  for (int pos = 0; pos < count; pos += 1) {
    met_format_rank(buffer, sizeof(buffer), pos + 1, ranked[pos]);
    printf("%s\n", buffer);
  }
  met_format_summary(buffer, sizeof(buffer), reg_count(engine->registry), count);
  printf("%s\n", buffer);
}
