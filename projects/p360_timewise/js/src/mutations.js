// State transitions for create, update, delete and completion.
"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function add_task(db, hist, args) {
  const fields = parser.parse_add(args);
  if (fields === null) {
    return "ERR ARG";
  }
  if (store.has_task(db, fields.id)) {
    return "ERR DUP";
  }
  const task = {
    id: fields.id,
    priority: fields.priority,
    duration: fields.duration,
    deadline: fields.deadline,
    status: "TODO",
    title: fields.title,
  };
  if (!store.insert_task(db, task)) {
    return "ERR FULL";
  }
  history.record(hist, "ADD", { id: task.id });
  return "OK ADD " + String(task.id);
}

function update_task(db, hist, args) {
  const fields = parser.parse_update(args);
  if (fields === null) {
    return "ERR ARG";
  }
  const current = store.get_task(db, fields.id);
  if (current === undefined) {
    return "ERR NOTFOUND";
  }
  const old = store.clone_task(current);
  current.priority = fields.priority;
  current.duration = fields.duration;
  current.deadline = fields.deadline;
  history.record(hist, "UPDATE", { id: fields.id, old: old });
  return "OK UPDATE " + String(fields.id);
}

function delete_task(db, hist, args) {
  const taskId = parser.parse_id(args);
  if (taskId === null) {
    return "ERR ARG";
  }
  const removed = store.remove_task(db, taskId);
  if (removed === undefined) {
    return "ERR NOTFOUND";
  }
  history.record(hist, "DEL", { id: taskId, task: removed });
  return "OK DEL " + String(taskId);
}

function complete_task(db, hist, args) {
  const taskId = parser.parse_id(args);
  if (taskId === null) {
    return "ERR ARG";
  }
  const current = store.get_task(db, taskId);
  if (current === undefined) {
    return "ERR NOTFOUND";
  }
  if (current.status === "DONE") {
    return "ERR STATE";
  }
  const old = store.clone_task(current);
  current.status = "DONE";
  history.record(hist, "DONE", { id: taskId, old: old });
  return "OK DONE " + String(taskId);
}

module.exports = {
  add_task: add_task,
  update_task: update_task,
  delete_task: delete_task,
  complete_task: complete_task,
};
