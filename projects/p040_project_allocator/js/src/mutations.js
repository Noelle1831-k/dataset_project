"use strict";

const { Member, Task, STATUS_ACTIVE, STATUS_DONE, STATUS_PENDING } = require("./store");

function add_member(store, ident, skill, rate) {
  if (Object.prototype.hasOwnProperty.call(store.members, ident)) {
    return "DUP";
  }
  store.add_member(new Member(ident, skill, rate));
  return null;
}

function add_task(store, ident, skill, duration, priority, dep) {
  if (Object.prototype.hasOwnProperty.call(store.tasks, ident)) {
    return "DUP";
  }
  if (dep !== "-" && !Object.prototype.hasOwnProperty.call(store.tasks, dep)) {
    return "NOTFOUND";
  }
  store.add_task(new Task(ident, skill, duration, priority, dep === "-" ? null : dep));
  return null;
}

function assign(store, task_id, member_id) {
  const task = store.tasks[task_id];
  const member = store.members[member_id];
  if (task === undefined || member === undefined) {
    return "NOTFOUND";
  }
  if (task.status !== STATUS_PENDING) {
    return "STATE";
  }
  if (task.member !== null) {
    return "STATE";
  }
  if (member.busy) {
    return "BUSY";
  }
  if (member.skill !== task.skill) {
    return "SKILL";
  }
  task.member = member_id;
  member.busy = true;
  member.task = task_id;
  return null;
}

function start(store, task_id) {
  const task = store.tasks[task_id];
  if (task === undefined) {
    return "NOTFOUND";
  }
  if (task.status !== STATUS_PENDING || task.member === null) {
    return "STATE";
  }
  const member = store.members[task.member];
  if (member === undefined) {
    return "NOTFOUND";
  }
  if (!store.dep_done(task)) {
    return "DEP";
  }
  const cost = member.rate * task.duration;
  if (cost > store.remaining()) {
    return "BUDGET";
  }
  task.status = STATUS_ACTIVE;
  task.cost = cost;
  store.spent += cost;
  store.day += task.duration;
  return null;
}

function complete(store, task_id) {
  const task = store.tasks[task_id];
  if (task === undefined) {
    return "NOTFOUND";
  }
  if (task.status !== STATUS_ACTIVE) {
    return "STATE";
  }
  const member = store.members[task.member];
  if (member === undefined) {
    return "NOTFOUND";
  }
  task.status = STATUS_DONE;
  member.busy = false;
  member.task = null;
  member.completed += 1;
  return null;
}

module.exports = { add_member, add_task, assign, start, complete };
