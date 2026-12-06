"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handleSearch(lib, rest) {
  const fields = parser.splitFields(rest, 2);
  if (fields === null) {
    return parser.ERR_ARG_COUNT;
  }
  const mode = fields[0].toLowerCase();
  const parsed = parser.parseQuery(mode, fields[1]);
  if (!parsed.ok) {
    return parsed.error;
  }
  const hits = query.search(lib, mode, parsed.text);
  const lines = ["RESULT " + hits.length];
  const ordered = ranking.rankBooks(hits);
  for (let index = 0; index < ordered.length; index += 1) {
    lines.push(analytics.formatBook(ordered[index]));
  }
  return lines.join("\n");
}

function handleTop(lib, rest) {
  if (rest === "") {
    return parser.ERR_ARG_COUNT;
  }
  let fields = null;
  if (rest.indexOf("|") >= 0) {
    fields = parser.splitFields(rest, 2);
    if (fields === null) {
      return parser.ERR_ARG_COUNT;
    }
  } else {
    fields = [rest.trim()];
  }
  const parsed = parser.parseInteger(fields[0], 0, 100);
  if (parsed.code === parser.BAD_RANGE) {
    return parser.ERR_BAD_RANGE;
  }
  if (parsed.code !== parser.OK) {
    return parser.ERR_BAD_VALUE;
  }
  let tag = "";
  if (fields.length === 2) {
    tag = fields[1].trim().toLowerCase();
    if (!parser.validTag(tag)) {
      return parser.ERR_BAD_VALUE;
    }
  }
  const candidates = query.selectTag(lib, tag);
  if (candidates === null) {
    return parser.ERR_BAD_VALUE;
  }
  const picked = ranking.topBooks(candidates, parsed.value);
  const lines = ["RANK " + picked.length];
  let position = 1;
  for (let index = 0; index < picked.length; index += 1) {
    const book = picked[index];
    lines.push("RANK " + position + "|" + book.id + "|" + ranking.score(book));
    position += 1;
  }
  return lines.join("\n");
}

function handleStats(lib, rest) {
  let books = null;
  if (rest === "") {
    books = store.allBooks(lib);
  } else {
    const tag = rest.trim().toLowerCase();
    if (!parser.validTag(tag)) {
      return parser.ERR_BAD_VALUE;
    }
    books = query.filterByTag(lib, tag);
  }
  return analytics.formatStats(analytics.computeStats(books));
}

function dispatch(lib, hist, line) {
  const token = parser.tokenize(line);
  if (token === null) {
    return { quit: false, output: "" };
  }
  if (token.command === "QUIT") {
    return { quit: true, output: "" };
  }
  if (token.command === "ADD") {
    const result = mutations.addBook(lib, hist, token.rest);
    return { quit: false, output: result.message };
  }
  if (token.command === "UPDATE") {
    const result = mutations.updateBook(lib, hist, token.rest);
    return { quit: false, output: result.message };
  }
  if (token.command === "DEL") {
    const result = mutations.deleteBook(lib, hist, token.rest);
    return { quit: false, output: result.message };
  }
  if (token.command === "UNDO") {
    if (token.rest !== "") {
      return { quit: false, output: parser.ERR_ARG_COUNT };
    }
    const result = historyModule.performUndo(lib, hist);
    return { quit: false, output: result.message };
  }
  if (token.command === "SEARCH") {
    return { quit: false, output: handleSearch(lib, token.rest) };
  }
  if (token.command === "TOP") {
    return { quit: false, output: handleTop(lib, token.rest) };
  }
  if (token.command === "STATS") {
    return { quit: false, output: handleStats(lib, token.rest) };
  }
  return { quit: false, output: parser.ERR_SYNTAX };
}

function main() {
  const lib = store.createStore();
  const hist = new historyModule.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const result = dispatch(lib, hist, lines[index]);
    if (result.quit) {
      break;
    }
    if (result.output !== "") {
      console.log(result.output);
    }
  }
  process.exitCode = 0;
}

main();
