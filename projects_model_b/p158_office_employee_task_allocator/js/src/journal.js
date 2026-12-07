"use strict";

const { createEmployee, createTask, release } = require("./domain");

function createJournal(registry) {
  const records = [];

  function push(record) {
    records.push(record);
  }

  function depth() {
    return records.length;
  }

  function rollback(count) {
    let undone = 0;
    while (undone < count && records.length > 0) {
      const record = records.pop();
      replay(record);
      undone += 1;
    }
    return undone;
  }

  function replay(record) {
    if (record.op === "ADD_EMP") {
      registry.dropEmployee(record.ident);
    } else if (record.op === "ADD_TASK") {
      registry.dropTask(record.ident);
    } else if (record.op === "BIND") {
      replayBind(record);
    } else if (record.op === "PROGRESS") {
      replayProgress(record);
    } else if (record.op === "DEL_EMP") {
      replayDeleteEmployee(record);
    } else if (record.op === "DEL_TASK") {
      replayDeleteTask(record);
    } else {
      throw new Error("unknown undo record");
    }
  }

  function replayBind(record) {
    const task = registry.getTask(record.task);
    const employee = registry.getEmployee(record.emp);
    task.progress = record.progress;
    release(employee, task);
  }

  function replayProgress(record) {
    const task = registry.getTask(record.task);
    if (record.freed !== 0 && record.emp !== null) {
      const employee = registry.getEmployee(record.emp);
      employee.load += record.freed;
    }
    task.progress = record.progress;
    task.status = record.status;
  }

  function replayDeleteEmployee(record) {
    const employee = createEmployee(
      record.ident, record.name, record.skill, record.capacity,
    );
    employee.load = record.load;
    employee.tasks = record.tasks;
    registry.restoreEmployee(employee);
  }

  function replayDeleteTask(record) {
    const task = createTask(
      record.ident, record.title, record.skill, record.effort, record.priority,
    );
    task.owner = record.owner === "" ? null : record.owner;
    task.progress = record.progress;
    task.status = record.status;
    registry.restoreTask(task);
    if (task.owner !== null && task.status === "COMPLETE") {
      const owner = registry.getEmployee(task.owner);
      owner.tasks += 1;
    }
  }

  return { push, depth, rollback };
}

module.exports = { createJournal };
