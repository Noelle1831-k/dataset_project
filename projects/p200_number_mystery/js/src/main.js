"use strict";

const fs = require("fs");

const { tokenize } = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, toks) {
  const cmd = toks[0].toUpperCase();
  if (cmd === "LEVEL") {
    return mutations.createLevel(store, toks);
  }
  if (cmd === "SHOW") {
    return query.showLevel(store, toks);
  }
  if (cmd === "ANSWER") {
    return mutations.answerLevel(store, toks);
  }
  if (cmd === "HINT") {
    return mutations.requestHint(store, toks);
  }
  if (cmd === "UNDO") {
    return history.undo(store, toks);
  }
  if (cmd === "LIST") {
    return query.listLevels(store, toks);
  }
  if (cmd === "TOP") {
    return ranking.topLevels(store, toks);
  }
  if (cmd === "STATS") {
    return analytics.stats(store, toks);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(input) {
  const store = new Store();
  const out = [];
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const toks = tokenize(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(store, toks);
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
    }
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const out = run(input);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
