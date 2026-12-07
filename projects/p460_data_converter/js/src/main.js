"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const HANDLERS = {
  DS: mutations.cmdDs,
  COL: mutations.cmdCol,
  ROW: mutations.cmdRow,
  SET: mutations.cmdSet,
  DELROW: mutations.cmdDelrow,
  CONV: query.cmdConv,
  SORT: ranking.cmdSort,
  TOP: ranking.cmdTop,
  STAT: analytics.cmdStat,
  UNDO: history.cmdUndo,
};

function dispatch(state, tokens) {
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, tokens[0])) {
    return "ERR SYNTAX";
  }
  return HANDLERS[tokens[0]](state, tokens.slice(1));
}

function main() {
  const state = store.newStore();
  const input = fs.readFileSync(0, "utf8");
  const out = [];
  for (const line of input.split(/\r?\n/)) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    out.push(dispatch(state, tokens));
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
