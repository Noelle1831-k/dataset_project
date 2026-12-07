"use strict";

const { parseBounded } = require("./parser");
const { DONE } = require("./store");

function rankedTasks(store, limit) {
  const pending = Array.from(store.tasks.values())
    .filter((task) => task.status(store.today) !== DONE);
  pending.sort((a, b) => {
    if (a.priority !== b.priority) {
      return b.priority - a.priority;
    }
    if (a.deadline !== b.deadline) {
      return a.deadline - b.deadline;
    }
    return a.tid - b.tid;
  });
  return pending.slice(0, limit);
}

function reportTop(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parseBounded(tokens[0], 0, 1000);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  const chosen = rankedTasks(store, limit);
  const lines = ["TOP " + chosen.length];
  chosen.forEach((task, index) => {
    lines.push("RANK " + (index + 1) + " " + task.tid + " " + task.priority + " " +
      task.deadline + " " + task.effort + " " + task.progress + " " +
      task.status(store.today));
  });
  return lines;
}

module.exports = { rankedTasks, reportTop };
