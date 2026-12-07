"use strict";

const fs = require("fs");
const {
  LexError,
  stripWhitespace,
  ensureKeys,
  parseInteger,
  tokenizeLine,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOpsEngine } = require("./ops");
const { resolveFilter, renderFilter } = require("./search");
const { renderReport } = require("./metrics");

function handleFilter(args, registry) {
  const filter = resolveFilter(args);
  return renderFilter(registry.allEntries(), filter);
}

function handleReport(args, registry) {
  ensureKeys(args, [], ["top"]);
  const topCount = parseInteger(args.top === undefined ? "3" : args.top, 0, 20);
  return renderReport(registry.allEntries(), topCount);
}

function dispatch(command, args, engine) {
  if (command === "REGISTER") {
    return { lines: engine.register(args), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(args), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.remove(args), stop: false };
  }
  if (command === "ANALYZE") {
    return { lines: engine.analyze(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(args), stop: false };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(args, engine.registry), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(args, engine.registry), stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) {
      throw new LexError("SYNTAX");
    }
    return { lines: [], stop: true };
  }
  throw new LexError("SYNTAX");
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOpsEngine(registry, journal);
  const output = [];
  const rawLines = fs.readFileSync(0, "utf8").split(/\r\n|\r|\n/);
  for (const raw of rawLines) {
    const line = stripWhitespace(raw);
    if (line === "") {
      continue;
    }
    try {
      const request = tokenizeLine(line);
      const result = dispatch(request.command, request.args, engine);
      output.push(...result.lines);
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error instanceof LexError ? error.code : "ARG";
      output.push(`ERR ${code}`);
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  process.exitCode = 0;
}

if (require.main === module) {
  run();
}

module.exports = {
  handleFilter,
  handleReport,
  dispatch,
  run,
};
