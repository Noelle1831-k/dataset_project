"use strict";

const fs = require("fs");
const { tokenizeLine, decodeEnum, decodeInt, CliError } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterProjects, leaderboard, metricValue, parseFilter } = require("./search");
const { renderProject, renderReport } = require("./metrics");

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  return {
    dispatch(tokens) {
      const command = tokens[0].toUpperCase();
      const args = tokens.slice(1);
      if (command === "EXIT" || command === "QUIT") {
        if (args.length !== 0) {
          throw new CliError("SYNTAX");
        }
        return { ok: true, lines: [], stop: true };
      }
      if (command === "REGISTER") {
        return { ok: true, lines: engine.register(args), stop: false };
      }
      if (command === "UPDATE") {
        return { ok: true, lines: engine.update(args), stop: false };
      }
      if (command === "REMOVE") {
        return { ok: true, lines: engine.remove(args), stop: false };
      }
      if (command === "ROLLBACK") {
        return { ok: true, lines: engine.rollback(args), stop: false };
      }
      if (command === "FILTER") {
        const spec = parseFilter(args);
        const selected = filterProjects(registry.allProjects(), spec);
        const lines = ["OK FILTER count=" + selected.length];
        for (const project of selected) {
          lines.push(renderProject(project));
        }
        return { ok: true, lines: lines, stop: false };
      }
      if (command === "LEADERBOARD") {
        if (args.length !== 2) {
          throw new CliError("SYNTAX");
        }
        const metric = decodeEnum(args[0], ["progress", "spend", "risk"]);
        const top = decodeInt(args[1], 1, 100);
        const ranked = leaderboard(registry.allProjects(), metric, top);
        const lines = ["OK LEADERBOARD metric=" + metric + " count=" + ranked.length];
        ranked.forEach((project, index) => {
          lines.push("RANK rank=" + (index + 1) + " id=" + project.ident +
            " value=" + metricValue(project, metric));
        });
        return { ok: true, lines: lines, stop: false };
      }
      if (command === "REPORT") {
        if (args.length !== 0) {
          throw new CliError("SYNTAX");
        }
        return { ok: true, lines: [renderReport(registry.allProjects())], stop: false };
      }
      throw new CliError("UNKNOWN");
    },
  };
}

function runSession(text) {
  const router = createRouter();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = tokenizeLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = router.dispatch(tokens);
    } catch (error) {
      if (error instanceof CliError) {
        output.push("ERR " + error.code);
        continue;
      }
      throw error;
    }
    output.push(...result.lines);
    if (result.stop) {
      return { lines: output, status: 0 };
    }
  }
  return { lines: output, status: 0 };
}

function main() {
  const result = runSession(fs.readFileSync(0, "utf8"));
  if (result.lines.length > 0) {
    process.stdout.write(result.lines.join("\n") + "\n");
  }
  return result.status;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createRouter, runSession, main };
