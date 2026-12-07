"use strict";

const { STATUS_DONE, STATUSES, DomainError, taskStatus } = require("./domain");
const { parseInteger, validLabel } = require("./lexer");

const FILTER_OPS = ["eq", "ne", "lt", "le", "gt", "ge"];
const FILTER_KEYS = ["status", "tag", "title", "pri", "dur", "start", "progress"];
const NUMERIC_BOUNDS = {
  pri: [0, 100],
  dur: [1, 600],
  start: [0, 10080],
  progress: [0, 100],
};

function compare(left, right, op) {
  if (op === "eq") {
    return left === right;
  }
  if (op === "ne") {
    return left !== right;
  }
  if (op === "lt") {
    return left < right;
  }
  if (op === "le") {
    return left <= right;
  }
  if (op === "gt") {
    return left > right;
  }
  return left >= right;
}

function fieldValue(task, key) {
  return key === "status" ? taskStatus(task) : task[key];
}

function normalise(key, raw) {
  if (Object.prototype.hasOwnProperty.call(NUMERIC_BOUNDS, key)) {
    return parseInteger(raw, NUMERIC_BOUNDS[key][0], NUMERIC_BOUNDS[key][1]);
  }
  if (key === "status") {
    if (STATUSES.indexOf(raw) < 0) {
      throw new DomainError("BAD_ARG");
    }
    return raw;
  }
  if (!validLabel(raw, 24)) {
    throw new DomainError("BAD_ARG");
  }
  return raw;
}

function applyFilter(registry, pairs) {
  ["key", "op", "val"].forEach((name) => {
    if (!Object.prototype.hasOwnProperty.call(pairs, name)) {
      throw new DomainError("BAD_ARG");
    }
  });
  const key = pairs.key;
  const op = pairs.op;
  if (FILTER_KEYS.indexOf(key) < 0) {
    throw new DomainError("BAD_ARG");
  }
  if (FILTER_OPS.indexOf(op) < 0) {
    throw new DomainError("BAD_ARG");
  }
  const target = normalise(key, pairs.val);
  const hits = registry.ranked().filter((task) => compare(fieldValue(task, key), target, op));
  const lines = ["FILTER " + hits.length];
  hits.forEach((task) => {
    lines.push("ROW " + task.id + " " + taskStatus(task) + " " + task.pri + " " + task.dur);
  });
  return lines;
}

function buildPlan(registry) {
  const pending = registry.ranked().filter((task) => taskStatus(task) !== STATUS_DONE);
  let cursor = 0;
  let planned = 0;
  const slots = [];
  pending.forEach((task) => {
    const begin = cursor > task.start ? cursor : task.start;
    const finish = begin + task.dur;
    slots.push({ begin, id: task.id, finish });
    cursor = finish;
    planned += task.dur;
  });
  slots.sort((left, right) => (left.begin - right.begin) || (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const rate = cursor === 0 ? 0 : Math.floor((planned * 10000) / cursor);
  const lines = ["PLAN " + slots.length + " " + cursor + " " + rate];
  slots.forEach((slot) => {
    lines.push("SLOT " + slot.id + " " + slot.begin + " " + slot.finish);
  });
  return lines;
}

module.exports = { FILTER_OPS, FILTER_KEYS, compare, fieldValue, normalise, applyFilter, buildPlan };
