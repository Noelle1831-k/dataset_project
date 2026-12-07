"use strict";
// Command router and stdin/stdout execution loop for Turbo Drift Extreme.

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MAX_STEP = 1000;
const MAX_UNDO = 100;
const DEFAULT_TOP = 3;
const MAX_TOP = 32;

function handleInit(world, args) {
  if (args.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const grip = parser.parseInteger(args[0]);
  const power = parser.parseInteger(args[1]);
  if (!parser.inRange(grip, 1, 100) || !parser.inRange(power, 1, 100)) {
    return ["ERR BAD_ARGS"];
  }
  store.resetWorld(world, grip, power);
  return ["OK INIT"];
}

function handleAdd(world, args) {
  if (args.length !== 4) {
    return ["ERR BAD_ARGS"];
  }
  const cid = parser.parseId(args[0]);
  const name = parser.parseWord(args[1], 12);
  const grip = parser.parseInteger(args[2]);
  const power = parser.parseInteger(args[3]);
  if (cid === null || name === null) {
    return ["ERR BAD_ARGS"];
  }
  if (!parser.inRange(grip, 1, 100) || !parser.inRange(power, 1, 100)) {
    return ["ERR BAD_ARGS"];
  }
  if (store.findCar(world, cid) >= 0) {
    return ["ERR DUP_ID"];
  }
  history.record(world);
  const code = mutations.addCar(world, cid, name, grip, power);
  if (code !== null) {
    world.history.pop();
    return ["ERR " + code];
  }
  return ["OK ADD " + cid];
}

function handleDrift(world, args) {
  if (args.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  const cid = parser.parseId(args[0]);
  const tier = parser.parseInteger(args[1]);
  const quality = parser.parseInteger(args[2]);
  if (cid === null || tier === null || quality === null) {
    return ["ERR BAD_ARGS"];
  }
  if (mutations.VALID_TIERS.indexOf(tier) < 0) {
    return ["ERR BAD_ARGS"];
  }
  if (!parser.inRange(quality, 1, 100)) {
    return ["ERR BAD_ARGS"];
  }
  let car = null;
  for (let i = 0; i < world.cars.length; i += 1) {
    if (world.cars[i].id === cid) {
      car = world.cars[i];
    }
  }
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  if (car.state === "SPIN") {
    return ["ERR SPUN"];
  }
  history.record(world);
  const gain = mutations.applyDrift(world, car, tier, quality);
  return ["OK DRIFT " + cid + " " + gain + " " + car.combo];
}

function handleStep(world, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  const n = parser.parseInteger(args[0]);
  if (!parser.inRange(n, 1, MAX_STEP)) {
    return ["ERR BAD_ARGS"];
  }
  history.record(world);
  const tick = mutations.stepWorld(world, n);
  return ["OK STEP " + tick];
}

function handleUndo(world, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  const k = parser.parseInteger(args[0]);
  if (!parser.inRange(k, 1, MAX_UNDO)) {
    return ["ERR BAD_ARGS"];
  }
  if (history.depth(world) === 0) {
    return ["ERR UNDO_EMPTY"];
  }
  const code = history.undo(world, k);
  if (code !== null) {
    return ["ERR " + code];
  }
  return ["OK UNDO " + k];
}

function handleQuery(world, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  if (args[0] === "ALL") {
    return query.queryAll(world);
  }
  const cid = parser.parseId(args[0]);
  if (cid === null) {
    return ["ERR BAD_ARGS"];
  }
  const lines = query.queryOne(world, cid);
  if (lines === null) {
    return ["ERR NO_CAR"];
  }
  return lines;
}

function handleRank(world, args) {
  let top = DEFAULT_TOP;
  if (args.length > 1) {
    return ["ERR BAD_ARGS"];
  }
  if (args.length === 1) {
    top = parser.parseInteger(args[0]);
    if (!parser.inRange(top, 1, MAX_TOP)) {
      return ["ERR BAD_ARGS"];
    }
  }
  return ranking.rankLines(world, top);
}

function handleStats(world, args) {
  if (args.length !== 0) {
    return ["ERR BAD_ARGS"];
  }
  return analytics.statsLines(world);
}

function dispatch(world, parts) {
  const cmd = parts[0];
  const rest = parts.slice(1);
  if (cmd === "INIT") {
    return { lines: handleInit(world, rest), stop: false };
  }
  if (cmd === "QUIT") {
    return { lines: [], stop: true };
  }
  let handler = null;
  if (cmd === "ADD_CAR") {
    handler = handleAdd;
  } else if (cmd === "DRIFT") {
    handler = handleDrift;
  } else if (cmd === "STEP") {
    handler = handleStep;
  } else if (cmd === "UNDO") {
    handler = handleUndo;
  } else if (cmd === "QUERY") {
    handler = handleQuery;
  } else if (cmd === "RANK") {
    handler = handleRank;
  } else if (cmd === "STATS") {
    handler = handleStats;
  } else {
    return { lines: ["ERR UNKNOWN"], stop: false };
  }
  if (!world.init) {
    return { lines: ["ERR NO_INIT"], stop: false };
  }
  return { lines: handler(world, rest), stop: false };
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const input = raw.split("\n");
  const world = store.makeWorld();
  const buffer = [];
  for (let i = 0; i < input.length; i += 1) {
    const parts = parser.tokenize(input[i]);
    if (parts.length === 0) {
      continue;
    }
    const result = dispatch(world, parts);
    for (let j = 0; j < result.lines.length; j += 1) {
      buffer.push(result.lines[j]);
    }
    if (result.stop) {
      break;
    }
  }
  if (buffer.length > 0) {
    process.stdout.write(buffer.join("\n") + "\n");
  }
  return 0;
}

main();
