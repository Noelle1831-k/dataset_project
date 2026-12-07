"use strict";

const fs = require("fs");
const { EngineError, expectArgs, parseCommand } = require("./parser");
const analytics = require("./analytics");
const journal = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const MUTATORS = {
  DEPLOY: mutations.deploy,
  DROP: mutations.drop,
  MOVE: mutations.move,
  FIRE: mutations.fire,
};

function actionLabel(command, args) {
  const text = args.join(" ");
  return text.length === 0 ? command : `${command} ${text}`;
}

function handleLine(state, undoLog, line) {
  const { command, args } = parseCommand(line);
  if (command === "") {
    return true;
  }
  if (command === "QUIT") {
    expectArgs(args, 0);
    return false;
  }
  if (command === "INIT") {
    const message = mutations.initArena(state, args);
    undoLog.clear();
    console.log(message);
    return true;
  }
  if (command === "UNDO") {
    expectArgs(args, 0);
    store.requireReady(state);
    const restored = undoLog.replay(state);
    if (restored === undefined) {
      throw new EngineError("EMPTY");
    }
    console.log(`OK UNDO ${restored}`);
    return true;
  }
  if (Object.prototype.hasOwnProperty.call(MUTATORS, command)) {
    const snapshot = store.cloneState(state);
    const message = MUTATORS[command](state, args);
    undoLog.record(snapshot, actionLabel(command, args));
    console.log(message);
    return true;
  }
  if (command === "QUERY") {
    console.log(query.queryTank(state, args));
  } else if (command === "RANK") {
    console.log(ranking.rankTanks(state, args));
  } else if (command === "STATS") {
    console.log(analytics.arenaStats(state, args));
  } else {
    throw new EngineError("SYNTAX");
  }
  return true;
}

function main() {
  const state = store.newState();
  const undoLog = new journal.History();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    try {
      if (!handleLine(state, undoLog, lines[i])) {
        break;
      }
    } catch (error) {
      if (error instanceof EngineError) {
        console.log(`ERR ${error.code}`);
      } else {
        throw error;
      }
    }
  }
  return 0;
}

main();
