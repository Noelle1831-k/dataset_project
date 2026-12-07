"use strict";

const fs = require("fs");
const { splitFields, isToken, parseIntToken } = require("./parser");
const { Vault } = require("./store");
const { addAccount, updateAccount, deleteAccount, MAX_ID } = require("./mutations");
const { History, rollback } = require("./history");
const { showAccount, listAccounts } = require("./query");
const { rankReport } = require("./ranking");
const { statsReport } = require("./analytics");

function listCommand(vault, tokens) {
  if (tokens.length > 3) {
    return "ERR SYNTAX";
  }
  let minScore = 0;
  let prefix = null;
  if (tokens.length >= 2) {
    minScore = parseIntToken(tokens[1], 0, 100);
    if (minScore === null) {
      return "ERR ARG";
    }
  }
  if (tokens.length === 3) {
    if (!isToken(tokens[2])) {
      return "ERR ARG";
    }
    prefix = tokens[2];
  }
  return listAccounts(vault, minScore, prefix);
}

function dispatch(tokens, vault, history) {
  const command = tokens[0];
  if (command === "ADD") {
    return addAccount(vault, history, tokens);
  }
  if (command === "UPDATE") {
    return updateAccount(vault, history, tokens);
  }
  if (command === "DEL") {
    return deleteAccount(vault, history, tokens);
  }
  if (command === "SHOW") {
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const id = parseIntToken(tokens[1], 1, MAX_ID);
    if (id === null) {
      return "ERR ARG";
    }
    return showAccount(vault, id);
  }
  if (command === "LIST") {
    return listCommand(vault, tokens);
  }
  if (command === "RANK") {
    return rankReport(vault, tokens);
  }
  if (command === "STATS") {
    return tokens.length === 1 ? statsReport(vault) : "ERR SYNTAX";
  }
  if (command === "UNDO") {
    return rollback(vault, history, tokens);
  }
  return "ERR UNKNOWN";
}

function emit(result) {
  if (Array.isArray(result)) {
    result.forEach((line) => console.log(line));
  } else {
    console.log(result);
  }
}

function main() {
  const vault = new Vault();
  const history = new History();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = splitFields(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    emit(dispatch(tokens, vault, history));
  }
}

main();
