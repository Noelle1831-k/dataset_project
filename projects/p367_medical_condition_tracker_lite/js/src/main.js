"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, history, tokens) {
  const cmd = tokens[0].toUpperCase();
  if (cmd === "ADD") {
    return mutations.addCondition(store, history, tokens);
  }
  if (cmd === "LOG") {
    return mutations.logEntry(store, history, tokens);
  }
  if (cmd === "UPDATE") {
    return mutations.updateCondition(store, history, tokens);
  }
  if (cmd === "RESOLVE") {
    return mutations.resolveCondition(store, history, tokens);
  }
  if (cmd === "DEL") {
    return mutations.deleteCondition(store, history, tokens);
  }
  if (cmd === "LIST") {
    return query.listConditions(store, history, tokens);
  }
  if (cmd === "RANK") {
    return ranking.rankConditions(store, history, tokens);
  }
  if (cmd === "STATS") {
    return analytics.stats(store, history, tokens);
  }
  if (cmd === "TREND") {
    return query.trend(store, history, tokens);
  }
  if (cmd === "UNDO") {
    return history.undo(store, tokens);
  }
  if (cmd === "QUIT") {
    return { ok: true, lines: [], quit: true };
  }
  return { ok: false, lines: ["ERR CMD"] };
}

function run(text) {
  const store = new Store();
  const history = new History();
  const out = [];
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(store, history, tokens);
    if (result.quit === true) {
      break;
    }
    for (let j = 0; j < result.lines.length; j += 1) {
      out.push(result.lines[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = run(data);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { run, dispatch, main };
