"use strict";

const history = require("./history");
const { Task } = require("./store");

function addTask(bank, taskId, deadline, duration, priority) {
  if (bank.find(taskId) >= 0) {
    return "DUPLICATE";
  }
  const task = new Task(taskId, deadline, duration, priority);
  if (!bank.insert(task)) {
    return "CAPACITY";
  }
  history.record(bank, "ADD", task);
  return null;
}

function updateTask(bank, taskId, deadline, duration, priority) {
  const index = bank.find(taskId);
  if (index < 0) {
    return "NOT_FOUND";
  }
  const task = bank.tasks[index];
  history.record(bank, "UPD", task);
  task.deadline = deadline;
  task.duration = duration;
  task.priority = priority;
  return null;
}

function deleteTask(bank, taskId) {
  const index = bank.find(taskId);
  if (index < 0) {
    return "NOT_FOUND";
  }
  const task = bank.tasks[index];
  history.record(bank, "DEL", task);
  bank.eraseAt(index);
  return null;
}

function completeTask(bank, taskId) {
  const index = bank.find(taskId);
  if (index < 0) {
    return "NOT_FOUND";
  }
  const task = bank.tasks[index];
  if (task.done) {
    return "ALREADY_DONE";
  }
  history.record(bank, "COMP", task);
  task.done = true;
  task.progress = 100;
  return null;
}

module.exports = { addTask, updateTask, deleteTask, completeTask };
