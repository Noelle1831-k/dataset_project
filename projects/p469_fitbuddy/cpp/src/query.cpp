#include "app.hpp"

namespace fb {

bool filterIds(const Store &st, const std::string &field, const std::string &value,
               std::vector<std::string> &out, std::string &err) {
  std::vector<std::string> ids = sortedIds(st);
  out.clear();
  if (field == "all") {
    out = ids;
    return true;
  }
  if (field == "muscle") {
    std::string muscle;
    if (!parseMuscle(value, muscle)) {
      err = "ERR MUSCLE";
      return false;
    }
    for (size_t i = 0; i < ids.size(); ++i) {
      int index = findEx(st, ids[i]);
      if (index >= 0 && st.exercises[index].muscle == muscle) {
        out.push_back(ids[i]);
      }
    }
    return true;
  }
  if (field == "equip") {
    int equip = 0;
    if (!parseEquip(value, equip)) {
      err = "ERR EQUIP";
      return false;
    }
    for (size_t i = 0; i < ids.size(); ++i) {
      int index = findEx(st, ids[i]);
      if (index >= 0 && st.exercises[index].equip == equip) {
        out.push_back(ids[i]);
      }
    }
    return true;
  }
  if (field == "intensity") {
    long long level = 0;
    if (!parseInt(value, level) || level < 1 || level > 5) {
      err = "ERR ARG";
      return false;
    }
    for (size_t i = 0; i < ids.size(); ++i) {
      int index = findEx(st, ids[i]);
      if (index >= 0 && st.exercises[index].intensity == level) {
        out.push_back(ids[i]);
      }
    }
    return true;
  }
  err = "ERR ARG";
  return false;
}

std::vector<std::string> cmdList(Store &st, const std::vector<std::string> &t) {
  std::vector<std::string> rows;
  std::string err;
  if (t.size() == 2) {
    if (t[1] != "all") {
      rows.push_back("ERR ARG");
      return rows;
    }
    filterIds(st, "all", "", rows, err);
  } else if (t.size() == 3) {
    const std::string &field = t[1];
    if (field != "muscle" && field != "equip" && field != "intensity") {
      rows.push_back("ERR ARG");
      return rows;
    }
    if (!filterIds(st, field, t[2], rows, err)) {
      rows.clear();
      rows.push_back(err);
      return rows;
    }
  } else {
    rows.push_back("ERR ARG");
    return rows;
  }
  std::vector<std::string> out;
  out.push_back("LIST " + std::to_string(rows.size()));
  for (size_t i = 0; i < rows.size(); ++i) {
    int index = findEx(st, rows[i]);
    if (index < 0) {
      continue;
    }
    const Exercise &ex = st.exercises[index];
    out.push_back(ex.exid + " " + ex.name + " " + ex.muscle + " "
                  + std::to_string(ex.intensity));
  }
  return out;
}

}  // namespace fb
