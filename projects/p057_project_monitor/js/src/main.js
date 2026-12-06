"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const BUDGET_MAX = 1000000000;
const COST_MAX = 1000000;
const COST_MIN = 1;
const DEADLINE_MAX = 100000;
const PRIORITY_MAX = 5;
const UNITS_MAX = 100;
const TICK_MAX = 10000;
const RANK_MAX = 1000;

function emit(text) {
  console.log(text);
}

function fail(code) {
  emit(code);
  return false;
}

function cmdInit(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return fail("ERR ARG");
  }
  const budget = parser.parseRange(tokens[1], 0, BUDGET_MAX);
  if (budget === null) {
    return fail("ERR ARG");
  }
  state.reset(budget);
  emit("OK INIT budget=" + budget + " tick=0");
  return false;
}

function cmdAdd(state, tokens) {
  if (!parser.arity(tokens, 5)) {
    return fail("ERR ARG");
  }
  if (!parser.validId(tokens[1])) {
    return fail("ERR ID");
  }
  const cost = parser.parseRange(tokens[2], COST_MIN, COST_MAX);
  const deadline = parser.parseRange(tokens[3], 1, DEADLINE_MAX);
  const priority = parser.parseRange(tokens[4], 1, PRIORITY_MAX);
  if (cost === null || deadline === null || priority === null) {
    return fail("ERR ARG");
  }
  const error = mutations.addProject(state, tokens[1], cost, deadline, priority);
  if (error !== null) {
    return fail(error);
  }
  emit("OK ADD " + tokens[1] + " cost=" + cost + " deadline=" + deadline + " priority=" + priority);
  return false;
}

function cmdAlloc(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return fail("ERR ARG");
  }
  if (!parser.validId(tokens[1])) {
    return fail("ERR ID");
  }
  const units = parser.parseRange(tokens[2], 0, UNITS_MAX);
  if (units === null) {
    return fail("ERR ARG");
  }
  const error = mutations.allocProject(state, tokens[1], units);
  if (error !== null) {
    return fail(error);
  }
  emit("OK ALLOC " + tokens[1] + " units=" + units);
  return false;
}

function cmdTick(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return fail("ERR ARG");
  }
  const steps = parser.parseRange(tokens[1], 1, TICK_MAX);
  if (steps === null) {
    return fail("ERR ARG");
  }
  if (!state.initialized) {
    return fail("ERR STATE");
  }
  const error = mutations.advanceTicks(state, steps);
  if (error !== null) {
    return fail(error);
  }
  emit("OK TICK tick=" + state.tick);
  return false;
}

function cmdDrop(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return fail("ERR ARG");
  }
  if (!parser.validId(tokens[1])) {
    return fail("ERR ID");
  }
  const proj = state.find(tokens[1]);
  if (proj === null) {
    return fail("ERR NOENT");
  }
  const refund = proj.cost;
  const error = mutations.dropProject(state, tokens[1]);
  if (error !== null) {
    return fail(error);
  }
  emit("OK DROP " + tokens[1] + " refund=" + refund);
  return false;
}

function cmdUndo(state, tokens) {
  if (!parser.arity(tokens, 1)) {
    return fail("ERR ARG");
  }
  const error = history.undo(state);
  if (error !== null) {
    return fail(error);
  }
  emit("OK UNDO tick=" + state.tick + " projects=" + state.liveCount());
  return false;
}

function cmdRank(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return fail("ERR ARG");
  }
  const limit = parser.parseRange(tokens[1], 0, RANK_MAX);
  if (limit === null) {
    return fail("ERR ARG");
  }
  const rows = ranking.topK(state, limit);
  emit("RANK " + limit + " count=" + rows.length);
  for (let i = 0; i < rows.length; i += 1) {
    const proj = rows[i];
    emit((i + 1) + " " + proj.id + " score=" + ranking.scoreOf(proj) +
      " progress=" + proj.progress + " status=" + query.statusName(proj.status));
  }
  return false;
}

function cmdStats(state, tokens) {
  if (!parser.arity(tokens, 1)) {
    return fail("ERR ARG");
  }
  emit(analytics.statsLine(state));
  return false;
}

function cmdState(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return fail("ERR ARG");
  }
  if (!parser.validId(tokens[1])) {
    return fail("ERR ID");
  }
  const proj = state.find(tokens[1]);
  if (proj === null) {
    return fail("ERR NOENT");
  }
  emit("STATE " + proj.id + " cost=" + proj.cost + " deadline=" + proj.deadline +
    " priority=" + proj.priority + " units=" + proj.units + " progress=" + proj.progress +
    " spent=" + proj.spent + " status=" + query.statusName(proj.status));
  return false;
}

const HANDLERS = {
  INIT: cmdInit,
  ADD: cmdAdd,
  ALLOC: cmdAlloc,
  TICK: cmdTick,
  DROP: cmdDrop,
  UNDO: cmdUndo,
  RANK: cmdRank,
  STATS: cmdStats,
  STATE: cmdState
};

function dispatch(state, tokens) {
  const word = tokens[0].toUpperCase();
  if (word === "QUIT" || word === "EOF") {
    return true;
  }
  const handler = HANDLERS[word];
  if (handler === undefined) {
    return fail("ERR CMD");
  }
  return handler(state, tokens);
}

function run(text) {
  const state = new store.State();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (dispatch(state, tokens)) {
      break;
    }
  }
  return 0;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  const status = run(text);
  process.exit(status);
}

main();
