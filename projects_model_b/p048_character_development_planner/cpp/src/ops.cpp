#include "common.hpp"

using namespace std;

namespace engine {

vector<string> OperationEngine::handle_register(const FieldMap &fields) {
  require_keys(fields, {"ID", "NAME", "ROLE", "LVL", "XP", "ATTR", "SKILL"});
  string cid = read_word(fields, "ID", 1, 8);
  string name = read_word(fields, "NAME", 1, 12);
  string role = read_enum(fields, "ROLE", role_names(), "BAD_ROLE");
  i64 lvl = read_int(fields, "LVL", LVL_LOW, LVL_HIGH);
  i64 xp = read_int(fields, "XP", XP_LOW, XP_HIGH, false, 0);
  i64 attr = read_int(fields, "ATTR", ATTR_LOW, ATTR_HIGH);
  i64 skill = read_int(fields, "SKILL", SKILL_LOW, SKILL_HIGH);
  Character hero;
  hero.cid = cid;
  hero.name = name;
  hero.role = role;
  hero.lvl = lvl;
  hero.xp = xp;
  hero.attr = attr;
  hero.skill = skill;
  hero.pool = base_pool(lvl);
  registry.add(hero);
  vector<string> lines;
  lines.push_back("OK REGISTERED id=" + cid + " name=" + name + " role=" + role +
                  " lvl=" + to_string(lvl) + " power=" + to_string(hero.power()) +
                  " tier=" + hero.tier() + " pool=" + to_string(hero.pool));
  return lines;
}

vector<string> OperationEngine::handle_invest(const FieldMap &fields) {
  require_keys(fields, {"ID", "STAT", "PTS"});
  string cid = read_word(fields, "ID", 1, 8);
  vector<string> stats{"attr", "skill"};
  string stat = read_enum(fields, "STAT", stats, "BAD_STAT");
  i64 pts = read_int(fields, "PTS", 1, 1000);
  Character &hero = registry.get(cid);
  if (pts > hero.pool) {
    throw Fault{"NO_POINTS"};
  }
  journal.record(cid, hero.snapshot());
  if (stat == "attr") {
    hero.attr += pts;
  } else {
    hero.skill += pts;
  }
  hero.pool -= pts;
  registry.note_mutation();
  vector<string> lines;
  lines.push_back("OK INVEST id=" + cid + " stat=" + stat + " pts=" + to_string(pts) +
                  " attr=" + to_string(hero.attr) + " skill=" + to_string(hero.skill) +
                  " power=" + to_string(hero.power()) + " pool=" + to_string(hero.pool));
  return lines;
}

vector<string> OperationEngine::handle_plan(const FieldMap &fields) {
  require_keys(fields, {"ID", "PATH", "STEPS"});
  string cid = read_word(fields, "ID", 1, 8);
  string path = read_enum(fields, "PATH", path_names(), "BAD_PATH");
  i64 steps = read_int(fields, "STEPS", 1, 6, false, 3);
  Character &hero = registry.get(cid);
  if (hero.pool <= 0) {
    throw Fault{"NO_POINTS"};
  }
  i64 attr_pct = 0;
  i64 skill_pct = 0;
  path_weights(path, attr_pct, skill_pct);
  i64 base = hero.pool / steps;
  i64 extra = hero.pool % steps;
  i64 attr_total = 0;
  i64 skill_total = 0;
  vector<string> lines;
  lines.push_back("OK PLAN id=" + cid + " path=" + path + " steps=" + to_string(steps) +
                  " pool=" + to_string(hero.pool));
  for (i64 index = 0; index < steps; ++index) {
    i64 budget = base + (index < extra ? 1 : 0);
    i64 gain_attr = (budget * attr_pct) / 100;
    i64 gain_skill = budget - gain_attr;
    attr_total += gain_attr;
    skill_total += gain_skill;
    i64 projected = power_of(hero.role, hero.attr + attr_total,
                             hero.skill + skill_total, hero.lvl, hero.xp);
    lines.push_back("STEP n=" + to_string(index + 1) + " attr=" + to_string(gain_attr) +
                    " skill=" + to_string(gain_skill) + " power=" + to_string(projected));
  }
  lines.push_back("END PLAN steps=" + to_string(steps) + " attr_total=" +
                  to_string(attr_total) + " skill_total=" + to_string(skill_total));
  return lines;
}

vector<string> OperationEngine::handle_rollback(const FieldMap &fields) {
  require_keys(fields, {"ID"});
  string cid = read_word(fields, "ID", 1, 8);
  Character &hero = registry.get(cid);
  Snapshot snap{0, 0, 0};
  if (!journal.replay(cid, snap)) {
    throw Fault{"EMPTY_JOURNAL"};
  }
  hero.restore(snap);
  registry.note_mutation();
  vector<string> lines;
  lines.push_back("OK ROLLBACK id=" + cid + " attr=" + to_string(hero.attr) +
                  " skill=" + to_string(hero.skill) + " power=" + to_string(hero.power()) +
                  " pool=" + to_string(hero.pool) +
                  " depth=" + to_string(journal.depth(cid)));
  return lines;
}

} // namespace engine
