// Command router and stdin to stdout execution loop.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeMod = require("./store");

const STATE_CHANGING = [
  "ADD_REP",
  "ADD_TERR",
  "ASSIGN",
  "RECORD",
  "UNASSIGN",
  "SET_ACTIVE",
  "DEL_REP",
];

function doUndo(state, hist, rest) {
  const tokens = parser.tokenize(rest);
  if (tokens.length > 1) {
    return ["ERR ARGS"];
  }
  let count = 1;
  if (tokens.length === 1) {
    count = parser.parseNonNegative(tokens[0]);
    if (count === null) {
      return ["ERR ARGS"];
    }
    if (count < 1) {
      return ["ERR DOMAIN"];
    }
  }
  const replayed = hist.undo(state, count);
  if (replayed === null) {
    return ["ERR NOHIST"];
  }
  return ["OK UNDO " + replayed];
}

function dispatch(state, hist, cmd, rest) {
  if (cmd === "ADD_REP") {
    return mutations.cmdAddRep(state, hist, rest);
  }
  if (cmd === "ADD_TERR") {
    return mutations.cmdAddTerr(state, hist, rest);
  }
  if (cmd === "ASSIGN") {
    return mutations.cmdAssign(state, hist, rest);
  }
  if (cmd === "RECORD") {
    return mutations.cmdRecord(state, hist, rest);
  }
  if (cmd === "UNASSIGN") {
    return mutations.cmdUnassign(state, hist, rest);
  }
  if (cmd === "SET_ACTIVE") {
    return mutations.cmdSetActive(state, hist, rest);
  }
  if (cmd === "DEL_REP") {
    return mutations.cmdDelRep(state, hist, rest);
  }
  if (cmd === "QUERY") {
    return query.cmdQuery(state, rest);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(state, rest);
  }
  if (cmd === "STATS") {
    return analytics.cmdStats(state, rest);
  }
  if (cmd === "UNDO") {
    return doUndo(state, hist, rest);
  }
  if (cmd === "QUIT") {
    return null;
  }
  return ["ERR SYNTAX"];
}

function runText(text) {
  const state = new storeMod.Store();
  const hist = new history.History();
  const out = [];
  const rows = String(text).split(/\r?\n/);
  for (const raw of rows) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const { cmd, rest } = parser.headAndRest(line);
    const name = cmd.toUpperCase();
    const result = dispatch(state, hist, name, rest);
    if (result === null) {
      break;
    }
    for (const ln of result) {
      out.push(ln);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  for (const ln of runText(text)) {
    console.log(ln);
  }
}

module.exports = { STATE_CHANGING, doUndo, dispatch, runText, main };

main();
