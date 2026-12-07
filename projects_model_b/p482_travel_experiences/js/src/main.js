"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { renderReport } = require("./metrics");
const { createEngine } = require("./ops");
const { renderFilter, renderLeaderboard } = require("./search");

const EXIT_WORDS = ["EXIT", "QUIT"];

function createRouter() {
  // Dispatches tokenized lines to the engine, search or metrics.
  const engine = createEngine();

  function dispatch(line) {
    const { command, fields } = lexer.tokenize(line);
    if (engine.handles(command)) {
      return engine.execute(command, fields);
    }
    const entries = engine.repo.entries();
    if (command === "FILTER") {
      return renderFilter(entries, fields);
    }
    if (command === "LEADERBOARD") {
      return renderLeaderboard(entries, fields);
    }
    if (command === "REPORT") {
      if (fields.length > 0) {
        throw lexer.fail("EXTRA_ARG");
      }
      return renderReport(entries);
    }
    throw lexer.fail("UNKNOWN_CMD");
  }

  return { dispatch };
}

function run(text) {
  // Consume lines until EOF or an explicit exit word.
  const router = createRouter();
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    if (EXIT_WORDS.includes(line.split(/\s+/)[0].toUpperCase())) {
      break;
    }
    try {
      for (const out of router.dispatch(line)) {
        console.log(out);
      }
    } catch (error) {
      if (error && error.code) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR INTERNAL");
      }
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

if (require.main === module) {
  main();
}

module.exports = { createRouter, run };
