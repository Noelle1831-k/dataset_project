"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { DomainError } = require("./domain");
const { createOperationEngine } = require("./ops");
const { handleFilter } = require("./search");
const { handleReport } = require("./metrics");

function runLine(engine, raw) {
  const line = raw.trim();
  if (line.length === 0) return { lines: [], stop: false };
  const upper = line.toUpperCase();
  if (upper === "EXIT" || upper === "QUIT") return { lines: ["BYE"], stop: true };
  try {
    const { verb, fields } = tokenize(line);
    if (verb === "FILTER") {
      return { lines: handleFilter(engine.registry, fields), stop: false };
    }
    if (verb === "REPORT") {
      return { lines: handleReport(engine.registry, engine.journal, fields), stop: false };
    }
    return { lines: engine.apply(verb, fields), stop: false };
  } catch (error) {
    if (error instanceof LexError || error instanceof DomainError) {
      return { lines: [`ERR ${error.code}`], stop: false };
    }
    throw error;
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine();
  for (const raw of input.split(/\r?\n/)) {
    const result = runLine(engine, raw);
    if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { runLine, main };
