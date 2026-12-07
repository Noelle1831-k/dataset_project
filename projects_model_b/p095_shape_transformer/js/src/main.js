"use strict";

const fs = require("fs");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { createOperations } = require("./ops");
const { parseInteger, parseLine, requireKeys } = require("./lexer");

function makeResult(lines, stop) {
  return { ok: false, lines, stop: stop === true };
}

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  return { registry, journal, operations };
}

function handleFilter(cli, args) {
  const found = search.filterShapes(cli.registry.ordered(), args);
  if (found.error !== null) {
    return makeResult(["ERR " + found.error], false);
  }
  const lines = ["FILTER count=" + found.rows.length];
  for (const shape of found.rows) {
    lines.push(metrics.formatMatch(shape));
  }
  lines.push("END count=" + found.rows.length);
  return makeResult(lines, false);
}

function handleReport(cli, args) {
  const badKey = requireKeys(args, ["top"], []);
  if (badKey !== null) {
    return makeResult(["ERR " + badKey], false);
  }
  let top = null;
  if (args.top !== undefined) {
    top = parseInteger(args.top, 1, 10);
    if (top === null) {
      return makeResult(["ERR ARG"], false);
    }
  }
  const summary = metrics.summarize(cli.registry.ordered());
  const lines = [metrics.formatReport(summary, cli.journal.currentVersion())];
  if (top !== null) {
    const rows = search.leaderboard(cli.registry.ordered(), top);
    rows.forEach((shape, index) => {
      lines.push(metrics.formatTop(index + 1, shape));
    });
  }
  return makeResult(lines, false);
}

function handleCommand(cli, command, args) {
  if (command === "REGISTER") {
    return makeResult(cli.operations.register(args), false);
  }
  if (command === "TRANSFORM") {
    return makeResult(cli.operations.transform(args), false);
  }
  if (command === "REMOVE") {
    return makeResult(cli.operations.remove(args), false);
  }
  if (command === "ROLLBACK") {
    return makeResult(cli.operations.rollback(args), false);
  }
  if (command === "INSPECT") {
    const badKey = requireKeys(args, ["id"], ["id"]);
    if (badKey !== null) {
      return makeResult(["ERR " + badKey], false);
    }
    const shape = cli.registry.get(args.id);
    if (shape === null) {
      return makeResult(["ERR NOT_FOUND"], false);
    }
    return makeResult([metrics.formatShape(shape)], false);
  }
  if (command === "FILTER") {
    return handleFilter(cli, args);
  }
  if (command === "REPORT") {
    return handleReport(cli, args);
  }
  if (command === "EXIT" || command === "QUIT") {
    const badKey = requireKeys(args, [], []);
    if (badKey !== null) {
      return makeResult(["ERR " + badKey], false);
    }
    return makeResult([], true);
  }
  return makeResult(["ERR CMD"], false);
}

function runText(text) {
  const cli = createCli();
  const output = [];
  const lines = text.split(/\r?\n/);
  let stop = false;
  for (const raw of lines) {
    if (stop) {
      break;
    }
    const parsed = parseLine(raw);
    if (parsed.error !== null) {
      output.push("ERR " + parsed.error);
      continue;
    }
    if (parsed.command === null) {
      continue;
    }
    const result = handleCommand(cli, parsed.command, parsed.args);
    for (const line of result.lines) {
      output.push(line);
    }
    stop = result.stop;
  }
  return output;
}

function main() {
  const output = runText(fs.readFileSync(0, "utf8"));
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createCli, handleCommand, runText, main };
