"use strict";

const { createPlan, effectiveGain, planStatus } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

class OpsError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const state = {
    initialized: false,
    name: "",
    budget: 0,
    target: 0,
    turn: 0,
  };

  function init(name, budget, target) {
    if (state.initialized) {
      throw new OpsError("STATE");
    }
    state.initialized = true;
    state.name = name;
    state.budget = budget;
    state.target = target;
    state.turn = 0;
    return `INIT name=${name} budget=${budget} target=${target} turn=0`;
  }

  function register(pid, sector, priority, cost) {
    if (!state.initialized) {
      throw new OpsError("STATE");
    }
    if (registry.contains(pid)) {
      throw new OpsError("CONFLICT");
    }
    registry.add(createPlan(pid, sector, priority, cost));
    return `REGISTERED id=${pid} sector=${sector} priority=${priority} cost=${cost}`;
  }

  function act(pid, amount) {
    if (!state.initialized) {
      throw new OpsError("STATE");
    }
    const plan = registry.get(pid);
    if (plan === null) {
      throw new OpsError("NOT_FOUND");
    }
    if (planStatus(plan) === "complete") {
      throw new OpsError("CONFLICT");
    }
    if (amount > state.budget) {
      throw new OpsError("BUDGET");
    }
    let applied = effectiveGain(amount, plan.sector);
    const remaining = plan.cost - plan.progress;
    if (applied > remaining) {
      applied = remaining;
    }
    journal.record({
      pid, progressBefore: plan.progress, spentBefore: plan.spent,
      budgetBefore: state.budget, turnBefore: state.turn, amount,
    });
    plan.progress += applied;
    plan.spent += amount;
    state.budget -= amount;
    state.turn += 1;
    return `ACT id=${pid} turn=${state.turn} progress=${plan.progress} ` +
      `applied=${applied} budget=${state.budget} status=${planStatus(plan)}`;
  }

  function undo(steps) {
    if (!state.initialized) {
      throw new OpsError("STATE");
    }
    if (steps < 1 || steps > journal.depth()) {
      throw new OpsError("UNDO");
    }
    for (let index = 0; index < steps; index += 1) {
      const entry = journal.popLast();
      const plan = registry.get(entry.pid);
      plan.progress = entry.progressBefore;
      plan.spent = entry.spentBefore;
      state.budget = entry.budgetBefore;
      state.turn = entry.turnBefore;
    }
    return `UNDO steps=${steps} budget=${state.budget} ` +
      `turn=${state.turn} remaining=${journal.depth()}`;
  }

  function summary() {
    return [state.budget, state.target, state.turn, registry.size(), registry.completedCount()];
  }

  return { state, registry, journal, init, register, act, undo, summary };
}

module.exports = { OpsError, createEngine };
