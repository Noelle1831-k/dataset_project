"use strict";
// State transitions: create, view count, reaction sentiment, delete.

const history = require("./history");
const ranking = require("./ranking");
const { Article } = require("./store");
const { isValidCategory, isValidId, parseInteger, clamp } = require("./parser");

const SENT_MIN = -10000;
const SENT_MAX = 10000;
const MAX_VIEWS = 1000000000000;

function takeInt(tokens, index) {
  if (index >= tokens.length) {
    return null;
  }
  return parseInteger(tokens[index]);
}

function cmdAdd(store, frames, tokens) {
  if (tokens.length < 6) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  if (!isValidId(ident)) {
    return ["ERR BAD_ID"];
  }
  const category = tokens[2];
  if (!isValidCategory(category)) {
    return ["ERR BAD_CATEGORY"];
  }
  const sentiment = takeInt(tokens, 3);
  if (sentiment === null) {
    return ["ERR BAD_NUM"];
  }
  if (sentiment < SENT_MIN || sentiment > SENT_MAX) {
    return ["ERR BAD_SENT"];
  }
  const views = takeInt(tokens, 4);
  if (views === null) {
    return ["ERR BAD_NUM"];
  }
  if (views < 0) {
    return ["ERR BAD_VIEWS"];
  }
  if (store.has(ident)) {
    return ["ERR DUP_ID"];
  }
  const title = tokens.slice(5).join(" ");
  const created = store.tick();
  const article = new Article(ident, category, sentiment,
    Math.min(views, MAX_VIEWS), title, created);
  store.insert(article);
  history.record(frames, history.OP_ADD, article);
  return ["OK ADD " + ident + " " + ranking.scoreOf(article, store.clock)];
}

function cmdView(store, frames, tokens) {
  if (tokens.length !== 3) {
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
  const amount = takeInt(tokens, 2);
  if (amount === null) {
    return ["ERR BAD_NUM"];
  }
  if (amount < 0) {
    return ["ERR BAD_VIEWS"];
  }
  history.record(frames, history.OP_UPD, article);
  store.tick();
  article.views = Math.min(article.views + amount, MAX_VIEWS);
  return ["OK VIEW " + ident + " " + article.views + " " +
    ranking.scoreOf(article, store.clock)];
}

function cmdReact(store, frames, tokens) {
  if (tokens.length !== 3) {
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
  const delta = takeInt(tokens, 2);
  if (delta === null) {
    return ["ERR BAD_NUM"];
  }
  history.record(frames, history.OP_UPD, article);
  store.tick();
  article.sentiment = clamp(article.sentiment + delta, SENT_MIN, SENT_MAX);
  article.reactions += 1;
  return ["OK REACT " + ident + " " + article.sentiment + " " +
    ranking.scoreOf(article, store.clock)];
}

function cmdDel(store, frames, tokens) {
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
  history.record(frames, history.OP_DEL, article);
  store.tick();
  store.remove(ident);
  return ["OK DEL " + ident];
}

module.exports = { cmdAdd, cmdView, cmdReact, cmdDel };
