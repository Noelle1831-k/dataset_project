"use strict";

const { ProtocolError } = require("./lexer");

const ROLES = ["GK", "DEF", "MID", "FWD"];
const TACTICS = ["ATTACK", "BALANCED", "DEFEND"];
const SORTS = ["id", "rating", "wage", "form"];
const ORDERS = ["asc", "desc"];
const SCOPES = ["summary", "squad", "leaders"];

function createState() {
  return {
    initialized: false,
    budget: 0,
    wageCap: 0,
    players: new Map(),
    tick: 0,
    points: 0,
    wins: 0,
    draws: 0,
    losses: 0,
  };
}

function resetState(state, budget, wageCap) {
  state.initialized = true;
  state.budget = budget;
  state.wageCap = wageCap;
  state.players = new Map();
  state.tick = 0;
  state.points = 0;
  state.wins = 0;
  state.draws = 0;
  state.losses = 0;
}

function clonePlayer(player) {
  return {
    id: player.id,
    role: player.role,
    rating: player.rating,
    wage: player.wage,
    form: player.form,
    trainings: player.trainings,
  };
}

function cloneState(state) {
  const copy = createState();
  copy.initialized = state.initialized;
  copy.budget = state.budget;
  copy.wageCap = state.wageCap;
  for (const [key, player] of state.players.entries()) {
    copy.players.set(key, clonePlayer(player));
  }
  copy.tick = state.tick;
  copy.points = state.points;
  copy.wins = state.wins;
  copy.draws = state.draws;
  copy.losses = state.losses;
  return copy;
}

function requireRange(value, low, high) {
  if (value === null || value === undefined || value < low || value > high) {
    throw new ProtocolError("BAD_ARG");
  }
  return value;
}

function requireChoice(value, choices) {
  if (typeof value !== "string") {
    throw new ProtocolError("BAD_ARG");
  }
  const chosen = value.toUpperCase();
  if (!choices.includes(chosen)) {
    throw new ProtocolError("BAD_ARG");
  }
  return chosen;
}

function makePlayer(id, role, rating, wage, form) {
  if (!id || id.length > 16) {
    throw new ProtocolError("BAD_ARG");
  }
  return { id, role, rating, wage, form, trainings: 0 };
}

function matchOutcome(margin) {
  if (margin >= 8) {
    return { result: "WIN", reward: 3000, points: 3 };
  }
  if (margin >= -8) {
    return { result: "DRAW", reward: 1000, points: 1 };
  }
  return { result: "LOSS", reward: 0, points: 0 };
}

module.exports = {
  ROLES, TACTICS, SORTS, ORDERS, SCOPES,
  createState, resetState, cloneState, requireRange, requireChoice,
  makePlayer, matchOutcome,
};
