"use strict";

const { MAX_TEAMS } = require("./domain");

function compareNames(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRepository() {
  const teams = new Map();

  function add(team) {
    if (teams.has(team.team)) {
      return "DOMAIN";
    }
    if (teams.size >= MAX_TEAMS) {
      return "LIMIT";
    }
    teams.set(team.team, team);
    return null;
  }

  function get(teamId) {
    return teams.get(teamId);
  }

  function contains(teamId) {
    return teams.has(teamId);
  }

  function allTeams() {
    const keys = Array.from(teams.keys()).sort(compareNames);
    return keys.map((key) => teams.get(key));
  }

  function count() {
    return teams.size;
  }

  function updatesTotal() {
    let total = 0;
    for (const team of teams.values()) {
      total += team.updates;
    }
    return total;
  }

  function restore(snapshot) {
    const team = teams.get(snapshot.team);
    if (team === undefined) {
      return false;
    }
    team.score = snapshot.score;
    team.ticks = snapshot.ticks;
    team.updates = snapshot.updates;
    return true;
  }

  return { add, get, contains, allTeams, count, updatesTotal, restore };
}

module.exports = { createRepository, compareNames };
