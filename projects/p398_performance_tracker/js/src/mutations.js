"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function addAthlete(store, history, athleteId, name, speed, agility, accuracy) {
  if (store.count() >= storeModule.CAPACITY) {
    return "CAPACITY";
  }
  if (store.get(athleteId) !== null) {
    return "DUP";
  }
  const athlete = new storeModule.Athlete(athleteId, name, speed, agility, accuracy);
  if (!store.add(athlete)) {
    return "CAPACITY";
  }
  history.record("ADD", athleteId);
  return null;
}

function setMetric(store, history, athleteId, metric, value) {
  const athlete = store.get(athleteId);
  if (athlete === null) {
    return "NOTFOUND";
  }
  const oldValue = storeModule.metricValue(athlete, metric);
  store.setMetric(athleteId, metric, value);
  history.record("SET", athleteId, metric, oldValue);
  return null;
}

function deleteAthlete(store, history, athleteId) {
  const athlete = store.remove(athleteId);
  if (athlete === null) {
    return "NOTFOUND";
  }
  history.record("DEL", athleteId, null, null, athlete);
  return null;
}

function undoLast(store, history) {
  const action = history.pop();
  if (action === null) {
    return null;
  }
  if (action.kind === "ADD") {
    store.remove(action.athleteId);
  } else if (action.kind === "SET") {
    const athlete = store.get(action.athleteId);
    if (athlete !== null && action.metric !== parser.TOTAL) {
      store.setMetric(action.athleteId, action.metric, action.oldValue);
    }
  } else if (action.kind === "DEL") {
    store.restore(action.snapshot);
  }
  return { kind: action.kind, athleteId: action.athleteId };
}

module.exports = { addAthlete, setMetric, deleteAthlete, undoLast };
