#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::evaluate_metrics(const vector<FitRecord> &records, int pieces, int slots) {
  Summary summary{"", 0, 0, 0, 0, slots, pieces, 0, 0, 0, 0, 0, 0};
  vector<int> points;
  for (const FitRecord &record : records) {
    if (record.label == "EXACT") ++summary.exact;
    else if (record.label == "PARTIAL") ++summary.partial;
    else if (record.label == "MISMATCH") ++summary.mismatch;
    else ++summary.off;
    points.push_back(record.points);
    summary.score += record.points;
  }
  summary.fit_bp = summary.score * 10000 / max(1, slots * 100);
  if (summary.fit_bp > 10000) summary.fit_bp = 10000;
  if (!points.empty()) {
    summary.mean = summary.score / static_cast<int>(points.size());
    vector<int> ordered = points;
    sort(ordered.begin(), ordered.end());
    summary.median = ordered[(ordered.size() - 1) / 2];
    int index = static_cast<int>((9 * ordered.size() + 9) / 10) - 1;
    if (index >= static_cast<int>(ordered.size())) index = static_cast<int>(ordered.size()) - 1;
    summary.p90 = ordered[index];
    int threshold = summary.mean / 2;
    for (int value : points) {
      if (value < threshold) ++summary.outliers;
    }
  }
  summary.state = board_state(pieces, summary.exact, slots);
  return summary;
}

string engine::render_score(const Summary &summary, const string &alert) {
  ostringstream out;
  out << "SCORE state=" << summary.state
      << " exact=" << summary.exact
      << " partial=" << summary.partial
      << " mismatch=" << summary.mismatch
      << " off=" << summary.off
      << " slots=" << summary.slots
      << " pieces=" << summary.pieces
      << " score=" << summary.score
      << " fit_bp=" << summary.fit_bp
      << " mean=" << summary.mean
      << " median=" << summary.median
      << " p90=" << summary.p90
      << " outliers=" << summary.outliers
      << " alert=" << alert;
  return out.str();
}

vector<string> engine::render_list(const vector<FitRecord> &records, size_t total) {
  vector<string> lines;
  lines.push_back("LIST count=" + to_string(total));
  for (const FitRecord &record : records) {
    ostringstream out;
    out << "PIECE id=" << record.piece.id
        << " shape=" << record.piece.shape
        << " x=" << record.piece.x
        << " y=" << record.piece.y
        << " rot=" << record.piece.rot
        << " fit=" << record.points
        << " class=" << record.label;
    lines.push_back(out.str());
  }
  return lines;
}
