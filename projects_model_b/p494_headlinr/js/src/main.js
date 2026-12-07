"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { isSlug, parseInteger, parseLine } = require("./lexer");
const { renderReport } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { renderFeed } = require("./search");

function handle(command, fields, engine) {
  const invalidKeys = (allowed) => Object.keys(fields).some((key) => !allowed.includes(key));
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) return { lines: ["ERR ARGS"], stop: false };
    return { lines: [], stop: true };
  }
  if (command === "PUBLISH") return { lines: engine.publish(fields), stop: false };
  if (command === "REVISE") return { lines: engine.revise(fields), stop: false };
  if (command === "RETRACT") return { lines: engine.retract(fields), stop: false };
  if (command === "PREF") return { lines: engine.setPreference(fields), stop: false };
  if (command === "HEADLINES") {
    if (invalidKeys(["topic", "source", "limit"])) {
      return { lines: ["ERR ARGS"], stop: false };
    }
    const topic = fields.topic ?? "*";
    const source = fields.source ?? "*";
    if ((topic !== "*" && !isSlug(topic)) || (source !== "*" && !isSlug(source))) {
      return { lines: ["ERR VALUE"], stop: false };
    }
    const limit = parseInteger(fields.limit ?? "10", 1, 100);
    if (limit === null) return { lines: ["ERR VALUE"], stop: false };
    return { lines: renderFeed(engine.registry, engine.preferences, topic, source, limit), stop: false };
  }
  if (command === "ROLLBACK") {
    if (invalidKeys(["steps"])) return { lines: ["ERR ARGS"], stop: false };
    const steps = parseInteger(fields.steps ?? "1", 1, 1000);
    if (steps === null) return { lines: ["ERR VALUE"], stop: false };
    const applied = engine.journal.rollback(steps, engine.registry, engine.preferences);
    return { lines: [`OK ROLLBACK applied=${applied}`], stop: false };
  }
  if (command === "REPORT") {
    if (Object.keys(fields).length > 0) return { lines: ["ERR ARGS"], stop: false };
    return { lines: renderReport(engine.registry, engine.preferences), stop: false };
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const output = [];
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const parsed = parseLine(raw);
    if (parsed.command === null) continue;
    let result;
    if (parsed.error !== null) result = { lines: [`ERR ${parsed.error}`], stop: false };
    else result = handle(parsed.command, parsed.fields, engine);
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
