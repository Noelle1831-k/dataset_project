#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> errorLine(Status status) {
  return vector<string>{"ERR " + string(statusCode(status))};
}

i64 medianOf(vector<i64> values) {
  if (values.empty()) return 0;
  sort(values.begin(), values.end());
  size_t n = values.size();
  size_t mid = n / 2;
  if (n % 2 == 1) return values[mid];
  return (values[mid - 1] + values[mid]) / 2;
}

i64 percentileOf(vector<i64> values, i64 pct) {
  if (values.empty()) return 0;
  sort(values.begin(), values.end());
  i64 n = static_cast<i64>(values.size());
  i64 idx = (n - 1) * pct / 100;
  return values[static_cast<size_t>(idx)];
}

i64 outlierCount(const vector<i64> &values, i64 mean) {
  if (mean <= 0) return 0;
  i64 limit = 2 * mean;
  i64 total = 0;
  for (i64 value : values) {
    if (value > limit) total += 1;
  }
  return total;
}

}  // namespace

MetricsCalculator::MetricsCalculator(Registry &registry) : registry_(registry) {}

vector<string> MetricsCalculator::reportCmd(const FieldMap &fields) const {
  for (const auto &kv : fields) {
    if (kv.first != "cat") return errorLine(Status::BadArg);
  }
  string cat;
  bool useCat = hasField(fields, "cat");
  if (useCat && lexCategory(fields.at("cat"), cat) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  vector<Article> pool = registry_.byCategory(cat, useCat);
  if (pool.empty()) return vector<string>{"REPORT 0 0 0 0 0"};
  vector<i64> heats;
  heats.reserve(pool.size());
  for (const Article &article : pool) heats.push_back(article.heat());
  i64 n = static_cast<i64>(heats.size());
  i64 total = 0;
  for (i64 value : heats) total += value;
  i64 mean = total / n;
  i64 median = medianOf(heats);
  i64 p90 = percentileOf(heats, 90);
  i64 outliers = outlierCount(heats, mean);
  char buffer[128];
  snprintf(buffer, sizeof(buffer), "REPORT %lld %lld %lld %lld %lld", n, mean, median, p90,
           outliers);
  return vector<string>{string(buffer)};
}

vector<string> MetricsCalculator::inspectCmd(const FieldMap &fields) const {
  for (const auto &kv : fields) {
    if (kv.first != "id") return errorLine(Status::BadArg);
  }
  if (!hasField(fields, "id")) return errorLine(Status::Syntax);
  const Article *article = registry_.find(fields.at("id"));
  if (article == nullptr) return errorLine(Status::NotFound);
  vector<Article> pool = registry_.all();
  i64 n = static_cast<i64>(pool.size());
  i64 total = registry_.heatTotal(pool);
  i64 mean = n > 0 ? total / n : 0;
  vector<Article> ranked = srchSort(pool, "heat");
  i64 rank = 0;
  for (size_t index = 0; index < ranked.size(); index += 1) {
    if (ranked[index].hid == article->hid) {
      rank = static_cast<i64>(index) + 1;
      break;
    }
  }
  i64 delta = article->heat() - mean;
  char buffer[256];
  snprintf(buffer, sizeof(buffer), "INSIGHT %s %s %lld %lld %lld %lld %lld %lld",
           article->hid.c_str(), article->cat.c_str(), article->sent, article->reads,
           article->shares, article->heat(), rank, delta);
  return vector<string>{string(buffer)};
}
