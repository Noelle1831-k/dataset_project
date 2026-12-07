const fs = require("fs");

const { History } = require("./history");
const { execute: mutate } = require("./mutations");
const { parseIntStrict, tokenize } = require("./parser");
const { execute: query } = require("./query");
const { Store } = require("./store");

function handleUndo(store, history, tokens) {
  if (tokens.length !== 2) {
    return "ERR BAD_ARGS";
  }
  const count = parseIntStrict(tokens[1]);
  if (count === null) {
    return "ERR BAD_ARGS";
  }
  if (count < 1 || count > 100000) {
    return "ERR RANGE";
  }
  const actual = history.undo(count, store);
  return `UNDONE ${actual}`;
}

function dispatch(store, history, tokens) {
  const command = tokens[0];
  if (command === "QUERY") {
    return query(store, tokens);
  }
  if (command === "UNDO") {
    return handleUndo(store, history, tokens);
  }
  return mutate(store, history, tokens);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    console.log(dispatch(store, history, tokens));
  }
}

main();
