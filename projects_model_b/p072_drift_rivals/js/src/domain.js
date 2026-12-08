"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const CARS = ["AE86", "S15", "RX7", "GT86", "SUPRA"];

function makeRival(options) {
  const keys = ["id", "car", "power", "control"];
  const actual = Object.keys(options);
  if (actual.length !== keys.length || keys.some((key) => !(key in options))) {
    throw new CommandError("ARG");
  }
  const rivalId = requireIdentifier(options.id);
  const car = options.car.toUpperCase();
  if (!CARS.includes(car)) throw new CommandError("RANGE");
  const power = decodeInteger(options.power, 1, 600);
  const control = decodeInteger(options.control, 1, 100);
  return { id: rivalId, car, power, control, runs: 0, total: 0, best: 0, last: 0 };
}

let lexer = null;
function requireIdentifier(raw) {
  if (lexer === null) lexer = require("./lexer.js");
  return lexer.identifier(raw);
}

function decodeInteger(raw, low, high) {
  if (lexer === null) lexer = require("./lexer.js");
  return lexer.parseIntStrict(raw, low, high);
}

function parseRun(options) {
  const keys = ["id", "points", "combo", "clean"];
  if (Object.keys(options).length !== keys.length || keys.some((key) => !(key in options))) {
    throw new CommandError("ARG");
  }
  if (lexer === null) lexer = require("./lexer.js");
  return {
    id: lexer.identifier(options.id),
    points: lexer.parseIntStrict(options.points, 0, 10000),
    combo: lexer.parseIntStrict(options.combo, 0, 200),
    clean: lexer.parseFlag(options.clean),
  };
}

function parseUpdate(options) {
  const keys = ["id", "field", "value"];
  if (Object.keys(options).length !== keys.length || keys.some((key) => !(key in options))) {
    throw new CommandError("ARG");
  }
  if (lexer === null) lexer = require("./lexer.js");
  const rivalId = lexer.identifier(options.id);
  if (options.field === "power") {
    return { id: rivalId, field: "power", value: lexer.parseIntStrict(options.value, 1, 600) };
  }
  if (options.field === "control") {
    return { id: rivalId, field: "control", value: lexer.parseIntStrict(options.value, 1, 100) };
  }
  throw new CommandError("RANGE");
}

function scoreRun(points, combo, control, clean) {
  const multiplier = 100 + combo + Math.floor(control / 10) + (clean ? 20 : 0);
  return Math.floor((points * multiplier) / 100);
}

function noteRun(rival, points, combo, clean) {
  const score = scoreRun(points, combo, rival.control, clean);
  rival.runs += 1;
  rival.total += score;
  rival.last = score;
  if (score > rival.best) rival.best = score;
  return score;
}

module.exports = { CommandError, CARS, makeRival, parseRun, parseUpdate, scoreRun, noteRun };
