"use strict";

const MAX_TEAMS = 64;
const MAX_PLAYERS = 512;
const MAX_OPS = 2048;

class Team {
  constructor(teamId, name, market) {
    this.teamId = teamId;
    this.name = name;
    this.market = market;
    this.fanbase = market * 1000;
    this.played = 0;
    this.won = 0;
    this.drawn = 0;
    this.lost = 0;
    this.gf = 0;
    this.ga = 0;
    this.points = 0;
  }

  goalDiff() {
    return this.gf - this.ga;
  }
}

class Player {
  constructor(playerId, teamId, name, role, rating, salary) {
    this.playerId = playerId;
    this.teamId = teamId;
    this.name = name;
    this.role = role;
    this.rating = rating;
    this.salary = salary;
  }
}

class State {
  constructor() {
    this.budget = 0;
    this.baseBudget = 0;
    this.wageCap = 0;
    this.wageBill = 0;
    this.revenue = 0;
    this.goals = 0;
    this.matches = 0;
    this.initialized = false;
    this.teams = new Map();
    this.players = new Map();
  }
}

function resetRuntime(state) {
  state.wageBill = 0;
  state.revenue = 0;
  state.goals = 0;
  state.matches = 0;
  state.teams.clear();
  state.players.clear();
}

function getTeam(state, teamId) {
  return state.teams.get(teamId);
}

function getPlayer(state, playerId) {
  return state.players.get(playerId);
}

module.exports = { MAX_TEAMS, MAX_PLAYERS, MAX_OPS, Team, Player, State, resetRuntime, getTeam, getPlayer };
