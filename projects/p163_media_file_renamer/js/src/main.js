"use strict";

const fs = require("fs");
const pr = require("./parser");
const mut = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");
const { History } = require("./history");

const MUTATORS = {
  ADD: mut.addMedia,
  UPD: mut.updateMedia,
  DEL: mut.deleteMedia,
  RENAME: mut.applyRename,
};

function cmdUndo(store, hist, args) {
  if (args.length > 1) {
    throw new pr.CmdError("ARG");
  }
  let count = 1;
  if (args.length === 1) {
    const value = pr.parseInteger(args[0]);
    if (value === null) {
      throw new pr.CmdError("ARG");
    }
    if (value < 1 || value > pr.HIST_MAX) {
      throw new pr.CmdError("RANGE");
    }
    count = value;
  }
  const left = hist.undo(count, store);
  return "OK UNDO " + count + " " + left;
}

function handle(store, hist, parts) {
  const cmd = parts[0].toUpperCase();
  const args = parts.slice(1);
  const actor = MUTATORS[cmd];
  if (actor !== undefined) {
    const snap = store.snapshot();
    const line = actor(store, args);
    hist.record(snap);
    return [line];
  }
  if (cmd === "UNDO") {
    return [cmdUndo(store, hist, args)];
  }
  if (cmd === "LIST") {
    return query.listFiles(store, args);
  }
  if (cmd === "RANK") {
    return ranking.rank(store, args);
  }
  if (cmd === "STATS") {
    pr.arity(args, 0);
    return [analytics.stats(store)];
  }
  throw new pr.CmdError("CMD");
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const store = new Store();
  const hist = new History();
  const out = [];
  const rows = raw.split(/\r?\n/);
  for (let i = 0; i < rows.length; i++) {
    const line = rows[i];
    if (line.trim() === "") {
      continue;
    }
    const parts = pr.tokenize(line);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0].toUpperCase() === "QUIT") {
      break;
    }
    try {
      const lines = handle(store, hist, parts);
      for (let j = 0; j < lines.length; j++) {
        out.push(lines[j]);
      }
    } catch (err) {
      if (err instanceof pr.CmdError) {
        out.push("ERR " + err.code);
        continue;
      }
      throw err;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
