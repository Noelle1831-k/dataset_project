"use strict";

const { ROLES, clamp, efficiency, loadStatus, makeEmployee } = require("./domain");
const { parseInteger, validId } = require("./lexer");

function createOperationEngine(registry, journal) {
  function hire(args) {
    if (args.length !== 3) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    const role = args[1];
    if (!validId(ident)) {
      return "ERR ARG";
    }
    if (!ROLES.includes(role)) {
      return "ERR ROLE";
    }
    const skill = parseInteger(args[2], 0, 100);
    if (skill === null) {
      return "ERR RANGE";
    }
    if (registry.get(ident) !== null) {
      return "ERR EXISTS";
    }
    journal.record(registry.snapshot());
    const employee = makeEmployee(ident, role, skill);
    registry.add(employee);
    return `OK HIRE id=${ident} role=${role} skill=${skill} morale=${employee.morale} ` +
      `load=${employee.load} eff=${efficiency(employee)}`;
  }

  function assign(args) {
    if (args.length !== 2) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    const units = parseInteger(args[1], 1, 100);
    if (!validId(ident)) {
      return "ERR ARG";
    }
    if (units === null) {
      return "ERR RANGE";
    }
    const employee = registry.get(ident);
    if (employee === null) {
      return "ERR NOT_FOUND";
    }
    journal.record(registry.snapshot());
    employee.load = clamp(employee.load + units, 0, 100);
    return `OK ASSIGN id=${ident} units=${units} load=${employee.load} ` +
      `eff=${efficiency(employee)} status=${loadStatus(employee)}`;
  }

  function feedback(args) {
    if (args.length !== 2) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    const delta = parseInteger(args[1], -20, 20);
    if (!validId(ident)) {
      return "ERR ARG";
    }
    if (delta === null) {
      return "ERR RANGE";
    }
    const employee = registry.get(ident);
    if (employee === null) {
      return "ERR NOT_FOUND";
    }
    journal.record(registry.snapshot());
    employee.morale = clamp(employee.morale + delta, 0, 100);
    return `OK FEEDBACK id=${ident} delta=${delta} morale=${employee.morale} ` +
      `eff=${efficiency(employee)}`;
  }

  function train(args) {
    if (args.length !== 2) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    const gain = parseInteger(args[1], 1, 20);
    if (!validId(ident)) {
      return "ERR ARG";
    }
    if (gain === null) {
      return "ERR RANGE";
    }
    const employee = registry.get(ident);
    if (employee === null) {
      return "ERR NOT_FOUND";
    }
    journal.record(registry.snapshot());
    employee.skill = clamp(employee.skill + gain, 0, 100);
    employee.load = clamp(employee.load + 5, 0, 100);
    return `OK TRAIN id=${ident} gain=${gain} skill=${employee.skill} ` +
      `load=${employee.load} eff=${efficiency(employee)}`;
  }

  function rollback(args) {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    const steps = parseInteger(args[0], 1, 100);
    if (steps === null) {
      return "ERR RANGE";
    }
    if (journal.depth() === 0) {
      return "ERR EMPTY";
    }
    const actual = journal.restore(registry, steps);
    return `OK ROLLBACK steps=${steps} restored=${actual} employees=${registry.count()}`;
  }

  function apply(command, args) {
    if (command === "HIRE") {
      return hire(args);
    }
    if (command === "ASSIGN") {
      return assign(args);
    }
    if (command === "FEEDBACK") {
      return feedback(args);
    }
    if (command === "TRAIN") {
      return train(args);
    }
    return rollback(args);
  }

  return { apply };
}

module.exports = { createOperationEngine };
