"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function buildState() {
  return new store.Store();
}

function route(st, tokens) {
  const cmd = tokens[0].toUpperCase();
  if (cmd === "ADD") {
    return [mutations.addEntry(st, tokens)];
  }
  if (cmd === "SET") {
    return [mutations.setField(st, tokens)];
  }
  if (cmd === "DEL") {
    return [mutations.delEntry(st, tokens)];
  }
  if (cmd === "UNDO") {
    return [history.undo(st, tokens)];
  }
  if (cmd === "LIST") {
    return query.listEntries(st, tokens);
  }
  if (cmd === "RANK") {
    return ranking.rank(st, tokens);
  }
  if (cmd === "STATS") {
    return analytics.stats(st, tokens);
  }
  return ["ERR SYNTAX"];
}

function run(lines, out) {
  const st = buildState();
  for (const raw of lines) {
    const line = raw.replace(/\r$/, "");
    if (parser.isBlank(line)) {
      continue;
    }
    if (parser.isComment(line)) {
      continue;
    }
    const tokens = parser.tokenize(line);
    const head = tokens[0].toUpperCase();
    if (head === "QUIT" || head === "EOF") {
      break;
    }
    const rows = route(st, tokens);
    for (const row of rows) {
      out.push(row);
    }
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = [];
  const code = run(data.split("\n"), out);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return code;
}

if (require.main === module) {
  const code = main();
  process.exitCode = code;
}

module.exports = { buildState, route, run, main };
