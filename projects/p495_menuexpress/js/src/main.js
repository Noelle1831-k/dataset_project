"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(st, hist, cmd, args) {
  if (cmd === "ADD_RESTAURANT") {
    return mutations.addRestaurant(st, hist, args);
  }
  if (cmd === "ADD_DISH") {
    return mutations.addDish(st, hist, args);
  }
  if (cmd === "MENU_ADD") {
    return mutations.menuAdd(st, hist, args);
  }
  if (cmd === "MENU_DROP") {
    return mutations.menuDrop(st, hist, args);
  }
  if (cmd === "MENU_SHOW") {
    return query.menuShowCommand(st, hist, args);
  }
  if (cmd === "SCHEDULE") {
    return mutations.schedule(st, hist, args);
  }
  if (cmd === "RANK") {
    return ranking.rankCommand(st, hist, args);
  }
  if (cmd === "STATS") {
    return analytics.statsCommand(st, hist, args);
  }
  if (cmd === "UNDO") {
    return history.undoCommand(st, hist, args);
  }
  return "ERR UNKNOWN_CMD";
}

function run(text) {
  const st = store.newState();
  const hist = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.splitTokens(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    console.log(dispatch(st, hist, tokens[0], tokens.slice(1)));
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main };
