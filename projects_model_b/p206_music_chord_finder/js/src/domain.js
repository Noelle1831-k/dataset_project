"use strict";

const parseIntStrict = require("./lexer").parseIntStrict;

const ROOTS = ["C", "D", "E", "F", "G", "A", "B"];
const QUALITIES = ["maj", "min", "dom7", "dim", "aug", "sus2", "sus4"];
const FIELDS = ["chord", "quality", "beats", "velocity"];

function validateToken(field, value) {
  if (field === "chord" && ROOTS.includes(value)) {
    return value;
  }
  if (field === "quality" && QUALITIES.includes(value)) {
    return value;
  }
  return null;
}

function validateNumber(field, text) {
  if (field === "id") {
    return parseIntStrict(text, 1, 9999);
  }
  if (field === "beats") {
    return parseIntStrict(text, 1, 16);
  }
  if (field === "velocity") {
    return parseIntStrict(text, 40, 120);
  }
  return null;
}

function buildEvent(args) {
  const keys = Object.keys(args).sort();
  const required = ["beats", "chord", "id", "quality", "velocity"];
  if (keys.length !== required.length || !keys.every((key, i) => key === required[i])) {
    return { event: null, error: "ERR ARG" };
  }
  const id = validateNumber("id", args.id);
  const beats = validateNumber("beats", args.beats);
  const velocity = validateNumber("velocity", args.velocity);
  const chord = validateToken("chord", args.chord);
  const quality = validateToken("quality", args.quality);
  if ([id, beats, velocity, chord, quality].some((value) => value === null)) {
    return { event: null, error: "ERR ARG" };
  }
  return { event: Object.freeze({ id, chord, quality, beats, velocity }), error: null };
}

function applyPatch(event, patch) {
  const keys = Object.keys(patch);
  if (keys.length === 0 || !keys.every((key) => FIELDS.includes(key))) {
    return { event: null, error: "ERR ARG" };
  }
  const changes = {};
  for (const key of keys) {
    const value = key === "chord" || key === "quality"
      ? validateToken(key, patch[key])
      : validateNumber(key, patch[key]);
    if (value === null) {
      return { event: null, error: "ERR ARG" };
    }
    changes[key] = value;
  }
  return { event: Object.freeze(Object.assign({}, event, changes)), error: null };
}

function renderEvent(event) {
  return `EVENT id=${event.id} chord=${event.chord} quality=${event.quality} `
    + `beats=${event.beats} velocity=${event.velocity}`;
}

module.exports = {
  ROOTS, QUALITIES, FIELDS, validateToken, validateNumber, buildEvent,
  applyPatch, renderEvent,
};
