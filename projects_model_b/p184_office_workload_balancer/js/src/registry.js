"use strict";

const { STATUS_OPEN, activeEffort, cloneEmployee, cloneTask } = require("./domain");

/** Compare identifiers by code-unit order for portable tie-breaking. */
function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

/** Indexed repository factory for employees and tasks. */
function createRegistry() {
  const employees = new Map();
  const tasks = new Map();

  function addEmployee(employee) {
    if (employees.has(employee.empId)) return false;
    employees.set(employee.empId, employee);
    return true;
  }

  function addTask(task) {
    if (tasks.has(task.taskId) || !employees.has(task.empId)) return false;
    tasks.set(task.taskId, task);
    return true;
  }

  function employee(empId) {
    return employees.get(empId);
  }

  function task(taskId) {
    return tasks.get(taskId);
  }

  function employeeTasks(empId) {
    const result = [];
    for (const taskId of Array.from(tasks.keys()).sort(compareIds)) {
      const current = tasks.get(taskId);
      if (current.empId === empId) result.push(current);
    }
    return result;
  }

  function load(empId) {
    return activeEffort(employeeTasks(empId));
  }

  function counts() {
    let openCount = 0;
    for (const current of tasks.values()) {
      if (current.status === STATUS_OPEN) openCount += 1;
    }
    return { employees: employees.size, tasks: tasks.size, open: openCount };
  }

  function sortedEmployees() {
    return Array.from(employees.keys()).sort(compareIds).map((key) => employees.get(key));
  }

  function snapshot() {
    const employeeCopy = new Map();
    const taskCopy = new Map();
    for (const [key, value] of employees.entries()) employeeCopy.set(key, cloneEmployee(value));
    for (const [key, value] of tasks.entries()) taskCopy.set(key, cloneTask(value));
    return { employees: employeeCopy, tasks: taskCopy };
  }

  function restore(saved) {
    employees.clear();
    tasks.clear();
    for (const [key, value] of saved.employees.entries()) employees.set(key, value);
    for (const [key, value] of saved.tasks.entries()) tasks.set(key, value);
  }

  return { addEmployee, addTask, employee, task, employeeTasks, load, counts,
    sortedEmployees, snapshot, restore, tasks, employees };
}

module.exports = { createRegistry, compareIds };
