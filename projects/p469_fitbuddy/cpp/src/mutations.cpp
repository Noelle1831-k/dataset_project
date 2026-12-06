#include "app.hpp"

namespace fb {

static std::vector<std::string> fail(const char *code) {
  std::vector<std::string> out;
  out.push_back(code);
  return out;
}

std::vector<std::string> cmdAddEx(Store &st, const std::vector<std::string> &t) {
  if (t.size() != 9) {
    return fail("ERR ARG");
  }
  const std::string &exid = t[1];
  if (!validId(exid)) {
    return fail("ERR ID");
  }
  const std::string &name = t[2];
  if (name.size() < 1 || name.size() > 24) {
    return fail("ERR ARG");
  }
  std::string muscle;
  if (!parseMuscle(t[3], muscle)) {
    return fail("ERR MUSCLE");
  }
  int equip = 0;
  if (!parseEquip(t[4], equip)) {
    return fail("ERR EQUIP");
  }
  long long numbers[4];
  for (int i = 0; i < 4; ++i) {
    if (!parseInt(t[5 + i], numbers[i])) {
      return fail("ERR ARG");
    }
  }
  long long intensity = numbers[0];
  long long minutes = numbers[1];
  long long sets = numbers[2];
  long long cal = numbers[3];
  if (!inRange(intensity, 1, 5)) {
    return fail("ERR RANGE");
  }
  if (!inRange(minutes, 5, 180)) {
    return fail("ERR RANGE");
  }
  if (!inRange(sets, 1, 10)) {
    return fail("ERR RANGE");
  }
  if (!inRange(cal, 0, 500)) {
    return fail("ERR RANGE");
  }
  if (findEx(st, exid) >= 0) {
    return fail("ERR DUP");
  }
  Exercise ex;
  ex.exid = exid;
  ex.name = name;
  ex.muscle = muscle;
  ex.equip = equip;
  ex.intensity = static_cast<int>(intensity);
  ex.minutes = static_cast<int>(minutes);
  ex.sets = static_cast<int>(sets);
  ex.cal = static_cast<int>(cal);
  addEx(st, ex);
  HistRecord rec;
  rec.kind = 1;
  rec.exid = exid;
  pushRecord(st, rec);
  std::vector<std::string> out;
  out.push_back("OK ADDEX " + exid);
  return out;
}

std::vector<std::string> cmdUpdEx(Store &st, const std::vector<std::string> &t) {
  if (t.size() != 6) {
    return fail("ERR ARG");
  }
  long long numbers[4];
  for (int i = 0; i < 4; ++i) {
    if (!parseInt(t[2 + i], numbers[i])) {
      return fail("ERR ARG");
    }
  }
  long long intensity = numbers[0];
  long long minutes = numbers[1];
  long long sets = numbers[2];
  long long cal = numbers[3];
  if (!inRange(intensity, 1, 5) || !inRange(minutes, 5, 180)) {
    return fail("ERR RANGE");
  }
  if (!inRange(sets, 1, 10) || !inRange(cal, 0, 500)) {
    return fail("ERR RANGE");
  }
  const std::string &exid = t[1];
  if (!validId(exid)) {
    return fail("ERR ID");
  }
  int index = findEx(st, exid);
  if (index < 0) {
    return fail("ERR NOEX");
  }
  Exercise &ex = st.exercises[index];
  HistRecord rec;
  rec.kind = 2;
  rec.exid = ex.exid;
  rec.name = ex.name;
  rec.muscle = ex.muscle;
  rec.equip = ex.equip;
  rec.intensity = ex.intensity;
  rec.minutes = ex.minutes;
  rec.sets = ex.sets;
  rec.cal = ex.cal;
  pushRecord(st, rec);
  ex.intensity = static_cast<int>(intensity);
  ex.minutes = static_cast<int>(minutes);
  ex.sets = static_cast<int>(sets);
  ex.cal = static_cast<int>(cal);
  std::vector<std::string> out;
  out.push_back("OK UPDEX " + exid);
  return out;
}

std::vector<std::string> cmdDelEx(Store &st, const std::vector<std::string> &t) {
  if (t.size() != 2) {
    return fail("ERR ARG");
  }
  const std::string &exid = t[1];
  if (!validId(exid)) {
    return fail("ERR ID");
  }
  int index = findEx(st, exid);
  if (index < 0) {
    return fail("ERR NOEX");
  }
  const Exercise &ex = st.exercises[index];
  HistRecord rec;
  rec.kind = 3;
  rec.exid = ex.exid;
  rec.name = ex.name;
  rec.muscle = ex.muscle;
  rec.equip = ex.equip;
  rec.intensity = ex.intensity;
  rec.minutes = ex.minutes;
  rec.sets = ex.sets;
  rec.cal = ex.cal;
  pushRecord(st, rec);
  removeEx(st, exid);
  std::vector<std::string> out;
  out.push_back("OK DELEX " + exid);
  return out;
}

std::vector<std::string> cmdSetGoal(Store &st, const std::vector<std::string> &t) {
  if (t.size() != 4) {
    return fail("ERR ARG");
  }
  std::string goal;
  if (!parseGoal(t[1], goal)) {
    return fail("ERR GOAL");
  }
  int level = 0;
  if (!parseLevel(t[2], level)) {
    return fail("ERR LEVEL");
  }
  int equip = 0;
  if (!parseEquip(t[3], equip)) {
    return fail("ERR EQUIP");
  }
  HistRecord rec;
  rec.kind = 4;
  rec.goal = st.goal;
  rec.level = st.level;
  rec.gEquip = st.equip;
  pushRecord(st, rec);
  applyGoal(st, goal, level, equip);
  std::vector<std::string> out;
  out.push_back("OK GOAL " + goal + " " + t[2] + " " + t[3]);
  return out;
}

std::vector<std::string> cmdLog(Store &st, const std::vector<std::string> &t) {
  if (t.size() != 4) {
    return fail("ERR ARG");
  }
  long long day = 0;
  long long minutes = 0;
  bool dayOk = parseInt(t[1], day);
  bool minOk = parseInt(t[3], minutes);
  if (!dayOk || !minOk) {
    return fail("ERR ARG");
  }
  if (!inRange(day, 1, 366) || !inRange(minutes, 1, 300)) {
    return fail("ERR RANGE");
  }
  const std::string &exid = t[2];
  if (!validId(exid)) {
    return fail("ERR ID");
  }
  int index = findEx(st, exid);
  if (index < 0) {
    return fail("ERR NOEX");
  }
  const Exercise &ex = st.exercises[index];
  long long kcal = (static_cast<long long>(ex.cal) * minutes) / 30;
  Log log;
  log.day = static_cast<int>(day);
  log.exid = exid;
  log.minutes = static_cast<int>(minutes);
  log.kcal = static_cast<int>(kcal);
  st.logs.push_back(log);
  HistRecord rec;
  rec.kind = 5;
  rec.log = log;
  pushRecord(st, rec);
  std::vector<std::string> out;
  out.push_back("OK LOG " + std::to_string(day) + " " + exid + " " + std::to_string(kcal));
  return out;
}

}  // namespace fb
