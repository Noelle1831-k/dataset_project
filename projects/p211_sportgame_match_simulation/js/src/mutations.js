"use strict";

const prs = require("./parser");
const store = require("./store");
const history = require("./history");

const ACTION_BP = {
  ATTACK: [12000, 8000, 10],
  DEFEND: [8000, 12000, 4],
  PRESS: [10000, 10000, 8],
  REST: [6000, 9000, -14],
};
const WEATHER_BP = { CLEAR: 10000, RAIN: 9200, WIND: 9600 };
const VENUE_BP = { HOME: [10600, 9400], AWAY: [9400, 10600], NEUTRAL: [10000, 10000] };
const RNG_MOD = 2147483648;
const RNG_MUL = 1664525;
const RNG_ADD = 1013904223;

function initMatch(state, args) {
  if (args.length !== 6) {
    return "INIT";
  }
  const sport = prs.upper(args[0]);
  if (prs.SPORTS[sport] === undefined) {
    return "SPORT";
  }
  const home = args[1];
  const away = args[2];
  if (!prs.validName(home) || !prs.validName(away)) {
    return "NAME";
  }
  if (home === away) {
    return "TEAM";
  }
  const venue = prs.upper(args[3]);
  if (!prs.contains(prs.VENUES, venue)) {
    return "VENUE";
  }
  const weather = prs.upper(args[4]);
  if (!prs.contains(prs.WEATHERS, weather)) {
    return "WEATHER";
  }
  const ticks = prs.parseStrictInt(args[5], 1, 60);
  if (ticks === null) {
    return "TICKS";
  }
  const fresh = store.newState();
  fresh.ready = true;
  fresh.sport = sport;
  fresh.home = home;
  fresh.away = away;
  fresh.venue = venue;
  fresh.weather = weather;
  fresh.totalTicks = ticks;
  fresh.rng = (20261104 + home.length * 977 + away.length * 131 + ticks * 7) % RNG_MOD;
  store.replaceState(state, fresh);
  return null;
}

function signPlayer(state, args) {
  if (!state.ready) {
    return "NOINIT";
  }
  if (args.length !== 5) {
    return "ARGS";
  }
  const side = store.teamSide(state, args[0]);
  if (side === null) {
    return "TEAM";
  }
  const name = args[1];
  if (!prs.validName(name)) {
    return "NAME";
  }
  if (store.findPlayer(state, name) !== null) {
    return "DUP";
  }
  const attack = prs.parseStrictInt(args[2], 1, 99);
  const defense = prs.parseStrictInt(args[3], 1, 99);
  const stamina = prs.parseStrictInt(args[4], 0, 100);
  if (attack === null || defense === null || stamina === null) {
    return "ATTR";
  }
  if (store.roster(state, side).length >= prs.MAX_ROSTER) {
    return "FULL";
  }
  state.players.push({
    team: side, name: name, attack: attack,
    defense: defense, stamina: stamina, points: 0,
  });
  return null;
}

function driftMomentum(value) {
  if (value > 0) {
    return prs.clamp(value - 3, 0, 100);
  }
  if (value < 0) {
    return prs.clamp(value + 3, -100, 0);
  }
  return 0;
}

function drainSquad(state, side, cost) {
  const squad = store.roster(state, side);
  for (let index = 0; index < squad.length; index += 1) {
    squad[index].stamina = prs.clamp(squad[index].stamina - cost, 0, 100);
  }
}

function actTick(state, args, stack) {
  if (!state.ready) {
    return "NOINIT";
  }
  if (args.length !== 2) {
    return "ARGS";
  }
  const side = store.teamSide(state, args[0]);
  if (side === null) {
    return "TEAM";
  }
  const action = prs.upper(args[1]);
  if (!prs.contains(prs.ACTIONS, action)) {
    return "ACTION";
  }
  if (state.finished || state.tick >= state.totalTicks) {
    return "FINISHED";
  }
  const atkBp = ACTION_BP[action][0];
  const defBp = ACTION_BP[action][1];
  const cost = ACTION_BP[action][2];
  const weatherBp = WEATHER_BP[state.weather];
  const venuePair = VENUE_BP[state.venue];
  const venueBp = side === "HOME" ? venuePair[0] : venuePair[1];
  let scaledAtk = store.teamAttack(state, side) * atkBp / 10000;
  scaledAtk = Math.floor(scaledAtk) * weatherBp / 10000;
  scaledAtk = Math.floor(scaledAtk) * venueBp / 10000;
  const scaledDef = Math.floor(store.teamDefense(state, store.opponent(side)) * defBp / 10000);
  let momentumBp = state.momentum * 6;
  if (side === "AWAY") {
    momentumBp = -momentumBp;
  }
  let chance = 4500 + (Math.floor(scaledAtk) - scaledDef) * 12 + momentumBp;
  chance = prs.clamp(chance, 500, 9200);
  history.push(state, stack);
  state.rng = (state.rng * RNG_MUL + RNG_ADD) % RNG_MOD;
  const roll = state.rng % 10000;
  state.tick += 1;
  let gained = 0;
  let result = "MISS";
  if (roll < chance) {
    gained = store.sportPoints(state.sport, roll);
    state.score[side] += gained;
    const scorer = store.scoringPlayer(state, side, state.tick + state.score[side]);
    if (scorer !== null) {
      scorer.points += gained;
    }
    const swing = side === "HOME" ? 10 : -10;
    state.momentum = prs.clamp(state.momentum + swing, -100, 100);
    result = state.sport !== "BASKET" ? "GOAL" : "SCORE";
  } else {
    state.momentum = driftMomentum(state.momentum);
  }
  drainSquad(state, side, cost);
  const text = [store.sideName(state, side), action, result, gained].join(" ");
  state.events.push({ tick: state.tick, text: text });
  if (state.tick >= state.totalTicks) {
    state.finished = true;
  }
  return null;
}

module.exports = { initMatch, signPlayer, actTick, driftMomentum, drainSquad };
