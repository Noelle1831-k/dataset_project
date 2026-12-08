"use strict";

// Branch-table command router and buffered stdin-to-stdout event loop.

const fs = require("fs");
const { DomainError } = require("./domain");
const { LexError, lexLine, validToken } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations, requireOnly, requireFields } = require("./ops");
const { filterQuests, leaderboard } = require("./search");
const {
  computeStats, renderStats, renderQuest, renderRegister, renderUpdate,
  renderRollback, renderMatch, renderRank,
} = require("./metrics");

function errorLine(code) {
  return "ERR " + code;
}

function handle(command, fields, registry, journal, engine) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) {
      throw new LexError("ARG");
    }
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    const quest = engine.register(fields);
    return { lines: [renderRegister(quest, journal.historySize(quest.id))], stop: false };
  }
  if (command === "UPDATE") {
    const quest = engine.update(fields);
    return { lines: [renderUpdate(quest, journal.historySize(quest.id))], stop: false };
  }
  if (command === "ROLLBACK") {
    const result = engine.rollback(fields);
    const history = journal.historySize(result.quest.id);
    return { lines: [renderRollback(result.quest, result.steps, history)], stop: false };
  }
  if (command === "FILTER") {
    const selected = filterQuests(registry.allQuests(), fields);
    const lines = ["OK FILTER count=" + selected.length];
    for (const quest of selected) {
      lines.push(renderMatch(quest));
    }
    return { lines, stop: false };
  }
  if (command === "LEADERBOARD") {
    const result = leaderboard(registry.allQuests(), fields);
    const lines = ["OK LEADERBOARD count=" + result.rows.length + " metric=" + result.metric];
    for (let index = 0; index < result.rows.length; index += 1) {
      lines.push(renderRank(index + 1, result.rows[index], result.metric));
    }
    lines.push(renderStats(computeStats(registry.allQuests())));
    return { lines, stop: false };
  }
  if (command === "INSPECT") {
    requireOnly(fields, new Set(["id"]));
    requireFields(fields, ["id"]);
    if (!validToken(fields.id, 24)) {
      throw new LexError("ID");
    }
    const quest = registry.get(fields.id);
    if (quest === undefined) {
      throw new LexError("NOT_FOUND");
    }
    return { lines: [renderQuest(quest, journal.historySize(fields.id))], stop: false };
  }
  throw new LexError("CMD");
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const output = [];
  const lines = input.split("\n");
  for (const raw of lines) {
    try {
      const parsed = lexLine(raw);
      if (parsed === null) {
        continue;
      }
      const result = handle(parsed.command, parsed.fields, registry, journal, engine);
      for (const line of result.lines) {
        output.push(line);
      }
      if (result.stop) {
        break;
      }
    } catch (err) {
      output.push(errorLine(err && err.code ? err.code : "CMD"));
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { errorLine, handle, run, main };

if (require.main === module) {
  main();
}
