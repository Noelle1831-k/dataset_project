"use strict";

const fs = require("fs");
const { parseArgs, tokenize } = require("./lexer");
const { filterRequests } = require("./search");
const { renderReport } = require("./metrics");
const { createOperationEngine } = require("./ops");

function createCliApp() {
  const engine = createOperationEngine();
  const routes = {
    REGISTER: engine.register,
    REQUEST: engine.request,
    DECIDE: engine.decide,
    CANCEL: engine.cancel,
    ROLLBACK: engine.rollback,
    FILTER: (args) => filterRequests(engine.registry, args),
    REPORT: (args) => renderReport(engine.registry, args),
  };

  function handle(command, raw) {
    if (!Object.prototype.hasOwnProperty.call(routes, command)) {
      return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
    }
    try {
      return { ok: true, lines: routes[command](parseArgs(raw)), stop: false };
    } catch (error) {
      const code = error && error.code ? error.code : "ARG";
      return { ok: false, lines: [`ERR ${code}`], stop: false };
    }
  }

  return { engine, routes, handle };
}

function main() {
  const app = createCliApp();
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    let parsed;
    try {
      parsed = tokenize(line);
    } catch (error) {
      const code = error && error.code ? error.code : "SYNTAX";
      console.log(`ERR ${code}`);
      continue;
    }
    if (parsed === null) continue;
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (parsed.raw.length > 0) {
        console.log("ERR ARG");
        continue;
      }
      break;
    }
    const result = app.handle(parsed.command, parsed.raw);
    for (const output of result.lines) console.log(output);
    if (result.stop) break;
  }
}

main();
