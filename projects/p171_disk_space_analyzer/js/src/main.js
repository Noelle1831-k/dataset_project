"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const historyModule = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(verb, args, st, hist) {
  if (verb === "ADD") {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const name = parser.parseName(args[0]);
    const size = parser.parseUint(args[1]);
    const folder = parser.parseDir(args[2]);
    if (name === null || size === null || folder === null) {
      return ["ERR ARG"];
    }
    return [mutations.opAdd(st, hist, name, size, folder)];
  }
  if (verb === "UPD") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const eid = parser.parseUint(args[0]);
    const size = parser.parseUint(args[1]);
    if (eid === null || size === null || eid < 1) {
      return ["ERR ARG"];
    }
    return [mutations.opUpdate(st, hist, eid, size)];
  }
  if (verb === "DEL") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const eid = parser.parseUint(args[0]);
    if (eid === null || eid < 1) {
      return ["ERR ARG"];
    }
    return [mutations.opDelete(st, hist, eid)];
  }
  if (verb === "UNDO") {
    if (args.length > 1) {
      return ["ERR SYNTAX"];
    }
    let count = 1;
    if (args.length === 1) {
      count = parser.parseCount(args[0], parser.MAX_UNDO);
      if (count === null) {
        return ["ERR ARG"];
      }
    }
    return [historyModule.opUndo(st, hist, count)];
  }
  if (verb === "LIST") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const folder = args[0];
    if (folder !== "*" && parser.parseDir(folder) === null) {
      return ["ERR ARG"];
    }
    const floor = parser.parseUint(args[1]);
    if (floor === null) {
      return ["ERR ARG"];
    }
    return query.listRows(st, folder, floor);
  }
  if (verb === "TOP") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const k = parser.parseCount(args[0], parser.MAX_TOP);
    if (k === null) {
      return ["ERR ARG"];
    }
    return ranking.topRows(st, k);
  }
  if (verb === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [analytics.statsLine(st)];
  }
  if (verb === "DIRS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.dirsLines(st);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const st = new storeModule.Store();
  const hist = new historyModule.History();
  const lines = text.split(/\r?\n/);
  const out = [];
  for (const raw of lines) {
    const parsed = parser.classify(raw);
    if (parsed.verb === "") {
      continue;
    }
    if (parsed.verb === "QUIT") {
      break;
    }
    const results = dispatch(parsed.verb, parsed.args, st, hist);
    for (const line of results) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

main();
