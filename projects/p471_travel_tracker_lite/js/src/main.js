"use strict";

// Stdin -> stdout command router for the travel tracker engine.

const fs = require("fs");
const { splitHead, parseIntStrict } = require("./parser");
const { makeStore, countOf, MAX_TRIPS } = require("./store");
const { mutAdd, mutUpd, mutDel } = require("./mutations");
const { histUndo } = require("./history");
const { normalizeMode, renderList } = require("./query");
const { renderTop, MAX_K } = require("./ranking");
const { buildStats } = require("./analytics");

function okLines(verb, tid, store) {
  return ["OK " + verb + " " + tid, "COUNT " + countOf(store)];
}

function dispatch(store, verb, args) {
  if (verb === "ADD") {
    if (args.length !== 7 && args.length !== 8) {
      return ["ERR SYNTAX"];
    }
    const acts = args.length === 7 ? "-" : args[7];
    const err = mutAdd(store, args[0], args[1], args[2], args[3], args[4], args[5], acts);
    if (err !== null) {
      return ["ERR " + err];
    }
    return okLines("ADD", args[0], store);
  }
  if (verb === "UPD") {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const err = mutUpd(store, args[0], args[1], args[2]);
    if (err !== null) {
      return ["ERR " + err];
    }
    return okLines("UPD", args[0], store);
  }
  if (verb === "DEL") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const err = mutDel(store, args[0]);
    if (err !== null) {
      return ["ERR " + err];
    }
    return okLines("DEL", args[0], store);
  }
  if (verb === "UNDO") {
    if (args.length > 1) {
      return ["ERR SYNTAX"];
    }
    let steps = 1;
    if (args.length === 1) {
      steps = parseIntStrict(args[0]);
      if (steps === null) {
        return ["ERR UNDO"];
      }
    }
    if (steps < 1 || steps > MAX_TRIPS) {
      return ["ERR UNDO"];
    }
    const err = histUndo(store, steps);
    if (err !== null) {
      return ["ERR " + err];
    }
    return ["OK UNDO " + steps, "COUNT " + countOf(store)];
  }
  if (verb === "LIST") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const mode = normalizeMode(args[0]);
    if (mode === null) {
      return ["ERR MODE"];
    }
    return renderList(store, mode);
  }
  if (verb === "TOP") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const k = parseIntStrict(args[0]);
    if (k === null || k < 1 || k > MAX_K) {
      return ["ERR K"];
    }
    return renderTop(store, k);
  }
  if (verb === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return buildStats(store);
  }
  return ["ERR SYNTAX"];
}

function runLines(rawLines) {
  const store = makeStore();
  const out = [];
  for (let i = 0; i < rawLines.length; i += 1) {
    const head = splitHead(rawLines[i]);
    if (head.verb === null) {
      continue;
    }
    if (head.verb === "QUIT") {
      break;
    }
    const lines = dispatch(store, head.verb, head.args);
    for (let j = 0; j < lines.length; j += 1) {
      out.push(lines[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = runLines(data.split(/\r?\n/));
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, runLines, main };
