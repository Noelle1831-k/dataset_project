"use strict";

const fs = require("fs");

const { createJournal } = require("./journal");
const { ProtocolError, parseLine } = require("./lexer");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const STOP_WORDS = ["EXIT", "QUIT"];

function formatError(err) {
  return err.detail ? `ERR ${err.code} ${err.detail}` : `ERR ${err.code}`;
}

function runLine(engine, line) {
  try {
    const { cmd, tokens } = parseLine(line);
    if (!cmd) {
      return { lines: [], stop: false };
    }
    if (STOP_WORDS.includes(cmd)) {
      return { lines: [], stop: true };
    }
    return { lines: engine.dispatch(cmd, tokens), stop: false };
  } catch (err) {
    if (err instanceof ProtocolError) {
      return { lines: [formatError(err)], stop: false };
    }
    throw err;
  }
}

function main() {
  const engine = createEngine(createRegistry(), createJournal());
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const line of input.split("\n")) {
    const result = runLine(engine, line);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runLine, main };
