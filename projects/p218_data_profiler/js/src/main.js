"use strict";

const fs = require("fs");
const { parseCommand, splitLine, parseInteger, validField } = require("./parser");
const { Store } = require("./store");
const { History, applyUndo } = require("./history");
const { createRow, updateRow, deleteRow } = require("./mutations");
const { runQuery } = require("./query");
const { rankRows, parseLimit } = require("./ranking");
const { profileReport } = require("./analytics");

function rowLine(row) {
  const score = row.score < 0 ? "_" : String(row.score);
  return "ROW " + row.id + " " + row.name + " " + score + " " + row.city;
}

function printRows(out, label, rows) {
  out.push(label + " " + rows.length);
  for (const row of rows) {
    out.push(rowLine(row));
  }
}

function handleQuery(store, args, out) {
  const field = args[0];
  const op = args[1];
  const target = args[2];
  if (!validField(field)) {
    return "ERR FIELD";
  }
  if (field === "score") {
    if (op !== "=" && op !== "!=" && op !== "<" && op !== "<=" && op !== ">" && op !== ">=") {
      return "ERR OP";
    }
    if (target !== "_" && parseInteger(target) === null) {
      return "ERR VALUE";
    }
  } else if (op !== "=" && op !== "!=" && op !== "~") {
    return "ERR OP";
  }
  printRows(out, "MATCH", runQuery(store, field, op, target));
  return null;
}

function dispatch(store, history, command, args, out) {
  if (command === "CREATE") {
    out.push(createRow(store, history, args));
  } else if (command === "UPDATE") {
    out.push(updateRow(store, history, args));
  } else if (command === "DELETE") {
    out.push(deleteRow(store, history, args));
  } else if (command === "UNDO") {
    out.push(applyUndo(store, history));
  } else if (command === "QUERY") {
    const message = handleQuery(store, args, out);
    if (message !== null) {
      out.push(message);
    }
  } else if (command === "RANK") {
    const limit = parseLimit(args[0]);
    if (limit === null) {
      out.push("ERR K");
      return;
    }
    printRows(out, "RANK", rankRows(store, limit));
  } else if (command === "PROFILE") {
    for (const line of profileReport(store)) {
      out.push(line);
    }
  } else {
    out.push("ERR SYNTAX");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const out = [];
  for (const raw of input.split(/\r?\n/)) {
    const tokens = splitLine(raw);
    if (!tokens.length) {
      continue;
    }
    const parsed = parseCommand(tokens);
    if (parsed === null) {
      out.push("ERR SYNTAX");
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    dispatch(store, history, parsed.command, parsed.args, out);
  }
  if (out.length) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
