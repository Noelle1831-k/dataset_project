"use strict";

const fs = require("fs");
const { COMMANDS, tokenize, parseFields } = require("./lexer");
const { composeEngine } = require("./ops");

function handleLine(composed, line) {
  if (line === "") {
    return null;
  }
  const tokens = tokenize(line);
  const command = tokens[0];
  if (!COMMANDS.includes(command)) {
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  }
  if (command === "EXIT") {
    if (tokens.length > 1) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: [], stop: true };
  }
  const parsed = parseFields(tokens.slice(1));
  if (parsed.error !== null) {
    return { lines: ["ERR " + parsed.error], stop: false };
  }
  if (command !== "INIT" && !composed.state.initialized) {
    return { lines: ["ERR NO_INIT"], stop: false };
  }
  const result = composed.engine.execute(command, parsed.fields);
  return { lines: result.lines, stop: false };
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const composed = composeEngine();
  for (const rawLine of text.split("\n")) {
    const outcome = handleLine(composed, rawLine.trim());
    if (outcome === null) {
      continue;
    }
    for (const output of outcome.lines) {
      console.log(output);
    }
    if (outcome.stop) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
