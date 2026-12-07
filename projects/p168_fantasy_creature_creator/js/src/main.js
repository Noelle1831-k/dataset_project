"use strict";

// Command router and stdin -> stdout execution loop.

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(world, toks) {
  const command = toks[0];
  if (command === "INIT") {
    return mutations.cmdInit(world, toks);
  }
  if (!world.initialized) {
    return ["ERR NOINIT"];
  }
  if (command === "ADD") {
    return mutations.cmdAdd(world, toks);
  }
  if (command === "UPDATE") {
    return mutations.cmdUpdate(world, toks);
  }
  if (command === "DELETE") {
    return mutations.cmdDelete(world, toks);
  }
  if (command === "UNDO") {
    return history.cmdUndo(world, toks);
  }
  if (command === "LIST") {
    return query.cmdList(world, toks);
  }
  if (command === "TOP") {
    return ranking.cmdTop(world, toks);
  }
  if (command === "STATS") {
    if (toks.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.cmdStats(world);
  }
  return ["ERR DOMAIN"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const world = new store.World();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const toks = parser.tokenize(raw);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    const outputs = dispatch(world, toks);
    for (const outLine of outputs) {
      console.log(outLine);
    }
  }
}

main();
