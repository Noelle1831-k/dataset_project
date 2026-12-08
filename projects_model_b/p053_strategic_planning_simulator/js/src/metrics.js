"use strict";

const { gradeFor, planStatus, ratioBp, scorePlan } = require("./domain");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let rank = Math.floor((percent * ordered.length + 99) / 100);
  if (rank < 1) {
    rank = 1;
  }
  return ordered[rank - 1];
}

function scoreRollup(plans) {
  const values = plans.map((plan) => scorePlan(plan));
  if (values.length === 0) {
    return [0, 0, 0];
  }
  const total = values.reduce((accumulator, value) => accumulator + value, 0);
  return [Math.floor(total / values.length), median(values), percentile(values, 90)];
}

function renderScore(plan) {
  const score = scorePlan(plan);
  return `SCORE id=${plan.pid} score=${score} grade=${gradeFor(score)} ` +
    `status=${planStatus(plan)} ratio_bp=${ratioBp(plan)}`;
}

function renderState(plan) {
  return `PLAN id=${plan.pid} sector=${plan.sector} priority=${plan.priority} ` +
    `cost=${plan.cost} progress=${plan.progress} spent=${plan.spent} ` +
    `status=${planStatus(plan)}`;
}

module.exports = { median, percentile, scoreRollup, renderScore, renderState };
