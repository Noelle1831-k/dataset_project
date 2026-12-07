"use strict";

const {
  createTask, taskEnd, taskSnapshot, copyTask, overlaps, rangeOk, validState,
} = require("./domain");
const {
  decodeInt, isValidId, hasKey, rejectUnknown,
} = require("./lexer");
const { OVERLOAD_LIMIT } = require("./domain");

const REGISTER_KEYS = ["id", "day", "start", "dur", "pri"];
const UPDATE_KEYS = ["id", "day", "start", "dur", "pri", "state"];
const FIELD_KEYS = ["day", "start", "dur", "pri"];

function renderAlert(registry, day) {
  const load = registry.dayLoad(day);
  if (load <= OVERLOAD_LIMIT) {
    return [];
  }
  return [`ALERT day=${day} load=${load} limit=${OVERLOAD_LIMIT}`];
}

function createEngine(registry, journal) {
  function conflicts(candidate) {
    const sameDay = registry.dayTasks(candidate.day);
    for (const other of sameDay) {
      if (other.tid !== candidate.tid && overlaps(candidate, other)) {
        return true;
      }
    }
    return false;
  }

  function register(args) {
    if (rejectUnknown(args, REGISTER_KEYS)) {
      return ["ERR ARG_SYNTAX"];
    }
    for (const key of REGISTER_KEYS) {
      if (!hasKey(args, key)) {
        return ["ERR ARG_MISSING"];
      }
    }
    const tid = args.id;
    if (!isValidId(tid)) {
      return ["ERR ARG_TYPE"];
    }
    const numbers = {};
    for (const key of FIELD_KEYS) {
      const value = decodeInt(args[key]);
      if (value === undefined) {
        return ["ERR ARG_TYPE"];
      }
      numbers[key] = value;
    }
    for (const key of FIELD_KEYS) {
      if (!rangeOk(key, numbers[key])) {
        return ["ERR RANGE"];
      }
    }
    if (registry.has(tid)) {
      return ["ERR DUP_ID"];
    }
    const task = createTask(tid, numbers.day, numbers.start, numbers.dur, numbers.pri);
    if (conflicts(task)) {
      return ["ERR CONFLICT"];
    }
    journal.record("register", tid, null);
    registry.insert(task);
    return [`OK REGISTER ${tid} day=${task.day} start=${task.start} end=${taskEnd(task)} pri=${task.pri}`]
      .concat(renderAlert(registry, task.day));
  }

  function update(args) {
    if (rejectUnknown(args, UPDATE_KEYS)) {
      return ["ERR ARG_SYNTAX"];
    }
    if (!hasKey(args, "id")) {
      return ["ERR ARG_MISSING"];
    }
    const touched = UPDATE_KEYS.filter((key) => key !== "id" && hasKey(args, key));
    if (touched.length === 0) {
      return ["ERR ARG_MISSING"];
    }
    const tid = args.id;
    if (!isValidId(tid)) {
      return ["ERR ARG_TYPE"];
    }
    const current = registry.get(tid);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const candidate = copyTask(current);
    for (const key of FIELD_KEYS) {
      if (hasKey(args, key)) {
        const value = decodeInt(args[key]);
        if (value === undefined) {
          return ["ERR ARG_TYPE"];
        }
        if (!rangeOk(key, value)) {
          return ["ERR RANGE"];
        }
        candidate[key] = value;
      }
    }
    if (hasKey(args, "state")) {
      if (!validState(args.state)) {
        return ["ERR ARG_TYPE"];
      }
      candidate.state = args.state;
    }
    if (conflicts(candidate)) {
      return ["ERR CONFLICT"];
    }
    journal.record("update", tid, taskSnapshot(current));
    registry.replace(candidate);
    const head = `OK UPDATE ${tid} day=${candidate.day} start=${candidate.start} `
      + `end=${taskEnd(candidate)} dur=${candidate.dur} pri=${candidate.pri} state=${candidate.state}`;
    return [head].concat(renderAlert(registry, candidate.day));
  }

  function remove(args) {
    if (rejectUnknown(args, ["id"])) {
      return ["ERR ARG_SYNTAX"];
    }
    if (!hasKey(args, "id")) {
      return ["ERR ARG_MISSING"];
    }
    const tid = args.id;
    if (!isValidId(tid)) {
      return ["ERR ARG_TYPE"];
    }
    const current = registry.get(tid);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.record("remove", tid, taskSnapshot(current));
    registry.remove(tid);
    return [`OK REMOVE ${tid}`];
  }

  return { register, update, remove };
}

module.exports = { createEngine, renderAlert, REGISTER_KEYS, UPDATE_KEYS };
