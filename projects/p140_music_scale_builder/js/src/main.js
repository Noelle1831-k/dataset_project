const fs = require("fs");

const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(state, hist, req, command) {
  if (command === "CREATE") {
    return mutations.createScale(state, hist, req);
  }
  if (command === "ADD") {
    return mutations.addDegree(state, hist, req);
  }
  if (command === "SET") {
    return mutations.setDegree(state, hist, req);
  }
  if (command === "DEL") {
    return mutations.deleteDegree(state, hist, req);
  }
  if (command === "RANGE") {
    return mutations.setRange(state, hist, req);
  }
  if (command === "SHOW") {
    return query.showScale(state, req);
  }
  if (command === "LIST") {
    return query.listScales(state, req);
  }
  if (command === "TOP") {
    return ranking.topScales(state, req);
  }
  if (command === "STATS") {
    return analytics.stats(state, req);
  }
  if (command === "UNDO") {
    return history.undoCommand(state, hist, req);
  }
  return "ERR SYNTAX";
}

function run(text) {
  const state = new store.State();
  const hist = new history.History();
  const lines = text.split("\n");
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      break;
    }
    const req = new parser.Request(tokens);
    console.log(dispatch(state, hist, req, command));
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
