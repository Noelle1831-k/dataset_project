"use strict";

const fs = require("fs");
const { decodeOptions, isId, isName, splitLine, toInt } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { registerLearner, logSession, updateLearner, removeLearner } = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function parseRegister(tokens) {
  if (tokens.length !== 4 || !isId(tokens[1]) || !isName(tokens[2])) {
    return undefined;
  }
  const target = toInt(tokens[3], 1, 10000);
  if (target === undefined) {
    return undefined;
  }
  return { learnerId: tokens[1], name: tokens[2], target };
}

function routeReport(tokens, registry) {
  if (tokens.length < 2) {
    return ["ERR SYNTAX"];
  }
  if (tokens[1] === "ALL") {
    const options = decodeOptions(tokens.slice(2));
    const query = options === undefined ? undefined : search.buildQuery(options);
    if (query === undefined) {
      return ["ERR BAD_ARG"];
    }
    const rows = search.selectRows(registry.values(), query);
    const lines = rows.map((row) => metrics.renderDetail("ROW", row));
    return lines.concat([metrics.renderSummary(metrics.calculate(rows))]);
  }
  if (tokens.length !== 2 || !isId(tokens[1])) {
    return ["ERR SYNTAX"];
  }
  const learner = registry.get(tokens[1]);
  if (learner === undefined) {
    return ["ERR NOT_FOUND"];
  }
  return [metrics.renderDetail("REPORT", learner)];
}

function routeLeaderboard(tokens, registry) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  if (!["minutes", "vocab", "grammar", "mastery"].includes(tokens[1])) {
    return ["ERR BAD_ARG"];
  }
  const limit = toInt(tokens[2], 1, 100);
  if (limit === undefined) {
    return ["ERR BAD_ARG"];
  }
  const rows = search.leaderboard(registry.values(), tokens[1], limit);
  if (rows.length === 0) {
    return ["ERR EMPTY"];
  }
  const lines = [];
  let position = 1;
  for (const row of rows) {
    lines.push(metrics.renderRank(position, row, tokens[1],
      search.metricValue(row, tokens[1])));
    position += 1;
  }
  return lines;
}

function execute(tokens, registry, journal) {
  const command = tokens[0];
  if (command === "REGISTER") {
    const parsed = parseRegister(tokens);
    if (parsed === undefined) {
      return { lines: [tokens.length === 4 ? "ERR BAD_ARG" : "ERR SYNTAX"], stop: false };
    }
    return { lines: registerLearner(registry, journal, parsed.learnerId,
      parsed.name, parsed.target), stop: false };
  }
  if (command === "LOG") {
    if (tokens.length !== 5) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    const learnerId = tokens[1];
    if (!isId(learnerId)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const minutes = toInt(tokens[2], 0, 1440);
    const vocab = toInt(tokens[3], 0, 1000);
    const grammar = toInt(tokens[4], 0, 1000);
    if (minutes === undefined || vocab === undefined || grammar === undefined) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: logSession(registry, journal, learnerId, minutes, vocab,
      grammar), stop: false };
  }
  if (command === "UPDATE") {
    if (tokens.length !== 4) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    if (!isId(tokens[1])) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: updateLearner(registry, journal, tokens[1], tokens[2],
      tokens[3]), stop: false };
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: removeLearner(registry, journal, tokens[1]), stop: false };
  }
  if (command === "ROLLBACK") {
    if (tokens.length !== 2) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    const steps = toInt(tokens[1], 0, 1000);
    if (steps === undefined) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const restored = journal.replay(registry, steps);
    return { lines: ["OK ROLLBACK steps=" + steps + " restored=" + restored],
      stop: false };
  }
  if (command === "REPORT") {
    return { lines: routeReport(tokens, registry), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: routeLeaderboard(tokens, registry), stop: false };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split("\n")) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if ((tokens[0] === "EXIT" || tokens[0] === "QUIT") && tokens.length === 1) {
      break;
    }
    const result = execute(tokens, registry, journal);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
}

main();
