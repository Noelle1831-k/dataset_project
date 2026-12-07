"use strict";

const {
  fail, checkKeys, intField, strField,
} = require("./lexer");
const {
  createEmployee, createTask, eligibility, bind, advance, isOpen, isActive,
} = require("./domain");
const { compareIdent } = require("./registry");

function createOperations(registry, journal) {
  function register(fields) {
    checkKeys(fields, ["emp", "name", "skill", "capacity"]);
    const ident = strField(fields, "emp", 16);
    const name = strField(fields, "name", 24);
    const skill = intField(fields, "skill", 0, 100);
    const capacity = intField(fields, "capacity", 0, 80);
    registry.addEmployee(createEmployee(ident, name, skill, capacity));
    journal.push({ op: "ADD_EMP", ident });
    return [`OK REGISTER emp=${ident} skill=${skill} capacity=${capacity}`];
  }

  function addTask(fields) {
    checkKeys(fields, ["task", "title", "skill", "effort", "priority"]);
    const ident = strField(fields, "task", 16);
    const title = strField(fields, "title", 24);
    const skill = intField(fields, "skill", 0, 100);
    const effort = intField(fields, "effort", 1, 40);
    const priority = intField(fields, "priority", 1, 5);
    registry.addTask(createTask(ident, title, skill, effort, priority));
    journal.push({ op: "ADD_TASK", ident });
    return [`OK ADD task=${ident} skill=${skill} effort=${effort} priority=${priority}`];
  }

  function assign(fields) {
    checkKeys(fields, ["task", "emp"]);
    const taskId = strField(fields, "task", 16);
    const empId = strField(fields, "emp", 16);
    const task = registry.getTask(taskId);
    const employee = registry.getEmployee(empId);
    if (!isOpen(task)) {
      fail("STATE");
    }
    const blocker = eligibility(employee, task);
    if (blocker !== null) {
      fail(blocker);
    }
    bind(employee, task);
    journal.push({ op: "BIND", task: taskId, emp: empId, progress: 0 });
    return [`OK ASSIGN task=${taskId} emp=${empId} load=${employee.load}/${employee.capacity}`];
  }

  function autoSchedule(fields) {
    checkKeys(fields, []);
    const backlog = registry.listTasks().filter((task) => isOpen(task));
    backlog.sort((a, b) => {
      if (a.priority !== b.priority) {
        return b.priority - a.priority;
      }
      if (a.skill !== b.skill) {
        return b.skill - a.skill;
      }
      return compareIdent(a.ident, b.ident);
    });
    const lines = [];
    let assigned = 0;
    let skipped = 0;
    for (const task of backlog) {
      let best = null;
      for (const employee of registry.listEmployees()) {
        if (eligibility(employee, task) !== null) {
          continue;
        }
        if (best === null) {
          best = employee;
          continue;
        }
        const surplus = employee.skill - task.skill;
        const bestSurplus = best.skill - task.skill;
        if (surplus < bestSurplus || (surplus === bestSurplus && (
          employee.load < best.load || (employee.load === best.load &&
            compareIdent(employee.ident, best.ident) < 0)))) {
          best = employee;
        }
      }
      if (best === null) {
        skipped += 1;
        continue;
      }
      bind(best, task);
      journal.push({ op: "BIND", task: task.ident, emp: best.ident, progress: 0 });
      assigned += 1;
      lines.push(`ASSIGN task=${task.ident} emp=${best.ident} load=${best.load}/${best.capacity}`);
    }
    lines.push(`AUTO assigned=${assigned} skipped=${skipped}`);
    return lines;
  }

  function progress(fields) {
    checkKeys(fields, ["task", "delta"]);
    const taskId = strField(fields, "task", 16);
    const delta = intField(fields, "delta", 1, 100);
    const task = registry.getTask(taskId);
    if (!isActive(task)) {
      fail("STATE");
    }
    const record = {
      op: "PROGRESS",
      task: taskId,
      progress: task.progress,
      status: task.status,
      emp: task.owner,
      freed: 0,
    };
    const status = advance(task, delta);
    if (status === "COMPLETE") {
      const employee = registry.getEmployee(task.owner);
      employee.load -= task.effort;
      if (employee.load < 0) {
        employee.load = 0;
      }
      record.freed = task.effort;
    }
    journal.push(record);
    return [`OK PROGRESS task=${taskId} progress=${task.progress} status=${task.status}`];
  }

  function remove(fields) {
    checkKeys(fields, ["emp", "task"]);
    const keys = Object.keys(fields);
    if (keys.length === 0) {
      fail("MISSING_ARG");
    }
    if (keys.length > 1) {
      fail("SYNTAX");
    }
    if (keys[0] === "emp") {
      return removeEmployee(strField(fields, "emp", 16));
    }
    return removeTask(strField(fields, "task", 16));
  }

  function removeEmployee(ident) {
    const employee = registry.getEmployee(ident);
    if (employee.tasks > 0) {
      fail("BUSY");
    }
    journal.push({
      op: "DEL_EMP",
      ident: employee.ident,
      name: employee.name,
      skill: employee.skill,
      capacity: employee.capacity,
      load: employee.load,
      tasks: employee.tasks,
    });
    registry.dropEmployee(ident);
    return [`OK REMOVE emp=${ident}`];
  }

  function removeTask(ident) {
    const task = registry.getTask(ident);
    if (isActive(task)) {
      fail("BUSY");
    }
    journal.push({
      op: "DEL_TASK",
      ident: task.ident,
      title: task.title,
      skill: task.skill,
      effort: task.effort,
      priority: task.priority,
      owner: task.owner || "",
      progress: task.progress,
      status: task.status,
    });
    registry.dropTask(ident);
    if (task.owner !== null) {
      const owner = registry.getEmployee(task.owner);
      if (owner.tasks > 0) {
        owner.tasks -= 1;
      }
    }
    return [`OK REMOVE task=${ident}`];
  }

  return { register, addTask, assign, autoSchedule, progress, remove };
}

module.exports = { createOperations };
