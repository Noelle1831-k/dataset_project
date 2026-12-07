"use strict";

const MAX_REQ = 1024;
const MAX_EMP = 256;
const DEFAULT_LIMIT = 30;

class Request {
  constructor(rid, emp, days, start, kind, priority) {
    this.id = rid;
    this.emp = emp;
    this.days = days;
    this.start = start;
    this.kind = kind;
    this.status = "PENDING";
    this.priority = priority;
  }

  end_day() {
    return this.start + this.days - 1;
  }

  snapshot() {
    const copy = new Request(this.id, this.emp, this.days, this.start,
      this.kind, this.priority);
    copy.status = this.status;
    return copy;
  }
}

class Employee {
  constructor(emp, limit) {
    this.emp = emp;
    this.limit = limit;
    this.used = 0;
  }

  available() {
    const rest = this.limit - this.used;
    return rest < 0 ? 0 : rest;
  }
}

class Store {
  constructor() {
    this.requests = [];
    this.employees = [];
    this.next_id = 1;
  }

  find_req(rid) {
    for (let i = 0; i < this.requests.length; i += 1) {
      if (this.requests[i].id === rid) {
        return this.requests[i];
      }
    }
    return null;
  }

  find_emp(emp) {
    for (let i = 0; i < this.employees.length; i += 1) {
      if (this.employees[i].emp === emp) {
        return this.employees[i];
      }
    }
    return null;
  }

  ensure_emp(emp) {
    const found = this.find_emp(emp);
    if (found !== null) {
      return found;
    }
    if (this.employees.length >= MAX_EMP) {
      return null;
    }
    const fresh = new Employee(emp, DEFAULT_LIMIT);
    this.employees.push(fresh);
    return fresh;
  }

  insert_req(row) {
    if (this.requests.length >= MAX_REQ) {
      return false;
    }
    this.requests.push(row);
    this.requests.sort((left, right) => left.id - right.id);
    return true;
  }

  remove_req(rid) {
    for (let i = 0; i < this.requests.length; i += 1) {
      if (this.requests[i].id === rid) {
        const row = this.requests[i];
        this.requests.splice(i, 1);
        return row;
      }
    }
    return null;
  }

  count_status(status) {
    let total = 0;
    for (let i = 0; i < this.requests.length; i += 1) {
      if (this.requests[i].status === status) {
        total += 1;
      }
    }
    return total;
  }

  distinct_employees() {
    const names = [];
    for (let i = 0; i < this.requests.length; i += 1) {
      const emp = this.requests[i].emp;
      let seen = false;
      for (let j = 0; j < names.length; j += 1) {
        if (names[j] === emp) {
          seen = true;
          break;
        }
      }
      if (!seen) {
        names.push(emp);
      }
    }
    return names;
  }
}

module.exports = { MAX_REQ, MAX_EMP, DEFAULT_LIMIT, Request, Employee, Store };
