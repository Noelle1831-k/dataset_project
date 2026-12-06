"use strict";

const { MAX_PLAYERS, MAX_TEAMS, Player, Team } = require("./store");

function changeFanbase(team, delta) {
  const next = team.fanbase + delta;
  team.fanbase = next > 0 ? next : 0;
}

function createTeam(state, teamId, name, market) {
  if (!state.initialized) {
    return "NO_INIT";
  }
  if (state.teams.has(teamId)) {
    return "EXISTS";
  }
  if (state.teams.size >= MAX_TEAMS) {
    return "LIMIT";
  }
  state.teams.set(teamId, new Team(teamId, name, market));
  return null;
}

function signPlayer(state, playerId, teamId, name, role, rating, salary) {
  if (!state.initialized) {
    return "NO_INIT";
  }
  if (state.players.has(playerId)) {
    return "EXISTS";
  }
  if (!state.teams.has(teamId)) {
    return "NOT_FOUND";
  }
  if (state.players.size >= MAX_PLAYERS) {
    return "LIMIT";
  }
  if (salary > state.budget) {
    return "BUDGET";
  }
  if (state.wageBill + salary > state.wageCap) {
    return "WAGE_CAP";
  }
  state.budget -= salary;
  state.wageBill += salary;
  state.players.set(playerId, new Player(playerId, teamId, name, role, rating, salary));
  return null;
}

function recordMatch(state, homeId, awayId, homeGoals, awayGoals) {
  if (!state.initialized) {
    return "NO_INIT";
  }
  const home = state.teams.get(homeId);
  if (!home) {
    return "NOT_FOUND";
  }
  const away = state.teams.get(awayId);
  if (!away) {
    return "NOT_FOUND";
  }
  if (homeId === awayId) {
    return "SELF_MATCH";
  }
  let revenue = home.market * 1500 + home.fanbase * 3 + (homeGoals + awayGoals) * 200;
  if (homeGoals > awayGoals) {
    revenue += 800;
    changeFanbase(home, home.market * 50 + homeGoals * 20);
    changeFanbase(away, -away.market * 10);
  } else if (homeGoals === awayGoals) {
    revenue += 300;
    changeFanbase(home, home.market * 10);
    changeFanbase(away, away.market * 10);
  } else {
    changeFanbase(home, -home.market * 20);
    changeFanbase(away, away.market * 30 + awayGoals * 10);
  }
  home.played += 1;
  away.played += 1;
  home.gf += homeGoals;
  home.ga += awayGoals;
  away.gf += awayGoals;
  away.ga += homeGoals;
  state.goals += homeGoals + awayGoals;
  if (homeGoals > awayGoals) {
    home.won += 1;
    away.lost += 1;
    home.points += 3;
  } else if (homeGoals === awayGoals) {
    home.drawn += 1;
    away.drawn += 1;
    home.points += 1;
    away.points += 1;
  } else {
    home.lost += 1;
    away.won += 1;
    away.points += 3;
  }
  state.matches += 1;
  state.revenue += revenue;
  state.budget += revenue;
  return null;
}

function updatePlayer(state, playerId, rating, salary) {
  if (!state.initialized) {
    return "NO_INIT";
  }
  const player = state.players.get(playerId);
  if (!player) {
    return "NOT_FOUND";
  }
  const delta = salary - player.salary;
  if (delta > state.budget) {
    return "BUDGET";
  }
  const nextBill = state.wageBill - player.salary + salary;
  if (nextBill > state.wageCap) {
    return "WAGE_CAP";
  }
  state.budget -= delta;
  state.wageBill = nextBill;
  player.rating = rating;
  player.salary = salary;
  return null;
}

function releasePlayer(state, playerId) {
  if (!state.initialized) {
    return "NO_INIT";
  }
  const player = state.players.get(playerId);
  if (!player) {
    return "NOT_FOUND";
  }
  state.players.delete(playerId);
  state.budget += player.salary;
  state.wageBill -= player.salary;
  return null;
}

function applyOp(state, op) {
  if (!op) {
    return "ARG";
  }
  if (op[0] === "TEAM") {
    return createTeam(state, op[1], op[2], op[3]);
  }
  if (op[0] === "SIGN") {
    return signPlayer(state, op[1], op[2], op[3], op[4], op[5], op[6]);
  }
  if (op[0] === "MATCH") {
    return recordMatch(state, op[1], op[2], op[3], op[4]);
  }
  if (op[0] === "UPDATE") {
    return updatePlayer(state, op[1], op[2], op[3]);
  }
  if (op[0] === "RELEASE") {
    return releasePlayer(state, op[1]);
  }
  return "ARG";
}

module.exports = { changeFanbase, createTeam, signPlayer, recordMatch, updatePlayer, releasePlayer, applyOp };
