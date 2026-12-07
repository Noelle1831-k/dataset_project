"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function emit(lines) {
  for (const line of lines) {
    process.stdout.write(line + "\n");
  }
}

function handleFind(catalog, tokens) {
  if (tokens.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const lang = tokens[1];
  const tag = tokens[2];
  if (lang !== "*" && !parser.validLang(lang)) {
    return ["ERR LANG"];
  }
  if (tag !== "*" && !parser.validTag(tag)) {
    return ["ERR TAGS"];
  }
  const low = parser.parseBound(tokens[3]);
  const high = parser.parseBound(tokens[4]);
  if (low === null || high === null || low > high) {
    return ["ERR RANGE"];
  }
  const rows = query.searchItems(catalog, lang, tag, low, high);
  return query.formatSearch(rows);
}

function dispatch(catalog, engine, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    if (tokens.length !== 6) {
      return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    const lang = tokens[2];
    if (!parser.validId(sid)) {
      return ["ERR ID"];
    }
    if (!parser.validLang(lang)) {
      return ["ERR LANG"];
    }
    const size = parser.parseSize(tokens[3]);
    if (size === null) {
      return ["ERR SIZE"];
    }
    const score = parser.parseScore(tokens[4]);
    if (score === null) {
      return ["ERR SCORE"];
    }
    const tags = parser.parseTags(tokens[5]);
    if (tags === null) {
      return ["ERR TAGS"];
    }
    return mutations.addItem(catalog, engine, sid, lang, size, score, tags);
  }
  if (cmd === "MOD") {
    if (tokens.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    if (!parser.validId(sid)) {
      return ["ERR ID"];
    }
    const size = parser.parseSize(tokens[2]);
    if (size === null) {
      return ["ERR SIZE"];
    }
    const score = parser.parseScore(tokens[3]);
    if (score === null) {
      return ["ERR SCORE"];
    }
    const tags = parser.parseTags(tokens[4]);
    if (tags === null) {
      return ["ERR TAGS"];
    }
    return mutations.modifyItem(catalog, engine, sid, size, score, tags);
  }
  if (cmd === "USE" || cmd === "DROP") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    if (!parser.validId(sid)) {
      return ["ERR ID"];
    }
    if (cmd === "USE") {
      return mutations.useItem(catalog, engine, sid);
    }
    return mutations.dropItem(catalog, engine, sid);
  }
  if (cmd === "FIND") {
    return handleFind(catalog, tokens);
  }
  if (cmd === "RANK") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const tag = tokens[1];
    if (tag !== "*" && !parser.validTag(tag)) {
      return ["ERR TAGS"];
    }
    const limit = parser.parseK(tokens[2]);
    if (limit === null) {
      return ["ERR K"];
    }
    return ranking.formatRank(ranking.rankItems(catalog, tag, limit));
  }
  if (cmd === "STAT") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [analytics.formatStats(analytics.catalogStats(catalog))];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const action = engine.undo(catalog);
    if (action === null) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO " + action];
  }
  return ["ERR CMD"];
}

function run(content) {
  const catalog = new storeModule.Store();
  const engine = new historyModule.History();
  const lines = content.split(/\r\n|\n|\r/);
  for (let pos = 0; pos < lines.length; pos += 1) {
    const tokens = parser.tokenize(lines[pos]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    emit(dispatch(catalog, engine, tokens));
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, handleFind, run };
