"use strict";

const history = require("./history");
const parser = require("./parser");
const storeModule = require("./store");

function rollFaces(state, count) {
  const sides = state.sides;
  const levels = state.levels;
  const faces = [];
  for (let d = 0; d < count; d += 1) {
    const raw = storeModule.nextRng(state);
    let face = (raw % sides) + 1;
    let drift = 0;
    let level = 0;
    while (level < levels) {
      const step = storeModule.nextRng(state);
      const kind = step % 3;
      if (kind === 0) {
        drift += 1;
      } else if (kind === 1) {
        drift -= 1;
      }
      if (drift > 2 || drift < -2) {
        break;
      }
      level += 1;
    }
    face += drift;
    if (face < 1) {
      face = 1;
    } else if (face > sides) {
      face = sides;
    }
    faces.push(face);
  }
  return faces;
}

function cmdInit(state, values) {
  if (values === null) {
    return ["ERR BAD_ARGS"];
  }
  const [sides, dice, levels, seed] = values;
  const err = parser.configError(sides, dice, levels);
  if (err !== null) {
    return ["ERR " + err];
  }
  if (!parser.inRange(seed, 1, parser.MAX_SEED)) {
    return ["ERR BAD_RANGE"];
  }
  const fresh = storeModule.makeStore(sides, dice, levels, seed);
  fresh.inited = true;
  for (const key of Object.keys(state)) {
    delete state[key];
  }
  Object.assign(state, fresh);
  return ["OK INIT " + sides + " " + dice + " " + levels];
}

function cmdConfig(state, values) {
  if (values === null) {
    return ["ERR BAD_ARGS"];
  }
  const [sides, dice, levels] = values;
  const err = parser.configError(sides, dice, levels);
  if (err !== null) {
    return ["ERR " + err];
  }
  history.push(state, "CONFIG", sides);
  storeModule.applyConfig(state, sides, dice, levels);
  return ["OK CONFIG " + sides + " " + dice + " " + levels];
}

function cmdDrop(state, tokens) {
  if (tokens.length > 2) {
    return ["ERR BAD_ARGS"];
  }
  let count = state.dice;
  if (tokens.length === 2) {
    const parsed = parser.parseInteger(tokens[1]);
    if (parsed === null) {
      return ["ERR BAD_ARGS"];
    }
    if (!parser.inRange(parsed, 1, parser.MAX_DICE)) {
      return ["ERR BAD_RANGE"];
    }
    count = parsed;
  }
  if (storeModule.isFull(state)) {
    return ["ERR FULL"];
  }
  history.push(state, "DROP", state.nextId);
  const faces = rollFaces(state, count);
  const roll = storeModule.addRoll(state, faces);
  const body = faces.map((face) => String(face)).join(",");
  return ["ROLL " + roll.id + " " + body + " TOTAL " + roll.total];
}

module.exports = { rollFaces, cmdInit, cmdConfig, cmdDrop };
