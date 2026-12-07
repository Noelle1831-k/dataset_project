"use strict";

const fs = require("fs");
const { ParseError, tokenize } = require("./parser");
const { Battle } = require("./store");
const { History, undo } = require("./history");
const { add, update, remove, step } = require("./mutations");
const { query } = require("./query");
const { rank } = require("./ranking");
const { stats } = require("./analytics");

function dispatch(battle, history, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return add(battle, history, args);
  }
  if (command === "UPDATE") {
    return update(battle, history, args);
  }
  if (command === "DELETE") {
    return remove(battle, history, args);
  }
  if (command === "STEP") {
    return step(battle, history, args);
  }
  if (command === "QUERY") {
    return query(battle, args);
  }
  if (command === "RANK") {
    return rank(battle, args);
  }
  if (command === "STATS") {
    return stats(battle, args);
  }
  if (command === "UNDO") {
    return undo(battle, history, args);
  }
  throw new ParseError("ERR_CMD");
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const battle = new Battle();
  const history = new History();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      process.stdout.write("ERR ARG_COUNT\n");
      continue;
    }
    try {
      const output = dispatch(battle, history, tokens);
      if (output !== "") {
        process.stdout.write(output + "\n");
      }
    } catch (error) {
      if (error instanceof ParseError) {
        process.stdout.write(error.code + "\n");
      } else {
        process.stdout.write("ERR CMD\n");
      }
    }
  }
}

run();
