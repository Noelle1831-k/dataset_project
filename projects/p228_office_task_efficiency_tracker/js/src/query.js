"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

const VALID_STATUS = [store.STATUS_OPEN, store.STATUS_ACTIVE, store.STATUS_DONE];

function matchesFilter(task, category, status) {
  if (category !== null && task.category !== category) {
    return false;
  }
  if (status !== null && task.status !== status) {
    return false;
  }
  return true;
}

function selectTasks(storeObj, category, status) {
  const picked = [];
  for (const task of storeObj.tasks) {
    if (matchesFilter(task, category, status)) {
      picked.push(task);
    }
  }
  return picked;
}

function compareListing(a, b) {
  if (a.deadline !== b.deadline) {
    return a.deadline - b.deadline;
  }
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function sortListing(tasks) {
  const ordered = tasks.slice();
  ordered.sort(compareListing);
  return ordered;
}

function formatTask(task) {
  return ["TASK", task.tid, task.name, task.category, task.status,
    task.deadline, task.estimate, task.spent, task.doneDay,
    ranking.scoreOf(task)].join(" ");
}

function runList(storeObj, args) {
  if (args.length !== 2) {
    return { err: "ARG", lines: [] };
  }
  const category = parser.parseFilter(args[0]);
  const status = parser.parseFilter(args[1]);
  if (!category.ok || !status.ok) {
    return { err: "ARG", lines: [] };
  }
  if (status.value !== null && VALID_STATUS.indexOf(status.value) < 0) {
    return { err: "ARG", lines: [] };
  }
  const picked = sortListing(selectTasks(storeObj, category.value, status.value));
  const lines = ["LIST " + picked.length];
  for (const task of picked) {
    lines.push(formatTask(task));
  }
  lines.push("END");
  return { err: null, lines: lines };
}

function countByCategory(storeObj) {
  const buckets = {};
  for (const task of storeObj.tasks) {
    if (Object.prototype.hasOwnProperty.call(buckets, task.category)) {
      buckets[task.category] += 1;
    } else {
      buckets[task.category] = 1;
    }
  }
  return buckets;
}

module.exports = {
  VALID_STATUS,
  matchesFilter,
  selectTasks,
  compareListing,
  sortListing,
  formatTask,
  runList,
  countByCategory
};
