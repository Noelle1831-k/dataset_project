"use strict";

const fs = require("fs");

const { tokenizeLine } = require("./lexer");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const STOP_WORDS = new Set(["EXIT", "QUIT"]);

function formatReply(status, lines) {
  if (status !== "OK" && status !== "EMPTY") {
    return ["ERR " + status];
  }
  return lines;
}

function serve(input, write) {
  const engine = createEngine(createRegistry(), createJournal());
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenizeLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (STOP_WORDS.has(tokens[0].toUpperCase())) {
      break;
    }
    const reply = engine.run(raw);
    for (const line of formatReply(reply.status, reply.lines)) {
      write(line + "\n");
    }
  }
  return 0;
}

function main() {
  return serve(fs.readFileSync(0, "utf8"), (text) => process.stdout.write(text));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { serve, main };
