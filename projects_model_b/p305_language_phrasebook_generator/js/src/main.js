"use strict";

const fs = require("fs");
const { decode } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function handleCommand(command, fields, engine) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) return { lines: ["ERR ARG"], stop: false };
    return { lines: [], stop: true };
  }
  return engine.execute(command, fields);
}

function runSession(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const source = input.split(/\r?\n/);
  const rendered = [];
  for (let index = 0; index < source.length; index += 1) {
    const parsed = decode(source[index]);
    if (parsed.command === null) continue;
    if (parsed.error !== null) {
      rendered.push("ERR " + parsed.error);
      continue;
    }
    const outcome = handleCommand(parsed.command, parsed.fields, engine);
    for (const line of outcome.lines) rendered.push(line);
    if (outcome.stop) break;
  }
  if (rendered.length > 0) process.stdout.write(rendered.join("\n") + "\n");
  return 0;
}

function main() {
  return runSession(fs.readFileSync(0, "utf8"));
}

if (require.main === module) process.exitCode = main();
