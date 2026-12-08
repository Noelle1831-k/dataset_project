#include "common.hpp"

using namespace std;
using namespace engine;

vector<Driver> SearchEngine::rank(const vector<Driver>& drivers) {
  vector<Driver> ranked = drivers;
  sort(ranked.begin(), ranked.end(), [](const Driver& left, const Driver& right) {
    if (left.best != right.best) return left.best > right.best;
    return left.ident < right.ident;
  });
  return ranked;
}

Response SearchEngine::filter(const Registry& registry, const FieldMap& fields) {
  lexer::requireKeys(fields, {}, {"car", "min_score"});
  bool hasCar = fields.has("car");
  bool hasMin = fields.has("min_score");
  string car;
  if (hasCar) {
    const string* raw = fields.find("car");
    if (raw == nullptr || !domain::normalizeCar(*raw, car)) {
      throw LexError("bad car");
    }
  }
  i64 minScore = 0;
  if (hasMin) minScore = lexer::parseInteger(fields, "min_score", 0, 1000000);
  vector<string> lines;
  size_t matches = 0;
  for (const Driver& driver : registry.allDrivers()) {
    if (hasCar && driver.car != car) continue;
    if (hasMin && driver.best < minScore) continue;
    lines.push_back(MetricsCalculator::formatItem(driver));
    ++matches;
  }
  lines.insert(lines.begin(), "OK FILTER " + to_string(matches));
  Response response(Status::Ok);
  response.lines = std::move(lines);
  return response;
}

Response SearchEngine::leaderboard(const Registry& registry, const FieldMap& fields) {
  lexer::requireKeys(fields, {}, {"n"});
  size_t limit = 5;
  if (fields.has("n")) {
    limit = static_cast<size_t>(lexer::parseInteger(fields, "n", 1, 64));
  }
  vector<Driver> ranked = rank(registry.allDrivers());
  if (ranked.size() > limit) ranked.resize(limit);
  vector<string> lines;
  lines.push_back("OK LEADERBOARD " + to_string(ranked.size()));
  for (size_t index = 0; index < ranked.size(); ++index) {
    lines.push_back(MetricsCalculator::formatRank(index + 1, ranked[index]));
  }
  Response response(Status::Ok);
  response.lines = std::move(lines);
  return response;
}
