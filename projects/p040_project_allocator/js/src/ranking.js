"use strict";

const { STATUS_DONE } = require("./store");

function rank_tasks(store, limit) {
  const picks = [];
  for (const ident of store.task_order) {
    const task = store.tasks[ident];
    if (task.status === STATUS_DONE) {
      continue;
    }
    picks.push(task);
  }
  picks.sort((left, right) => {
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    if (left.duration !== right.duration) {
      return left.duration - right.duration;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    if (left.ident > right.ident) {
      return 1;
    }
    return 0;
  });
  if (limit < picks.length) {
    picks.length = limit;
  }
  const lines = [`RANK TASKS ${picks.length}`];
  for (const task of picks) {
    lines.push(`${task.ident} ${task.priority} ${task.duration}`);
  }
  return [null, lines];
}

function rank_members(store, limit) {
  const picks = [];
  for (const ident of store.member_order) {
    picks.push(store.members[ident]);
  }
  picks.sort((left, right) => {
    if (left.completed !== right.completed) {
      return right.completed - left.completed;
    }
    if (left.rate !== right.rate) {
      return left.rate - right.rate;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    if (left.ident > right.ident) {
      return 1;
    }
    return 0;
  });
  if (limit < picks.length) {
    picks.length = limit;
  }
  const lines = [`RANK MEMBERS ${picks.length}`];
  for (const member of picks) {
    lines.push(`${member.ident} ${member.completed} ${member.rate}`);
  }
  return [null, lines];
}

function dispatch(store, args) {
  if (args.length !== 2) {
    return ["SYNTAX", []];
  }
  const limit = args[1];
  if (limit < 0) {
    return ["ARG", []];
  }
  if (args[0] === "TASKS") {
    return rank_tasks(store, limit);
  }
  if (args[0] === "MEMBERS") {
    return rank_members(store, limit);
  }
  return ["SYNTAX", []];
}

module.exports = { dispatch };
