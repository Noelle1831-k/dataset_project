#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Timer &require(Engine &engine, const string &ident) {
  Timer *timer = reg_get(engine.registry, ident);
  if (timer == nullptr) {
    fail(Status::NotFound, "id=" + ident);
  }
  return *timer;
}

string yes_no(bool value) {
  return value ? "yes" : "no";
}

}  // namespace

vector<string> engine::ops_register(Engine &engine, const string &ident,
                                    const string &phase, i64 turns,
                                    i64 budget, i64 alert) {
  if (reg_get(engine.registry, ident) != nullptr) {
    fail(Status::Duplicate, "id=" + ident);
  }
  Timer timer = dom_create(ident, phase, turns, budget, alert);
  reg_add(engine.registry, timer);
  jrn_record(engine.journal, "REGISTER", ident, false, Timer{});
  engine.commands += 1;
  return {"OK REGISTER id=" + ident + " phase=" + phase + " turns=" +
          to_string(turns) + " budget=" + to_string(budget) + " alert=" +
          to_string(alert)};
}

vector<string> engine::ops_tick(Engine &engine, const string &ident,
                                i64 seconds) {
  Timer &timer = require(engine, ident);
  Timer before = timer;
  i64 ended = 0;
  bool alerted = false;
  if (!dom_consume(timer, seconds, ended, alerted)) {
    fail(Status::InvalidState, "id=" + ident);
  }
  jrn_record(engine.journal, "TICK", ident, true, before);
  engine.commands += 1;
  engine.ticks += 1;
  vector<string> lines;
  if (alerted) {
    lines.push_back("ALERT id=" + ident + " remaining=" +
                    to_string(dom_remaining(timer)));
  }
  lines.push_back("OK TICK id=" + ident + " used=" + to_string(timer.used) +
                  " remaining=" + to_string(dom_remaining(timer)) +
                  " turns=" + to_string(timer.turns) + " state=" +
                  timer.status);
  return lines;
}

vector<string> engine::ops_hold(Engine &engine, const string &ident) {
  Timer &timer = require(engine, ident);
  Timer before = timer;
  if (!dom_hold(timer)) {
    fail(Status::InvalidState, "id=" + ident);
  }
  jrn_record(engine.journal, "HOLD", ident, true, before);
  engine.commands += 1;
  return {"OK HOLD id=" + ident + " state=" + timer.status};
}

vector<string> engine::ops_resume(Engine &engine, const string &ident) {
  Timer &timer = require(engine, ident);
  Timer before = timer;
  if (!dom_resume(timer)) {
    fail(Status::InvalidState, "id=" + ident);
  }
  jrn_record(engine.journal, "RESUME", ident, true, before);
  engine.commands += 1;
  return {"OK RESUME id=" + ident + " state=" + timer.status};
}

vector<string> engine::ops_next(Engine &engine, const string &ident) {
  Timer &timer = require(engine, ident);
  Timer before = timer;
  if (!dom_end_turn(timer)) {
    fail(Status::InvalidState, "id=" + ident);
  }
  jrn_record(engine.journal, "NEXT", ident, true, before);
  engine.commands += 1;
  return {"OK NEXT id=" + ident + " turns=" + to_string(timer.turns) +
          " state=" + timer.status};
}

vector<string> engine::ops_rollback(Engine &engine, i64 count) {
  if (count < 1) {
    fail(Status::BadArg, "range=n");
  }
  vector<JournalEntry> batch;
  if (!jrn_take(engine.journal, count, batch)) {
    fail(Status::OutOfRange, "n=" + to_string(count));
  }
  for (size_t position = batch.size(); position > 0; position -= 1) {
    const JournalEntry &entry = batch[position - 1];
    reg_restore(engine.registry, entry.ident, entry.present, entry.before);
  }
  engine.rollbacks += 1;
  engine.commands += 1;
  return {"OK ROLLBACK n=" + to_string(count) + " restored=" +
          to_string(batch.size()) + " timers=" +
          to_string(reg_size(engine.registry))};
}

vector<string> engine::ops_filter(const Engine &engine, const string &phase,
                                  const string &state, const string &alert) {
  vector<Timer> rows = srch_select(reg_all(engine.registry), phase, state,
                                   alert);
  return met_filter(rows);
}

vector<string> engine::ops_rank(const Engine &engine, i64 limit,
                                const string &phase) {
  vector<Timer> rows = srch_topk(reg_all(engine.registry), limit, phase);
  return met_rank(rows);
}

vector<string> engine::ops_report(Engine &engine, const string &ident) {
  const Timer &timer = require(engine, ident);
  return {"REPORT id=" + timer.ident + " phase=" + timer.phase + " state=" +
          timer.status + " turns=" + to_string(timer.turns) + " used=" +
          to_string(timer.used) + " budget=" + to_string(timer.budget) +
          " alert=" + to_string(timer.alert) + " elapsed=" +
          to_string(timer.elapsed) + " alerts=" + to_string(timer.alerts) +
          " flagged=" + yes_no(timer.flagged)};
}

vector<string> engine::ops_stats(const Engine &engine) {
  return met_stats(reg_all(engine.registry), engine.ticks, engine.rollbacks);
}
