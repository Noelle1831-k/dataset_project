"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleInit(state, args) {
  if (args.length !== 1) {
    return { state: state, lines: ["ERR ARGS"], fresh: false };
  }
  const cap = parser.parseInteger(args[0], 1, 1440);
  if (!cap.ok) {
    return { state: state, lines: ["ERR INIT_CAP"], fresh: false };
  }
  return { state: store.newState(cap.value), lines: ["OK INIT " + cap.value], fresh: true };
}

function handleReport(state, stack, toks) {
  if (toks.length < 2) {
    return ["ERR ARGS"];
  }
  const mode = toks[1];
  if (mode === "LIST") {
    if (toks.length !== 3) {
      return ["ERR ARGS"];
    }
    const filter = parser.parseTagFilter(toks[2]);
    if (!filter.ok) {
      return ["ERR TAG"];
    }
    return query.listReport(state, filter.tag);
  }
  if (mode === "RANK") {
    if (toks.length !== 3) {
      return ["ERR ARGS"];
    }
    const k = parser.parseInteger(toks[2], 1, 1000);
    if (!k.ok) {
      return ["ERR K"];
    }
    return ranking.rankReport(state, k.value);
  }
  if (mode === "STATS") {
    if (toks.length !== 2) {
      return ["ERR ARGS"];
    }
    return [analytics.statsReport(state)];
  }
  if (mode === "TAGS") {
    if (toks.length !== 2) {
      return ["ERR ARGS"];
    }
    return analytics.tagsReport(state);
  }
  if (mode === "STATE") {
    if (toks.length !== 2) {
      return ["ERR ARGS"];
    }
    return [query.summarizeState(state, history.depth(stack))];
  }
  return ["ERR MODE"];
}

function dispatch(state, stack, toks) {
  const cmd = toks[0];
  const args = toks.slice(1);
  if (cmd === "QUIT") {
    return { state: state, lines: ["BYE"], stop: true };
  }
  if (cmd === "INIT") {
    const handled = handleInit(state, args);
    if (handled.fresh) {
      history.clear(stack);
    }
    return { state: handled.state, lines: handled.lines, stop: false };
  }
  if (state === null) {
    return { state: state, lines: ["ERR NO_INIT"], stop: false };
  }
  if (cmd === "ADD") {
    return { state: state, lines: mutations.addTask(state, stack, args), stop: false };
  }
  if (cmd === "UPDATE") {
    return { state: state, lines: mutations.updateTask(state, stack, args), stop: false };
  }
  if (cmd === "DEL") {
    return { state: state, lines: mutations.deleteTask(state, stack, args), stop: false };
  }
  if (cmd === "STEP") {
    return { state: state, lines: mutations.stepDays(state, stack, args), stop: false };
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return { state: state, lines: ["ERR ARGS"], stop: false };
    }
    return { state: state, lines: history.undo(state, stack), stop: false };
  }
  if (cmd === "REPORT") {
    return { state: state, lines: handleReport(state, stack, toks), stop: false };
  }
  return { state: state, lines: ["ERR SYNTAX"], stop: false };
}

function main() {
  let state = null;
  const stack = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    if (parser.isBlank(lines[i])) {
      continue;
    }
    const toks = parser.tokenize(lines[i]);
    const result = dispatch(state, stack, toks);
    state = result.state;
    for (let j = 0; j < result.lines.length; j += 1) {
      console.log(result.lines[j]);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
