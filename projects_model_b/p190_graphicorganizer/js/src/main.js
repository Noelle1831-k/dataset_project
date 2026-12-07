// Command router and stdin-to-stdout CLI loop.
const fs = require("fs");
const { CliError, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { query } = require("./search");
const { computeStats, formatElement, formatRollback, requireStatFields } = require("./metrics");

function handleAdd(engine, fields) {
  return { lines: ["OK ADD id=" + engine.add(fields)], stop: false };
}

function handleUpdate(engine, fields) {
  return { lines: ["OK UPDATE id=" + engine.update(fields)], stop: false };
}

function dispatch(engine, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length !== 0) throw new CliError("ARG");
    return { lines: [], stop: true };
  }
  if (command === "GRID") {
    const grid = engine.setGrid(fields);
    return { lines: ["OK GRID cols=" + grid.cols + " rows=" + grid.rows +
      " cell=" + grid.cell + " gap=" + grid.gap], stop: false };
  }
  if (command === "ADD") return handleAdd(engine, fields);
  if (command === "UPDATE") return handleUpdate(engine, fields);
  if (command === "REMOVE") {
    return { lines: ["OK REMOVE id=" + engine.remove(fields)], stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: [formatRollback(engine.rollback(fields))], stop: false };
  }
  if (command === "FILTER") {
    const matches = query(engine.registry, fields);
    return { lines: matches.length ? matches.map(formatElement) : ["NONE"], stop: false };
  }
  if (command === "STATS") {
    requireStatFields(fields);
    return { lines: computeStats(engine.registry, engine.getGrid()), stop: false };
  }
  throw new CliError("UNKNOWN");
}

function run(text) {
  const engine = createEngine(createRegistry(), createJournal());
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) continue;
      const result = dispatch(engine, parsed.command, parsed.fields);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      if (!(error instanceof CliError)) throw error;
      console.log("ERR " + error.code);
    }
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run, dispatch };
