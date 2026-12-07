"use strict";

class Employee {
  constructor(eid, name, role, skill, salary, morale) {
    this.eid = eid;
    this.name = name;
    this.role = role;
    this.skill = skill;
    this.salary = salary;
    this.morale = morale;
    this.task = "IDLE";
    this.hours = 40;
  }

  clone() {
    const copy = new Employee(this.eid, this.name, this.role,
      this.skill, this.salary, this.morale);
    copy.task = this.task;
    copy.hours = this.hours;
    return copy;
  }
}

class State {
  constructor() {
    this.capacity = 0;
    this.budget = 0;
    this.week = 0;
    this.ready = false;
    this.employees = [];
  }
}

function freshState(capacity, budget) {
  const state = new State();
  state.capacity = capacity;
  state.budget = budget;
  state.ready = true;
  return state;
}

function findEmployee(state, eid) {
  for (let i = 0; i < state.employees.length; i += 1) {
    if (state.employees[i].eid === eid) {
      return i;
    }
  }
  return -1;
}

function addEmployee(state, employee) {
  state.employees.push(employee);
  return state.employees.length - 1;
}

function removeIndex(state, index) {
  return state.employees.splice(index, 1)[0];
}

function payrollTotal(state) {
  let total = 0;
  for (const employee of state.employees) {
    total += employee.salary;
  }
  return total;
}

module.exports = {
  Employee, State, freshState, findEmployee, addEmployee, removeIndex, payrollTotal,
};
