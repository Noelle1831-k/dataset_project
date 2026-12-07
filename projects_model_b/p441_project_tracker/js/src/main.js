"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function inspect(registry, args) {
  const error = lexer.requireKeys(args, ["id"]);
  if (error) {
    return { error, lines: [] };
  }
  const pid = lexer.parseWord(args.id, 32);
  if (pid === null) {
    return { error: "BAD_ID", lines: [] };
  }
  const project = registry.get(pid);
  if (project === undefined) {
    return { error: "NOT_FOUND", lines: [] };
  }
  return { error: null, lines: [domain.renderProject(project)] };
}

function rollback(registry, journal, args) {
  const error = lexer.requireKeys(args, ["n"]);
  if (error) {
    return { error, lines: [] };
  }
  const count = lexer.parseInteger(args.n, 0, 1000000);
  if (count === null) {
    return { error: "BAD_N", lines: [] };
  }
  const state = journal.rollback(count);
  if (state === null) {
    return { error: "ROLLBACK_RANGE", lines: [] };
  }
  registry.restore(state);
  return { error: null, lines: ["OK ROLLBACK n=" + count + " count=" + registry.size()] };
}

function dispatch(registry, journal, verb, args) {
  if (verb === "EXIT" || verb === "QUIT") {
    return { stop: true, lines: [] };
  }
  let result;
  if (verb === "REGISTER") {
    result = ops.applyRegister(registry, journal, args);
  } else if (verb === "UPDATE") {
    result = ops.applyUpdate(registry, journal, args);
  } else if (verb === "REMOVE") {
    result = ops.applyRemove(registry, journal, args);
  } else if (verb === "ROLLBACK") {
    result = rollback(registry, journal, args);
  } else if (verb === "FILTER") {
    result = search.applyFilter(registry, args);
  } else if (verb === "REPORT") {
    result = { error: null, lines: metrics.buildReport(registry) };
  } else if (verb === "INSPECT") {
    result = inspect(registry, args);
  } else {
    result = { error: "UNKNOWN_CMD", lines: [] };
  }
  if (result.error !== null) {
    return { stop: false, lines: ["ERR " + result.error] };
  }
  return { stop: false, lines: result.lines };
}

function run() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split(/\r?\n/)) {
    const parsed = lexer.tokenize(raw);
    if (parsed.verb === null) {
      continue;
    }
    if (parsed.error !== null) {
      process.stdout.write("ERR " + parsed.error + "\n");
      continue;
    }
    const outcome = dispatch(registry, journal, parsed.verb, parsed.args);
    if (outcome.lines.length > 0) {
      process.stdout.write(outcome.lines.join("\n") + "\n");
    }
    if (outcome.stop) {
      break;
    }
  }
}

run();

module.exports = { dispatch, run };
