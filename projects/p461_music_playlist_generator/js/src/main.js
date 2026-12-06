"use strict";

const fs = require("fs");

const { cmdStats } = require("./analytics");
const { cmdUndo } = require("./history");
const { cmdAdd, cmdDel, cmdGen, cmdUpd } = require("./mutations");
const { tokenize } = require("./parser");
const { cmdList, cmdShow } = require("./query");
const { newStore } = require("./store");

const HANDLERS = {
  ADD: cmdAdd,
  UPD: cmdUpd,
  DEL: cmdDel,
  GEN: cmdGen,
  SHOW: cmdShow,
  LIST: cmdList,
  STATS: cmdStats,
  UNDO: cmdUndo,
};

function execute(store, line) {
  const args = tokenize(line);
  if (args.length === 0) {
    return null;
  }
  const command = args[0];
  if (!Object.hasOwn(HANDLERS, command)) {
    return "ERR CMD";
  }
  return HANDLERS[command](store, args);
}

function run(text) {
  const store = newStore();
  const rows = text.split("\n");
  const outputs = [];
  for (const raw of rows) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    const result = execute(store, line);
    if (result !== null) {
      outputs.push(result);
    }
  }
  return outputs;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const outputs = run(text);
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
}

main();
