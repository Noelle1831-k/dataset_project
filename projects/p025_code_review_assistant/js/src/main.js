"use strict";

const fs = require("fs");
const { Engine, EngineError, dispatch } = require("./core");
const { isBlank, words } = require("./parser");

function runText(engine, raw) {
  const out = [];
  const lines = raw.split("\n");
  for (const line of lines) {
    if (isBlank(line)) {
      continue;
    }
    const parts = words(line);
    if (parts[0].toUpperCase() === "QUIT") {
      break;
    }
    let result;
    try {
      result = dispatch(engine, line.trim());
    } catch (err) {
      if (err instanceof EngineError) {
        result = [`ERR ${err.code}`];
      } else {
        result = ["ERR SYNTAX"];
      }
    }
    for (const item of result) {
      out.push(item);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const engine = new Engine();
  const lines = runText(engine, data);
  for (const line of lines) {
    process.stdout.write(line + "\n");
  }
}

main();
