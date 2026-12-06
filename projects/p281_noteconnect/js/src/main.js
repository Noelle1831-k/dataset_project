"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");

function runQuery(store, tokens) {
  if (tokens.length < 2) {
    return ["ERR SYNTAX"];
  }
  const action = tokens[1];
  if (action === "NOTE") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const id = parser.parseId(tokens[2]);
    return id === null ? ["ERR ID"] : query.noteLines(store, id);
  }
  if (action === "LIST") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const tag = tokens[2];
    if (tag !== "*" && !parser.validText(tag)) {
      return ["ERR TAG"];
    }
    return query.listTag(store, tag);
  }
  if (action === "RANK") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const limit = parser.parsePositive(tokens[2]);
    return limit === null ? ["ERR RANGE"] : query.topNotes(store, limit);
  }
  if (action === "PATH") {
    if (tokens.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const first = parser.parseId(tokens[2]);
    const second = parser.parseId(tokens[3]);
    if (first === null || second === null) {
      return ["ERR ID"];
    }
    return query.pathLines(store, first, second);
  }
  if (action === "SUGGEST") {
    if (tokens.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const id = parser.parseId(tokens[2]);
    if (id === null) {
      return ["ERR ID"];
    }
    const limit = parser.parsePositive(tokens[3]);
    if (limit === null) {
      return ["ERR RANGE"];
    }
    return query.suggestLines(store, id, limit);
  }
  if (action === "STATS") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return query.statsLines(store);
  }
  return ["ERR UNKNOWN"];
}

function dispatch(store, history, tokens) {
  const command = tokens[0];
  if (command === "ADD" || command === "UPDATE") {
    if (tokens.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const parsed = parser.parseNoteFields(tokens.slice(1));
    if (parsed.error !== null) {
      return [parsed.error];
    }
    const operation = command === "ADD" ? mutations.addNote : mutations.updateNote;
    return [operation(store, history, ...parsed.fields)[1]];
  }
  if (command === "DELETE") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const id = parser.parseId(tokens[1]);
    if (id === null) {
      return ["ERR ID"];
    }
    return [mutations.deleteNote(store, history, id)[1]];
  }
  if (command === "LINK" || command === "UNLINK") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const first = parser.parseId(tokens[1]);
    const second = parser.parseId(tokens[2]);
    if (first === null || second === null) {
      return ["ERR ID"];
    }
    const operation = command === "LINK" ? mutations.linkNotes : mutations.unlinkNotes;
    return [operation(store, history, first, second)[1]];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [mutations.undo(store, history)[1]];
  }
  if (command === "QUERY") {
    return runQuery(store, tokens);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const inputLines = input.split(/\r?\n/);
  for (const rawLine of inputLines) {
    const tokens = parser.splitTokens(rawLine);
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
    for (const line of dispatch(store, history, tokens)) {
      console.log(line);
    }
  }
}

main();
