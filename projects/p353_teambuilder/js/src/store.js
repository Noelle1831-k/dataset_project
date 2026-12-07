"use strict";

const CAPACITY = 32;
const MAX_BUDGET = 1000000;

function makeState() {
  return { budget: 0, tick: 0, roster: [], matches: [], log: [], history: [] };
}

function resetState(state, budget) {
  state.budget = budget;
  state.tick = 0;
  state.roster = [];
  state.matches = [];
  state.log = [];
  state.history = [];
  return state;
}

function makeAthlete(aid, name, role, cost, skill) {
  return { id: aid, name: name, role: role, cost: cost, skill: skill, matches: 0 };
}

function findAthlete(state, aid) {
  for (let index = 0; index < state.roster.length; index += 1) {
    if (state.roster[index].id === aid) {
      return state.roster[index];
    }
  }
  return null;
}

function addAthlete(state, athlete) {
  if (state.roster.length >= CAPACITY) {
    return false;
  }
  state.roster.push(athlete);
  return true;
}

function removeAthlete(state, aid) {
  let index = 0;
  while (index < state.roster.length) {
    if (state.roster[index].id === aid) {
      return state.roster.splice(index, 1)[0];
    }
    index += 1;
  }
  return null;
}

function rosterCount(state) {
  return state.roster.length;
}

function totalSkill(state) {
  let total = 0;
  for (const athlete of state.roster) {
    total += athlete.skill;
  }
  return total;
}

function totalSpent(state) {
  let spent = 0;
  for (const athlete of state.roster) {
    spent += athlete.cost;
  }
  return spent;
}

function cloneRoster(state) {
  return state.roster.map((athlete) => Object.assign({}, athlete));
}

function cloneMatches(state) {
  return state.matches.map((entry) => entry.slice());
}

function hasRole(state, role) {
  return role === "FWD" || role === "MID" || role === "DEF" || role === "GK";
}

module.exports = {
  CAPACITY,
  MAX_BUDGET,
  makeState,
  resetState,
  makeAthlete,
  findAthlete,
  addAthlete,
  removeAthlete,
  rosterCount,
  totalSkill,
  totalSpent,
  cloneRoster,
  cloneMatches,
  hasRole,
};
