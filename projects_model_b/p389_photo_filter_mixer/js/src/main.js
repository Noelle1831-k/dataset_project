"use strict";

const fs = require("fs");
const { cleanLine, tokenize } = require("./lexer");
const { createEngine } = require("./ops");

function dispatch(engine, tokens) {
  const command = tokens[0];
  if (command === "DEFINE") {
    return engine.define(tokens);
  }
  if (command === "LOAD") {
    return engine.load(tokens);
  }
  if (command === "APPLY") {
    return engine.apply(tokens);
  }
  if (command === "ADJUST") {
    return engine.adjust(tokens);
  }
  if (command === "INSPECT") {
    return engine.inspect(tokens);
  }
  if (command === "SEARCH") {
    return engine.search(tokens);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(tokens);
  }
  return ["ERR CMD"];
}

function run(input) {
  const engine = createEngine();
  const output = [];
  let stopped = false;
  for (const raw of input.split(/\r?\n/)) {
    if (stopped) {
      break;
    }
    const text = cleanLine(raw);
    if (text === null) {
      continue;
    }
    const tokens = tokenize(text);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
      stopped = true;
      continue;
    }
    dispatch(engine, tokens).forEach((line) => {
      output.push(line);
    });
  }
  return output.length === 0 ? "" : `${output.join("\n")}\n`;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.stdout.write(run(input));
  return 0;
}

process.exitCode = main();
