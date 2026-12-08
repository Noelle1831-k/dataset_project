// Command router and stdin -> stdout session loop.
const fs = require("fs");
const { parseLine, ensureKeys, decodeId } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterSegments, evaluateLeaderboard, orderedSegments } = require("./search");
const { aggregateLine, reportEntityLine } = require("./metrics");

const REPORT_KEYS = new Set(["id"]);

function createWatcher() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);

  function report(params) {
    ensureKeys(params, REPORT_KEYS);
    if (Object.prototype.hasOwnProperty.call(params, "id")) {
      const segment = registry.get(decodeId(params));
      if (segment === undefined) {
        throw Object.assign(new Error("NOT_FOUND"), { code: "NOT_FOUND" });
      }
      return { ok: true, lines: [reportEntityLine(segment)] };
    }
    const segments = registry.allSegments();
    const topId = segments.length === 0 ? "-" : orderedSegments(segments)[0].id;
    return {
      ok: true,
      lines: [aggregateLine(segments, registry.statusCounts(), topId)],
    };
  }

  function dispatch(verb, params) {
    if (verb === "REGISTER") {
      return engine.register(params);
    }
    if (verb === "UPDATE") {
      return engine.update(params);
    }
    if (verb === "REMOVE") {
      return engine.remove(params);
    }
    if (verb === "ROLLBACK") {
      return engine.rollback(params);
    }
    if (verb === "FILTER") {
      return filterSegments(registry, params);
    }
    if (verb === "LEADERBOARD") {
      return evaluateLeaderboard(registry, params);
    }
    if (verb === "REPORT") {
      return report(params);
    }
    if (verb === "EXIT") {
      ensureKeys(params, new Set());
      return { ok: true, lines: [], stop: true };
    }
    throw Object.assign(new Error("SYNTAX"), { code: "SYNTAX" });
  }

  return { dispatch, registry, journal, engine };
}

function resolveErrorCode(error) {
  if (error && typeof error.code === "string" && /^[A-Z_]+$/.test(error.code)) {
    return error.code;
  }
  return "SYNTAX";
}

function runText(text, write) {
  const watcher = createWatcher();
  const output = write || ((line) => process.stdout.write(line + "\n"));
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    try {
      const parsed = parseLine(rawLine);
      if (parsed === null) {
        continue;
      }
      const result = watcher.dispatch(parsed.verb, parsed.params);
      for (const line of result.lines) {
        output(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      output("ERR " + resolveErrorCode(error));
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  runText(text);
}

if (require.main === module) {
  main();
}

module.exports = { createWatcher, resolveErrorCode, runText };
