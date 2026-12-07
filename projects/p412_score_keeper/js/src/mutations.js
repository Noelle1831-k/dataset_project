"use strict";

const parser = require("./parser");
const store = require("./store");

function handleInit(state, args) {
  if (args.length !== 3) {
    return ["ERR INIT_ARGS"];
  }
  if (state.active) {
    return ["ERR STATE"];
  }
  const home = args[0];
  const away = args[1];
  const period = parser.parseBounded(args[2], 1, 100000);
  if (!parser.validName(home) || !parser.validName(away) || period === null) {
    return ["ERR INIT_RANGE"];
  }
  if (parser.sameName(home, away)) {
    return ["ERR INIT_RANGE"];
  }
  store.activate(state, home, away, period);
  return ["OK MATCH home=" + home + " away=" + away + " period=" + period];
}

function parseSide(text) {
  const folded = text.toUpperCase();
  if (folded === "HOME") {
    return store.HOME;
  }
  if (folded === "AWAY") {
    return store.AWAY;
  }
  return -1;
}

function handleTeam(state, args) {
  if (args.length < 2) {
    return ["ERR TEAM_ARGS"];
  }
  if (!state.active) {
    return ["ERR STATE"];
  }
  const side = parseSide(args[0]);
  if (side < 0) {
    return ["ERR TEAM_ARGS"];
  }
  const name = args[1];
  if (!parser.validName(name)) {
    return ["ERR TEAM_RANGE"];
  }
  const other = store.teamName(state, 1 - side);
  if (parser.sameName(name, other)) {
    return ["ERR TEAM_DUP"];
  }
  store.renameTeam(state, side, name);
  const label = side === store.HOME ? "HOME" : "AWAY";
  return ["OK TEAM side=" + label + " name=" + name];
}

function handleScore(state, args) {
  if (args.length < 3) {
    return ["ERR SCORE_ARGS"];
  }
  if (!state.active) {
    return ["ERR STATE"];
  }
  const side = store.sideForName(state, args[0]);
  if (side < 0) {
    return ["ERR SCORE_TEAM"];
  }
  const points = parser.parseBounded(args[1], 0, 1000);
  if (points === null) {
    return ["ERR SCORE_POINTS"];
  }
  const tick = parser.parseBounded(args[2], 0, state.period);
  if (tick === null || tick <= state.tick) {
    return ["ERR SCORE_TICK"];
  }
  const event = store.appendEvent(state, side, points, tick);
  const total = store.teamScore(state, side);
  return [
    "OK SCORE seq=" +
      event.seq +
      " team=" +
      store.teamName(state, side) +
      " total=" +
      total +
      " tick=" +
      tick,
  ];
}

module.exports = { handleInit, handleTeam, handleScore, parseSide };
