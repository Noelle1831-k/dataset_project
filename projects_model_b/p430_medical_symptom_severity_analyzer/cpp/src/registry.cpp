#include "common.hpp"
using namespace std;
using namespace engine;
i64 Registry::count() const { return static_cast<i64>(rows.size()); }
bool Registry::has(const string& rid) const { return rows.find(rid) != rows.end(); }
const Record* Registry::get(const string& rid) const {
  auto found = rows.find(rid);
  return found == rows.end() ? nullptr : &found->second;
}
bool Registry::add(const Record& record) { return rows.emplace(record.rid, record).second; }
bool Registry::remove(const string& rid) { return rows.erase(rid) > 0; }
void Registry::replace(const Record& record) { rows[record.rid] = record; }
vector<Record> Registry::all() const {
  vector<Record> out;
  out.reserve(rows.size());
  for (const auto& pair : rows) out.push_back(pair.second);
  return out;
}
vector<Record> Registry::by_symptom(const string& symptom) const {
  vector<Record> out;
  for (const auto& pair : rows) if (pair.second.symptom == symptom) out.push_back(pair.second);
  return out;
}
