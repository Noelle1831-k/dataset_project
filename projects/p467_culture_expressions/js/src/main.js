"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addRecord, updateRecord, removeRecord } = require("./mutations");
const { parseFilters, listRecords } = require("./query");
const { parseRank, rankRecords, formatRank } = require("./ranking");
const { statsLine } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    const error = addRecord(store, history, args);
    return error ? ["ERR " + error] : ["OK ADD " + args[0]];
  }
  if (command === "UPDATE") {
    const result = updateRecord(store, history, args);
    if (result.error) {
      return ["ERR " + result.error];
    }
    return ["OK UPDATE " + args[0] + " " + args[1] + " " + result.value];
  }
  if (command === "REMOVE") {
    const error = removeRecord(store, history, args);
    return error ? ["ERR " + error] : ["OK REMOVE " + args[0]];
  }
  if (command === "LIST") {
    const parsed = parseFilters(args);
    if (parsed.error) {
      return ["ERR " + parsed.error];
    }
    const records = listRecords(store, parsed.filters);
    const lines = ["COUNT " + String(records.length)];
    for (let pos = 0; pos < records.length; pos += 1) {
      const record = records[pos];
      lines.push(
        "REC " + record.id + " " + record.culture + " " + record.form + " " +
        record.title + " " + String(record.duration) + " " + String(record.rating)
      );
    }
    return lines;
  }
  if (command === "RANK") {
    const parsed = parseRank(args);
    if (parsed.error) {
      return ["ERR " + parsed.error];
    }
    return formatRank(rankRecords(store, parsed.form, parsed.count));
  }
  if (command === "STATS") {
    return args.length > 0 ? ["ERR SYNTAX"] : [statsLine(store)];
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    const result = history.undo(store);
    if (result === null) {
      return ["ERR NO_HISTORY"];
    }
    return ["OK UNDO " + result[0] + " " + result[1]];
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      console.log("ERR SYNTAX");
      continue;
    }
    const output = dispatch(tokens, store, history);
    for (let pos = 0; pos < output.length; pos += 1) {
      console.log(output[pos]);
    }
  }
}

main();
