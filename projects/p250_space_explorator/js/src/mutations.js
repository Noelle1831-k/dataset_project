"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

const FIELD_BOUNDS = {
  dist: [0, 100000],
  radius: [0, 100000],
  moons: [0, 1000],
};

function commandAdd(state, tokens) {
  if (tokens.length !== 7) {
    return "ARG_COUNT";
  }
  const bodyId = tokens[1];
  if (!parser.isValidId(bodyId)) {
    return "ID";
  }
  const name = tokens[2];
  if (!parser.isValidName(name)) {
    return "NAME";
  }
  const bodyType = tokens[3];
  if (!parser.isValidType(bodyType)) {
    return "TYPE";
  }
  const dist = parser.parseRange(tokens[4], 0, 100000);
  if (dist === null) {
    return "VALUE";
  }
  const radius = parser.parseRange(tokens[5], 0, 100000);
  if (radius === null) {
    return "VALUE";
  }
  const moons = parser.parseRange(tokens[6], 0, 1000);
  if (moons === null) {
    return "VALUE";
  }
  const body = store.buildBody(bodyId, name, bodyType, dist, radius, moons);
  if (!store.insert(state, body)) {
    return "DUP";
  }
  history.recordAdd(state, bodyId);
  console.log("OK ADD " + bodyId);
  return null;
}

function commandUpdate(state, tokens) {
  if (tokens.length !== 4) {
    return "ARG_COUNT";
  }
  const bodyId = tokens[1];
  if (!parser.isValidId(bodyId)) {
    return "ID";
  }
  const body = store.find(state, bodyId);
  if (body === undefined) {
    return "NOT_FOUND";
  }
  const field = tokens[2];
  if (!parser.isValidField(field)) {
    return "FIELD";
  }
  const text = tokens[3];
  let newValue = text;
  if (field === "name") {
    if (!parser.isValidName(text)) {
      return "NAME";
    }
  } else if (field === "type") {
    if (!parser.isValidType(text)) {
      return "TYPE";
    }
  } else {
    const bounds = FIELD_BOUNDS[field];
    newValue = parser.parseRange(text, bounds[0], bounds[1]);
    if (newValue === null) {
      return "VALUE";
    }
  }
  history.recordUpdate(state, body);
  body[field] = newValue;
  console.log("OK UPDATE " + bodyId);
  return null;
}

function commandDelete(state, tokens) {
  if (tokens.length !== 2) {
    return "ARG_COUNT";
  }
  const bodyId = tokens[1];
  if (!parser.isValidId(bodyId)) {
    return "ID";
  }
  const body = store.find(state, bodyId);
  if (body === undefined) {
    return "NOT_FOUND";
  }
  history.recordDelete(state, body);
  store.remove(state, bodyId);
  console.log("OK DELETE " + bodyId);
  return null;
}

module.exports = { commandAdd, commandUpdate, commandDelete };
