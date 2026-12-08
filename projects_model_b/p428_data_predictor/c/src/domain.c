#include "common.h"

void dom_init(DomDataset *dataset, const char *ident, const char *target, int k) {
  memset(dataset, 0, sizeof(*dataset));
  strncpy(dataset->ident, ident, MAX_ID);
  dataset->ident[MAX_ID] = '\0';
  strncpy(dataset->target, target, MAX_TARGET);
  dataset->target[MAX_TARGET] = '\0';
  dataset->k = k;
}

int dom_width(const DomDataset *dataset) {
  if (dataset->nrows == 0) return 0;
  return dataset->rows[0].nfeat;
}

void dom_invalidate(DomDataset *dataset) {
  dataset->trained = 0;
  dataset->mae_bp = 0;
  dataset->exact = 0;
  dataset->has_eval = 0;
}

int64_t dom_round_half_away(int64_t numerator, int64_t denominator) {
  if (denominator <= 0) return 0;
  int negative = numerator < 0;
  int64_t absolute = negative ? -numerator : numerator;
  int64_t value = (2 * absolute + denominator) / (2 * denominator);
  return negative ? -value : value;
}

StatusCode dom_check_new(bool args_ok, bool exists, int count) {
  if (!args_ok) return ST_BAD_ARG;
  if (exists) return ST_EXISTS;
  if (count >= MAX_DATASETS) return ST_LIMIT;
  return ST_OK;
}

StatusCode dom_check_row(const DomDataset *dataset, bool row_ok, bool label_ok, int width) {
  if (!row_ok || !label_ok) return ST_BAD_ARG;
  if (dataset->nrows >= MAX_ROWS) return ST_LIMIT;
  if (dataset->nrows > 0 && width != dataset->rows[0].nfeat) return ST_BAD_ARG;
  return ST_OK;
}

void dom_adopt(DomDataset *dataset, const DomDataset *snapshot) {
  strcpy(dataset->target, snapshot->target);
  dataset->k = snapshot->k;
  memcpy(dataset->rows, snapshot->rows, sizeof(DomRow) * (size_t)snapshot->nrows);
  dataset->nrows = snapshot->nrows;
  dataset->trained = snapshot->trained;
  dataset->mae_bp = snapshot->mae_bp;
  dataset->exact = snapshot->exact;
  dataset->has_eval = snapshot->has_eval;
}

const char *dom_status_text(StatusCode status) {
  switch (status) {
    case ST_BAD_ARG:
      return "ERR BAD_ARG";
    case ST_NOT_FOUND:
      return "ERR NOT_FOUND";
    case ST_EMPTY:
      return "ERR EMPTY";
    case ST_EXISTS:
      return "ERR EXISTS";
    case ST_LIMIT:
      return "ERR LIMIT";
    case ST_STATE:
      return "ERR STATE";
    case ST_SYNTAX:
    default:
      return "ERR SYNTAX";
  }
}
