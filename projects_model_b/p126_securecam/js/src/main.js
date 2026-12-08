"use strict";

const fs = require("fs");
const { commandParts } = require("./lexer");
const { createEngine } = require("./ops");

const STOP_COMMANDS = ["EXIT", "QUIT"];

function createCliApp() {
  const engine = createEngine();

  function handleLine(line) {
    const parts = commandParts(line);
    if (parts.command === null) {
      return true;
    }
    if (STOP_COMMANDS.includes(parts.command)) {
      return false;
    }
    const result = engine.dispatch(parts.command, parts.args);
    for (let i = 0; i < result.lines.length; i += 1) {
      console.log(result.lines[i]);
    }
    return !result.stop;
  }

  function run(text) {
    const lines = text.split(/\r?\n/);
    for (let i = 0; i < lines.length; i += 1) {
      if (!handleLine(lines[i])) {
        break;
      }
    }
    return 0;
  }

  return { engine, handleLine, run };
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const app = createCliApp();
  app.run(text);
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { createCliApp, main };
