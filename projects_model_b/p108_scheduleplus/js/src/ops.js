"use strict";

const { LIMITS, DomainError, createTask, cloneTask, applyProgress, taskStatus } = require("./domain");
const { parseInteger, validId, validLabel } = require("./lexer");

const ADD_REQUIRED = ["id", "title", "dur", "pri", "start"];
const ADD_KEYS = new Set(["id", "title", "dur", "pri", "start", "tag"]);
const UPDATE_KEYS = new Set(["id", "dur", "pri", "start", "progress", "title", "tag"]);
const MUTABLE = ["dur", "pri", "start", "progress", "title", "tag"];

function createOperations(registry, journal) {
  function add(pairs) {
    ADD_REQUIRED.forEach((key) => {
      if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
        throw new DomainError("BAD_ARG");
      }
    });
    const id = pairs.id;
    if (!validId(id)) {
      throw new DomainError("BAD_ARG");
    }
    const title = pairs.title;
    const tag = Object.prototype.hasOwnProperty.call(pairs, "tag") ? pairs.tag : "general";
    if (!validLabel(title, LIMITS.title) || !validLabel(tag, LIMITS.tag)) {
      throw new DomainError("BAD_ARG");
    }
    const dur = parseInteger(pairs.dur, LIMITS.dur[0], LIMITS.dur[1]);
    const pri = parseInteger(pairs.pri, LIMITS.pri[0], LIMITS.pri[1]);
    const start = parseInteger(pairs.start, LIMITS.start[0], LIMITS.start[1]);
    if (registry.has(id)) {
      throw new DomainError("DUP_ID");
    }
    const task = createTask({ id, title, dur, pri, start, tag });
    registry.insert(task);
    journal.record("ADD", registry);
    return ["OK ADD " + id + " " + taskStatus(task)];
  }

  function update(pairs) {
    if (!Object.prototype.hasOwnProperty.call(pairs, "id")) {
      throw new DomainError("BAD_ARG");
    }
    const id = pairs.id;
    if (!validId(id)) {
      throw new DomainError("BAD_ARG");
    }
    const task = registry.get(id);
    if (task === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    const present = MUTABLE.filter((key) => Object.prototype.hasOwnProperty.call(pairs, key));
    if (present.length === 0) {
      throw new DomainError("BAD_ARG");
    }
    let draft = cloneTask(task);
    MUTABLE.forEach((key) => {
      if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
        return;
      }
      const raw = pairs[key];
      if (key === "title") {
        if (!validLabel(raw, LIMITS.title)) {
          throw new DomainError("BAD_ARG");
        }
        draft = Object.assign({}, draft, { title: raw });
      } else if (key === "tag") {
        if (!validLabel(raw, LIMITS.tag)) {
          throw new DomainError("BAD_ARG");
        }
        draft = Object.assign({}, draft, { tag: raw });
      } else {
        const bounds = LIMITS[key];
        const value = parseInteger(raw, bounds[0], bounds[1]);
        draft = key === "progress" ? applyProgress(draft, value)
          : Object.assign({}, draft, { [key]: value });
      }
    });
    registry.insert(draft);
    journal.record("UPDATE", registry);
    return ["OK UPDATE " + id + " " + taskStatus(draft)];
  }

  function remove(pairs) {
    if (!Object.prototype.hasOwnProperty.call(pairs, "id")) {
      throw new DomainError("BAD_ARG");
    }
    const id = pairs.id;
    if (!validId(id)) {
      throw new DomainError("BAD_ARG");
    }
    if (!registry.has(id)) {
      throw new DomainError("NOT_FOUND");
    }
    registry.remove(id);
    journal.record("REMOVE", registry);
    return ["OK REMOVE " + id + " " + registry.count()];
  }

  function inspect(pairs) {
    if (!Object.prototype.hasOwnProperty.call(pairs, "id")) {
      throw new DomainError("BAD_ARG");
    }
    const id = pairs.id;
    if (!validId(id)) {
      throw new DomainError("BAD_ARG");
    }
    const task = registry.get(id);
    if (task === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    return ["TASK id=" + task.id + " title=" + task.title + " dur=" + task.dur +
      " pri=" + task.pri + " start=" + task.start + " progress=" + task.progress +
      " tag=" + task.tag + " status=" + taskStatus(task)];
  }

  function rollback(pairs) {
    if (!Object.prototype.hasOwnProperty.call(pairs, "n")) {
      throw new DomainError("BAD_ARG");
    }
    const steps = parseInteger(pairs.n, 1, 100000);
    if (steps > journal.depth()) {
      throw new DomainError("RANGE");
    }
    const count = journal.rollback(steps, registry);
    return ["ROLLBACK n=" + steps + " tasks=" + count];
  }

  return { registry, journal, add, update, remove, inspect, rollback };
}

module.exports = { ADD_KEYS, UPDATE_KEYS, MUTABLE, createOperations };
