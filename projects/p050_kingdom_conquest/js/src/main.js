"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const DEFAULT_RANK = 3;

function dispatch(kingdom, parts) {
  const command = parser.parseCommand(parts[0]);
  if (command === null) {
    return ["ERR SYNTAX"];
  }
  if (command === "QUIT") {
    if (parts.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return null;
  }
  if (command === "INIT") {
    return handleInit(kingdom, parts);
  }
  if (!kingdom.initialized) {
    return ["ERR STATE"];
  }
  if (command === "BUILD") {
    return handleBuild(kingdom, parts);
  }
  if (command === "TRAIN") {
    return handleTrain(kingdom, parts);
  }
  if (command === "TICK") {
    return handleTick(kingdom, parts);
  }
  if (command === "RAID") {
    return handleRaid(kingdom, parts);
  }
  if (command === "UNDO") {
    return handleUndo(kingdom, parts);
  }
  if (command === "QUERY") {
    return query.dispatchQuery(kingdom, parts);
  }
  if (command === "RANK") {
    return handleRank(kingdom, parts);
  }
  if (parts.length !== 1) {
    return ["ERR SYNTAX"];
  }
  return analytics.stats(kingdom);
}

function handleInit(kingdom, parts) {
  if (parts.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const gold = parser.parseIntStrict(parts[1], 0, 1000000);
  const food = parser.parseIntStrict(parts[2], 0, 1000000);
  const wood = parser.parseIntStrict(parts[3], 0, 1000000);
  if (gold === null || food === null || wood === null) {
    return ["ERR ARG"];
  }
  kingdom.reset(gold, food, wood);
  return [
    "OK INIT gold=" + kingdom.gold + " food=" + kingdom.food +
    " wood=" + kingdom.wood + " tick=" + kingdom.tick,
  ];
}

function handleBuild(kingdom, parts) {
  if (parts.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const kind = parser.lowerToken(parts[1]);
  if (store.BUILD_TYPES.indexOf(kind) < 0) {
    return ["ERR ARG"];
  }
  const count = parser.parseIntStrict(parts[2], 1, 20);
  if (count === null) {
    return ["ERR ARG"];
  }
  return mutations.build(kingdom, kind, count);
}

function handleTrain(kingdom, parts) {
  if (parts.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const unit = parser.lowerToken(parts[1]);
  if (store.UNIT_TYPES.indexOf(unit) < 0) {
    return ["ERR ARG"];
  }
  const count = parser.parseIntStrict(parts[2], 1, 50);
  if (count === null) {
    return ["ERR ARG"];
  }
  return mutations.train(kingdom, unit, count);
}

function handleTick(kingdom, parts) {
  if (parts.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const ticks = parser.parseIntStrict(parts[1], 1, 500);
  if (ticks === null) {
    return ["ERR ARG"];
  }
  return mutations.tick(kingdom, ticks);
}

function handleRaid(kingdom, parts) {
  if (parts.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const targetId = parser.parseIntStrict(parts[1], 1, store.TARGET_TABLE.length);
  if (targetId === null) {
    return ["ERR ARG"];
  }
  return mutations.raid(kingdom, targetId);
}

function handleUndo(kingdom, parts) {
  if (parts.length > 2) {
    return ["ERR SYNTAX"];
  }
  let steps = 1;
  if (parts.length === 2) {
    steps = parser.parseIntStrict(parts[1], 1, store.MAX_HISTORY);
    if (steps === null) {
      return ["ERR ARG"];
    }
  }
  const restored = history.undo(kingdom, steps);
  if (restored === 0) {
    return ["ERR HISTORY"];
  }
  return ["OK UNDO steps=" + restored + " tick=" + kingdom.tick];
}

function handleRank(kingdom, parts) {
  if (parts.length > 2) {
    return ["ERR SYNTAX"];
  }
  let limit = DEFAULT_RANK;
  if (parts.length === 2) {
    limit = parser.parseIntStrict(parts[1], 1, store.TARGET_TABLE.length);
    if (limit === null) {
      return ["ERR ARG"];
    }
  }
  return ranking.rank(kingdom, limit);
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const kingdom = new store.Kingdom();
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const parts = parser.tokenize(line);
    let result;
    try {
      result = dispatch(kingdom, parts);
    } catch (error) {
      result = ["ERR SYNTAX"];
    }
    if (result === null) {
      break;
    }
    for (const entry of result) {
      console.log(entry);
    }
  }
}

run();
