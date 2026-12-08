"use strict";
// Stateful domain operations and snapshot recording.
const { DomainError, buildTask, score } = require("./domain");
const { LexError, asId, asInt, ensureKeys } = require("./lexer");
const { createEngineJournal } = require("./journal");

function createEngine(registry) {
  const journal = createEngineJournal(registry);
  const engine = {
    registry,
    journal,
    register(args) {
      const fields = ensureKeys(args, ["id", "pri", "start", "dur", "done"], ["id", "pri", "start", "dur"]);
      const task = buildTask(decode(fields));
      if (engine.registry.findConflict(task)) throw new DomainError("OVERLAP");
      engine.registry.add(task);
      journal.record(engine.registry, "register");
      return `OK REGISTER id=${task.taskId} score=${score(task)}`;
    },
    update(args) {
      const fields = ensureKeys(args, ["id", "pri", "start", "dur", "done"], ["id"]);
      if (!["pri", "start", "dur", "done"].some((key) => key in fields)) throw new LexError("SYNTAX");
      const taskId = asId(fields.id);
      const current = engine.registry.get(taskId);
      const patch = { ...fields };
      delete patch.id;
      const candidate = buildTask(decode(patch, current));
      if (engine.registry.findConflict(candidate, taskId)) throw new DomainError("OVERLAP");
      engine.registry.tasks[taskId] = candidate;
      journal.record(engine.registry, "update");
      return `OK UPDATE id=${taskId} score=${score(candidate)}`;
    },
    remove(args) {
      const fields = ensureKeys(args, ["id"], ["id"]);
      const task = engine.registry.remove(asId(fields.id));
      journal.record(engine.registry, "remove");
      return `OK REMOVE id=${task.taskId}`;
    },
    rollback(args) {
      const fields = ensureKeys(args, ["steps"], ["steps"]);
      const steps = asInt(fields.steps, 1, 100);
      engine.registry = journal.rollback(steps);
      const counts = engine.registry.counters();
      return `OK ROLLBACK steps=${steps} count=${counts.total}`;
    }
  };
  return engine;
}

function decode(fields, base = null) {
  const pick = (key, lo, hi, fallback) => key in fields ? asInt(fields[key], lo, hi) : fallback;
  return {
    id: "id" in fields ? asId(fields.id) : base.taskId,
    pri: pick("pri", 1, 5, base ? base.pri : undefined),
    start: pick("start", 0, 1000, base ? base.start : undefined),
    dur: pick("dur", 1, 500, base ? base.dur : undefined),
    done: pick("done", 0, 1, base ? base.done : 0)
  };
}

module.exports = { createEngine };
