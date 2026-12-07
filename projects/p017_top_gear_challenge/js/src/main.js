const fs = require("fs");
const { cmdStats } = require("./analytics");
const { undo } = require("./history");
const { cmdAdd, cmdDrive, cmdInit, cmdRetire, cmdTune } = require("./mutations");
const { splitCommand } = require("./parser");
const { cmdStatus } = require("./query");
const { cmdRank } = require("./ranking");
const { freshState } = require("./store");

const KNOWN = new Set(["ADD", "TUNE", "RETIRE", "DRIVE", "UNDO", "STATUS", "RANK", "STATS"]);

function dispatch(state, line) {
  const { command, args } = splitCommand(line);
  if (command === null) {
    return null;
  }
  if (command === "QUIT") {
    if (args.length > 0) {
      return "ERR BAD_ARGS";
    }
    return null;
  }
  if (command === "INIT") {
    return cmdInit(state, args);
  }
  if (!KNOWN.has(command)) {
    return "ERR UNKNOWN";
  }
  if (!state.initialized) {
    return "ERR NO_INIT";
  }
  if (command === "ADD") {
    return cmdAdd(state, args);
  }
  if (command === "TUNE") {
    return cmdTune(state, args);
  }
  if (command === "RETIRE") {
    return cmdRetire(state, args);
  }
  if (command === "DRIVE") {
    return cmdDrive(state, args);
  }
  if (command === "STATUS") {
    return cmdStatus(state, args);
  }
  if (command === "RANK") {
    return cmdRank(state, args);
  }
  if (command === "STATS") {
    return cmdStats(state, args);
  }
  const label = undo(state);
  if (label === null) {
    return "ERR EMPTY_HISTORY";
  }
  return `OK UNDO ${label}`;
}

function main() {
  const state = freshState();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const result = dispatch(state, line);
    if (result === null) {
      break;
    }
    if (Array.isArray(result)) {
      for (const item of result) {
        console.log(item);
      }
    } else {
      console.log(result);
    }
  }
}

main();
