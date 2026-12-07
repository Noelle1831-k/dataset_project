"use strict";

const fs = require("fs");
const {
  FIELDS, argCount, isToken, parseStrict, splitLine, validKind,
  validateField, validateIdea,
} = require("./parser");
const { newStore } = require("./store");
const { doCreate, doDelete, doLink, doUpdate } = require("./mutations");
const { undoLast } = require("./history");
const { formatRank, rankPage } = require("./ranking");
const { findMatches } = require("./query");
const { formatStats } = require("./analytics");

function dispatch(store, command, tokens) {
  if (command === "CREATE") {
    if (!argCount(tokens, 6)) {
      return ["ERR ARG"];
    }
    const ideaId = parseStrict(tokens[0], 1, 9999);
    if (ideaId === null) {
      return ["ERR ARG"];
    }
    if (!validateIdea(tokens[1], tokens[2], tokens[3], tokens[4], tokens[5])) {
      return ["ERR ARG"];
    }
    return [doCreate(store, ideaId, parseStrict(tokens[1], 1, 999),
      tokens[2], tokens[3], tokens[4], parseStrict(tokens[5], 1, 100))];
  }
  if (command === "UPDATE") {
    if (!argCount(tokens, 3)) {
      return ["ERR ARG"];
    }
    const ideaId = parseStrict(tokens[0], 1, 9999);
    if (ideaId === null) {
      return ["ERR ARG"];
    }
    if (!FIELDS.includes(tokens[1])) {
      return ["ERR FIELD"];
    }
    if (!validateField(tokens[1], tokens[2])) {
      return ["ERR ARG"];
    }
    return [doUpdate(store, ideaId, tokens[1], tokens[2])];
  }
  if (command === "DELETE") {
    if (!argCount(tokens, 1)) {
      return ["ERR ARG"];
    }
    const ideaId = parseStrict(tokens[0], 1, 9999);
    if (ideaId === null) {
      return ["ERR ARG"];
    }
    return [doDelete(store, ideaId)];
  }
  if (command === "LINK") {
    if (!argCount(tokens, 3)) {
      return ["ERR ARG"];
    }
    const left = parseStrict(tokens[0], 1, 9999);
    const right = parseStrict(tokens[1], 1, 9999);
    const strength = parseStrict(tokens[2], 1, 9);
    if (left === null || right === null || strength === null) {
      return ["ERR ARG"];
    }
    return [doLink(store, left, right, strength)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 0) {
      return ["ERR ARG"];
    }
    return [undoLast(store)];
  }
  if (command === "RANK") {
    if (!argCount(tokens, 3)) {
      return ["ERR ARG"];
    }
    const page = parseStrict(tokens[0], 1, 999);
    const limit = parseStrict(tokens[1], 1, 50);
    if (page === null || limit === null) {
      return ["ERR ARG"];
    }
    if (tokens[2] !== "*" && !validKind(tokens[2])) {
      return ["ERR ARG"];
    }
    return formatRank(rankPage(store, page, limit, tokens[2]));
  }
  if (command === "FIND") {
    if (!argCount(tokens, 2)) {
      return ["ERR ARG"];
    }
    const page = parseStrict(tokens[0], 1, 999);
    if (page === null || !isToken(tokens[1])) {
      return ["ERR ARG"];
    }
    const matches = findMatches(store, page, tokens[1]);
    const lines = ["FIND " + String(matches.length)];
    for (const idea of matches) {
      lines.push("ITEM " + String(idea.id) + " " + idea.label);
    }
    return lines;
  }
  if (command === "STATS") {
    if (!argCount(tokens, 1)) {
      return ["ERR ARG"];
    }
    const page = tokens[0] === "*" ? 0 : parseStrict(tokens[0], 1, 999);
    if (page === null) {
      return ["ERR ARG"];
    }
    return [formatStats(store, page)];
  }
  return ["ERR CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = newStore();
  const output = [];
  for (const line of input.split("\n")) {
    const parsed = splitLine(line);
    if (parsed.command === "QUIT") {
      break;
    }
    if (!parsed.command) {
      continue;
    }
    for (const result of dispatch(store, parsed.command, parsed.tokens)) {
      output.push(result);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exit(main());
