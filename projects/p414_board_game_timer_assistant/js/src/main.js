const fs = require("fs");
const { parseCommand } = require("./parser");
const { GameState } = require("./store");
const { History, doUndo } = require("./history");
const {
  doInit,
  doName,
  doTick,
  doPause,
  doResume,
  doNext,
} = require("./mutations");
const { formatStatus } = require("./query");
const { formatRank } = require("./ranking");
const { formatStats } = require("./analytics");

function dispatch(state, history, command, args) {
  if (command === "INIT") {
    return doInit(state, history, args);
  }
  if (!state.initialized) {
    return "ERR NO_INIT";
  }
  if (command === "NAME") {
    return doName(state, history, args);
  }
  if (command === "TICK") {
    return doTick(state, history, args);
  }
  if (command === "PAUSE") {
    return doPause(state, history, args);
  }
  if (command === "RESUME") {
    return doResume(state, history, args);
  }
  if (command === "NEXT") {
    return doNext(state, history, args);
  }
  if (command === "UNDO") {
    return doUndo(state, history, args);
  }
  if (command === "STATUS") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return formatStatus(state, history);
  }
  if (command === "RANK") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return formatRank(state);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return formatStats(state);
  }
  return "ERR UNKNOWN";
}

function run(lines) {
  const state = new GameState();
  const history = new History();
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const parsed = parseCommand(lines[index]);
    if (parsed === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    output.push(dispatch(state, history, parsed.command, parsed.args));
  }
  return output.join("\n");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const text = run(input.split(/\r?\n/));
  if (text.length > 0) {
    console.log(text);
  }
}

main();
