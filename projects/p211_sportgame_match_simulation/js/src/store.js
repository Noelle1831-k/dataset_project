"use strict";

const prs = require("./parser");

function newState() {
  return {
    ready: false,
    sport: "",
    home: "",
    away: "",
    venue: "",
    weather: "",
    totalTicks: 0,
    tick: 0,
    score: { HOME: 0, AWAY: 0 },
    momentum: 0,
    players: [],
    events: [],
    rng: 20261104,
    finished: false,
  };
}

function replaceState(state, fresh) {
  const keys = Object.keys(state);
  for (let index = 0; index < keys.length; index += 1) {
    delete state[keys[index]];
  }
  const next = Object.keys(fresh);
  for (let index = 0; index < next.length; index += 1) {
    state[next[index]] = fresh[next[index]];
  }
}

function sideName(state, side) {
  if (side === "HOME") {
    return state.home;
  }
  return state.away;
}

function opponent(side) {
  if (side === "HOME") {
    return "AWAY";
  }
  return "HOME";
}

function teamSide(state, name) {
  if (!state.ready) {
    return null;
  }
  if (name === state.home) {
    return "HOME";
  }
  if (name === state.away) {
    return "AWAY";
  }
  return null;
}

function roster(state, side) {
  const squad = [];
  for (let index = 0; index < state.players.length; index += 1) {
    const player = state.players[index];
    if (player.team === side) {
      squad.push(player);
    }
  }
  return squad;
}

function findPlayer(state, name) {
  for (let index = 0; index < state.players.length; index += 1) {
    if (state.players[index].name === name) {
      return state.players[index];
    }
  }
  return null;
}

function effective(value, stamina) {
  return Math.floor((value * (60 + stamina)) / 100);
}

function teamAttack(state, side) {
  const squad = roster(state, side);
  if (squad.length === 0) {
    return 60;
  }
  let total = 0;
  for (let index = 0; index < squad.length; index += 1) {
    total += effective(squad[index].attack, squad[index].stamina);
  }
  return total;
}

function teamDefense(state, side) {
  const squad = roster(state, side);
  if (squad.length === 0) {
    return 60;
  }
  let total = 0;
  for (let index = 0; index < squad.length; index += 1) {
    total += effective(squad[index].defense, squad[index].stamina);
  }
  return total;
}

function scoringPlayer(state, side, index) {
  const squad = roster(state, side);
  if (squad.length === 0) {
    return null;
  }
  return squad[index % squad.length];
}

function sportPoints(sport, roll) {
  if (sport === "SOCCER" || sport === "HOCKEY") {
    return 1;
  }
  if (sport === "BASKET") {
    if (roll % 7 === 0) {
      return 3;
    }
    return 2;
  }
  return prs.clamp(roll % 4, 0, 3);
}

module.exports = {
  newState, replaceState, sideName, opponent, teamSide, roster, findPlayer,
  effective, teamAttack, teamDefense, scoringPlayer, sportPoints,
};
