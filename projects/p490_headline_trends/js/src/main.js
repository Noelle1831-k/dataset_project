"use strict";
// Command router and stdin -> stdout execution loop.

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const history = require("./history");
const ranking = require("./ranking");
const { isValidCategory, isValidId, parseInteger, splitTokens } = require("./parser");
const { Store } = require("./store");

function handleTrend(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const limit = parseInteger(tokens[1]);
  if (limit === null) {
    return ["ERR BAD_NUM"];
  }
  if (limit < 1) {
    return ["ERR BAD_K"];
  }
  const items = ranking.topK(store, limit);
  const out = ["TREND " + items.length];
  let index = 1;
  for (let i = 0; i < items.length; i += 1) {
    const article = items[i];
    out.push(index + " " + article.ident + " " +
      ranking.scoreOf(article, store.clock));
    index += 1;
  }
  return out;
}

function handleList(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  const category = tokens[1];
  if (category !== "*" && !isValidCategory(category)) {
    return ["ERR BAD_CATEGORY"];
  }
  const floor = parseInteger(tokens[2]);
  if (floor === null) {
    return ["ERR BAD_NUM"];
  }
  const picked = query.listArticles(store, category, floor);
  const out = ["LIST " + picked.length];
  for (let i = 0; i < picked.length; i += 1) {
    out.push((i + 1) + " " + picked[i][1] + " " + picked[i][0]);
  }
  return out;
}

function handleScore(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  if (!isValidId(ident)) {
    return ["ERR BAD_ID"];
  }
  const article = store.get(ident);
  if (article === null) {
    return ["ERR NO_ID"];
  }
  let age = store.clock - article.createdAt;
  if (age < 0) {
    age = 0;
  }
  return ["SCORE " + ident + " " + ranking.scoreOf(article, store.clock) + " " +
    article.views + " " + article.sentiment + " " + article.reactions + " " +
    age + " " + article.category];
}

function handleRelate(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  if (!isValidId(ident)) {
    return ["ERR BAD_ID"];
  }
  if (store.get(ident) === null) {
    return ["ERR NO_ID"];
  }
  const limit = parseInteger(tokens[2]);
  if (limit === null) {
    return ["ERR BAD_NUM"];
  }
  if (limit < 1) {
    return ["ERR BAD_K"];
  }
  const picked = query.relate(store, ident, limit);
  const out = ["RELATE " + picked.length];
  for (let i = 0; i < picked.length; i += 1) {
    out.push((i + 1) + " " + picked[i][1] + " " + picked[i][0]);
  }
  return out;
}

function dispatch(store, frames, line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    return mutations.cmdAdd(store, frames, tokens);
  }
  if (command === "VIEW") {
    return mutations.cmdView(store, frames, tokens);
  }
  if (command === "REACT") {
    return mutations.cmdReact(store, frames, tokens);
  }
  if (command === "DEL") {
    return mutations.cmdDel(store, frames, tokens);
  }
  if (command === "TREND") {
    return handleTrend(store, tokens);
  }
  if (command === "LIST") {
    return handleList(store, tokens);
  }
  if (command === "SCORE") {
    return handleScore(store, tokens);
  }
  if (command === "RELATE") {
    return handleRelate(store, tokens);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return [analytics.statsLine(store)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    const frame = history.undoLast(store, frames);
    if (frame === null) {
      return ["ERR EMPTY_HISTORY"];
    }
    return ["UNDO " + frame.op + " " + frame.snapshot.ident];
  }
  return ["ERR BAD_CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const store = new Store();
  const frames = [];
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = splitTokens(lines[i]);
    if (tokens.length > 0 && tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const produced = dispatch(store, frames, lines[i]);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
