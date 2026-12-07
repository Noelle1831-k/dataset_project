"use strict";

const { createEmployee, createTask, hasRoom, STATUS_DONE, STATUS_OPEN, utilization } = require("./domain");
const { makeError, asId, asInt, asName, asStatus, requireArgs, rejectExtra } = require("./lexer");

/** Stateful command engine with a journal and registry dependency. */
function createOperationEngine(registry, journal) {
  function register(args) {
    rejectExtra(args, ["emp", "name", "capacity", "skill"]);
    const [empRaw, nameRaw, capRaw, skillRaw] = requireArgs(args, ["emp", "name", "capacity", "skill"]);
    const empId = asId(empRaw);
    const name = asName(nameRaw);
    const capacity = asInt(capRaw, 1, 1000);
    const skill = asInt(skillRaw, 1, 100);
    if (registry.employee(empId) !== undefined) throw makeError("DUPLICATE");
    journal.record();
    registry.addEmployee(createEmployee(empId, name, capacity, skill));
    return [`OK REGISTER emp=${empId} name=${name} capacity=${capacity} skill=${skill}`];
  }

  function assign(args) {
    rejectExtra(args, ["task", "emp", "effort", "priority"]);
    const [taskRaw, empRaw, effortRaw, priorityRaw] = requireArgs(args, ["task", "emp", "effort", "priority"]);
    const taskId = asId(taskRaw);
    const empId = asId(empRaw);
    const effort = asInt(effortRaw, 1, 1000);
    const priority = asInt(priorityRaw, 1, 5);
    const employee = registry.employee(empId);
    if (employee === undefined || registry.task(taskId) !== undefined) {
      throw makeError(employee === undefined ? "NOT_FOUND" : "DUPLICATE");
    }
    const current = registry.load(empId);
    if (!hasRoom(employee, current, effort)) throw makeError("OVERLOAD");
    journal.record();
    registry.addTask(createTask(taskId, empId, effort, priority));
    const load = current + effort;
    return [`OK ASSIGN task=${taskId} emp=${empId} load=${load} util=${utilization(load, employee.capacity)}`];
  }

  function update(args) {
    if (Object.prototype.hasOwnProperty.call(args, "emp")) {
      rejectExtra(args, ["emp", "capacity"]);
      const [empRaw, capRaw] = requireArgs(args, ["emp", "capacity"]);
      const empId = asId(empRaw);
      const capacity = asInt(capRaw, 1, 1000);
      const employee = registry.employee(empId);
      if (employee === undefined) throw makeError("NOT_FOUND");
      const load = registry.load(empId);
      if (load > capacity) throw makeError("OVERLOAD");
      journal.record();
      employee.capacity = capacity;
      return [`OK UPDATE emp=${empId} capacity=${capacity} load=${load}`];
    }
    rejectExtra(args, ["task", "status"]);
    const [taskRaw, statusRaw] = requireArgs(args, ["task", "status"]);
    const taskId = asId(taskRaw);
    const status = asStatus(statusRaw);
    const task = registry.task(taskId);
    if (task === undefined) throw makeError("NOT_FOUND");
    if (task.status === status) return [`OK UPDATE task=${taskId} status=${status} unchanged=1`];
    const employee = registry.employee(task.empId);
    const load = registry.load(task.empId);
    if (status === STATUS_OPEN && load + task.effort > employee.capacity) throw makeError("OVERLOAD");
    journal.record();
    task.status = status;
    const finalLoad = status === STATUS_DONE ? load - task.effort : load + task.effort;
    return [`OK UPDATE task=${taskId} status=${status} load=${finalLoad}`];
  }

  function remove(args) {
    if (Object.prototype.hasOwnProperty.call(args, "emp")) {
      rejectExtra(args, ["emp"]);
      const empId = asId(requireArgs(args, ["emp"])[0]);
      if (registry.employee(empId) === undefined) throw makeError("NOT_FOUND");
      journal.record();
      const owned = registry.employeeTasks(empId);
      for (const task of owned) registry.tasks.delete(task.taskId);
      registry.employees.delete(empId);
      return [`OK REMOVE emp=${empId} tasks=${owned.length}`];
    }
    rejectExtra(args, ["task"]);
    const taskId = asId(requireArgs(args, ["task"])[0]);
    const task = registry.task(taskId);
    if (task === undefined) throw makeError("NOT_FOUND");
    journal.record();
    registry.tasks.delete(taskId);
    return [`OK REMOVE task=${taskId} emp=${task.empId}`];
  }

  return { register, assign, update, remove };
}

module.exports = { createOperationEngine };
