// Command router and stdin -> stdout line protocol loop.
const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const STOP_COMMANDS = ["EXIT", "QUIT"];

function filterCommand(tokens, registry) {
  if (tokens.length !== 7 && tokens.length !== 8) {
    return ["ERR SYNTAX"];
  }
  const selection = lexer.decodeWindow(tokens.slice(1));
  if (selection.error !== undefined) {
    return ["ERR " + selection.error];
  }
  const hits = search.filterTiles(registry, selection.bounds, selection.top);
  return metrics.formatFilter(hits, registry.totalTiles());
}

function reportCommand(tokens, registry) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!lexer.isIdent(tokens[1])) {
    return ["ERR ARG"];
  }
  const mosaic = registry.mosaic(tokens[1]);
  if (mosaic === undefined) {
    return ["ERR NO_MOSAIC"];
  }
  return [metrics.formatReport(metrics.computeReport(registry, mosaic))];
}

function route(tokens, engine, registry) {
  const command = tokens[0];
  switch (command) {
    case "TILE":
      return { lines: engine.registerTile(tokens), stop: false };
    case "MOSAIC":
      return { lines: engine.createMosaic(tokens), stop: false };
    case "PLACE":
      return { lines: engine.placeTile(tokens), stop: false };
    case "CLEAR":
      return { lines: engine.clearCell(tokens), stop: false };
    case "FILTER":
      return { lines: filterCommand(tokens, registry), stop: false };
    case "REPORT":
      return { lines: reportCommand(tokens, registry), stop: false };
    case "ROLLBACK":
      return { lines: engine.rollback(tokens), stop: false };
    default:
      if (STOP_COMMANDS.includes(command)) {
        return { lines: [], stop: true };
      }
      return { lines: ["ERR SYNTAX"], stop: false };
  }
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const text = fs.readFileSync(0, "utf8");
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = lexer.tokenize(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = route(tokens, engine, registry);
    result.lines.forEach((line) => {
      process.stdout.write(line + "\n");
    });
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  return run();
}

module.exports = { run, main, route, filterCommand, reportCommand };

if (require.main === module) {
  process.exitCode = main();
}
