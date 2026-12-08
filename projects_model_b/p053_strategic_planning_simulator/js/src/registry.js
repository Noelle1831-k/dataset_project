"use strict";

const { STATUS_COMPLETE, planStatus } = require("./domain");

function createRegistry() {
  const plans = Object.create(null);

  function add(plan) {
    plans[plan.pid] = plan;
  }

  function get(pid) {
    return Object.prototype.hasOwnProperty.call(plans, pid) ? plans[pid] : null;
  }

  function contains(pid) {
    return Object.prototype.hasOwnProperty.call(plans, pid);
  }

  function size() {
    return Object.keys(plans).length;
  }

  function ordered() {
    return Object.keys(plans).sort().map((pid) => plans[pid]);
  }

  function completedCount() {
    return Object.values(plans).filter((plan) => planStatus(plan) === STATUS_COMPLETE).length;
  }

  function totalSpent() {
    return Object.values(plans).reduce((total, plan) => total + plan.spent, 0);
  }

  return { add, get, contains, size, ordered, completedCount, totalSpent };
}

module.exports = { createRegistry };
