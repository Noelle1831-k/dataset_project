#include "app.hpp"

namespace fb {

void pushRecord(Store &st, const HistRecord &rec) {
  st.history.push_back(rec);
  if (st.history.size() > 5000) {
    st.history.erase(st.history.begin());
  }
}

static void undoAdd(Store &st, const HistRecord &rec) {
  removeEx(st, rec.exid);
}

static void undoUpdate(Store &st, const HistRecord &rec) {
  int index = findEx(st, rec.exid);
  if (index < 0) {
    return;
  }
  Exercise &ex = st.exercises[index];
  ex.name = rec.name;
  ex.muscle = rec.muscle;
  ex.equip = rec.equip;
  ex.intensity = rec.intensity;
  ex.minutes = rec.minutes;
  ex.sets = rec.sets;
  ex.cal = rec.cal;
}

static void undoDelete(Store &st, const HistRecord &rec) {
  if (findEx(st, rec.exid) >= 0) {
    return;
  }
  Exercise ex;
  ex.exid = rec.exid;
  ex.name = rec.name;
  ex.muscle = rec.muscle;
  ex.equip = rec.equip;
  ex.intensity = rec.intensity;
  ex.minutes = rec.minutes;
  ex.sets = rec.sets;
  ex.cal = rec.cal;
  addEx(st, ex);
}

static void undoGoal(Store &st, const HistRecord &rec) {
  applyGoal(st, rec.goal, rec.level, rec.gEquip);
}

static void undoLog(Store &st, const HistRecord &rec) {
  for (size_t i = st.logs.size(); i > 0; --i) {
    const Log &cur = st.logs[i - 1];
    if (cur.day == rec.log.day && cur.exid == rec.log.exid
        && cur.minutes == rec.log.minutes && cur.kcal == rec.log.kcal) {
      st.logs.erase(st.logs.begin() + static_cast<long>(i - 1));
      return;
    }
  }
}

void undoOne(Store &st) {
  if (st.history.empty()) {
    return;
  }
  HistRecord rec = st.history.back();
  st.history.pop_back();
  if (rec.kind == 1) {
    undoAdd(st, rec);
  } else if (rec.kind == 2) {
    undoUpdate(st, rec);
  } else if (rec.kind == 3) {
    undoDelete(st, rec);
  } else if (rec.kind == 4) {
    undoGoal(st, rec);
  } else if (rec.kind == 5) {
    undoLog(st, rec);
  }
}

std::vector<std::string> cmdUndo(Store &st, const std::vector<std::string> &t) {
  std::vector<std::string> out;
  if (t.size() != 2) {
    out.push_back("ERR ARG");
    return out;
  }
  long long k = 0;
  if (!parseInt(t[1], k)) {
    out.push_back("ERR ARG");
    return out;
  }
  if (!inRange(k, 1, 20)) {
    out.push_back("ERR RANGE");
    return out;
  }
  int done = 0;
  long long remaining = k;
  while (remaining > 0 && !st.history.empty()) {
    undoOne(st);
    done += 1;
    remaining -= 1;
  }
  out.push_back("UNDO " + std::to_string(done));
  return out;
}

}  // namespace fb
