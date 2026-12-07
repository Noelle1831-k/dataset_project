"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function runSearch(state, tokens, out) {
  if (tokens.length !== 2) {
    out.push("ERR ARGS");
    return;
  }
  const term = parser.textField(tokens[1], 200);
  if (term === null) {
    out.push("ERR FIELD");
    return;
  }
  const matches = query.searchMatches(state, term);
  if (matches.length === 0) {
    out.push("NONE");
    return;
  }
  const ordered = ranking.sortSearch(matches);
  for (const entry of ordered) {
    const book = entry.book;
    out.push("RESULT " + book.id + " " + entry.relevance + " " + book.score + " " + book.title);
  }
}

function runList(state, tokens, out) {
  if (tokens.length !== 1 && tokens.length !== 3) {
    out.push("ERR ARGS");
    return;
  }
  let low = 0;
  let high = 2100;
  if (tokens.length === 3) {
    low = parser.parseInteger(tokens[1]);
    high = parser.parseInteger(tokens[2]);
    if (low === null || high === null) {
      out.push("ERR INT");
      return;
    }
    if (low < 0 || high > 2100 || low > high) {
      out.push("ERR RANGE");
      return;
    }
  }
  const selected = query.yearRange(state, low, high);
  if (selected.length === 0) {
    out.push("NONE");
    return;
  }
  const ordered = ranking.sortList(selected);
  for (const book of ordered) {
    out.push("LIST " + book.id + " " + book.year + " " + book.score + " " + book.title);
  }
}

function dispatch(state, tokens, out) {
  const command = tokens[0];
  if (command === "ADD") {
    mutations.addBookCommand(state, tokens, out);
  } else if (command === "UPDATE") {
    mutations.updateBookCommand(state, tokens, out);
  } else if (command === "DEL") {
    mutations.deleteBookCommand(state, tokens, out);
  } else if (command === "SEARCH") {
    runSearch(state, tokens, out);
  } else if (command === "LIST") {
    runList(state, tokens, out);
  } else if (command === "READ") {
    mutations.readBookCommand(state, tokens, out);
  } else if (command === "DROP") {
    mutations.dropBookCommand(state, tokens, out);
  } else if (command === "UNDO") {
    history.undoCommand(state, tokens, out);
  } else if (command === "STATS") {
    if (tokens.length !== 1) {
      out.push("ERR ARGS");
    } else {
      out.push(analytics.formatStats(state));
    }
  } else {
    out.push("ERR CMD");
  }
}

function main() {
  const state = store.newStore();
  const lines = fs.readFileSync(0, "utf8").split("\n");
  for (const line of lines) {
    const clean = parser.trim(line);
    if (!clean) {
      continue;
    }
    const tokens = parser.tokenize(clean);
    if (tokens === null || tokens.length === 0) {
      console.log("ERR ARGS");
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = [];
    dispatch(state, tokens, out);
    for (const result of out) {
      console.log(result);
    }
  }
}

main();
