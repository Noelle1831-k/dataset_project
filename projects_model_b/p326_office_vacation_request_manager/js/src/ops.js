"use strict";

const { APPROVED, CANCELLED, PENDING, ACTIVE_STATES,
  createEmployee, createRequest, parseDecision, requestEndOrd } = require("./domain");
const { parseInteger, parseText, requireKeys } = require("./lexer");
const { createJournal } = require("./journal");
const { MAX_EMPLOYEES, MAX_REQUESTS, createRegistry } = require("./registry");

function domainFail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createOperationEngine(registry = createRegistry(), journal = createJournal()) {
  function register(args) {
    requireKeys(args, ["emp", "name", "dept", "balance"]);
    const employee = createEmployee(args.emp, args.name, args.dept,
      parseInteger(args.balance, 0, 365));
    if (registry.employees.has(employee.emp)) throw domainFail("DUP");
    if (registry.employees.size >= MAX_EMPLOYEES) throw domainFail("LIMIT");
    journal.record(registry);
    registry.addEmployee(employee);
    return [`OK REGISTER emp=${employee.emp} name=${employee.name} ` +
      `dept=${employee.dept} balance=${employee.balance}`];
  }

  function request(args) {
    requireKeys(args, ["req", "emp", "start", "days"], ["reason"]);
    const days = parseInteger(args.days, 1, 60);
    const reason = parseText(args.reason !== undefined ? args.reason : "PTO", 20);
    const item = createRequest(args.req, args.emp, args.start, days, reason);
    registry.employee(item.emp);
    if (registry.requests.has(item.req)) throw domainFail("DUP");
    if (registry.requests.size >= MAX_REQUESTS) throw domainFail("LIMIT");
    for (const existing of registry.requests.values()) {
      if (existing.emp !== item.emp || !ACTIVE_STATES.includes(existing.status)) continue;
      if (item.startOrd <= requestEndOrd(existing) &&
          existing.startOrd <= requestEndOrd(item)) throw domainFail("OVERLAP");
    }
    journal.record(registry);
    registry.addRequest(item);
    return [`OK REQUEST req=${item.req} emp=${item.emp} start=${item.start} ` +
      `days=${item.days} reason=${item.reason} status=PENDING`];
  }

  function decide(args) {
    requireKeys(args, ["req", "decision", "manager"], ["note"]);
    const manager = parseText(args.manager, 16);
    const note = parseText(args.note !== undefined ? args.note : "-", 20);
    const status = parseDecision(args.decision);
    const item = registry.request(args.req);
    if (item.status !== PENDING) throw domainFail("STATE");
    const employee = registry.employee(item.emp);
    if (status === APPROVED && employee.balance < item.days) throw domainFail("BALANCE");
    journal.record(registry);
    item.status = status;
    item.manager = manager;
    item.note = note;
    if (status === APPROVED) {
      employee.balance -= item.days;
      employee.used += item.days;
    }
    return [`OK DECIDE req=${item.req} status=${item.status} manager=${manager} ` +
      `note=${note} balance=${employee.balance} used=${employee.used}`];
  }

  function cancel(args) {
    requireKeys(args, ["req", "actor"]);
    const actor = parseText(args.actor, 16);
    const item = registry.request(args.req);
    if (!ACTIVE_STATES.includes(item.status)) throw domainFail("STATE");
    if (actor !== item.emp) throw domainFail("STATE");
    const employee = registry.employee(item.emp);
    const refunded = item.status === APPROVED ? item.days : 0;
    journal.record(registry);
    item.status = CANCELLED;
    if (refunded > 0) {
      employee.balance += refunded;
      employee.used -= refunded;
    }
    return [`OK CANCEL req=${item.req} status=CANCELLED refunded=${refunded} ` +
      `balance=${employee.balance} used=${employee.used}`];
  }

  function rollback(args) {
    requireKeys(args, [], ["steps"]);
    const steps = parseInteger(args.steps !== undefined ? args.steps : "1", 1, 1000);
    const remaining = journal.rollback(steps, registry);
    return [`OK ROLLBACK steps=${steps} journal=${remaining}`];
  }

  return { registry, journal, register, request, decide, cancel, rollback };
}

module.exports = { createOperationEngine };
