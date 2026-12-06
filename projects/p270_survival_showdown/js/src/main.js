"use strict";

const fs = require("fs");

const { cmdStats } = require("./analytics");
const { History, undoLine } = require("./history");
const { cmdAttack, cmdInit, cmdSpawn, cmdTick } = require("./mutations");
const { CmdError, isKnownVerb, splitCommand } = require("./parser");
const { cmdList } = require("./query");
const { GameState } = require("./store");

const MUTATORS = { SPAWN: cmdSpawn, ATTACK: cmdAttack, TICK: cmdTick };

function dispatch(state, history, verb, args) {
  if (verb === "INIT") {
    history.clear();
    return { lines: cmdInit(state, args), state };
  }
  if (verb === "UNDO") {
    const restored = history.undo();
    return { lines: [undoLine(restored)], state: restored };
  }
  if (verb === "LIST") {
    return { lines: cmdList(state, args), state };
  }
  if (verb === "STATS") {
    return { lines: cmdStats(state, args), state };
  }
  const runner = MUTATORS[verb];
  if (runner === undefined) {
    throw new CmdError("CMD");
  }
  history.record(state);
  try {
    return { lines: runner(state, args), state };
  } catch (err) {
    history.dropLast();
    throw err;
  }
}

function run(text) {
  let state = new GameState();
  const history = new History();
  for (const raw of text.split("\n")) {
    const parsed = splitCommand(raw);
    const verb = parsed.verb;
    if (verb === "") {
      continue;
    }
    if (verb === "QUIT") {
      break;
    }
    if (!isKnownVerb(verb)) {
      console.log("ERR CMD");
      continue;
    }
    try {
      const result = dispatch(state, history, verb, parsed.args);
      state = result.state;
      for (const line of result.lines) {
        console.log(line);
      }
    } catch (err) {
      const code = err instanceof CmdError ? err.code : "ARGS";
      console.log("ERR " + code);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

main();
