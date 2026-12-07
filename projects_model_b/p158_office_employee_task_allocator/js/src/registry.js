"use strict";

const { fail } = require("./lexer");
const { STATUS } = require("./domain");

function compareIdent(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const employees = new Map();
  const tasks = new Map();

  function addEmployee(employee) {
    if (employees.has(employee.ident)) {
      fail("DUPLICATE");
    }
    employees.set(employee.ident, employee);
  }

  function addTask(task) {
    if (tasks.has(task.ident)) {
      fail("DUPLICATE");
    }
    tasks.set(task.ident, task);
  }

  function getEmployee(ident) {
    const found = employees.get(ident);
    if (found === undefined) {
      fail("NOT_FOUND");
    }
    return found;
  }

  function getTask(ident) {
    const found = tasks.get(ident);
    if (found === undefined) {
      fail("NOT_FOUND");
    }
    return found;
  }

  function dropEmployee(ident) {
    employees.delete(ident);
  }

  function dropTask(ident) {
    tasks.delete(ident);
  }

  function restoreEmployee(employee) {
    employees.set(employee.ident, employee);
  }

  function restoreTask(task) {
    tasks.set(task.ident, task);
  }

  function listEmployees() {
    return Array.from(employees.values()).sort((a, b) => compareIdent(a.ident, b.ident));
  }

  function listTasks() {
    return Array.from(tasks.values()).sort((a, b) => compareIdent(a.ident, b.ident));
  }

  function counts() {
    let open = 0;
    let active = 0;
    let complete = 0;
    for (const task of tasks.values()) {
      if (task.status === STATUS.OPEN) {
        open += 1;
      } else if (task.status === STATUS.ACTIVE) {
        active += 1;
      } else if (task.status === STATUS.COMPLETE) {
        complete += 1;
      }
    }
    return { employees: employees.size, tasks: tasks.size, open, active, complete };
  }

  function assignedEffort() {
    let total = 0;
    for (const task of tasks.values()) {
      if (task.status === STATUS.ACTIVE) {
        total += task.effort;
      }
    }
    return total;
  }

  function totalCapacity() {
    let total = 0;
    for (const employee of employees.values()) {
      total += employee.capacity;
    }
    return total;
  }

  return {
    addEmployee,
    addTask,
    getEmployee,
    getTask,
    dropEmployee,
    dropTask,
    restoreEmployee,
    restoreTask,
    listEmployees,
    listTasks,
    counts,
    assignedEffort,
    totalCapacity,
  };
}

module.exports = { createRegistry, compareIdent };
