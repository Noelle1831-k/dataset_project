"use strict";
/* stdin -> stdout dispatcher and execution loop for the caption engine. */

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeMod = require("./store");

function dispatch(store, recorder, cmd, args) {
  if (mutations.MUTATING.indexOf(cmd) >= 0) {
    return mutations.apply(store, recorder, cmd, args);
  }
  if (cmd === "UNDO") {
    return history.handle_undo(store, recorder);
  }
  if (cmd === "LIST") {
    return query.handle_list(store, args);
  }
  if (cmd === "TOP") {
    return ranking.handle_top(store, args);
  }
  if (cmd === "STATS") {
    return analytics.handle_stats(store, args);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const store = storeMod.new_store();
  const recorder = new history.History();
  const output = [];
  const lines = text.split("\n");
  for (let pos = 0; pos < lines.length; pos += 1) {
    let raw = lines[pos];
    if (raw.endsWith("\r")) {
      raw = raw.slice(0, -1);
    }
    const tokens = parser.tokenize(raw);
    if (!tokens.length) {
      continue;
    }
    const cmd = tokens[0].toUpperCase();
    if (cmd === "QUIT") {
      break;
    }
    for (const row of dispatch(store, recorder, cmd, tokens.slice(1))) {
      output.push(row);
    }
  }
  return output;
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const rows = run(raw);
  if (rows.length) {
    process.stdout.write(rows.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}
