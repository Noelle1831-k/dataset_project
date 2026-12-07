"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function parseOrError(text, low, high, code) {
  const value = parser.parseInteger(text, low, high);
  return { ok: value !== null, value, error: value === null ? code : null };
}

function handle(fields, state) {
  const command = fields[0].toUpperCase();
  if (command === "ADD") {
    if (fields.length !== 5) {
      return "ERR ARGS";
    }
    const idCheck = parseOrError(fields[1], 1, 999999, "ERR ID");
    if (!idCheck.ok) {
      return idCheck.error;
    }
    const lineCheck = parseOrError(fields[3], 1, 1000000000, "ERR LINE");
    if (!lineCheck.ok) {
      return lineCheck.error;
    }
    if (!parser.validName(fields[2], parser.FILE_LEN)) {
      return "ERR FILE";
    }
    const tokens = parser.parseTokens(fields[4]);
    if (tokens === null) {
      return "ERR TOKENS";
    }
    const error = mutations.addBlock(state, idCheck.value, fields[2], lineCheck.value, tokens);
    return error !== null ? error : `OK ADD ${idCheck.value}`;
  }
  if (command === "UPDATE") {
    if (fields.length !== 5) {
      return "ERR ARGS";
    }
    const idCheck = parseOrError(fields[1], 1, 999999, "ERR ID");
    if (!idCheck.ok) {
      return idCheck.error;
    }
    const lineCheck = parseOrError(fields[3], 1, 1000000000, "ERR LINE");
    if (!lineCheck.ok) {
      return lineCheck.error;
    }
    if (!parser.validName(fields[2], parser.FILE_LEN)) {
      return "ERR FILE";
    }
    const tokens = parser.parseTokens(fields[4]);
    if (tokens === null) {
      return "ERR TOKENS";
    }
    const error = mutations.updateBlock(state, idCheck.value, fields[2], lineCheck.value, tokens);
    return error !== null ? error : `OK UPDATE ${idCheck.value}`;
  }
  if (command === "DELETE") {
    if (fields.length !== 2) {
      return "ERR ARGS";
    }
    const idCheck = parseOrError(fields[1], 1, 999999, "ERR ID");
    if (!idCheck.ok) {
      return idCheck.error;
    }
    const error = mutations.deleteBlock(state, idCheck.value);
    return error !== null ? error : `OK DELETE ${idCheck.value}`;
  }
  if (command === "UNDO") {
    if (fields.length !== 1) {
      return "ERR ARGS";
    }
    const result = history.undo(state);
    return result.error !== null ? result.error : result.message;
  }
  if (command === "DUP") {
    if (fields.length !== 2 && fields.length !== 3) {
      return "ERR ARGS";
    }
    const thresholdCheck = parseOrError(fields[1], 0, 10000, "ERR NUM");
    if (!thresholdCheck.ok) {
      return thresholdCheck.error;
    }
    let limit = 20;
    if (fields.length === 3) {
      const limitCheck = parseOrError(fields[2], 1, 100, "ERR LIMIT");
      if (!limitCheck.ok) {
        return limitCheck.error;
      }
      limit = limitCheck.value;
    }
    ranking.findPairs(state, thresholdCheck.value, limit);
    return null;
  }
  if (command === "LIST") {
    if (fields.length !== 4) {
      return "ERR ARGS";
    }
    if (!parser.validPrefix(fields[1])) {
      return "ERR PREFIX";
    }
    const minCheck = parseOrError(fields[2], 1, 1000000000, "ERR LINE");
    if (!minCheck.ok) {
      return minCheck.error;
    }
    const maxCheck = parseOrError(fields[3], 1, 1000000000, "ERR LINE");
    if (!maxCheck.ok) {
      return maxCheck.error;
    }
    if (minCheck.value > maxCheck.value) {
      return "ERR RANGE";
    }
    for (const line of query.listBlocks(state, fields[1], minCheck.value, maxCheck.value)) {
      console.log(line);
    }
    return null;
  }
  if (command === "STATS") {
    if (fields.length !== 1) {
      return "ERR ARGS";
    }
    analytics.statsLines(state);
    return null;
  }
  return "ERR UNKNOWN";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const state = store.newStore();
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const fields = parser.splitFields(line);
    if (fields[0].toUpperCase() === "QUIT") {
      if (fields.length === 1) {
        return;
      }
      console.log("ERR ARGS");
      continue;
    }
    const message = handle(fields, state);
    if (message !== null) {
      console.log(message);
    }
  }
}

main();
