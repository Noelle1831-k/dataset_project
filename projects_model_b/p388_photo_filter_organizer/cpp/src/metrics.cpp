#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_mean(const vector<i64> &values) {
  // Floor mean over non-negative integers, zero when the list is empty.
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 engine::met_median(vector<i64> values) {
  // Floor median; even counts average the two middle samples.
  if (values.empty()) {
    return 0;
  }
  sort(values.begin(), values.end());
  size_t mid = values.size() / 2;
  if (values.size() % 2 == 1) {
    return values[mid];
  }
  return (values[mid - 1] + values[mid]) / 2;
}

i64 engine::met_percentile(vector<i64> values, i64 numerator, i64 denominator) {
  // Sample index floor(numerator*(n-1)/denominator) of the sorted values.
  if (values.empty()) {
    return 0;
  }
  sort(values.begin(), values.end());
  i64 index = numerator * (static_cast<i64>(values.size()) - 1) / denominator;
  if (index < 0) {
    index = 0;
  }
  if (index >= static_cast<i64>(values.size())) {
    index = static_cast<i64>(values.size()) - 1;
  }
  return values[static_cast<size_t>(index)];
}

static vector<i64> rating_vector(const Registry &registry) {
  // Collect every live rating in insertion order.
  vector<i64> values;
  for (const Filter &record : registry.values()) {
    values.push_back(record.rating);
  }
  return values;
}

vector<string> engine::met_report(const Registry &registry) {
  // Deterministic metrics block for the current repository state.
  vector<Filter> records = registry.values();
  char buffer[128];
  vector<string> lines;
  snprintf(buffer, sizeof(buffer), "%lld",
           static_cast<i64>(records.size()));
  lines.push_back("OK REPORT " + string(buffer));

  vector<pair<string, i64>> categories = registry.category_counts();
  snprintf(buffer, sizeof(buffer), "CATEGORIES %lld",
           static_cast<i64>(categories.size()));
  lines.push_back(string(buffer));
  for (const auto &entry : categories) {
    lines.push_back(entry.first + " " + to_string(entry.second));
  }

  vector<pair<string, i64>> styles = registry.style_counts();
  snprintf(buffer, sizeof(buffer), "STYLES %lld",
           static_cast<i64>(styles.size()));
  lines.push_back(string(buffer));
  for (const auto &entry : styles) {
    lines.push_back(entry.first + " " + to_string(entry.second));
  }

  vector<i64> values = rating_vector(registry);
  i64 minimum = values.empty() ? 0 : *min_element(values.begin(), values.end());
  i64 maximum = values.empty() ? 0 : *max_element(values.begin(), values.end());
  snprintf(buffer, sizeof(buffer),
           "RATING mean=%lld median=%lld p90=%lld min=%lld max=%lld",
           met_mean(values), met_median(values), met_percentile(values, 9, 10),
           minimum, maximum);
  lines.push_back(string(buffer));

  i64 total_uses = 0;
  vector<i64> use_values;
  for (const Filter &record : records) {
    total_uses += record.uses;
    use_values.push_back(record.uses);
  }
  const Filter *top = nullptr;
  for (const Filter &record : records) {
    if (top == nullptr || record.uses > top->uses ||
        (record.uses == top->uses && record.id < top->id)) {
      top = &record;
    }
  }
  snprintf(buffer, sizeof(buffer), "USES total=%lld mean=%lld top=%s",
           total_uses, met_mean(use_values),
           top == nullptr ? "-" : top->id.c_str());
  lines.push_back(string(buffer));

  snprintf(buffer, sizeof(buffer), "OUTLIERS %lld",
           static_cast<i64>(count_if(records.begin(), records.end(),
                                     [](const Filter &record) {
                                       return record.rating < 60;
                                     })));
  lines.push_back(string(buffer));
  vector<Filter> cold;
  for (const Filter &record : records) {
    if (record.rating < 60) {
      cold.push_back(record);
    }
  }
  sort(cold.begin(), cold.end(),
       [](const Filter &left, const Filter &right) { return left.id < right.id; });
  for (const Filter &record : cold) {
    lines.push_back(record.id + " " + to_string(record.rating));
  }
  return lines;
}

vector<string> engine::met_inspect(const Filter &record) {
  // Detail block for a single record.
  vector<string> lines;
  lines.push_back("OK INSPECT " + record.id);
  lines.push_back("NAME " + (record.name.empty() ? string("-") : record.name));
  lines.push_back("CATEGORY " + record.category_text());
  lines.push_back("STYLE " + record.style);
  lines.push_back("RATING " + to_string(record.rating));
  lines.push_back("USES " + to_string(record.uses));
  lines.push_back("TAGS " + to_string(static_cast<i64>(record.tags.size())) +
                  " " + record.tag_text());
  return lines;
}
