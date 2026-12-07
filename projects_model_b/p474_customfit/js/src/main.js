"use strict";

const fs = require("fs");
const { tokenizeLine } = require("./lexer");
const { createEngine } = require("./ops");

function runStream(text) {
  const engine = createEngine();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const parsed = tokenizeLine(raw);
    if (parsed.kind === "blank") continue;
    if (parsed.kind === "error") {
      console.log("ERR " + parsed.code);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") return 0;
    const output = engine.execute(parsed.command, parsed.args);
    for (const line of output) console.log(line);
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runStream(input);
}

process.exitCode = main();
