"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handleStats(db, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const iid = parser.parseIdent(args[0]);
  if (iid === null) {
    return ["ERR SYNTAX"];
  }
  const img = db.findImage(iid);
  if (img === null) {
    return ["ERR NO_IMG"];
  }
  return [analytics.formatStats(img, analytics.computeStats(img))];
}

function handleUndo(db, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const iid = parser.parseIdent(args[0]);
  if (iid === null) {
    return ["ERR SYNTAX"];
  }
  const img = db.findImage(iid);
  if (img === null) {
    return ["ERR NO_IMG"];
  }
  if (!history.undo(img)) {
    return ["ERR HIST_EMPTY"];
  }
  return ["OK UNDO " + img.id + " rev=" + img.rev];
}

function handleTop(db, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const iid = parser.parseIdent(args[0]);
  if (iid === null) {
    return ["ERR SYNTAX"];
  }
  const img = db.findImage(iid);
  if (img === null) {
    return ["ERR NO_IMG"];
  }
  const k = parser.parseInteger(args[1], 1, 100);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k > img.n) {
    return ["ERR RANGE"];
  }
  return ranking.renderTop(img, k);
}

function dispatch(db, toks) {
  const cmd = toks[0];
  const args = toks.slice(1);
  if (cmd === "DEF") {
    return mutations.define(db, args);
  }
  if (cmd === "LOAD") {
    return mutations.load(db, args);
  }
  if (cmd === "APPLY") {
    return mutations.apply(db, args);
  }
  if (cmd === "MIX") {
    return mutations.mix(db, args);
  }
  if (cmd === "UNDO") {
    return handleUndo(db, args);
  }
  if (cmd === "STATS") {
    return handleStats(db, args);
  }
  if (cmd === "TOP") {
    return handleTop(db, args);
  }
  if (cmd === "LIST") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    return query.cmdList(db);
  }
  return ["ERR SYNTAX"];
}

function run(lines) {
  const db = new store.Store();
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const toks = parser.tokenize(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      out.push("BYE");
      break;
    }
    for (const line of dispatch(db, toks)) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  const out = run(lines);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
