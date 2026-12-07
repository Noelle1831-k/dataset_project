"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createEngine } = require("./ops");

const STOP_WORDS = ["EXIT", "QUIT"];

function handleLine(engine, raw) {
  let parsed;
  try {
    parsed = tokenize(raw);
  } catch (error) {
    const code = error instanceof LexError ? error.code : "INTERNAL";
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }
  if (parsed === null) {
    return { ok: true, lines: [], stop: false };
  }
  if (STOP_WORDS.includes(parsed.cmd)) {
    return { ok: true, lines: [], stop: true };
  }
  try {
    return { ok: true, lines: engine.execute(parsed.cmd, parsed.pairs), stop: false };
  } catch (error) {
    const code = error instanceof LexError ? error.code : "INTERNAL";
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }
}

function run(text, write) {
  const engine = createEngine();
  const rows = text.split("\n");
  for (let index = 0; index < rows.length; index += 1) {
    const outcome = handleLine(engine, rows[index]);
    for (const line of outcome.lines) {
      write(line);
    }
    if (outcome.stop) {
      break;
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = [];
  run(text, (line) => lines.push(line));
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleLine, run, main };
