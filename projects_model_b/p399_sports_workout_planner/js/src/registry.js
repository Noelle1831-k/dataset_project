"use strict";

function createRegistry() {
  const plans = new Map();

  function add(plan) {
    if (plans.has(plan.planId)) {
      return false;
    }
    plans.set(plan.planId, plan);
    return true;
  }

  function get(planId) {
    return plans.get(planId);
  }

  function remove(planId) {
    const plan = plans.get(planId);
    if (plan === undefined) {
      return undefined;
    }
    plans.delete(planId);
    return plan;
  }

  function allPlans() {
    return Array.from(plans.values());
  }

  function bySport(sport) {
    return allPlans().filter((plan) => plan.sport === sport);
  }

  function count() {
    return plans.size;
  }

  function clear() {
    plans.clear();
  }

  return { add, get, remove, allPlans, bySport, count, clear };
}

function describeRegistry(registry) {
  const sports = {};
  for (const plan of registry.allPlans()) {
    sports[plan.sport] = (sports[plan.sport] || 0) + 1;
  }
  return { plans: registry.count(), sports };
}

module.exports = { createRegistry, describeRegistry };
