#include "common.hpp"

using namespace std;

namespace engine {

string render_row(const Animal& animal) {
  ostringstream out;
  out << "ROW id=" << animal.ident << " species=" << animal.species
      << " habitat=" << animal.habitat << " status=" << animal.status
      << " wellness=" << animal.wellness << " health=" << animal.health
      << " score=" << score_of(animal);
  return out.str();
}

i64 mean_wellness(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 median_wellness(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  const size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    return ordered[middle];
  }
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile_90(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  const size_t index = ((ordered.size() - 1) * 90) / 100;
  return ordered[index];
}

string summarize(const Repository& registry) {
  const vector<Animal> animals = registry.all();
  vector<i64> values;
  for (const Animal& animal : animals) {
    values.push_back(animal.wellness);
  }
  const i64 mean = mean_wellness(values);
  i64 outliers = 0;
  for (i64 value : values) {
    if (is_outlier(value, mean)) {
      ++outliers;
    }
  }
  const i64 total = static_cast<i64>(animals.size());
  const i64 conservation = total == 0 ? 0
      : registry.released * kConservationScale / total;
  ostringstream out;
  out << "OK STATS total=" << total << " active=" << registry.active
      << " released=" << registry.released << " mean=" << mean
      << " median=" << median_wellness(values) << " p90=" << percentile_90(values)
      << " outliers=" << outliers << " conservation=" << conservation;
  return out.str();
}

}  // namespace engine
