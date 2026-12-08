#include "common.hpp"

using namespace std;
using namespace engine;

Dataset engine::buildDataset(const string &ident, const string &target, int k) {
  Dataset dataset;
  dataset.ident = ident;
  dataset.target = target;
  dataset.k = k;
  return dataset;
}

int engine::widthOf(const Dataset &dataset) {
  return dataset.rows.empty() ? 0 : static_cast<int>(dataset.rows[0].feats.size());
}

void engine::invalidate(Dataset &dataset) {
  dataset.trained = false;
  dataset.maeBp = 0;
  dataset.exact = 0;
  dataset.hasEval = false;
}

i64 engine::roundHalfAway(i64 numerator, i64 denominator) {
  if (denominator <= 0) return 0;
  bool negative = numerator < 0;
  i64 absolute = negative ? -numerator : numerator;
  i64 value = (2 * absolute + denominator) / (2 * denominator);
  return negative ? -value : value;
}

Status engine::checkNewDataset(bool argsOk, bool exists, int count) {
  if (!argsOk) return Status::BadArg;
  if (exists) return Status::Exists;
  if (count >= kMaxDatasets) return Status::Limit;
  return Status::Ok;
}

Status engine::checkNewRow(const Dataset &dataset, bool rowOk, bool labelOk, size_t width) {
  if (!rowOk || !labelOk) return Status::BadArg;
  if (dataset.rows.size() >= static_cast<size_t>(kMaxRows)) return Status::Limit;
  if (!dataset.rows.empty() && width > 0 && width != dataset.rows[0].feats.size()) {
    return Status::BadArg;
  }
  return Status::Ok;
}

void engine::adoptDataset(Dataset &target, const Dataset &snapshot) {
  target.target = snapshot.target;
  target.k = snapshot.k;
  target.rows = snapshot.rows;
  target.trained = snapshot.trained;
  target.maeBp = snapshot.maeBp;
  target.exact = snapshot.exact;
  target.hasEval = snapshot.hasEval;
}

string engine::errLine(Status status) {
  switch (status) {
    case Status::BadArg:
      return "ERR BAD_ARG";
    case Status::NotFound:
      return "ERR NOT_FOUND";
    case Status::Empty:
      return "ERR EMPTY";
    case Status::Exists:
      return "ERR EXISTS";
    case Status::Limit:
      return "ERR LIMIT";
    case Status::Syntax:
      return "ERR SYNTAX";
    case Status::State:
      return "ERR STATE";
    default:
      return "ERR SYNTAX";
  }
}
