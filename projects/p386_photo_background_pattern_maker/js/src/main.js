"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(app, toks) {
  const cmd = toks[0];
  if (cmd === "INIT") {
    return mutations.cmdInit(app, toks);
  }
  if (cmd === "LAYER") {
    return mutations.cmdLayer(app, toks);
  }
  if (cmd === "ELEM") {
    return mutations.cmdElem(app, toks);
  }
  if (cmd === "MOVE") {
    return mutations.cmdMove(app, toks);
  }
  if (cmd === "DEL") {
    return mutations.cmdDel(app, toks);
  }
  if (cmd === "RANK") {
    return ranking.handleRank(app, toks);
  }
  if (cmd === "REPORT") {
    return analytics.handleReport(app, toks);
  }
  if (cmd === "UNDO") {
    return history.handleUndo(app, toks);
  }
  return ["ERR SYNTAX"];
}

function run(input) {
  const app = store.newApp();
  const out = [];
  const lines = input.split("\n");
  for (const line of lines) {
    const toks = parser.tokenize(line);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    const responses = dispatch(app, toks);
    for (const response of responses) {
      out.push(response);
    }
  }
  if (out.length > 0) {
    process.stdout.write(`${out.join("\n")}\n`);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
