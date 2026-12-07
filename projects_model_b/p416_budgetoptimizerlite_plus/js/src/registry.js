// Closure-backed indexed repository with deterministic id ordering.
const { clonePlan } = require("./domain");

function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function createRegistry() {
  const plans = new Map();
  let nextSeq = 1;

  function add(plan) {
    if (plans.has(plan.id)) return false;
    plans.set(plan.id, plan);
    return true;
  }

  function get(planId) {
    return plans.get(planId);
  }

  function remove(planId) {
    return plans.delete(planId);
  }

  function allPlans() {
    return Array.from(plans.values()).sort(compareId);
  }

  function count() {
    return plans.size;
  }

  function recordCount() {
    let total = 0;
    for (const plan of plans.values()) total += plan.records.length;
    return total;
  }

  function takeSequence() {
    const current = nextSeq;
    nextSeq += 1;
    return current;
  }

  function snapshot() {
    const copied = new Map();
    for (const [id, plan] of plans.entries()) copied.set(id, clonePlan(plan));
    return { plans: copied, nextSeq };
  }

  function restore(state) {
    plans.clear();
    for (const [id, plan] of state.plans.entries()) plans.set(id, clonePlan(plan));
    nextSeq = state.nextSeq;
  }

  return { add, get, remove, allPlans, count, recordCount, takeSequence, snapshot, restore };
}

module.exports = { createRegistry, compareId };
