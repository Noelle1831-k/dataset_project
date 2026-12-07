"use strict";

const { parseDate, parseText } = require("./lexer");

const PENDING = "PENDING";
const APPROVED = "APPROVED";
const REJECTED = "REJECTED";
const CANCELLED = "CANCELLED";
const ACTIVE_STATES = [PENDING, APPROVED];
const ALL_STATES = [PENDING, APPROVED, REJECTED, CANCELLED];

function domainFail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createEmployee(emp, name, dept, balance) {
  return {
    emp: parseText(emp, 16),
    name: parseText(name, 20),
    dept: parseText(dept, 8),
    balance,
    used: 0,
  };
}

function createRequest(req, emp, startText, days, reason) {
  const requestId = parseText(req, 16);
  const employeeId = parseText(emp, 16);
  const startOrd = parseDate(startText);
  return {
    req: requestId,
    emp: employeeId,
    start: Number(startText),
    startOrd,
    days,
    reason: parseText(reason, 20),
    status: PENDING,
    manager: "-",
    note: "-",
  };
}

function requestEndOrd(request) {
  return request.startOrd + request.days - 1;
}

function employeeCapacity(employee) {
  return employee.balance + employee.used;
}

function parseStatus(value) {
  const status = value.toUpperCase();
  if (!ALL_STATES.includes(status)) throw domainFail("ARG");
  return status;
}

function parseDecision(value) {
  const choice = value.toLowerCase();
  if (choice === "approve") return APPROVED;
  if (choice === "reject") return REJECTED;
  throw domainFail("ARG");
}

function assertEmployee(employee) {
  if (employee.balance < 0 || employee.used < 0) throw domainFail("STATE");
}

module.exports = {
  PENDING, APPROVED, REJECTED, CANCELLED, ACTIVE_STATES, ALL_STATES,
  createEmployee, createRequest, requestEndOrd, employeeCapacity,
  parseStatus, parseDecision, assertEmployee,
};
