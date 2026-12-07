"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = ["pri_min", "due_max", "tag"];

function decodeFilter(values) {
  const preds = {};
  for (const key of Object.keys(values)) {
    let decoded;
    if (key === "pri_min") {
      decoded = lexer.parseInteger(values[key], domain.LIMITS.priMin, domain.LIMITS.priMax, key);
    } else if (key === "due_max") {
      decoded = lexer.parseInteger(values[key], domain.LIMITS.dueMin, domain.LIMITS.dueMax, key);
    } else {
      decoded = lexer.parseWord(values[key], key, domain.LIMITS.tagMax);
    }
    if (!decoded.ok) {
      return { preds: null, error: decoded.error };
    }
    preds[key] = decoded.value;
  }
  return { preds, error: "" };
}

function matches(task, preds) {
  if (preds.pri_min !== undefined && task.pri < preds.pri_min) {
    return false;
  }
  if (preds.due_max !== undefined && task.due > preds.due_max) {
    return false;
  }
  if (preds.tag !== undefined && task.tag !== preds.tag) {
    return false;
  }
  return true;
}

function filterTasks(tasks, preds) {
  return tasks
    .filter((task) => matches(task, preds))
    .sort(domain.compareTasks);
}

function topK(tasks, k) {
  if (!Number.isInteger(k) || k <= 0) {
    return [];
  }
  return tasks.slice().sort(domain.compareTasks).slice(0, k);
}

function renderFilter(hits) {
  const lines = ["FILTER count=" + hits.length];
  for (const task of hits) {
    lines.push("TASK " + task.tid + " pri=" + task.pri + " dur=" + task.dur
      + " due=" + task.due + " tag=" + task.tag + " score=" + domain.taskScore(task));
  }
  lines.push("END count=" + hits.length);
  return lines;
}

module.exports = { FILTER_KEYS, decodeFilter, matches, filterTasks, topK, renderFilter };
