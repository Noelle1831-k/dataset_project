"use strict";

const { validId, parseInteger, parsePattern, ROOT_MIN, ROOT_MAX } = require("./parser");
const { Scale } = require("./store");

function okLine(verb, pattern) {
  return "OK " + verb + " " + String(pattern.length) + " " + String(pattern[pattern.length - 1]);
}

function cmdDefine(store, history, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const scaleId = tokens[1];
  if (!validId(scaleId)) {
    return "ERR ID";
  }
  const root = parseInteger(tokens[2]);
  if (root === null) {
    return "ERR ARG";
  }
  if (root < ROOT_MIN || root > ROOT_MAX) {
    return "ERR ARG";
  }
  const pattern = parsePattern(tokens[3]);
  if (pattern === null) {
    return "ERR PATTERN";
  }
  if (store.has(scaleId)) {
    return "ERR DUP";
  }
  store.put(new Scale(scaleId, root, pattern));
  history.recordCreate(scaleId);
  return "OK DEFINE " + scaleId + " " + String(pattern.length) + " " + String(pattern[pattern.length - 1]);
}

function cmdUpdate(store, history, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const scaleId = tokens[1];
  if (!validId(scaleId)) {
    return "ERR ID";
  }
  const root = parseInteger(tokens[2]);
  if (root === null) {
    return "ERR ARG";
  }
  if (root < ROOT_MIN || root > ROOT_MAX) {
    return "ERR ARG";
  }
  const pattern = parsePattern(tokens[3]);
  if (pattern === null) {
    return "ERR PATTERN";
  }
  const scale = store.get(scaleId);
  if (scale === null) {
    return "ERR NOENT";
  }
  history.recordUpdate(scaleId, scale.root, scale.pattern);
  scale.root = root;
  scale.pattern = pattern.slice();
  return okLine("UPDATE " + scaleId, pattern);
}

function cmdDelete(store, history, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  const scaleId = tokens[1];
  if (!validId(scaleId)) {
    return "ERR ID";
  }
  const scale = store.get(scaleId);
  if (scale === null) {
    return "ERR NOENT";
  }
  history.recordDelete(scaleId, scale.root, scale.pattern);
  store.remove(scaleId);
  return "OK DELETE " + scaleId;
}

module.exports = { cmdDefine, cmdUpdate, cmdDelete };
