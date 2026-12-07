"use strict";

const { cloneTeam } = require("./domain");

function createRegistry() {
  const teams = new Map();
  let gamesTotal = 0;

  function add(team) {
    if (teams.has(team.teamId)) return false;
    teams.set(team.teamId, team);
    return true;
  }

  function get(teamId) {
    return teams.get(teamId);
  }

  function allTeams() {
    return Array.from(teams.keys()).sort().map((key) => teams.get(key));
  }

  function count() {
    return teams.size;
  }

  function snapshot() {
    const copy = new Map();
    for (const [key, team] of teams.entries()) copy.set(key, cloneTeam(team));
    return copy;
  }

  function restore(saved) {
    teams.clear();
    for (const [key, team] of saved.entries()) teams.set(key, cloneTeam(team));
    recount();
  }

  function recount() {
    gamesTotal = 0;
    for (const team of teams.values()) gamesTotal += team.games.length;
    return gamesTotal;
  }

  function totalGames() {
    return gamesTotal;
  }

  return { add, get, allTeams, count, snapshot, restore, recount, totalGames };
}

module.exports = { createRegistry };
