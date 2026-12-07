"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handle(st, toks) {
  const cmd = toks[0].toUpperCase();
  if (cmd === "ADD") {
    const err = mutations.doAdd(st, toks);
    return err ? ["ERR " + err] : ["OK ADD " + toks[1]];
  }
  if (cmd === "UPDATE") {
    const err = mutations.doUpdate(st, toks);
    return err ? ["ERR " + err] : ["OK UPDATE " + toks[1]];
  }
  if (cmd === "DEL") {
    const err = mutations.doDel(st, toks);
    return err ? ["ERR " + err] : ["OK DEL " + toks[1]];
  }
  if (cmd === "LIMIT") {
    const err = mutations.doLimit(st, toks);
    return err ? ["ERR " + err] : ["OK LIMIT " + toks[1]];
  }
  if (cmd === "UNDO") {
    if (toks.length !== 2) {
      return ["ERR E_ARG"];
    }
    const steps = parser.parseInt(toks[1]);
    if (steps === null || steps < 1 || steps > 100000) {
      return ["ERR E_ARG"];
    }
    return ["OK UNDO " + history.undo(st, steps)];
  }
  if (cmd === "LIST") {
    const res = query.runList(st, toks);
    return res.err ? ["ERR " + res.err] : res.lines;
  }
  if (cmd === "RANK") {
    const res = ranking.runRank(st, toks);
    return res.err ? ["ERR " + res.err] : res.lines;
  }
  if (cmd === "REPORT") {
    if (toks.length !== 1) {
      return ["ERR E_ARG"];
    }
    return analytics.reportLines(st);
  }
  return ["ERR E_CMD"];
}

function run(text) {
  const st = new storeModule.Store();
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (line === "") {
      continue;
    }
    const toks = parser.tokenize(line);
    if (toks[0].toUpperCase() === "QUIT") {
      break;
    }
    const out = handle(st, toks);
    for (const row of out) {
      process.stdout.write(row + "\n");
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

main();
