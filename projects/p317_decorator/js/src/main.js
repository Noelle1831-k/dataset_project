"use strict";

const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");
const { History } = require("./history");

function dispatch(store, history, fields) {
  const parsed = parser.parseMutation(fields);
  if (typeof parsed === "string") {
    return ["ERR " + parsed];
  }
  if (parsed.command !== "QUERY") {
    return [mutations.apply(store, history, parsed.command, parsed.args)];
  }
  const args = parsed.args;
  if (["list", "filter", "box", "find"].includes(args[0])) {
    return query.runQuery(store, args);
  }
  if (args[0] === "top") {
    return ranking.runTop(store, args[1], args[2]);
  }
  if (args[0] === "hist") {
    return ranking.runHist(store, args[1]);
  }
  if (args[0] === "stats") {
    return analytics.runStats(store);
  }
  return ["ERR CMD"];
}

function runText(text) {
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  for (const raw of lines) {
    const fields = parser.tokenize(raw);
    if (fields.length === 0) {
      continue;
    }
    if (fields[0] === "QUIT") {
      if (fields.length === 1) {
        break;
      }
      console.log("ERR ARGS");
      continue;
    }
    let output;
    try {
      output = dispatch(store, history, fields);
    } catch (err) {
      output = ["ERR STATE"];
    }
    for (const line of output) {
      console.log(line);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return runText(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, runText, main };
