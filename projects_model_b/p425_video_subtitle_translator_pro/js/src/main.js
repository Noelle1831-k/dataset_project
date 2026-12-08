const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");

function createApplication() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const search = createSearch(registry);
  const routes = {
    REGISTER: operations.register,
    UPDATE: operations.update,
    FINALIZE: operations.finalize,
    REMOVE: operations.remove,
    ROLLBACK: operations.rollback,
    FILTER: search.filterJobs,
  };

  function handle(parsed) {
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (Object.keys(parsed.args).length > 0) {
        return { lines: ["ERR ARG"], stop: true };
      }
      return { lines: [], stop: true };
    }
    if (parsed.command === "REPORT") {
      if (Object.keys(parsed.args).length > 0) {
        return { lines: ["ERR ARG"], stop: false };
      }
      return { lines: evaluateMetrics(registry), stop: false };
    }
    const route = routes[parsed.command];
    if (route === undefined) {
      return { lines: ["ERR COMMAND"], stop: false };
    }
    const result = route(parsed.args);
    return { lines: result.lines, stop: false };
  }

  return { handle };
}

function runStream(text) {
  const app = createApplication();
  const lines = text.split("\n");
  for (const raw of lines) {
    const parsed = lexer.parseLine(raw);
    if (parsed.command === "") {
      continue;
    }
    if (parsed.error !== null) {
      console.log(`ERR ${parsed.error}`);
      continue;
    }
    const result = app.handle(parsed);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runStream(input);
}

main();

module.exports = { createApplication, runStream };
