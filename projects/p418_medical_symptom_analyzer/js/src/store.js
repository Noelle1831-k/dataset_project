"use strict";

class Condition {
  constructor(condId, name, severity, cost, symptoms) {
    this.condId = condId;
    this.name = name;
    this.severity = severity;
    this.cost = cost;
    this.symptoms = symptoms.slice();
  }

  clone() {
    return new Condition(this.condId, this.name, this.severity, this.cost, this.symptoms);
  }

  csv() {
    return this.symptoms.join(",");
  }
}

class Case {
  constructor(caseId, patient, symptoms, matches) {
    this.caseId = caseId;
    this.patient = patient;
    this.symptoms = symptoms.slice();
    this.matches = matches.slice();
  }
}

class Store {
  constructor() {
    this.conditions = new Map();
    this.cases = [];
    this.caseCounter = 0;
  }

  hasCondition(condId) {
    return this.conditions.has(condId);
  }

  getCondition(condId) {
    return this.conditions.get(condId);
  }

  putCondition(condition) {
    this.conditions.set(condition.condId, condition);
  }

  deleteCondition(condId) {
    const condition = this.conditions.get(condId);
    this.conditions.delete(condId);
    return condition === undefined ? null : condition;
  }

  nextCaseId() {
    this.caseCounter += 1;
    return "C" + String(this.caseCounter).padStart(4, "0");
  }

  addCase(item) {
    this.cases.push(item);
  }

  removeCase(caseId) {
    for (let index = 0; index < this.cases.length; index += 1) {
      if (this.cases[index].caseId === caseId) {
        const removed = this.cases[index];
        this.cases.splice(index, 1);
        return removed;
      }
    }
    return null;
  }
}

module.exports = { Condition, Case, Store };
