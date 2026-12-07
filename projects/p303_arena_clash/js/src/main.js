"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const lex = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const arena = require("./store");

function dispatch(st, hist, toks) {
  const cmd = lex.upperWord(toks[0]);
  if (cmd === "INIT") {
    return mutations.doInit(st, hist, toks);
  }
  if (cmd === "ADD") {
    return mutations.doAdd(st, hist, toks);
  }
  if (cmd === "ACT") {
    return mutations.doAct(st, hist, toks);
  }
  if (cmd === "TICK") {
    return mutations.doTick(st, hist, toks);
  }
  if (cmd === "UNDO") {
    return history.doUndo(st, hist, toks);
  }
  if (cmd === "QUERY") {
    return query.doQuery(st, toks);
  }
  if (cmd === "RANK") {
    return ranking.doRank(st, toks);
  }
  if (cmd === "STATS") {
    return analytics.doStats(st, toks);
  }
  if (cmd === "STATE") {
    return query.doState(st, toks);
  }
  return [lex.err("UNKNOWN_CMD")];
}

function run() {
  const st = new arena.Store();
  const hist = new history.History(arena.UNDO_LIMIT);
  const data = fs.readFileSync(0, "utf8");
  const parts = data.split("\n");
  let out = "";
  for (const raw of parts) {
    const toks = lex.tokenize(raw);
    if (toks.length === 0) {
      continue;
    }
    if (lex.upperWord(toks[0]) === "QUIT") {
      break;
    }
    for (const line of dispatch(st, hist, toks)) {
      out += line + "\n";
    }
  }
  process.stdout.write(out);
}

run();
