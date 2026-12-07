"use strict";

const STATUS_OPEN = "OPEN";
const STATUS_DONE = "DONE";

/** Build an employee entity with capacity and expertise scalars. */
function createEmployee(empId, name, capacity, skill) {
  return { empId, name, capacity, skill };
}

/** Build an OPEN task entity assigned to one employee. */
function createTask(taskId, empId, effort, priority) {
  if (priority < 1 || priority > 5) throw new Error("priority");
  return { taskId, empId, effort, priority, status: STATUS_OPEN };
}

/** Report whether an employee can absorb one more unit of open effort. */
function hasRoom(employee, currentLoad, effort) {
  return currentLoad + effort <= employee.capacity;
}

/** Report whether the task still contributes to active workload. */
function isOpen(task) {
  return task.status === STATUS_OPEN;
}

/** Sum only OPEN task efforts in a task list. */
function activeEffort(tasks) {
  let total = 0;
  for (let index = 0; index < tasks.length; index += 1) {
    if (isOpen(tasks[index])) total += tasks[index].effort;
  }
  return total;
}

/** Compute non-negative floor utilization in basis points. */
function utilization(load, capacity) {
  if (capacity <= 0) return 0;
  return Math.floor((load * 10000) / capacity);
}

/** Copy an employee so journal snapshots do not share mutable state. */
function cloneEmployee(employee) {
  return createEmployee(employee.empId, employee.name, employee.capacity, employee.skill);
}

/** Copy a task including its current lifecycle status. */
function cloneTask(task) {
  return { taskId: task.taskId, empId: task.empId, effort: task.effort,
    priority: task.priority, status: task.status };
}

module.exports = { STATUS_OPEN, STATUS_DONE, createEmployee, createTask, hasRoom,
  isOpen, activeEffort, utilization, cloneEmployee, cloneTask };
