"use strict";

const parser = require("./parser");
const store = require("./store");

function queryTeamScore(state, name) {
  const side = store.sideForName(state, name);
  if (side < 0) {
    return ["ERR QUERY_TEAM"];
  }
  const total = store.teamScore(state, side);
  const count = store.teamEvents(state, side);
  return ["OK QUERY team=" + store.teamName(state, side) + " score=" + total + " events=" + count];
}

function queryLast(state) {
  const event = store.lastEvent(state);
  if (event === null) {
    return ["OK QUERY none"];
  }
  return [
    "OK QUERY team=" +
      store.teamName(state, event.side) +
      " points=" +
      event.points +
      " tick=" +
      event.tick +
      " seq=" +
      event.seq,
  ];
}

function queryRange(state, args) {
  if (args.length < 3) {
    return ["ERR QUERY_ARGS"];
  }
  const low = parser.parseBounded(args[1], 0, state.period);
  const high = parser.parseBounded(args[2], 0, state.period);
  if (low === null || high === null || low > high) {
    return ["ERR QUERY_RANGE"];
  }
  const hits = [];
  let total = 0;
  for (const event of state.events) {
    if (event.tick < low || event.tick > high) {
      continue;
    }
    hits.push(event);
    total += event.points;
  }
  const lines = ["OK QUERY n=" + hits.length + " pts=" + total];
  for (const event of hits) {
    lines.push("EV " + event.seq + " " + store.teamName(state, event.side) + " " + event.points + " " + event.tick);
  }
  return lines;
}

function queryTotal(state) {
  const home = store.teamScore(state, store.HOME);
  const away = store.teamScore(state, store.AWAY);
  return ["OK QUERY home=" + home + " away=" + away + " diff=" + (home - away)];
}

function handleQuery(state, args) {
  if (!state.active) {
    return ["ERR STATE"];
  }
  if (args.length < 2) {
    return ["ERR QUERY_ARGS"];
  }
  const what = args[1].toUpperCase();
  const rest = args.slice(2);
  if (what === "SCORE") {
    if (rest.length !== 1) {
      return ["ERR QUERY_ARGS"];
    }
    return queryTeamScore(state, rest[0]);
  }
  if (what === "LAST") {
    if (rest.length !== 0) {
      return ["ERR QUERY_ARGS"];
    }
    return queryLast(state);
  }
  if (what === "RANGE") {
    return queryRange(state, args);
  }
  if (what === "TOTAL") {
    if (rest.length !== 0) {
      return ["ERR QUERY_ARGS"];
    }
    return queryTotal(state);
  }
  return ["ERR QUERY_ARGS"];
}

module.exports = { handleQuery, queryTeamScore, queryLast, queryRange, queryTotal };
