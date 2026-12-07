const fs = require("fs");

const { tokenize } = require("./parser");
const { World } = require("./store");
const { History } = require("./history");
const { doInit, doRecruit, doMove, doAttack } = require("./mutations");
const { doState, doQuery } = require("./query");
const { doStats } = require("./analytics");

function runCommand(world, hist, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    return [doInit(world, hist, args)];
  }
  if (cmd === "RECRUIT") {
    return [doRecruit(world, hist, args)];
  }
  if (cmd === "MOVE") {
    return [doMove(world, hist, args)];
  }
  if (cmd === "ATTACK") {
    return [doAttack(world, hist, args)];
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    if (hist.is_empty()) {
      return ["ERR EMPTY"];
    }
    const name = hist.undo(world);
    if (name === null) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO " + name];
  }
  if (cmd === "STATE") {
    return [doState(world, args)];
  }
  if (cmd === "QUERY") {
    return [doQuery(world, args)];
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    return doStats(world);
  }
  return ["ERR CMD"];
}

function processLine(world, hist, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return true;
  }
  if (tokens[0].toUpperCase() === "QUIT") {
    return false;
  }
  const outs = runCommand(world, hist, tokens);
  for (let i = 0; i < outs.length; i += 1) {
    process.stdout.write(outs[i] + "\n");
  }
  return true;
}

function main() {
  const world = new World();
  const hist = new History();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    if (!processLine(world, hist, lines[i])) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
