"use strict";

const { evaluateParty } = require("./analytics");
const { buildParty } = require("./ranking");
const { makeCharacter } = require("./store");
const { parseAdd, parseSet, parseMaxsize, parseInteger, validClass, inRange } = require("./parser");

function addCharacter(store, history, tokens) {
  const parsed = parseAdd(tokens);
  if (parsed === null) {
    return ["ERR ARGS"];
  }
  if (!validClass(parsed.cls)) {
    return ["ERR CLASS"];
  }
  if (store.find(parsed.id) >= 0) {
    return ["ERR DUP"];
  }
  history.push(store);
  store.insert(makeCharacter(parsed.id, parsed.name, parsed.cls, parsed.power, parsed.synergy));
  return ["ADD OK " + parsed.id];
}

function deleteCharacter(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const id = parseInteger(tokens[1]);
  if (!inRange(id, 1, 9999)) {
    return ["ERR ARGS"];
  }
  if (store.find(id) < 0) {
    return ["ERR NOENT"];
  }
  history.push(store);
  store.remove(id);
  return ["DEL OK " + id];
}

function updateCharacter(store, history, tokens) {
  const parsed = parseSet(tokens);
  if (parsed === null) {
    return ["ERR ARGS"];
  }
  if (store.find(parsed.id) < 0) {
    return ["ERR NOENT"];
  }
  history.push(store);
  const ch = store.get(parsed.id);
  ch.power = parsed.power;
  ch.synergy = parsed.synergy;
  return ["SET OK " + parsed.id];
}

function formParty(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const maxsize = parseMaxsize(tokens);
  if (!inRange(maxsize, 1, 8)) {
    return ["ERR RANGE"];
  }
  history.push(store);
  const result = buildParty(store.roster, maxsize);
  store.party = result.ids.slice();
  let line = "FORM " + result.score + " " + result.ids.length;
  if (result.ids.length > 0) {
    line += " " + result.ids.join(" ");
  }
  return [line];
}

function evalParty(store) {
  const result = evaluateParty(store.roster, store.partySorted());
  return ["EVAL " + result[0] + " " + result[1] + " " + result[2] + " " + result[3] + " " + store.party.length];
}

function undoAction(store, history, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  if (!history.undo(store)) {
    return ["UNDO EMPTY"];
  }
  return ["UNDO OK"];
}

module.exports = { addCharacter, deleteCharacter, updateCharacter, formParty, evalParty, undoAction };
