"use strict";

const fs = require("fs");
const { LexError, parseLine } = require("./lexer");
const { renderReport, renderTasks } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { applyFilter, buildFilter } = require("./search");

function createCli() {
  const engine = createOperationEngine();

  function route(line) {
    let parsed;
    try {
      parsed = parseLine(line);
    } catch (error) {
      return { ok: false, lines: [`ERR ${error.code}`], stop: false };
    }
    if (parsed === null) {
      return { ok: true, lines: [], stop: false };
    }
    const { command, args } = parsed;
    if (command === "EXIT" || command === "QUIT") {
      return { ok: true, lines: [], stop: true };
    }
    try {
      if (command === "FILTER") {
        const spec = buildFilter(args);
        return {
          ok: true,
          lines: renderTasks(applyFilter(engine.repository.allTasks(), spec)),
          stop: false,
        };
      }
      if (command === "REPORT") {
        if (Object.keys(args).length > 0) {
          throw new LexError("SYNTAX");
        }
        const repo = engine.repository;
        return {
          ok: true,
          lines: renderReport(repo.allTasks(), repo.windowBegin, repo.windowEnd),
          stop: false,
        };
      }
      const methods = {
        REGISTER: engine.register,
        UPDATE: engine.update,
        REMOVE: engine.remove,
        WINDOW: engine.setWindow,
        SCHEDULE: engine.schedule,
        ROLLBACK: engine.rollback,
      };
      const method = methods[command];
      if (method === undefined) {
        throw new LexError("UNKNOWN");
      }
      return { ok: true, lines: method(args), stop: false };
    } catch (error) {
      const code = error instanceof LexError ? error.code : "SYNTAX";
      return { ok: false, lines: [`ERR ${code}`], stop: false };
    }
  }

  function run() {
    const input = fs.readFileSync(0, "utf8");
    const lines = input.split(/\r?\n/);
    for (let index = 0; index < lines.length; index += 1) {
      const result = route(lines[index]);
      for (const output of result.lines) {
        process.stdout.write(`${output}\n`);
      }
      if (result.stop) {
        break;
      }
    }
    return 0;
  }

  return { route, run };
}

if (require.main === module) {
  process.exitCode = createCli().run();
}

module.exports = { createCli };
