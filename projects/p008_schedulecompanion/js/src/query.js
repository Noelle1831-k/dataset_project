"use strict";

const { parseInteger, isStatus } = require("./parser");
const { taskStatus } = require("./store");

function queryKey(task) {
  return [-task.priority, -task.progress, task.id];
}

function compareKeys(left, right) {
  let i = 0;
  while (i < left.length) {
    if (left[i] < right[i]) {
      return -1;
    }
    if (left[i] > right[i]) {
      return 1;
    }
    i += 1;
  }
  return 0;
}

function inWindow(progress, lo, hi) {
  return progress >= lo && progress <= hi;
}

function collectMatches(store, status, lo, hi) {
  const matches = [];
  for (const task of store.tasks.values()) {
    if (taskStatus(task) === status && inWindow(task.progress, lo, hi)) {
      matches.push(task);
    }
  }
  matches.sort((a, b) => compareKeys(queryKey(a), queryKey(b)));
  return matches;
}

function doQuery(store, args, emit) {
  if (args.length !== 3) {
    emit("ERR ARGS");
    return;
  }
  const lo = parseInteger(args[1]);
  const hi = parseInteger(args[2]);
  if (lo === null || hi === null) {
    emit("ERR BAD_INT");
    return;
  }
  const status = args[0];
  if (!isStatus(status)) {
    emit("ERR STATUS");
    return;
  }
  const matches = collectMatches(store, status, lo, hi);
  emit(`QUERY ${matches.length}`);
  for (const task of matches) {
    emit(`Q ${task.id} ${task.priority} ${task.progress} ${task.title}`);
  }
}

module.exports = { doQuery, collectMatches, queryKey, inWindow };
