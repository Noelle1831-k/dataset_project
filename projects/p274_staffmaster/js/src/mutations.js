"use strict";

const { CommandError, clamp, parseInteger, parseRole, parseTask, validToken } = require("./parser");
const { Employee, addEmployee, findEmployee, payrollTotal } = require("./store");

function requireReady(state) {
  if (!state.ready) {
    throw new CommandError("STATE");
  }
}

function hire(state, args) {
  requireReady(state);
  if (args.length !== 6) {
    throw new CommandError("ARG");
  }
  const [eid, name, roleToken, skillToken, salaryToken, moraleToken] = args;
  if (!validToken(eid) || !validToken(name)) {
    throw new CommandError("TOKEN");
  }
  if (findEmployee(state, eid) >= 0) {
    throw new CommandError("DUP");
  }
  if (state.employees.length >= state.capacity) {
    throw new CommandError("FULL");
  }
  const role = parseRole(roleToken);
  const skill = parseInteger(skillToken, 0, 100);
  const salary = parseInteger(salaryToken, 1, 5000);
  const morale = parseInteger(moraleToken, 0, 100);
  const employee = new Employee(eid, name, role, skill, salary, morale);
  addEmployee(state, employee);
  return eid;
}

function act(state, eid, action, args) {
  requireReady(state);
  const index = findEmployee(state, eid);
  if (index < 0) {
    throw new CommandError("ID");
  }
  const employee = state.employees[index];
  if (action === "train") {
    if (args.length !== 1) {
      throw new CommandError("ARG");
    }
    const amount = parseInteger(args[0], 1, 20);
    if (employee.skill >= 100) {
      throw new CommandError("LIMIT");
    }
    const cost = amount * 75;
    if (state.budget < cost) {
      throw new CommandError("FUNDS");
    }
    state.budget -= cost;
    employee.skill = clamp(employee.skill + amount, 0, 100);
    return "train";
  }
  if (action === "feedback") {
    if (args.length !== 1) {
      throw new CommandError("ARG");
    }
    const delta = parseInteger(args[0], -20, 20);
    employee.morale = clamp(employee.morale + delta, 0, 100);
    return "feedback";
  }
  if (action === "assign") {
    if (args.length !== 2) {
      throw new CommandError("ARG");
    }
    employee.task = parseTask(args[0]);
    employee.hours = parseInteger(args[1], 1, 80);
    return "assign";
  }
  throw new CommandError("ACTION");
}

function fire(state, eid) {
  requireReady(state);
  const index = findEmployee(state, eid);
  if (index < 0) {
    throw new CommandError("ID");
  }
  state.employees.splice(index, 1);
  return eid;
}

function tick(state, weeks) {
  requireReady(state);
  const payroll = payrollTotal(state);
  const cost = payroll * weeks;
  if (state.budget < cost) {
    throw new CommandError("FUNDS");
  }
  for (let week = 0; week < weeks; week += 1) {
    for (const employee of state.employees) {
      let fatigue = 1;
      if (employee.hours > 50) {
        fatigue += 2;
      } else if (employee.hours >= 30) {
        fatigue += 1;
      }
      if (employee.morale < 25) {
        fatigue += 1;
      }
      employee.morale = clamp(employee.morale - fatigue, 0, 100);
      if (employee.task !== "IDLE") {
        employee.skill = clamp(employee.skill + Math.floor(employee.hours / 16), 0, 100);
      }
    }
    state.budget -= payroll;
    state.week += 1;
  }
  return payroll;
}

module.exports = { requireReady, hire, act, fire, tick };
