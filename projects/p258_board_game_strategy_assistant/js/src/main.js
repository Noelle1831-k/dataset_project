const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const OUTPUT = [];

function emit(message) {
  OUTPUT.push(message);
}

function moveCommand(state, snapshots, args) {
  if (args.length !== 3) {
    emit("ERR ARG");
    return;
  }
  const pid = parser.parseInteger(args[0], 1, 6);
  const steps = parser.parseInteger(args[1], 1, 6);
  const invest = parser.parseInteger(args[2], 0, 10);
  if (pid === null || steps === null || invest === null) {
    emit("ERR ARG");
    return;
  }
  if (!state.initialized) {
    emit("ERR NO_GAME");
    return;
  }
  const snapshot = history.capture(state, "MOVE");
  const result = mutations.applyMove(state, pid, steps, invest);
  if (!result.ok) {
    emit(result.error);
    return;
  }
  history.push(snapshots, snapshot);
  emit("OK MOVE " + pid + " " + result.plan.from + " " + result.plan.to +
    " " + result.plan.gain + " " + result.plan.lap + " " +
    result.plan.energy + " " + result.plan.score);
}

function dropCommand(state, snapshots, args) {
  const pid = parser.parseSingle(args, 1, 6);
  if (pid === null) {
    emit("ERR ARG");
    return;
  }
  if (!state.initialized) {
    emit("ERR NO_GAME");
    return;
  }
  const snapshot = history.capture(state, "DROP");
  const result = mutations.dropPlayer(state, pid);
  if (!result.ok) {
    emit(result.error);
    return;
  }
  history.push(snapshots, snapshot);
  emit("OK DROP " + pid);
}

function strategyCommand(state, args) {
  const pid = parser.parseSingle(args, 1, 6);
  if (pid === null) {
    emit("ERR ARG");
    return;
  }
  if (!state.initialized) {
    emit("ERR NO_GAME");
    return;
  }
  const tip = ranking.chooseStrategy(state, pid);
  if (tip === null) {
    emit("ERR NO_PLAYER");
    return;
  }
  emit("TIP " + pid + " " + tip.steps + " " + tip.invest + " " +
    tip.score + " " + tip.energy + " " + tip.code);
}

function printRows(players) {
  for (const player of players) {
    emit(query.formatRow(player));
  }
}

function queryCommand(state, args) {
  if (!state.initialized) {
    emit("ERR NO_GAME");
    return;
  }
  if (args.length === 1) {
    const word = args[0].toUpperCase();
    if (word === "ALL") {
      const ordered = query.allRanked(state);
      emit("BOARD " + state.count() + " " + state.target);
      printRows(ordered);
      return;
    }
    const pid = parser.parseInteger(args[0], 1, 6);
    if (pid === null) {
      emit("ERR ARG");
      return;
    }
    const player = query.findPlayer(state, pid);
    if (player === null) {
      emit("ERR NO_PLAYER");
      return;
    }
    emit("PLAYER " + player.pid + " " + player.pos + " " + player.energy +
      " " + player.score + " " + player.laps + " " + player.moves);
    return;
  }
  if (args.length === 2 && args[0].toUpperCase() === "SCORE") {
    const minimum = parser.parseInteger(args[1], -100000, 100000);
    if (minimum === null) {
      emit("ERR ARG");
      return;
    }
    const selected = query.scoreAtLeast(state, minimum);
    emit("RESULT " + selected.length);
    printRows(selected);
    return;
  }
  if (args.length === 2 && args[0].toUpperCase() === "TOP") {
    const amount = parser.parseInteger(args[1], 1, 6);
    if (amount === null) {
      emit("ERR ARG");
      return;
    }
    const selected = query.topRanked(state, amount);
    emit("RESULT " + selected.length);
    printRows(selected);
    return;
  }
  emit("ERR ARG");
}

function handleLine(state, snapshots, line) {
  const parsed = parser.parseCommand(line);
  const command = parsed.command;
  const args = parsed.args;
  if (command === null) {
    return true;
  }
  if (command === "QUIT") {
    return false;
  }
  if (command === "INIT") {
    const pair = parser.parsePair(args, 1, 6, 10, 500);
    if (pair === null) {
      emit("ERR ARG");
      return true;
    }
    mutations.initGame(state, pair[0], pair[1]);
    history.clear(snapshots);
    emit("OK INIT players=" + pair[0] + " target=" + pair[1]);
    return true;
  }
  if (command === "MOVE") {
    moveCommand(state, snapshots, args);
    return true;
  }
  if (command === "DROP") {
    dropCommand(state, snapshots, args);
    return true;
  }
  if (command === "STRAT") {
    strategyCommand(state, args);
    return true;
  }
  if (command === "UNDO") {
    if (!parser.hasNoArgs(args)) {
      emit("ERR ARG");
      return true;
    }
    if (!state.initialized) {
      emit("ERR NO_GAME");
      return true;
    }
    const action = history.undo(snapshots, state);
    emit(action === null ? "ERR NO_HISTORY" : "OK UNDO " + action);
    return true;
  }
  if (command === "QUERY") {
    queryCommand(state, args);
    return true;
  }
  if (command === "STATS") {
    if (!parser.hasNoArgs(args)) {
      emit("ERR ARG");
      return true;
    }
    if (!state.initialized) {
      emit("ERR NO_GAME");
      return true;
    }
    emit(analytics.formatStats(analytics.computeStats(state)));
    return true;
  }
  emit("ERR UNKNOWN");
  return true;
}

function main() {
  const state = new store.GameState();
  const snapshots = [];
  let input = "";
  try {
    input = fs.readFileSync(0, "utf8");
  } catch (error) {
    input = "";
  }
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    if (!handleLine(state, snapshots, line)) {
      break;
    }
  }
  if (OUTPUT.length > 0) {
    process.stdout.write(OUTPUT.join("\n") + "\n");
  }
  return 0;
}

main();
