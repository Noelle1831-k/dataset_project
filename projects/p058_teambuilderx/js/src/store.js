"use strict";

const { positionBonus } = require("./parser");

function createState() {
  return { teams: [], players: [] };
}

function findTeam(state, teamId) {
  for (let index = 0; index < state.teams.length; index += 1) {
    if (state.teams[index].id === teamId) {
      return state.teams[index];
    }
  }
  return null;
}

function findPlayer(state, playerId) {
  for (let index = 0; index < state.players.length; index += 1) {
    const player = state.players[index];
    if (player.active && player.id === playerId) {
      return player;
    }
  }
  return null;
}

function findPlayerAny(state, playerId) {
  for (let index = state.players.length - 1; index >= 0; index -= 1) {
    if (state.players[index].id === playerId) {
      return state.players[index];
    }
  }
  return null;
}

function activeRoster(state, team) {
  const roster = [];
  for (const player of state.players) {
    if (player.active && player.teamId === team.id) {
      roster.push(player);
    }
  }
  return roster;
}

function teamPower(state, team) {
  let total = 0;
  for (const player of activeRoster(state, team)) {
    total += player.rating + positionBonus(player.position);
  }
  return total;
}

function teamPoints(team) {
  return team.wins * 3 + team.draws;
}

function newTeam(teamId, name, sport, budget) {
  return {
    id: teamId,
    name: name,
    sport: sport,
    budget: budget,
    wins: 0,
    draws: 0,
    losses: 0,
    gf: 0,
    ga: 0,
    playerCount: 0,
  };
}

function newPlayer(playerId, name, teamId, position, salary, rating) {
  return {
    id: playerId,
    name: name,
    teamId: teamId,
    position: position,
    salary: salary,
    rating: rating,
    training: 0,
    apps: 0,
    active: true,
  };
}

function cloneTeam(team) {
  return { ...team };
}

function clonePlayer(player) {
  return { ...player };
}

function removeTeam(state, teamId) {
  for (let index = 0; index < state.teams.length; index += 1) {
    if (state.teams[index].id === teamId) {
      state.teams.splice(index, 1);
      return true;
    }
  }
  return false;
}

module.exports = {
  createState,
  findTeam,
  findPlayer,
  findPlayerAny,
  activeRoster,
  teamPower,
  teamPoints,
  newTeam,
  newPlayer,
  cloneTeam,
  clonePlayer,
  removeTeam,
};
