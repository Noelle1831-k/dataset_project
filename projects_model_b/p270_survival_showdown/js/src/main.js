"use strict";
const fs = require("fs");
const { tokenize } = require("./lexer");
const { currentWave } = require("./domain");
const { createEngine } = require("./ops");

function goodbye(engine) {
  if (!engine.initialized) {
    return "BYE score=0 kills=0 wave=0 tick=0";
  }
  return `BYE score=${engine.score} kills=${engine.kills} wave=${currentWave(engine.player, engine.kills)} tick=${engine.tick}`;
}

function run(text) {
  const engine = createEngine();
  const lines = [];
  for (const raw of text.split("\n")) {
    const parsed = tokenize(raw);
    if (parsed.command === null && parsed.error === null) {
      continue;
    }
    if (parsed.error) {
      lines.push("ERR " + parsed.error);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (Object.keys(parsed.tokens).length > 0) {
        lines.push("ERR BAD_ARG");
        continue;
      }
      lines.push(goodbye(engine));
      break;
    }
    const result = engine.handle(parsed.command, parsed.tokens);
    for (const line of result.lines) {
      lines.push(line);
    }
  }
  return lines;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = run(data);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, goodbye };
