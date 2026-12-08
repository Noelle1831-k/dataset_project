#include "common.hpp"

using namespace std;
using namespace engine;

vector<FitRecord> engine::scan_records(const Registry &registry, const Puzzle &puzzle) {
  vector<FitRecord> records;
  for (const Piece &piece : registry.ordered()) {
    Fit fit = classify(piece, puzzle);
    records.push_back({piece, fit.points, fit.label});
  }
  return records;
}

vector<FitRecord> engine::filter_records(const vector<FitRecord> &records,
                                         const string *shape, const string *status) {
  vector<FitRecord> selected;
  string wanted = status == nullptr ? "" : *status;
  for (char &ch : wanted) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  for (const FitRecord &record : records) {
    if (shape != nullptr && record.piece.shape != *shape) continue;
    if (status != nullptr && record.label != wanted) continue;
    selected.push_back(record);
  }
  return selected;
}

vector<FitRecord> engine::sort_records(vector<FitRecord> records, const string &mode) {
  sort(records.begin(), records.end(), [&mode](const FitRecord &left, const FitRecord &right) {
    if (mode == "fit") {
      if (left.points != right.points) return left.points > right.points;
      return left.piece.id < right.piece.id;
    }
    if (mode == "x") {
      if (left.piece.x != right.piece.x) return left.piece.x < right.piece.x;
      if (left.piece.y != right.piece.y) return left.piece.y < right.piece.y;
      return left.piece.id < right.piece.id;
    }
    if (mode == "y") {
      if (left.piece.y != right.piece.y) return left.piece.y < right.piece.y;
      if (left.piece.x != right.piece.x) return left.piece.x < right.piece.x;
      return left.piece.id < right.piece.id;
    }
    return left.piece.id < right.piece.id;
  });
  return records;
}

vector<FitRecord> engine::top_k(const vector<FitRecord> &records, int limit) {
  if (limit < 0 || static_cast<size_t>(limit) >= records.size()) return records;
  return vector<FitRecord>(records.begin(), records.begin() + limit);
}
