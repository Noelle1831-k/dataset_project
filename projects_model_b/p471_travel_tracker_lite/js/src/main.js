"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { AppError } = domain;
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { select, leaderboard } = require("./search");
const { evaluateMetrics, renderReport, renderRow } = require("./metrics");

const ALLOWED = {
  REGISTER: ["id", "dest", "days", "budget", "mode"],
  UPDATE: ["id", "days", "budget"],
  REMOVE: ["id"],
  ROLLBACK: ["n"],
  FILTER: lexer.FILTER_KEYS,
  LEADERBOARD: ["top"],
  REPORT: [],
};
const DEFAULTS = { sort: "id", order: "asc", top: "5" };

function buildState() {
  const registry = createRegistry();
  const journal = createJournal();
  return { registry, journal, engine: createEngine(registry, journal) };
}

function filterParams(pairs) {
  const params = {};
  if (pairs.mode !== undefined) {
    params.mode = domain.parseMode(pairs.mode);
  }
  if (pairs.min_days !== undefined) {
    params.minDays = lexer.decodeInt(pairs.min_days, 0, domain.DAYS_MAX);
  }
  if (pairs.max_days !== undefined) {
    params.maxDays = lexer.decodeInt(pairs.max_days, 0, domain.DAYS_MAX);
  }
  if (pairs.min_score !== undefined) {
    params.minScore = lexer.decodeInt(pairs.min_score, 0, domain.SCORE_CAP);
  }
  let limit = null;
  if (pairs.limit !== undefined) {
    limit = lexer.decodeInt(pairs.limit, 1, 100);
  }
  const sortKey = pairs.sort !== undefined ? pairs.sort : DEFAULTS.sort;
  lexer.decodeChoice(sortKey, lexer.SORT_KEYS);
  const order = pairs.order !== undefined ? pairs.order : DEFAULTS.order;
  lexer.decodeChoice(order, lexer.ORDERS);
  return { params, sortKey, order, limit };
}

function handleRegister(state, pairs) {
  const tripId = lexer.decodeWord(lexer.requireKey(pairs, "id"), domain.ID_MIN, domain.ID_MAX);
  const dest = lexer.decodeWord(lexer.requireKey(pairs, "dest"), domain.DEST_MIN, domain.DEST_MAX);
  const days = lexer.decodeInt(lexer.requireKey(pairs, "days"), domain.DAYS_MIN, domain.DAYS_MAX);
  const budget = lexer.decodeInt(lexer.requireKey(pairs, "budget"), domain.BUDGET_MIN, domain.BUDGET_MAX);
  const mode = domain.parseMode(lexer.requireKey(pairs, "mode"));
  const trip = state.engine.register(tripId, dest, days, budget, mode);
  return { lines: ["OK REGISTER id=" + trip.tripId + " mode=" + trip.mode +
    " score=" + String(trip.score)], stop: false };
}

function handleUpdate(state, pairs) {
  const tripId = lexer.requireKey(pairs, "id");
  const days = lexer.decodeInt(lexer.requireKey(pairs, "days"), domain.DAYS_MIN, domain.DAYS_MAX);
  const budget = lexer.decodeInt(lexer.requireKey(pairs, "budget"), domain.BUDGET_MIN, domain.BUDGET_MAX);
  const trip = state.engine.update(tripId, days, budget);
  return { lines: ["OK UPDATE id=" + trip.tripId + " days=" + String(trip.days) +
    " budget=" + String(trip.budget) + " score=" + String(trip.score)], stop: false };
}

function handleFilter(state, pairs) {
  const spec = filterParams(pairs);
  const rows = select(state.registry, spec.params, spec.sortKey, spec.order === "desc", spec.limit);
  const lines = ["RESULT count=" + String(rows.length)];
  for (const trip of rows) {
    lines.push(renderRow(trip));
  }
  return { lines, stop: false };
}

function handleBoard(state, pairs) {
  const top = lexer.decodeInt(pairs.top !== undefined ? pairs.top : DEFAULTS.top, 1, 100);
  const rows = leaderboard(state.registry, top);
  const lines = ["BOARD count=" + String(rows.length)];
  for (let index = 0; index < rows.length; index += 1) {
    lines.push("RANK pos=" + String(index + 1) + " id=" + rows[index].tripId +
      " score=" + String(rows[index].score));
  }
  return { lines, stop: false };
}

function dispatch(state, tokens) {
  const name = lexer.resolveCommand(tokens);
  if (name === "EXIT" || name === "QUIT") {
    if (tokens.length > 1) {
      throw new AppError("SYNTAX");
    }
    return { lines: [], stop: true };
  }
  const pairs = lexer.parsePairs(tokens, ALLOWED[name]);
  if (name === "REGISTER") {
    return handleRegister(state, pairs);
  }
  if (name === "UPDATE") {
    return handleUpdate(state, pairs);
  }
  if (name === "REMOVE") {
    const trip = state.engine.remove(lexer.requireKey(pairs, "id"));
    return { lines: ["OK REMOVE id=" + trip.tripId + " removed=1"], stop: false };
  }
  if (name === "ROLLBACK") {
    const count = state.engine.rollback(lexer.decodeInt(lexer.requireKey(pairs, "n"), 1, 64));
    return { lines: ["OK ROLLBACK n=" + String(count) + " left=" + String(state.journal.size())],
      stop: false };
  }
  if (name === "FILTER") {
    return handleFilter(state, pairs);
  }
  if (name === "LEADERBOARD") {
    return handleBoard(state, pairs);
  }
  return { lines: [renderReport(evaluateMetrics(state.registry))], stop: false };
}

function run(text) {
  const state = buildState();
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = dispatch(state, tokens);
    } catch (issue) {
      if (!(issue instanceof AppError)) {
        throw issue;
      }
      result = { lines: ["ERR " + issue.code], stop: false };
    }
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
  return 0;
}

main();
