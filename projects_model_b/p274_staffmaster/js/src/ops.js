"use strict";
// Workforce command semantics, budget policy and alert thresholds.
const domain = require("./domain");
const registryModule = require("./registry");
const journalModule = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function createState() {
  return { registry: registryModule.createRegistry(), budget: 0, capacity: 0, initialized: false };
}

function createEngine() {
  let state = createState();
  const journal = journalModule.createJournal();
  function fail(code) { return { ok: false, code }; }
  function ok(lines) { return { ok: true, lines }; }
  function snapshot() {
    return {
      registry: state.registry.clone(), budget: state.budget,
      capacity: state.capacity, initialized: state.initialized,
    };
  }
  function restore(snap) {
    state = {
      registry: snap.registry.clone(), budget: snap.budget,
      capacity: snap.capacity, initialized: snap.initialized,
    };
  }
  return {
    get state() { return state; },
    journal,
    initialize(budget, capacity) {
      state = createState();
      state.budget = budget;
      state.capacity = capacity;
      state.initialized = true;
      journal.clear();
      return ok([`OK INIT budget=${budget} capacity=${capacity}`]);
    },
    hire(eid, role, skill, salary) {
      if (!state.initialized) return fail("STATE");
      if (state.registry.contains(eid)) return fail("DUP");
      if (state.registry.count() >= state.capacity) return fail("CAPACITY");
      const cost = salary * 2;
      if (cost > state.budget) return fail("BUDGET");
      const employee = domain.buildEmployee(eid, role, skill, salary);
      if (employee === null) return fail("ARG");
      const saved = snapshot();
      state.budget -= cost;
      state.registry.add(employee);
      journal.record(saved);
      const lines = [`OK HIRE id=${eid} role=${role} skill=${skill} salary=${salary} cost=${cost} budget=${state.budget}`];
      if (employee.satisfaction < 60) lines.push(`ALERT id=${eid} code=LOW_SAT`);
      return ok(lines);
    },
    train(eid, points) {
      if (!state.initialized) return fail("STATE");
      const employee = state.registry.get(eid);
      if (employee === undefined) return fail("NOT_FOUND");
      const cost = points * 10;
      if (cost > state.budget) return fail("BUDGET");
      const saved = snapshot();
      state.budget -= cost;
      employee.skill = Math.max(0, Math.min(100, employee.skill + points));
      employee.satisfaction = Math.max(0, Math.min(100, employee.satisfaction + Math.floor(points / 2)));
      employee.trained += points;
      journal.record(saved);
      const lines = [`OK TRAIN id=${eid} skill=${employee.skill} sat=${employee.satisfaction} cost=${cost} budget=${state.budget}`];
      if (employee.skill === 100) lines.push(`ALERT id=${eid} code=SKILL_MAX`);
      return ok(lines);
    },
    assign(eid, task, load) {
      if (!state.initialized) return fail("STATE");
      const employee = state.registry.get(eid);
      if (employee === undefined) return fail("NOT_FOUND");
      const saved = snapshot();
      employee.task = task;
      employee.load = load;
      employee.assignments += 1;
      journal.record(saved);
      const lines = [`OK ASSIGN id=${eid} task=${task} load=${load} perf=${domain.performance(employee)} status=${domain.statusOf(employee)}`];
      if (load > 80) lines.push(`ALERT id=${eid} code=OVERLOAD`);
      return ok(lines);
    },
    review(eid, rating) {
      if (!state.initialized) return fail("STATE");
      const employee = state.registry.get(eid);
      if (employee === undefined) return fail("NOT_FOUND");
      const saved = snapshot();
      employee.rating = rating;
      employee.satisfaction = Math.floor((employee.satisfaction + rating) / 2);
      journal.record(saved);
      return ok([`OK REVIEW id=${eid} rating=${rating} sat=${employee.satisfaction} ` +
        `perf=${domain.performance(employee)} status=${domain.statusOf(employee)}`]);
    },
    rollback(steps) {
      const target = journal.rewind(steps);
      if (target === null) return fail("JOURNAL");
      const before = snapshot();
      restore(target);
      journal.record(before);
      return ok([`OK ROLLBACK steps=${steps} count=${state.registry.count()} budget=${state.budget}`]);
    },
    report(mode, params) {
      if (!state.initialized) return fail("STATE");
      if (mode === "summary") return ok(metrics.summaryLines(state));
      if (mode === "employee") {
        const employee = params.id ? state.registry.get(params.id) : undefined;
        if (employee === undefined) return fail("NOT_FOUND");
        return ok(metrics.employeeLines(employee));
      }
      if (mode === "filter") {
        const rows = search.filterEmployees(state.registry.all(), params);
        return ok(metrics.filterLines(rows, params));
      }
      if (mode === "leader") {
        const rows = search.leaderboard(state.registry.all(), params);
        return ok(metrics.leaderLines(rows, params));
      }
      return fail("ARG");
    },
  };
}

module.exports = { createEngine };
