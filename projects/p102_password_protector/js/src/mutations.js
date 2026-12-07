"use strict";

const { Entry, scorePassword, fingerprint } = require("./store");
const { isToken, parseIntToken } = require("./parser");

const MAX_ID = 1000000;

function addAccount(vault, history, tokens) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const id = parseIntToken(tokens[1], 1, MAX_ID);
  if (id === null || !isToken(tokens[2]) || !isToken(tokens[3]) || !isToken(tokens[4])) {
    return "ERR ARG";
  }
  if (vault.contains(id)) {
    return "ERR DUP_ID";
  }
  const entry = new Entry(id, tokens[2], tokens[3], tokens[4]);
  history.record(id, null);
  vault.put(entry);
  return `OK ADD ${id} ${entry.score}`;
}

function updateAccount(vault, history, tokens) {
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const id = parseIntToken(tokens[1], 1, MAX_ID);
  if (id === null || !isToken(tokens[3])) {
    return "ERR ARG";
  }
  const old = vault.get(id);
  if (old === undefined) {
    return "ERR NOT_FOUND";
  }
  const field = tokens[2];
  if (field !== "service" && field !== "user" && field !== "password") {
    return "ERR FIELD";
  }
  const replacement = old.copy();
  if (field === "service") {
    replacement.service = tokens[3];
  } else if (field === "user") {
    replacement.username = tokens[3];
  } else {
    replacement.password = tokens[3];
    replacement.score = scorePassword(tokens[3]);
    replacement.fingerprint = fingerprint(tokens[3]);
  }
  history.record(id, old);
  vault.put(replacement);
  return `OK UPDATE ${id} ${replacement.score}`;
}

function deleteAccount(vault, history, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const id = parseIntToken(tokens[1], 1, MAX_ID);
  if (id === null) {
    return "ERR ARG";
  }
  const old = vault.get(id);
  if (old === undefined) {
    return "ERR NOT_FOUND";
  }
  history.record(id, old);
  vault.remove(id);
  return `OK DEL ${id}`;
}

module.exports = { addAccount, updateAccount, deleteAccount, MAX_ID };
