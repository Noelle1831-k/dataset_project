"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Store } = require("./store");

const MODES = ["plain", "hl"];

function cmdAdd(store, hist, line) {
  const parts = parser.takeFields(line, 5);
  if (parts.head.length < 5) {
    return ["ERR SYNTAX"];
  }
  const id = parts.head[1];
  const lang = parts.head[2];
  const tags = parts.head[3];
  const title = parts.head[4];
  if (!parser.validId(id)) {
    return ["ERR ID"];
  }
  if (!parser.validLang(lang)) {
    return ["ERR LANG"];
  }
  const result = mutations.addSnippet(store, hist, id, lang, tags, title, parts.rest);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return ["OK ADD " + result.payload.id + " " + result.payload.lines];
}

function cmdUpdate(store, hist, line) {
  const parts = parser.takeFields(line, 3);
  if (parts.head.length < 3) {
    return ["ERR SYNTAX"];
  }
  const id = parts.head[1];
  const field = parts.head[2];
  if (!parser.validId(id)) {
    return ["ERR ID"];
  }
  const result = mutations.updateSnippet(store, hist, id, field, parts.rest);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return ["OK UPDATE " + result.payload.id + " " + result.payload.field];
}

function cmdDel(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const id = tokens[1];
  if (!parser.validId(id)) {
    return ["ERR ID"];
  }
  const result = mutations.deleteSnippet(store, hist, id);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return ["OK DEL " + result.payload.id];
}

function cmdUndo(store, hist, tokens) {
  let count = 1;
  if (tokens.length > 2) {
    return ["ERR SYNTAX"];
  }
  if (tokens.length === 2) {
    const parsed = parser.parseIntStrict(tokens[1], 1, 256);
    if (parsed === null) {
      return ["ERR ARG"];
    }
    count = parsed;
  }
  const applied = hist.undo(store, count);
  return ["OK UNDO " + applied + " " + hist.size()];
}

function cmdList(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const lang = tokens[1];
  if (lang !== "*" && !parser.validLang(lang)) {
    return ["ERR LANG"];
  }
  const rows = query.listRows(store, lang);
  const out = ["OK LIST " + rows.length];
  for (const row of rows) {
    out.push(row[0] + "|" + row[1] + "|" + row[2] + "|" + row[3] + "|" + row[4]);
  }
  return out;
}

function cmdSearch(store, line) {
  const parts = parser.takeFields(line, 1);
  const term = parts.rest;
  if (parts.head.length < 1 || !term) {
    return ["ERR SYNTAX"];
  }
  if (term.length > 40) {
    return ["ERR ARG"];
  }
  for (let i = 0; i < term.length; i += 1) {
    const code = term.charCodeAt(i);
    if (code < 32 || code > 126) {
      return ["ERR ARG"];
    }
  }
  const rows = query.searchRows(store, term);
  const out = ["OK SEARCH " + rows.length];
  for (const row of rows) {
    out.push(row[0] + "|" + row[1] + "|" + row[2]);
  }
  return out;
}

function cmdStats(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  return ["OK STATS"].concat(analytics.reportLines(store));
}

function cmdRank(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const k = parser.parseIntStrict(tokens[1], 1, 512);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (ranking.METRICS.indexOf(tokens[2]) < 0) {
    return ["ERR ARG"];
  }
  const rows = ranking.rankRows(store, k, tokens[2]);
  const out = ["OK RANK " + rows.length];
  for (const row of rows) {
    out.push(row[0] + "|" + row[1] + "|" + row[2]);
  }
  return out;
}

function cmdFmt(store, tokens) {
  if (tokens.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const id = tokens[1];
  if (!parser.validId(id)) {
    return ["ERR ID"];
  }
  const snippet = store.get(id);
  if (snippet === null) {
    return ["ERR NO_ID"];
  }
  const width = parser.parseIntStrict(tokens[2], 0, 200);
  if (width === null) {
    return ["ERR ARG"];
  }
  if (MODES.indexOf(tokens[3]) < 0) {
    return ["ERR ARG"];
  }
  const bodyLines = query.formatBody(snippet, width, tokens[3]);
  const out = ["OK FMT " + id + " " + bodyLines.length];
  for (let idx = 0; idx < bodyLines.length; idx += 1) {
    out.push((idx + 1) + "|" + bodyLines[idx]);
  }
  return out;
}

function dispatch(store, hist, line) {
  const tokens = parser.tokenize(line);
  const verb = tokens[0].toUpperCase();
  if (verb === "ADD") {
    return cmdAdd(store, hist, line);
  }
  if (verb === "UPDATE") {
    return cmdUpdate(store, hist, line);
  }
  if (verb === "DEL") {
    return cmdDel(store, hist, tokens);
  }
  if (verb === "UNDO") {
    return cmdUndo(store, hist, tokens);
  }
  if (verb === "LIST") {
    return cmdList(store, tokens);
  }
  if (verb === "SEARCH") {
    return cmdSearch(store, line);
  }
  if (verb === "STATS") {
    return cmdStats(store, tokens);
  }
  if (verb === "RANK") {
    return cmdRank(store, tokens);
  }
  if (verb === "FMT") {
    return cmdFmt(store, tokens);
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const store = new Store();
  const hist = new History();
  const out = [];
  for (const raw of data.split("\n")) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const rendered of dispatch(store, hist, line)) {
      out.push(rendered);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
