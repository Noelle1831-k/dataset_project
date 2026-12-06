"use strict";

const { STATUS_PENDING } = require("./store");

function format_task(task) {
  const dep = task.dep === null ? "-" : task.dep;
  const member = task.member === null ? "-" : task.member;
  return `TASK ${task.ident} ${task.status} ${task.skill} ${task.duration} ${task.priority} ${dep} ${member}`;
}

function format_member(member) {
  const task = member.task === null ? "-" : member.task;
  const state = member.busy ? "BUSY" : "IDLE";
  return `MEMBER ${member.ident} ${member.skill} ${member.rate} ${state} ${task} ${member.completed}`;
}

function task_detail(store, ident) {
  const task = store.tasks[ident];
  if (task === undefined) {
    return ["NOTFOUND", []];
  }
  return [null, [format_task(task)]];
}

function member_detail(store, ident) {
  const member = store.members[ident];
  if (member === undefined) {
    return ["NOTFOUND", []];
  }
  return [null, [format_member(member)]];
}

function list_tasks(store) {
  const lines = [`LIST ${store.task_order.length}`];
  for (const ident of store.task_order) {
    lines.push(format_task(store.tasks[ident]));
  }
  return [null, lines];
}

function ready_tasks(store) {
  const ids = [];
  for (const ident of store.task_order) {
    const task = store.tasks[ident];
    if (task.status !== STATUS_PENDING) {
      continue;
    }
    if (task.member !== null) {
      continue;
    }
    if (!store.dep_done(task)) {
      continue;
    }
    ids.push(ident);
  }
  if (ids.length > 0) {
    return [null, [`READY ${ids.length} ${ids.join(" ")}`]];
  }
  return [null, ["READY 0"]];
}

function budget_view(store) {
  return [null, [`BUDGET ${store.remaining()} ${store.spent}`]];
}

function dispatch(store, args) {
  if (args.length === 0) {
    return ["SYNTAX", []];
  }
  const mode = args[0];
  if (mode === "TASK") {
    if (args.length !== 2) {
      return ["SYNTAX", []];
    }
    return task_detail(store, args[1]);
  }
  if (mode === "MEMBER") {
    if (args.length !== 2) {
      return ["SYNTAX", []];
    }
    return member_detail(store, args[1]);
  }
  if (mode === "LIST") {
    if (args.length !== 1) {
      return ["SYNTAX", []];
    }
    return list_tasks(store);
  }
  if (mode === "READY") {
    if (args.length !== 1) {
      return ["SYNTAX", []];
    }
    return ready_tasks(store);
  }
  if (mode === "BUDGET") {
    if (args.length !== 1) {
      return ["SYNTAX", []];
    }
    return budget_view(store);
  }
  return ["SYNTAX", []];
}

module.exports = { dispatch, format_task, format_member };
