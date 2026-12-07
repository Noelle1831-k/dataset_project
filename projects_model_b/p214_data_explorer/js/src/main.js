"use strict";

const fs = require("fs");
const { tokenize, parseIntStrict, validId, renderErr } = require("./lexer");
const { createRegistry } = require("./registry");
const { createOperations } = require("./ops");
const { createJournal } = require("./journal");
const { filterObservations, validateFilterOp } = require("./search");
const { formatFilter, formatReport, summarize } = require("./metrics");

function createRouter() {
  const repo = createRegistry();
  const journal = createJournal();
  const engine = createOperations(repo, journal);
  const handlers = {
    REGISTER: engine.register,
    APPEND: engine.append,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    ROLLBACK: engine.rollback,
  };

  function handleFilter(args) {
    if (args.length !== 3 && args.length !== 4) {
      return [renderErr("ARGS")];
    }
    const datasetId = args[0];
    const op = args[1];
    const threshold = parseIntStrict(args[2]);
    const tag = args.length === 4 ? args[3] : undefined;
    if (!validId(datasetId)) {
      return [renderErr("ID")];
    }
    if (!validateFilterOp(op)) {
      return [renderErr("OP")];
    }
    if (threshold === null) {
      return [renderErr("NUMBER")];
    }
    if (tag !== undefined && !validId(tag)) {
      return [renderErr("TAG")];
    }
    const dataset = repo.resolve(datasetId);
    if (dataset === undefined) {
      return [renderErr("NO_DATASET")];
    }
    return formatFilter(filterObservations(dataset, op, threshold, tag));
  }

  function handleReport(args) {
    if (args.length !== 1) {
      return [renderErr("ARGS")];
    }
    const datasetId = args[0];
    if (!validId(datasetId)) {
      return [renderErr("ID")];
    }
    const dataset = repo.resolve(datasetId);
    if (dataset === undefined) {
      return [renderErr("NO_DATASET")];
    }
    return [formatReport(datasetId, summarize(dataset))];
  }

  function dispatch(cmd, args) {
    if (cmd === "EXIT" || cmd === "QUIT") {
      if (args.length > 0) {
        return { lines: [renderErr("ARGS")], stop: false };
      }
      return { lines: [], stop: true };
    }
    if (Object.prototype.hasOwnProperty.call(handlers, cmd)) {
      return { lines: handlers[cmd](args), stop: false };
    }
    if (cmd === "FILTER") {
      return { lines: handleFilter(args), stop: false };
    }
    if (cmd === "REPORT") {
      return { lines: handleReport(args), stop: false };
    }
    return { lines: [renderErr("CMD")], stop: false };
  }

  return { dispatch };
}

function processLines(lines) {
  const router = createRouter();
  const output = [];
  for (const raw of lines) {
    const parsed = tokenize(raw);
    if (parsed.length === 0) {
      continue;
    }
    let result;
    try {
      result = router.dispatch(parsed[0], parsed.slice(1));
    } catch (error) {
      result = { lines: [renderErr("INTERNAL")], stop: false };
    }
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = processLines(text.split("\n"));
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
}

if (require.main === module) {
  main();
}

module.exports = { createRouter, processLines };
