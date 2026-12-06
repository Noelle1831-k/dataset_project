"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const KNOWN = ["INIT", "BUILD", "TRAIN", "TURN", "MARCH", "UNDO", "RANK", "STATS"];

function bounded(text, low, high) {
  const value = parser.parseIntStrict(text);
  if (value === null) {
    return [null, "SYNTAX"];
  }
  if (value < low || value > high) {
    return [null, "ARGS"];
  }
  return [value, null];
}

function handleInit(app, tokens, emit) {
  if (tokens.length !== 5) {
    emit("ERR SYNTAX");
    return;
  }
  const values = [];
  for (const token of tokens.slice(1)) {
    const value = parser.parseIntStrict(token);
    if (value === null) {
      emit("ERR SYNTAX");
      return;
    }
    if (value < 0 || value > 1000000) {
      emit("ERR ARGS");
      return;
    }
    values.push(value);
  }
  store.resetWorld(app, values[0], values[1], values[2], values[3]);
  history.clear(app);
  emit("OK INIT");
}

function handleBuild(app, tokens, emit) {
  if (tokens.length !== 3) {
    emit("ERR SYNTAX");
    return;
  }
  const building = parser.buildingIndex(tokens[1]);
  if (building < 0) {
    emit("ERR ARGS");
    return;
  }
  const [count, error] = bounded(tokens[2], 1, 100);
  if (error !== null) {
    emit("ERR " + error);
    return;
  }
  const failure = mutations.doBuild(app, building, count);
  if (failure !== null) {
    emit("ERR " + failure);
    return;
  }
  const total = query.totalBuildings(app.kingdoms[0]);
  emit("OK BUILD " + tokens[1] + " " + count + " " + total);
}

function handleTrain(app, tokens, emit) {
  if (tokens.length !== 3) {
    emit("ERR SYNTAX");
    return;
  }
  const unit = parser.unitIndex(tokens[1]);
  if (unit < 0) {
    emit("ERR ARGS");
    return;
  }
  const [count, error] = bounded(tokens[2], 1, 500);
  if (error !== null) {
    emit("ERR " + error);
    return;
  }
  const failure = mutations.doTrain(app, unit, count);
  if (failure !== null) {
    emit("ERR " + failure);
    return;
  }
  const total = store.armyTotal(app.kingdoms[0]);
  emit("OK TRAIN " + tokens[1] + " " + count + " " + total);
}

function handleTurn(app, tokens, emit) {
  if (tokens.length !== 2) {
    emit("ERR SYNTAX");
    return;
  }
  const [ticks, error] = bounded(tokens[1], 1, 50);
  if (error !== null) {
    emit("ERR " + error);
    return;
  }
  mutations.doTurn(app, ticks);
  const player = app.kingdoms[0];
  emit("OK TURN " + app.tick + " " + player.gold + " " + player.food);
}

function handleMarch(app, tokens, emit) {
  if (tokens.length !== 4) {
    emit("ERR SYNTAX");
    return;
  }
  const unit = parser.unitIndex(tokens[2]);
  if (unit < 0) {
    emit("ERR ARGS");
    return;
  }
  const [count, error] = bounded(tokens[3], 1, 500);
  if (error !== null) {
    emit("ERR " + error);
    return;
  }
  const outcome = mutations.doMarch(app, tokens[1], unit, count);
  if (typeof outcome === "string") {
    emit("ERR " + outcome);
    return;
  }
  emit("OK MARCH " + tokens[1] + " " + outcome.result + " " + outcome.lost + " " +
    outcome.defenderLost + " " + outcome.lands);
}

function handleUndo(app, tokens, emit) {
  if (tokens.length !== 1) {
    emit("ERR SYNTAX");
    return;
  }
  if (!history.undo(app)) {
    emit("ERR HISTORY");
    return;
  }
  emit("OK UNDO " + history.depth(app));
}

function handleRank(app, tokens, emit) {
  if (tokens.length !== 1) {
    emit("ERR SYNTAX");
    return;
  }
  let position = 1;
  for (const kingdom of ranking.order(app)) {
    emit("RANK " + position + " " + kingdom.kid + " " + ranking.score(kingdom) + " " +
      store.armyTotal(kingdom) + " " + kingdom.lands + " " + kingdom.gold);
    position += 1;
  }
  emit("END");
}

function handleStats(app, tokens, emit) {
  if (tokens.length !== 1) {
    emit("ERR SYNTAX");
    return;
  }
  for (const line of analytics.statsLines(app)) {
    emit(line);
  }
  emit("END");
}

function dispatch(app, tokens, emit) {
  const command = tokens[0];
  if (!KNOWN.includes(command)) {
    emit("ERR UNKNOWN");
    return;
  }
  if (!app.initialized && command !== "INIT") {
    emit("ERR STATE");
    return;
  }
  if (command === "INIT") {
    handleInit(app, tokens, emit);
  } else if (command === "BUILD") {
    handleBuild(app, tokens, emit);
  } else if (command === "TRAIN") {
    handleTrain(app, tokens, emit);
  } else if (command === "TURN") {
    handleTurn(app, tokens, emit);
  } else if (command === "MARCH") {
    handleMarch(app, tokens, emit);
  } else if (command === "UNDO") {
    handleUndo(app, tokens, emit);
  } else if (command === "RANK") {
    handleRank(app, tokens, emit);
  } else {
    handleStats(app, tokens, emit);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const app = store.createApp();
  const output = [];
  const emit = (line) => output.push(line);
  for (const raw of input.split("\n")) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.isQuit(tokens)) {
      break;
    }
    dispatch(app, tokens, emit);
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { main, bounded, dispatch };
