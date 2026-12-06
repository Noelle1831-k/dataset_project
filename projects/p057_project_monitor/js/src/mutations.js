"use strict";

const history = require("./history");
const query = require("./query");
const store = require("./store");

function addProject(state, id, cost, deadline, priority) {
  if (!state.initialized) {
    return "ERR STATE";
  }
  if (state.find(id) !== null) {
    return "ERR DUP";
  }
  if (!state.slotsFree()) {
    return "ERR RANGE";
  }
  if (state.budgetUsed + cost > state.orgBudget) {
    return "ERR BUDGET";
  }
  history.push(state);
  state.projects.push(store.makeProject(id, cost, deadline, priority));
  state.budgetUsed += cost;
  return null;
}

function allocProject(state, id, units) {
  const proj = state.find(id);
  if (proj === null) {
    return "ERR NOENT";
  }
  if (proj.status === store.STATUS_DONE) {
    return "ERR LOCKED";
  }
  history.push(state);
  proj.units = units;
  return null;
}

function dropProject(state, id) {
  const proj = state.find(id);
  if (proj === null) {
    return "ERR NOENT";
  }
  history.push(state);
  proj.active = false;
  state.budgetUsed -= proj.cost;
  if (state.budgetUsed < 0) {
    state.budgetUsed = 0;
  }
  return null;
}

function advanceTicks(state, steps) {
  history.push(state);
  let step = 0;
  while (step < steps) {
    state.tick += 1;
    step += 1;
    for (let i = 0; i < state.projects.length; i += 1) {
      const proj = state.projects[i];
      if (!proj.active) {
        continue;
      }
      if (proj.status === store.STATUS_DONE) {
        continue;
      }
      proj.progress += proj.units * store.PROGRESS_PER_UNIT;
      if (proj.progress > store.PROGRESS_MAX) {
        proj.progress = store.PROGRESS_MAX;
      }
      proj.spent += proj.units * store.SPEND_PER_UNIT;
      if (proj.spent > proj.cost) {
        proj.spent = proj.cost;
      }
      proj.status = query.statusOf(proj, state.tick);
    }
  }
  return null;
}

module.exports = {
  addProject: addProject,
  allocProject: allocProject,
  dropProject: dropProject,
  advanceTicks: advanceTicks
};
