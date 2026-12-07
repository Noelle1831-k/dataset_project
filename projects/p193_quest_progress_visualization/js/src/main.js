const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function numericError(tokens, count) {
  if (tokens.length !== count + 1) {
    return "ERR ARGS";
  }
  for (let i = 1; i < tokens.length; i += 1) {
    if (parser.parseNumber(tokens[i]) === null) {
      return "ERR NUM";
    }
  }
  return null;
}

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "QUIT") {
    return tokens.length === 1 ? { lines: ["OK QUIT"], running: false } : { lines: ["ERR ARGS"], running: true };
  }
  if (command === "INIT") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARGS"], running: true };
    }
    state.quests = [];
    history.clear(state);
    return { lines: ["OK INIT"], running: true };
  }
  if (command === "ADD" || command === "UPDATE") {
    const error = numericError(tokens, 4);
    if (error !== null) {
      return { lines: [error], running: true };
    }
    const values = parser.numericArgs(tokens, 4);
    const result = command === "ADD"
      ? mutations.addQuest(state, values[0], values[1], values[2], values[3])
      : mutations.updateQuest(state, values[0], values[1], values[2], values[3]);
    return { lines: [result], running: true };
  }
  if (command === "ACT") {
    const error = numericError(tokens, 2);
    if (error !== null) {
      return { lines: [error], running: true };
    }
    const values = parser.numericArgs(tokens, 2);
    return { lines: [mutations.applyAct(state, values[0], values[1])], running: true };
  }
  if (command === "REMOVE") {
    const error = numericError(tokens, 1);
    if (error !== null) {
      return { lines: [error], running: true };
    }
    const values = parser.numericArgs(tokens, 1);
    return { lines: [mutations.removeQuest(state, values[0])], running: true };
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARGS"], running: true };
    }
    if (!history.available(state)) {
      return { lines: ["ERR NO_HISTORY"], running: true };
    }
    history.undo(state);
    return { lines: ["OK UNDO"], running: true };
  }
  if (command === "VIEW") {
    const view = parser.parseView(tokens);
    if (view === null) {
      return { lines: ["ERR ARGS"], running: true };
    }
    if (view.mode === "id") {
      return { lines: [query.renderOne(state, view.value)], running: true };
    }
    if (view.mode === "rank") {
      return { lines: ranking.renderRank(state, view.value), running: true };
    }
    if (view.mode === "stats") {
      return { lines: [analytics.formatStats(state)], running: true };
    }
    return { lines: query.renderList(state, view.mode), running: true };
  }
  return { lines: ["ERR UNKNOWN_CMD"], running: true };
}

function main() {
  const state = store.newState();
  state.history = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(state, tokens);
    for (const line of result.lines) {
      console.log(line);
    }
    if (!result.running) {
      break;
    }
  }
}

main();
