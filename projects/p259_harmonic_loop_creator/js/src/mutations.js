"use strict";

const parser = require("./parser");
const history = require("./history");

function add(store, args) {
  if (args.length < 4 || args.length > 5) {
    return ["ERR ARGS"];
  }
  const stepId = args[0];
  if (!parser.validId(stepId)) {
    return ["ERR ARGS"];
  }
  const root = parser.parseRoot(args[1]);
  if (root === null) {
    return ["ERR ROOT"];
  }
  const quality = parser.parseQuality(args[2]);
  if (quality === null) {
    return ["ERR QUALITY"];
  }
  const beats = parser.parseInteger(args[3], 1, 16);
  if (beats === null) {
    return ["ERR RANGE"];
  }
  let velocity = 100;
  if (args.length === 5) {
    velocity = parser.parseInteger(args[4], 1, 127);
    if (velocity === null) {
      return ["ERR RANGE"];
    }
  }
  if (store.hasId(stepId)) {
    return ["ERR DUP"];
  }
  if (store.isFull()) {
    return ["ERR CAP"];
  }
  history.push(store);
  store.steps.push({ id: stepId, root: root, quality: quality, beats: beats, velocity: velocity });
  return ["OK ADD " + stepId + " " + store.indexOf(stepId)];
}

function setStep(store, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const step = store.get(args[0]);
  if (step === null) {
    return ["ERR NOID"];
  }
  const beats = parser.parseInteger(args[1], 1, 16);
  const velocity = parser.parseInteger(args[2], 1, 127);
  if (beats === null || velocity === null) {
    return ["ERR RANGE"];
  }
  history.push(store);
  step.beats = beats;
  step.velocity = velocity;
  return ["OK SET " + args[0]];
}

function removeStep(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const index = store.indexOf(args[0]);
  if (index < 0) {
    return ["ERR NOID"];
  }
  history.push(store);
  store.steps.splice(index, 1);
  return ["OK DEL " + args[0] + " " + store.count()];
}

function move(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const index = store.indexOf(args[0]);
  if (index < 0) {
    return ["ERR NOID"];
  }
  const target = parser.parseInteger(args[1], 0, 63);
  if (target === null || target >= store.count()) {
    return ["ERR RANGE"];
  }
  history.push(store);
  const moved = store.steps.splice(index, 1)[0];
  store.steps.splice(target, 0, moved);
  return ["OK MOVE " + args[0] + " " + target];
}

function tempo(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const bpm = parser.parseInteger(args[0], 40, 300);
  if (bpm === null) {
    return ["ERR RANGE"];
  }
  history.push(store);
  store.bpm = bpm;
  return ["OK TEMPO " + bpm];
}

function transpose(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const delta = parser.parseInteger(args[0], -24, 24);
  if (delta === null) {
    return ["ERR RANGE"];
  }
  history.push(store);
  store.shift = (((store.shift + delta) % 12) + 12) % 12;
  return ["OK TRANSPOSE " + store.shift];
}

module.exports = { add, setStep, removeStep, move, tempo, transpose };
