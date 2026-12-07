/* Branch router and stdin -> stdout protocol loop. */

const fs = require("fs");
const { ProtocolError, parseLine } = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const {
  parseFilter, filterEntries, renderFilter,
  parseLeaderboard, leaderboard, renderLeaderboard,
} = require("./search");
const { computeRollup, parseReport, renderReport } = require("./metrics");

const EXIT_TOKENS = ["EXIT", "QUIT"];

function handleFilter(registry, fields) {
  const criteria = parseFilter(fields);
  return renderFilter(filterEntries(registry, criteria));
}

function handleReport(registry, fields) {
  const spec = parseReport(fields);
  const entries = registry.allEntries().filter((entry) => (
    spec.key === "patient" ? entry.patient === spec.value : entry.symptom === spec.value
  ));
  const stats = computeRollup(entries);
  if (stats === null) {
    return ["ERR EMPTY"];
  }
  return [renderReport(spec.key, spec.value, stats)];
}

function handleLeaderboard(registry, fields) {
  const options = parseLeaderboard(fields);
  return renderLeaderboard(leaderboard(registry, options.symptom, options.rank));
}

function buildHandlers(engine, registry) {
  return {
    LOG: engine.handleLog,
    UPDATE: engine.handleUpdate,
    REMOVE: engine.handleRemove,
    ROLLBACK: engine.handleRollback,
    FILTER: (fields) => handleFilter(registry, fields),
    REPORT: (fields) => handleReport(registry, fields),
    LEADERBOARD: (fields) => handleLeaderboard(registry, fields),
  };
}

function runStream(lines, out) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const handlers = buildHandlers(engine, registry);
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    let parsed;
    try {
      parsed = parseLine(line);
    } catch (error) {
      if (error instanceof ProtocolError) {
        out.push(`ERR ${error.code}`);
        continue;
      }
      throw error;
    }
    const command = parsed.command;
    if (EXIT_TOKENS.indexOf(command) >= 0) {
      if (Object.keys(parsed.fields).length > 0) {
        out.push("ERR SYNTAX");
        continue;
      }
      out.push("BYE");
      return 0;
    }
    const handler = handlers[command];
    if (handler === undefined) {
      out.push("ERR SYNTAX");
      continue;
    }
    try {
      const produced = handler(parsed.fields);
      for (const row of produced) {
        out.push(row);
      }
    } catch (error) {
      if (error instanceof ProtocolError) {
        out.push(`ERR ${error.code}`);
        continue;
      }
      throw error;
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = [];
  runStream(text.split("\n"), out);
  if (out.length > 0) {
    process.stdout.write(`${out.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runStream, main };
