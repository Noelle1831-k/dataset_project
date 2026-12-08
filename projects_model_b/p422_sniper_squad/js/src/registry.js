"use strict";
// Factory-backed indexed store with pure snapshot/restore state.

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function createRegistry() {
  const state = {
    initialized: false,
    budget: 0,
    snipers: {},
    missions: {},
  };

  function reset(budget) {
    state.initialized = true;
    state.budget = budget;
    state.snipers = {};
    state.missions = {};
  }

  return {
    reset,
    isOnline: () => state.initialized,
    budget: () => state.budget,
    setBudget: (value) => { state.budget = value; },
    addBudget: (delta) => { state.budget += delta; },
    addSniper: (sniper) => { state.snipers[sniper.id] = sniper; },
    addMission: (mission) => { state.missions[mission.id] = mission; },
    sniper: (id) => state.snipers[id],
    mission: (id) => state.missions[id],
    sniperList: () => Object.values(state.snipers),
    missionList: () => Object.values(state.missions),
    sniperCount: () => Object.keys(state.snipers).length,
    missionCount: () => Object.keys(state.missions).length,
    snapshot: () => clone(state),
    restore: (snapshot) => {
      state.initialized = snapshot.initialized;
      state.budget = snapshot.budget;
      state.snipers = clone(snapshot.snipers);
      state.missions = clone(snapshot.missions);
    },
    tally: () => {
      const missions = Object.values(state.missions);
      return {
        cleared: missions.filter((item) => item.status === "CLEARED").length,
        failed: missions.filter((item) => item.status === "FAILED").length,
      };
    },
  };
}

module.exports = { createRegistry };
