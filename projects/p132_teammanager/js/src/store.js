"use strict";

const ROLE_WEIGHTS = { gk: 1, def: 2, mid: 3, fwd: 4 };

function newState(budget, rosterLimit) {
  return {
    budget: budget,
    rosterLimit: rosterLimit,
    tick: 0,
    points: 0,
    wins: 0,
    draws: 0,
    losses: 0,
    matches: 0,
    players: [],
  };
}

function findPlayer(state, pid) {
  for (const player of state.players) {
    if (player.id === pid) {
      return player;
    }
  }
  return null;
}

function makePlayer(pid, role, skill, salary) {
  return { id: pid, role: role, skill: skill, fatigue: 0, salary: salary };
}

function roleWeight(role) {
  const weight = ROLE_WEIGHTS[role];
  if (weight === undefined) {
    return 1;
  }
  return weight;
}

function playerPower(player) {
  const fresh = 100 - player.fatigue;
  return Math.floor((player.skill * roleWeight(player.role) * fresh) / 100);
}

function teamPower(state) {
  let total = 0;
  for (const player of state.players) {
    total += playerPower(player);
  }
  return total;
}

function roleCount(state, role) {
  let count = 0;
  for (const player of state.players) {
    if (player.role === role) {
      count += 1;
    }
  }
  return count;
}

function cloneState(state) {
  const players = [];
  for (const player of state.players) {
    players.push({
      id: player.id,
      role: player.role,
      skill: player.skill,
      fatigue: player.fatigue,
      salary: player.salary,
    });
  }
  const copy = {
    budget: state.budget,
    rosterLimit: state.rosterLimit,
    tick: state.tick,
    points: state.points,
    wins: state.wins,
    draws: state.draws,
    losses: state.losses,
    matches: state.matches,
    players: players,
  };
  return copy;
}

module.exports = {
  ROLE_WEIGHTS,
  newState,
  findPlayer,
  makePlayer,
  roleWeight,
  playerPower,
  teamPower,
  roleCount,
  cloneState,
};
