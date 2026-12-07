"use strict";

const fs = require("fs");
const { summarize } = require("./analytics");
const { History } = require("./history");
const { Mutations } = require("./mutations");
const parser = require("./parser");
const { audit } = require("./query");
const { Store } = require("./store");

function execute(tokens, store, history, mutations) {
  const command = tokens[0];
  const count = tokens.length;
  if (command === "SCAN") {
    if (count !== 5) {
      return ["ERR SYNTAX"];
    }
    const ident = tokens[1];
    const name = tokens[2];
    if (!parser.isValidId(ident)) {
      return ["ERR ID"];
    }
    if (!parser.isValidName(name)) {
      return ["ERR NAME"];
    }
    const severity = parser.parseSeverity(tokens[3]);
    if (severity === null) {
      return ["ERR SEVERITY"];
    }
    const size = parser.parseSize(tokens[4]);
    if (size === null) {
      return ["ERR SIZE"];
    }
    return [mutations.scan(ident, name, severity, size)];
  }
  if (command === "UPDATE") {
    if (count !== 4) {
      return ["ERR SYNTAX"];
    }
    const ident = tokens[1];
    if (!parser.isValidId(ident)) {
      return ["ERR ID"];
    }
    const severity = parser.parseSeverity(tokens[2]);
    if (severity === null) {
      return ["ERR SEVERITY"];
    }
    const size = parser.parseSize(tokens[3]);
    if (size === null) {
      return ["ERR SIZE"];
    }
    return [mutations.update(ident, severity, size)];
  }
  if (command === "ISOLATE" || command === "PURGE") {
    if (count !== 2) {
      return ["ERR SYNTAX"];
    }
    const ident = tokens[1];
    if (!parser.isValidId(ident)) {
      return ["ERR ID"];
    }
    if (command === "ISOLATE") {
      return [mutations.isolate(ident)];
    }
    return [mutations.purge(ident)];
  }
  if (command === "UNDO") {
    if (count > 2) {
      return ["ERR SYNTAX"];
    }
    let steps = 1;
    if (count === 2) {
      const parsed = parser.parseIntStrict(tokens[1]);
      if (!parsed.ok || parsed.value < 1 || parsed.value > 100) {
        return ["ERR UNDO_RANGE"];
      }
      steps = parsed.value;
    }
    return [mutations.undo(steps)];
  }
  if (command === "AUDIT") {
    if (count < 2 || count > 3) {
      return ["ERR SYNTAX"];
    }
    const status = parser.parseStatus(tokens[1]);
    if (status === null) {
      return ["ERR STATUS"];
    }
    let limit = 20;
    if (count === 3) {
      const parsed = parser.parseLimit(tokens[2]);
      if (parsed === null) {
        return ["ERR LIMIT"];
      }
      limit = parsed;
    }
    return audit(store, status, limit);
  }
  if (command === "STATS") {
    if (count !== 1) {
      return ["ERR SYNTAX"];
    }
    return [summarize(store)];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const mutations = new Mutations(store, history);
  const lines = input.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    const tokens = parser.tokenize(line);
    const outputs = execute(tokens, store, history, mutations);
    for (let j = 0; j < outputs.length; j += 1) {
      console.log(outputs[j]);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { execute, main };
