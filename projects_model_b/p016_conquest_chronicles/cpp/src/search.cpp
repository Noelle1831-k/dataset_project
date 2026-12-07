#include "common.hpp"
using namespace std;
using namespace engine;

FilterSpec engine::decodeFilter(const vector<string>& tokens) {
  const set<string> keys = {
      "owner", "terrain", "min_garrison", "max_garrison",
      "min_resource", "max_resource", "min_tech", "max_tech"};
  set<string> seen;
  FilterSpec spec;
  for (const string& token : tokens) {
    pair<string, string> item = splitPair(token);
    const string& key = item.first;
    if (keys.find(key) == keys.end() || seen.find(key) != seen.end()) {
      throw DomainError("ARG");
    }
    seen.insert(key);
    const string& value = item.second;
    if (key == "terrain") {
      spec.has_terrain = true;
      spec.terrain = decodeTerrain(value);
      continue;
    }
    i64 number = boundedInt(value, key == "owner" ? 0 : 0,
                            key == "owner" ? 2 : 1000000);
    if (key == "owner") {
      spec.has_owner = true;
      spec.owner = number;
    } else if (key == "min_garrison") {
      spec.has_min_garrison = true;
      spec.min_garrison = number;
    } else if (key == "max_garrison") {
      spec.has_max_garrison = true;
      spec.max_garrison = number;
    } else if (key == "min_resource") {
      spec.has_min_resource = true;
      spec.min_resource = number;
    } else if (key == "max_resource") {
      spec.has_max_resource = true;
      spec.max_resource = number;
    } else if (key == "min_tech") {
      spec.has_min_tech = true;
      spec.min_tech = number;
    } else {
      spec.has_max_tech = true;
      spec.max_tech = number;
    }
  }
  return spec;
}

bool engine::matches(const Province& province, const FilterSpec& spec) {
  if (spec.has_owner && province.owner != spec.owner) {
    return false;
  }
  if (spec.has_terrain && province.terrain != spec.terrain) {
    return false;
  }
  if (spec.has_min_garrison && province.garrison < spec.min_garrison) {
    return false;
  }
  if (spec.has_max_garrison && province.garrison > spec.max_garrison) {
    return false;
  }
  if (spec.has_min_resource && province.resource < spec.min_resource) {
    return false;
  }
  if (spec.has_max_resource && province.resource > spec.max_resource) {
    return false;
  }
  if (spec.has_min_tech && province.tech < spec.min_tech) {
    return false;
  }
  if (spec.has_max_tech && province.tech > spec.max_tech) {
    return false;
  }
  return true;
}

vector<Province> engine::filterProvinces(const Registry& registry,
                                         const FilterSpec& spec) {
  vector<Province> found;
  for (const Province& province : registry.ordered()) {
    if (matches(province, spec)) {
      found.push_back(province);
    }
  }
  return found;
}

vector<string> engine::renderFilter(const Registry& registry,
                                    const vector<string>& tokens) {
  FilterSpec spec = decodeFilter(tokens);
  vector<Province> found = filterProvinces(registry, spec);
  vector<string> lines;
  lines.push_back("COUNT " + to_string(found.size()));
  for (const Province& province : found) {
    lines.push_back("PROV " + to_string(province.pid) + " " +
                    province.terrain + " " + to_string(province.owner) +
                    " " + to_string(province.garrison) + " " +
                    to_string(province.resource) + " " +
                    to_string(province.tech));
  }
  return lines;
}

vector<Province> engine::topProvinces(const Registry& registry, i64 limit) {
  vector<Province> ranked = registry.ordered();
  sort(ranked.begin(), ranked.end(),
       [](const Province& left, const Province& right) {
         i64 left_score = left.score();
         i64 right_score = right.score();
         if (left_score != right_score) {
           return left_score > right_score;
         }
         if (left.garrison != right.garrison) {
           return left.garrison > right.garrison;
         }
         return left.pid < right.pid;
       });
  if (ranked.size() > static_cast<size_t>(limit)) {
    ranked.resize(static_cast<size_t>(limit));
  }
  return ranked;
}
