#!/usr/bin/env node
// Command table and stdin-to-stdout dispatch loop.
const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const opsModule = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const KNOWN = ["REGISTER", "INGEST", "REVISE", "ROLLBACK", "FILTER", "FORECAST"];

function execute(command, args, registry, operations) {
  if (command === "REGISTER") {
    const status = operations.register(args);
    if (status !== domain.ST.OK) {
      return { status, lines: [] };
    }
    const series = registry.find(args.id);
    return { status, lines: ["OK REGISTER id=" + args.id + " label=" + series.label] };
  }
  if (command === "INGEST") {
    const status = operations.ingest(args);
    if (status !== domain.ST.OK) {
      return { status, lines: [] };
    }
    const series = registry.find(args.id);
    return { status, lines: ["OK INGEST id=" + args.id + " n=" +
      series.values.length + " value=" + series.values[series.values.length - 1]] };
  }
  if (command === "REVISE") {
    const status = operations.revise(args);
    if (status !== domain.ST.OK) {
      return { status, lines: [] };
    }
    const series = registry.find(args.id);
    const point = Number.parseInt(args.point, 10);
    return { status, lines: ["OK REVISE id=" + args.id + " point=" + point +
      " value=" + series.values[point - 1] + " n=" + series.values.length] };
  }
  if (command === "ROLLBACK") {
    const status = operations.rollback(args);
    if (status !== domain.ST.OK) {
      return { status, lines: [] };
    }
    const steps = Number.parseInt(args.steps, 10);
    return { status, lines: ["OK ROLLBACK steps=" + steps + " undone=" + steps] };
  }
  if (command === "FILTER") {
    return search.filterSeries(registry, args);
  }
  return metrics.forecastLines(registry, args);
}

function main() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const operations = opsModule.createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const parsed = lexer.parseLine(lines[index]);
      if (parsed === null) {
        continue;
      }
      const { command, args } = parsed;
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(args).length > 0) {
          console.log("ERR ARG");
          continue;
        }
        break;
      }
      if (!KNOWN.includes(command)) {
        console.log("ERR CMD");
        continue;
      }
      const result = execute(command, args, registry, operations);
      if (result.status !== domain.ST.OK) {
        console.log("ERR " + domain.STATUS_TEXT[result.status]);
      } else {
        for (let lineIndex = 0; lineIndex < result.lines.length; lineIndex += 1) {
          console.log(result.lines[lineIndex]);
        }
      }
    } catch (error) {
      if (error instanceof lexer.LexError) {
        console.log("ERR " + error.code);
      } else {
        console.log("ERR ARG");
      }
    }
  }
}

main();
