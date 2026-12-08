/** Indexed repository factory with global plan identifier issuance. */
"use strict";

const { PENDING, COMPLETED } = require("./domain");

function createRegistry() {
  const athletes = new Map();
  const plans = new Map();
  const maxPlans = 512;
  let nextPlan = 1;

  function addAthlete(athlete) {
    if (athletes.has(athlete.athleteId)) {
      return false;
    }
    athletes.set(athlete.athleteId, athlete);
    return true;
  }

  function getAthlete(athleteId) {
    return athletes.get(athleteId);
  }

  function issuePlanId() {
    if (plans.size >= maxPlans) {
      return null;
    }
    const planId = "P" + String(nextPlan).padStart(4, "0");
    nextPlan += 1;
    return planId;
  }

  function addPlan(plan) {
    plans.set(plan.planId, plan);
  }

  function getPlan(planId) {
    return plans.get(planId);
  }

  function pendingCount(athleteId) {
    let count = 0;
    for (const plan of plans.values()) {
      if (plan.athleteId === athleteId && plan.status === PENDING) {
        count += 1;
      }
    }
    return count;
  }

  function completedPlans(athleteId) {
    const rows = [];
    for (const plan of plans.values()) {
      if (plan.athleteId === athleteId && plan.status === COMPLETED) {
        rows.push(plan);
      }
    }
    return rows;
  }

  function allAthletes() {
    return Array.from(athletes.values());
  }

  function planCount() {
    return plans.size;
  }

  return {
    addAthlete, getAthlete, issuePlanId, addPlan, getPlan,
    pendingCount, completedPlans, allAthletes, planCount,
  };
}

module.exports = { createRegistry };
