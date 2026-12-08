"use strict";

const { DONE, PENDING, createTask, taskStatus } = require("./domain");
const { decodeInt, requireKeys } = require("./lexer");

class OpFault extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createOperationEngine(registry, journal) {
  function requireDay() {
    if (!registry.initialized) throw new OpFault("INIT");
  }

  function init(args) {
    requireKeys(args, ["budget"], ["budget"]);
    const budget = decodeInt(args.budget);
    if (budget < 1 || budget > 10000) throw new OpFault("ARG");
    registry.reset(budget);
    journal.clear();
    return `OK INIT budget=${budget}`;
  }

  function add(args) {
    requireKeys(args, ["id", "name", "duration", "priority", "deadline"],
      ["id", "duration", "priority"]);
    requireDay();
    const tid = args.id;
    const name = args.name === undefined ? "task" : args.name;
    const duration = decodeInt(args.duration);
    const priority = decodeInt(args.priority);
    const deadline = decodeInt(args.deadline === undefined ? "0" : args.deadline);
    if (registry.find(tid) !== undefined) throw new OpFault("DUP");
    if (registry.count() >= 1000) throw new OpFault("FULL");
    const total = registry.totals();
    if (total.planned + duration > registry.budget) {
      throw new OpFault("CAPACITY");
    }
    let task;
    try {
      task = createTask(tid, name, duration, priority, deadline, registry.seq);
    } catch (error) {
      throw new OpFault("ARG");
    }
    registry.advanceSeq();
    registry.add(task);
    journal.recordAdd(tid);
    return `OK ADD id=${tid}`;
  }

  function progress(args) {
    requireKeys(args, ["id", "delta"], ["id", "delta"]);
    requireDay();
    const task = registry.find(args.id);
    if (task === undefined) throw new OpFault("NOT_FOUND");
    const delta = decodeInt(args.delta);
    if (delta < 1 || delta > 600) throw new OpFault("ARG");
    if (taskStatus(task) === DONE) throw new OpFault("DONE");
    const total = registry.totals();
    if (total.used + delta > registry.budget) throw new OpFault("CAPACITY");
    const previous = task.progress;
    task.progress += delta;
    journal.recordProgress(task.tid, previous);
    return `OK PROGRESS id=${task.tid} progress=${task.progress} status=${taskStatus(task)}`;
  }

  function remove(args) {
    requireKeys(args, ["id"], ["id"]);
    requireDay();
    const task = registry.find(args.id);
    if (task === undefined) throw new OpFault("NOT_FOUND");
    if (taskStatus(task) !== PENDING) throw new OpFault("STATE");
    const index = registry.remove(task);
    journal.recordRemove(task, index);
    return `OK REMOVE id=${task.tid}`;
  }

  function rollback(args) {
    requireKeys(args, ["steps"], ["steps"]);
    requireDay();
    const steps = decodeInt(args.steps);
    if (steps < 1 || steps > 200) throw new OpFault("ARG");
    if (steps > journal.length()) throw new OpFault("RANGE");
    journal.rollback(registry, steps);
    return `OK ROLLBACK steps=${steps}`;
  }

  return { registry, journal, init, add, progress, remove, rollback };
}

module.exports = { OpFault, createOperationEngine };
