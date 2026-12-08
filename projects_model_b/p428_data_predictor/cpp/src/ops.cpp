#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::create(const string &ident, const string &target, int k) {
  Status status = checkNewDataset(true, registry_.has(ident), registry_.size());
  if (status != Status::Ok) return vector<string>{errLine(status)};
  registry_.put(buildDataset(ident, target, k));
  std::ostringstream out;
  out << "OK DATASET id=" << ident << " rows=0 k=" << k << " target=" << target;
  return vector<string>{out.str()};
}

vector<string> OperationEngine::add(const string &ident, bool rowOk, const vector<i64> &feats,
                                    bool labelOk, i64 label) {
  Dataset *dataset = registry_.find(ident);
  if (dataset == nullptr) return vector<string>{errLine(Status::NotFound)};
  Status status = checkNewRow(*dataset, rowOk, labelOk, rowOk ? feats.size() : 0);
  if (status != Status::Ok) return vector<string>{errLine(status)};
  journal_.push(ident, "ADD", *dataset);
  Row row;
  row.feats = feats;
  row.label = label;
  row.index = static_cast<int>(dataset->rows.size());
  dataset->rows.push_back(row);
  invalidate(*dataset);
  registry_.noteAdd(1);
  std::ostringstream out;
  out << "OK ADD id=" << ident << " rows=" << dataset->rows.size()
      << " nf=" << widthOf(*dataset);
  return vector<string>{out.str()};
}

vector<string> OperationEngine::train(const string &ident) {
  Dataset *dataset = registry_.find(ident);
  if (dataset == nullptr) return vector<string>{errLine(Status::NotFound)};
  if (dataset->rows.empty()) return vector<string>{errLine(Status::Empty)};
  if (static_cast<int>(dataset->rows.size()) < dataset->k) {
    return vector<string>{errLine(Status::Empty)};
  }
  journal_.push(ident, "TRAIN", *dataset);
  dataset->trained = true;
  dataset->maeBp = 0;
  dataset->exact = 0;
  dataset->hasEval = false;
  std::ostringstream out;
  out << "OK TRAIN id=" << ident << " rows=" << dataset->rows.size() << " k=" << dataset->k
      << " target=" << dataset->target;
  return vector<string>{out.str()};
}

vector<string> OperationEngine::predict(const string &ident, bool rowOk, const vector<i64> &feats) {
  Dataset *dataset = registry_.find(ident);
  if (dataset == nullptr) return vector<string>{errLine(Status::NotFound)};
  if (!rowOk) return vector<string>{errLine(Status::BadArg)};
  if (!dataset->trained) return vector<string>{errLine(Status::State)};
  if (static_cast<int>(feats.size()) != widthOf(*dataset)) {
    return vector<string>{errLine(Status::BadArg)};
  }
  int used = std::min(dataset->k, static_cast<int>(dataset->rows.size()));
  vector<Neighbor> neighbors = rankNeighbors(feats, dataset->rows, used, -1);
  i64 value = predictValue(neighbors);
  i64 dist = totalDistance(neighbors);
  std::ostringstream out;
  out << "OK PREDICT id=" << ident << " value=" << value << " used=" << used
      << " dist=" << dist;
  return vector<string>{out.str()};
}

vector<string> OperationEngine::evaluate(const string &ident) {
  Dataset *dataset = registry_.find(ident);
  if (dataset == nullptr) return vector<string>{errLine(Status::NotFound)};
  if (!dataset->trained) return vector<string>{errLine(Status::State)};
  if (dataset->rows.size() < 2) return vector<string>{errLine(Status::Empty)};
  i64 totalError = 0;
  int exact = 0;
  int count = static_cast<int>(dataset->rows.size());
  for (const Row &row : dataset->rows) {
    int used = std::min(dataset->k, count - 1);
    vector<Neighbor> neighbors = rankNeighbors(row.feats, dataset->rows, used, row.index);
    i64 predicted = predictValue(neighbors);
    i64 error = predicted - row.label;
    if (error < 0) error = -error;
    totalError += error;
    if (error == 0) exact += 1;
  }
  dataset->maeBp = maeBasisPoints(totalError, count);
  dataset->exact = exact;
  dataset->hasEval = true;
  std::ostringstream out;
  out << "OK EVAL id=" << ident << " mae_bp=" << dataset->maeBp << " exact=" << exact
      << " samples=" << count;
  return vector<string>{out.str()};
}

vector<string> OperationEngine::undo(const string &ident) {
  Dataset *dataset = registry_.find(ident);
  if (dataset == nullptr) return vector<string>{errLine(Status::NotFound)};
  Entry entry;
  if (!journal_.pop(ident, entry)) return vector<string>{errLine(Status::Empty)};
  adoptDataset(*dataset, entry.snapshot);
  std::ostringstream out;
  out << "OK UNDO id=" << ident << " action=" << entry.action
      << " rows=" << dataset->rows.size();
  return vector<string>{out.str()};
}

vector<string> OperationEngine::report() {
  vector<Dataset *> ranked = byErrorThenId(registry_.evaluated());
  vector<string> lines;
  for (size_t pos = 0; pos < ranked.size(); pos += 1) {
    lines.push_back(formatRank(static_cast<int>(pos) + 1, *ranked[pos]));
  }
  lines.push_back(formatSummary(registry_.size(), static_cast<int>(ranked.size())));
  return lines;
}
