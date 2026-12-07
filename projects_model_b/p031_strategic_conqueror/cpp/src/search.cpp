#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::filter_regions(const Registry &registry, const FieldMap &fields,
                              vector<Territory> &rows) {
  vector<string> terrains = {"any", "plain", "forest", "hill", "mountain"};
  vector<string> owners = {"any", "neutral", "empire", "enemy"};
  vector<string> sorts = {"id", "value", "defense"};
  vector<string> orders = {"asc", "desc"};
  string terrain, owner, sort_key, order;
  i64 min_value = 0, max_defense = 0, top = 0;
  Status status = enum_field(fields, "terrain", "any", terrains, terrain);
  if (status != Status::Ok) return status;
  status = enum_field(fields, "owner", "any", owners, owner);
  if (status != Status::Ok) return status;
  status = int_field(fields, "min_value", 0, 0, 10000, min_value);
  if (status != Status::Ok) return status;
  status = int_field(fields, "max_defense", 10000, 0, 10000, max_defense);
  if (status != Status::Ok) return status;
  status = enum_field(fields, "sort", "id", sorts, sort_key);
  if (status != Status::Ok) return status;
  status = enum_field(fields, "order", "asc", orders, order);
  if (status != Status::Ok) return status;
  status = int_field(fields, "top", 0, 0, MAX_REGIONS, top);
  if (status != Status::Ok) return status;
  rows.clear();
  for (const Territory &territory : registry.all()) {
    if (terrain != "any" && territory.terrain != terrain) continue;
    if (owner != "any" && owner_name(territory.owner) != owner) continue;
    if (territory.value < min_value || territory.defense > max_defense) continue;
    rows.push_back(territory);
  }
  bool descending = order == "desc";
  sort(rows.begin(), rows.end(), [&](const Territory &left, const Territory &right) {
    i64 left_key = sort_key == "value" ? left.value : (sort_key == "defense" ? left.defense : left.tid);
    i64 right_key = sort_key == "value" ? right.value : (sort_key == "defense" ? right.defense : right.tid);
    if (left_key != right_key) return descending ? left_key > right_key : left_key < right_key;
    return left.tid < right.tid;
  });
  if (top > 0 && static_cast<i64>(rows.size()) > top) rows.resize(static_cast<size_t>(top));
  return Status::Ok;
}

vector<Territory> engine::leaderboard(const Registry &registry, int limit) {
  vector<Territory> rows = registry.owned();
  sort(rows.begin(), rows.end(), [](const Territory &left, const Territory &right) {
    if (left.value != right.value) return left.value > right.value;
    return left.tid < right.tid;
  });
  if (limit >= 0 && static_cast<int>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
  return rows;
}

vector<string> engine::filter_lines(const vector<Territory> &rows) {
  vector<string> lines;
  ostringstream header;
  header << "FILTER COUNT=" << rows.size();
  lines.push_back(header.str());
  i64 total_value = 0, total_defense = 0;
  for (const Territory &territory : rows) {
    lines.push_back(territory_token(territory));
    total_value += territory.value;
    total_defense += territory.defense;
  }
  ostringstream footer;
  footer << "TOTAL VALUE=" << total_value << " DEFENSE=" << total_defense;
  lines.push_back(footer.str());
  return lines;
}
