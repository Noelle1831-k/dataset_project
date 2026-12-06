"use strict";

// Command router and stdin/stdout execution loop for the transport engine.

const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");
const { History } = require("./history");

function handlePlan(store, args) {
  if (args.length !== 4) {
    return "ERR ARG_COUNT";
  }
  if (!parser.validId(args[0]) || !parser.validId(args[1])) {
    return "ERR BAD_ID";
  }
  const criterion = args[2];
  if (query.CRITERIA.indexOf(criterion) < 0) {
    return "ERR BAD_METRIC";
  }
  const hops = parser.parseInteger(args[3]);
  if (hops === null) {
    return "ERR BAD_INT";
  }
  if (!parser.intInRange(hops, 0, parser.MAX_HOPS)) {
    return "ERR RANGE";
  }
  if (!store.hasStop(args[0]) || !store.hasStop(args[1])) {
    return "ERR NO_STOP";
  }
  const state = query.planJourney(store, args[0], args[1], criterion, hops);
  if (state === null) {
    return "ERR NO_PATH";
  }
  const totals = state.totals;
  const joined = state.path.length > 0 ? state.path.join("+") : "-";
  return "PATH " + totals[0] + " " + totals[1] + " " + totals[2] + " "
    + totals[3] + " " + joined;
}

function handleQuery(store, args) {
  if (args.length !== 2) {
    return "ERR ARG_COUNT";
  }
  if (!parser.validId(args[0])) {
    return "ERR BAD_ID";
  }
  const bound = parser.parseInteger(args[1]);
  if (bound === null) {
    return "ERR BAD_INT";
  }
  if (!parser.intInRange(bound, 0, parser.MAX_MINUTES)) {
    return "ERR RANGE";
  }
  if (!store.hasStop(args[0])) {
    return "ERR NO_STOP";
  }
  const rows = query.departures(store, args[0], bound);
  if (rows.length === 0) {
    return "NONE";
  }
  const lines = [];
  for (const row of rows) {
    lines.push("ROUTE " + row[2] + " " + row[3] + " " + row[0] + " " + row[1] + " " + row[4]);
  }
  return lines.join("\n");
}

function handleRank(store, args) {
  if (args.length !== 2) {
    return "ERR ARG_COUNT";
  }
  const k = parser.parseInteger(args[0]);
  if (k === null) {
    return "ERR BAD_INT";
  }
  if (!parser.intInRange(k, 1, 100000)) {
    return "ERR RANGE";
  }
  if (ranking.METRICS.indexOf(args[1]) < 0) {
    return "ERR BAD_METRIC";
  }
  return ranking.formatRank(ranking.rankStops(store, k, args[1])).join("\n");
}

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "STOP_ADD") {
    const code = mutations.stopAdd(store, history, args);
    if (code !== null) {
      return "ERR " + code;
    }
    return "OK STOP " + args[0] + " " + store.getZone(args[0]);
  }
  if (command === "ROUTE_ADD") {
    const code = mutations.routeAdd(store, history, args);
    if (code !== null) {
      return "ERR " + code;
    }
    return "OK ROUTE " + args[0];
  }
  if (command === "ROUTE_UPD") {
    const code = mutations.routeUpd(store, history, args);
    if (code !== null) {
      return "ERR " + code;
    }
    return "OK UPD " + args[0];
  }
  if (command === "ROUTE_DEL") {
    const code = mutations.routeDel(store, history, args);
    if (code !== null) {
      return "ERR " + code;
    }
    return "OK DEL " + args[0];
  }
  if (command === "PLAN") {
    return handlePlan(store, args);
  }
  if (command === "QUERY") {
    return handleQuery(store, args);
  }
  if (command === "RANK") {
    return handleRank(store, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARG_COUNT";
    }
    const kind = history.undo(store);
    if (kind === null) {
      return "ERR NO_HISTORY";
    }
    return "OK UNDO " + kind;
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return "ERR ARG_COUNT";
    }
    return analytics.summarize(store);
  }
  return "ERR UNKNOWN";
}

function execute(text) {
  const store = new Store();
  const history = new History();
  const blocks = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0 || parser.isComment(tokens)) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    blocks.push(dispatch(store, history, tokens));
  }
  return blocks;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  for (const block of execute(input)) {
    console.log(block);
  }
}

module.exports = { execute, dispatch, handlePlan, handleQuery, handleRank };
