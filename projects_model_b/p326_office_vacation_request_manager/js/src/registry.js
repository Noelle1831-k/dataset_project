"use strict";

const MAX_EMPLOYEES = 128;
const MAX_REQUESTS = 512;

function domainFail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function copyMap(source) {
  const target = new Map();
  for (const [key, value] of source.entries()) target.set(key, { ...value });
  return target;
}

function createRegistry() {
  const employees = new Map();
  const requests = new Map();

  function addEmployee(employee) {
    if (employees.has(employee.emp)) throw domainFail("DUP");
    if (employees.size >= MAX_EMPLOYEES) throw domainFail("LIMIT");
    employees.set(employee.emp, employee);
  }

  function addRequest(request) {
    if (requests.has(request.req)) throw domainFail("DUP");
    if (requests.size >= MAX_REQUESTS) throw domainFail("LIMIT");
    requests.set(request.req, request);
  }

  function employee(emp) {
    const found = employees.get(emp);
    if (!found) throw domainFail("NOTFOUND");
    return found;
  }

  function request(req) {
    const found = requests.get(req);
    if (!found) throw domainFail("NOTFOUND");
    return found;
  }

  function cloneState() {
    return { employees: copyMap(employees), requests: copyMap(requests) };
  }

  function restoreState(snapshot) {
    employees.clear();
    requests.clear();
    for (const [key, value] of copyMap(snapshot.employees).entries()) employees.set(key, value);
    for (const [key, value] of copyMap(snapshot.requests).entries()) requests.set(key, value);
  }

  function countsByStatus() {
    const counts = { PENDING: 0, APPROVED: 0, REJECTED: 0, CANCELLED: 0 };
    for (const item of requests.values()) counts[item.status] += 1;
    return counts;
  }

  return {
    employees, requests, addEmployee, addRequest, employee, request,
    cloneState, restoreState, countsByStatus,
  };
}

module.exports = { MAX_EMPLOYEES, MAX_REQUESTS, createRegistry };
