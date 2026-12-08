"use strict";

const {
  FIELDS, MAX_TASKS, canMove, isLate, isStatus, makeTask, scoreOf,
} = require("./domain");
const {
  LexError, collect, decodeInt, requireArgs, validId, validTitle,
} = require("./lexer");
const { reportLines } = require("./metrics");
const { filterTasks, leaderboard } = require("./search");

function createPlanner(registry, journal) {
  const state = { tick: 0 };
  const has = (obj, key) => Object.prototype.hasOwnProperty.call(obj, key);

  function opAdd(pairs) {
    const args = collect(pairs, ["id", "title", "prio", "est", "due"]);
    requireArgs(args, ["id", "title", "prio", "est", "due"]);
    const id = validId(args.id);
    const title = validTitle(args.title);
    const prio = decodeInt(args.prio, 0, 10);
    const est = decodeInt(args.est, 1, 100);
    const due = decodeInt(args.due, 0, 10000);
    if (registry.get(id) !== undefined) {
      throw new LexError("DUP_ID");
    }
    if (registry.size() >= MAX_TASKS) {
      throw new LexError("CAPACITY");
    }
    journal.push(registry, state.tick);
    registry.add(makeTask(id, title, prio, est, due));
    return ["OK ADD " + id + " tick=" + state.tick];
  }

  function opUpdate(pairs) {
    const args = collect(pairs, ["id", "prio", "est", "due", "title"]);
    requireArgs(args, ["id"]);
    const mutable = ["prio", "est", "due", "title"].filter((key) => has(args, key));
    if (mutable.length === 0) {
      throw new LexError("MISSING_ARG");
    }
    const id = validId(args.id);
    const task = registry.get(id);
    if (task === undefined) {
      throw new LexError("NOT_FOUND");
    }
    const staged = {};
    for (const key of ["prio", "est", "due"]) {
      if (has(args, key)) {
        staged[key] = decodeInt(args[key], FIELDS[key][0], FIELDS[key][1]);
      }
    }
    if (has(args, "title")) {
      staged.title = validTitle(args.title);
    }
    journal.push(registry, state.tick);
    for (const key of Object.keys(staged)) {
      task[key] = staged[key];
    }
    task.rev += 1;
    return ["OK UPDATE " + id + " rev=" + task.rev];
  }

  function opMove(pairs) {
    const args = collect(pairs, ["id", "to"]);
    requireArgs(args, ["id", "to"]);
    const id = validId(args.id);
    const dst = args.to.toUpperCase();
    if (!isStatus(dst)) {
      throw new LexError("BAD_STATUS");
    }
    const task = registry.get(id);
    if (task === undefined) {
      throw new LexError("NOT_FOUND");
    }
    if (task.status === dst) {
      throw new LexError("SAME_STATUS");
    }
    if (!canMove(task.status, dst)) {
      throw new LexError("BAD_TRANSITION");
    }
    journal.push(registry, state.tick);
    task.status = dst;
    task.rev += 1;
    return ["OK MOVE " + id + " " + dst];
  }

  function opRemove(pairs) {
    const args = collect(pairs, ["id"]);
    requireArgs(args, ["id"]);
    const id = validId(args.id);
    if (registry.get(id) === undefined) {
      throw new LexError("NOT_FOUND");
    }
    journal.push(registry, state.tick);
    registry.remove(id);
    return ["OK REMOVE " + id];
  }

  function opTick(pairs) {
    const args = collect(pairs, ["n"]);
    requireArgs(args, ["n"]);
    const step = decodeInt(args.n, 1, 1000);
    state.tick += step;
    return ["OK TICK tick=" + state.tick + " overdue=" + countLate()];
  }

  function countLate() {
    let late = 0;
    for (const task of registry.tasks()) {
      if (isLate(task, state.tick)) {
        late += 1;
      }
    }
    return late;
  }

  function opFilter(pairs) {
    const args = collect(pairs, ["status", "prio_min", "due_max"]);
    let status = null;
    if (has(args, "status")) {
      status = args.status.toUpperCase();
      if (!isStatus(status)) {
        throw new LexError("BAD_STATUS");
      }
    }
    const prioMin = has(args, "prio_min") ? decodeInt(args.prio_min, 0, 10) : null;
    const dueMax = has(args, "due_max") ? decodeInt(args.due_max, 0, 10000) : null;
    const rows = filterTasks(registry.tasks(), status, prioMin, dueMax);
    const lines = ["COUNT " + rows.length];
    for (const task of rows) {
      lines.push("TASK " + task.id + " " + task.status + " prio=" + task.prio +
        " est=" + task.est + " due=" + task.due + " score=" + scoreOf(task));
    }
    return lines;
  }

  function opInspect(pairs) {
    const args = collect(pairs, ["id"]);
    requireArgs(args, ["id"]);
    const id = validId(args.id);
    const task = registry.get(id);
    if (task === undefined) {
      throw new LexError("NOT_FOUND");
    }
    return ["TASK " + id + " " + task.status + " prio=" + task.prio + " est=" + task.est +
      " due=" + task.due + " score=" + scoreOf(task) + " rev=" + task.rev +
      " title=" + task.title];
  }

  function opLeaderboard(pairs) {
    const args = collect(pairs, ["k"]);
    requireArgs(args, ["k"]);
    const k = decodeInt(args.k, 1, 100);
    const rows = leaderboard(registry.tasks(), k);
    const lines = ["COUNT " + rows.length];
    rows.forEach((task, index) => {
      lines.push("RANK " + (index + 1) + " " + task.id + " score=" + scoreOf(task));
    });
    return lines;
  }

  function opReport(pairs) {
    collect(pairs, []);
    return reportLines(registry, state.tick);
  }

  function opRollback(pairs) {
    const args = collect(pairs, ["n"]);
    requireArgs(args, ["n"]);
    const count = decodeInt(args.n, 1, 1000);
    const result = journal.rollback(registry, count);
    if (result.restored === 0) {
      throw new LexError("EMPTY_JOURNAL");
    }
    state.tick = result.tick;
    return ["OK ROLLBACK restored=" + result.restored + " tick=" + state.tick];
  }

  function dispatch(cmd, pairs) {
    const handlers = {
      ADD: opAdd, UPDATE: opUpdate, MOVE: opMove, REMOVE: opRemove,
      TICK: opTick, FILTER: opFilter, INSPECT: opInspect,
      LEADERBOARD: opLeaderboard, REPORT: opReport, ROLLBACK: opRollback,
    };
    const handler = handlers[cmd];
    if (handler === undefined) {
      throw new LexError("UNKNOWN_CMD");
    }
    return handler(pairs);
  }

  return { dispatch, getTick: () => state.tick };
}

module.exports = { createPlanner };
