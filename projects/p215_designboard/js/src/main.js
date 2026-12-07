"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function statsBlock(canvas, args) {
  if (args.length !== 0) {
    return ["ERR BAD_ARG"];
  }
  if (!canvas.ready()) {
    return ["ERR NO_CANVAS"];
  }
  return analytics.statsLines(canvas);
}

function exportBlock(canvas, args) {
  if (args.length !== 0) {
    return ["ERR BAD_ARG"];
  }
  return analytics.exportLines(canvas);
}

function dispatch(canvas, stack, cmd, args) {
  if (cmd === "CANVAS") {
    return [mutations.cmdCanvas(canvas, args)];
  }
  if (cmd === "ADD") {
    return [mutations.cmdAdd(canvas, args)];
  }
  if (cmd === "MOVE") {
    return [mutations.cmdMove(canvas, args)];
  }
  if (cmd === "STYLE") {
    return [mutations.cmdStyle(canvas, args)];
  }
  if (cmd === "LINK") {
    return [mutations.cmdLink(canvas, args)];
  }
  if (cmd === "DEL") {
    return [mutations.cmdDel(canvas, args)];
  }
  if (cmd === "UNDO") {
    return [history.cmdUndo(canvas, args, stack)];
  }
  if (cmd === "QUERY") {
    return query.dispatch(canvas, args);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(canvas, args);
  }
  if (cmd === "STATS") {
    return statsBlock(canvas, args);
  }
  if (cmd === "EXPORT") {
    return exportBlock(canvas, args);
  }
  return ["ERR BAD_CMD"];
}

function runLine(canvas, stack, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const cmd = tokens[0].toUpperCase();
  if (cmd === "QUIT") {
    return null;
  }
  const argv = tokens.slice(1);
  if (!history.shouldRecord(cmd)) {
    return dispatch(canvas, stack, cmd, argv);
  }
  const frame = history.snapshot(canvas, cmd);
  const result = dispatch(canvas, stack, cmd, argv);
  if (result[0].indexOf("OK") === 0) {
    history.push(stack, frame);
  }
  return result;
}

function main() {
  const canvas = new store.Canvas();
  const stack = [];
  const text = fs.readFileSync(0, "utf8");
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const out = runLine(canvas, stack, rows[i]);
    if (out === null) {
      break;
    }
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
  return 0;
}

process.exitCode = main();

module.exports = { dispatch, runLine, statsBlock, exportBlock };
