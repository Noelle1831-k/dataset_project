"use strict";

const store = require("./store");

function statusOf(proj, tick) {
  if (proj.progress >= store.PROGRESS_MAX) {
    return store.STATUS_DONE;
  }
  if (tick > proj.deadline) {
    return store.STATUS_LATE;
  }
  return store.STATUS_ACTIVE;
}

function statusName(code) {
  if (code < 0 || code >= store.STATUS_NAMES.length) {
    return store.STATUS_NAMES[store.STATUS_ACTIVE];
  }
  return store.STATUS_NAMES[code];
}

function liveProjects(state) {
  const rows = [];
  for (let i = 0; i < state.projects.length; i += 1) {
    if (state.projects[i].active) {
      rows.push(state.projects[i]);
    }
  }
  return rows;
}

function statusCounts(state) {
  const counts = [0, 0, 0];
  for (let i = 0; i < state.projects.length; i += 1) {
    const proj = state.projects[i];
    if (!proj.active) {
      continue;
    }
    let code = proj.status;
    if (code < 0 || code > 2) {
      code = store.STATUS_ACTIVE;
    }
    counts[code] += 1;
  }
  return counts;
}

function progressTotal(state) {
  let total = 0;
  for (let i = 0; i < state.projects.length; i += 1) {
    if (state.projects[i].active) {
      total += state.projects[i].progress;
    }
  }
  return total;
}

function spentTotal(state) {
  let total = 0;
  for (let i = 0; i < state.projects.length; i += 1) {
    if (state.projects[i].active) {
      total += state.projects[i].spent;
    }
  }
  return total;
}

function budgetLeft(state) {
  const remaining = state.orgBudget - state.budgetUsed;
  return remaining < 0 ? 0 : remaining;
}

module.exports = {
  statusOf: statusOf,
  statusName: statusName,
  liveProjects: liveProjects,
  statusCounts: statusCounts,
  progressTotal: progressTotal,
  spentTotal: spentTotal,
  budgetLeft: budgetLeft
};
