"use strict";

const fs = require("fs");
const { Engine } = require("./core");
const { isBlank, tokenize } = require("./parser");

function main() {
  const data = fs.readFileSync(0, "utf8");
  const engine = new Engine();
  const lines = data.split("\n");
  for (const raw of lines) {
    if (isBlank(raw)) {
      continue;
    }
    const tokens = tokenize(raw);
    if (tokens.length > 0 && tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = engine.handle(raw);
    if (result !== null) {
      process.stdout.write(result + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
