"use strict";

const parser = require("./parser");
const history = require("./history");
const query = require("./query");
const store = require("./store");

function cmdAdd(state, args) {
  const parsed = parser.validateEmployeeArgs(args);
  if (parsed.error !== null) {
    return ["ERR " + parsed.error];
  }
  const record = parsed.record;
  if (store.findEmp(state, record.id) >= 0) {
    return ["ERR DUP_EMP"];
  }
  history.recordEmpAdd(state, record);
  store.insertEmp(state, record);
  return ["OK EMP " + String(record.id)];
}

function cmdTask(state, args) {
  const parsed = parser.validateTaskArgs(args);
  if (parsed.error !== null) {
    return ["ERR " + parsed.error];
  }
  const record = parsed.record;
  if (store.findTask(state, record.id) >= 0) {
    return ["ERR DUP_TASK"];
  }
  history.recordTaskAdd(state, record);
  store.insertTask(state, record);
  return ["OK TASK " + String(record.id) + " PENDING"];
}

function cmdSet(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const taskId = parser.parseInteger(args[0], 1, parser.MAX_ID);
  const empId = parser.parseInteger(args[1], 1, parser.MAX_ID);
  if (taskId === null || empId === null) {
    return ["ERR ARG"];
  }
  const taskIndex = store.findTask(state, taskId);
  if (taskIndex < 0) {
    return ["ERR NO_TASK"];
  }
  const task = state.tasks[taskIndex];
  if (task.status === "done") {
    return ["ERR BAD_STATE"];
  }
  const empIndex = store.findEmp(state, empId);
  if (empIndex < 0) {
    return ["ERR NO_EMP"];
  }
  const emp = state.emps[empIndex];
  if (emp.skill !== task.skill) {
    return ["ERR SKILL"];
  }
  const load = store.empLoad(state, empId);
  const unchanged = task.status === "active" && task.emp === empId;
  if (!unchanged && load + task.effort > emp.capacity) {
    return ["ERR CAPACITY"];
  }
  history.recordTaskChange(state, task);
  task.emp = empId;
  task.status = "active";
  return ["OK TASK " + String(taskId) + " EMP " + String(empId)];
}

function cmdAuto(state, args) {
  const parsed = parser.parseTaskId(args);
  if (parsed.error !== null) {
    return ["ERR " + parsed.error];
  }
  const taskIndex = store.findTask(state, parsed.taskId);
  if (taskIndex < 0) {
    return ["ERR NO_TASK"];
  }
  const task = state.tasks[taskIndex];
  if (task.status !== "pending") {
    return ["ERR BAD_STATE"];
  }
  const candidates = query.skillCandidates(state, task);
  if (candidates.length === 0) {
    return ["ERR NOMATCH"];
  }
  let best = candidates[0];
  for (let index = 1; index < candidates.length; index += 1) {
    const emp = candidates[index];
    const load = store.empLoad(state, emp.id);
    const bestLoad = store.empLoad(state, best.id);
    if (load < bestLoad || (load === bestLoad && emp.id < best.id)) {
      best = emp;
    }
  }
  history.recordTaskChange(state, task);
  task.emp = best.id;
  task.status = "active";
  return ["OK TASK " + String(parsed.taskId) + " EMP " + String(best.id)];
}

function cmdDone(state, args) {
  const parsed = parser.parseTaskId(args);
  if (parsed.error !== null) {
    return ["ERR " + parsed.error];
  }
  const taskIndex = store.findTask(state, parsed.taskId);
  if (taskIndex < 0) {
    return ["ERR NO_TASK"];
  }
  const task = state.tasks[taskIndex];
  if (task.status !== "active") {
    return ["ERR BAD_STATE"];
  }
  history.recordTaskChange(state, task);
  task.status = "done";
  return ["OK TASK " + String(parsed.taskId) + " DONE"];
}

function cmdDelete(state, args) {
  const parsed = parser.parseTaskId(args);
  if (parsed.error !== null) {
    return ["ERR " + parsed.error];
  }
  const taskIndex = store.findTask(state, parsed.taskId);
  if (taskIndex < 0) {
    return ["ERR NO_TASK"];
  }
  const task = state.tasks[taskIndex];
  history.recordTaskDelete(state, task);
  store.removeTask(state, parsed.taskId);
  return ["OK DEL " + String(parsed.taskId)];
}

module.exports = { cmdAdd, cmdTask, cmdSet, cmdAuto, cmdDone, cmdDelete };
