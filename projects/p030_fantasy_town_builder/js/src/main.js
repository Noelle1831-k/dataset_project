"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");
const parser = require("./parser");

const ERROR_NAMES = {
  1: "ARG", 2: "TYPE", 3: "SLOT", 4: "DUP", 5: "RESOURCE",
  6: "NOTFOUND", 7: "MAXLEVEL", 8: "LIMIT",
};

function fail(code) {
  console.log("ERR " + code);
}

function mappedError(code) {
  fail(ERROR_NAMES[code] || "ARG");
}

function printQuery(town, args) {
  if (args.length !== 2) {
    fail("ARG");
    return;
  }
  const typeFilter = args[0];
  if (typeFilter !== "ALL" && store.typeIndex(typeFilter) < 0) {
    fail("TYPE");
    return;
  }
  const minLevel = parser.parseInteger(args[1], 0, store.MAX_LEVEL);
  if (minLevel === null) {
    fail("ARG");
    return;
  }
  const rows = query.queryRows(town, typeFilter, minLevel);
  console.log("OK QUERY " + rows.length);
  for (const row of rows) {
    console.log(`B ${row.id} ${row.type} ${row.slot} ${row.level} ${row.score}`);
  }
}

function printRank(town, args) {
  if (args.length !== 1) {
    fail("ARG");
    return;
  }
  const limit = parser.parseInteger(args[0], 1, store.MAX_SLOTS);
  if (limit === null) {
    fail("ARG");
    return;
  }
  const rows = ranking.rankRows(town, limit);
  console.log("OK RANK " + rows.length);
  for (let index = 0; index < rows.length; index += 1) {
    console.log(`${index + 1} ${rows[index].id} ${rows[index].score}`);
  }
}

function printStats(town, args) {
  if (args.length !== 0) {
    fail("ARG");
    return;
  }
  const stats = analytics.townStats(town);
  console.log("OK STATS");
  console.log("GOLD " + stats.gold);
  console.log("WOOD " + stats.wood);
  console.log("MANA " + stats.mana);
  console.log(`TURN ${stats.turn} ${stats.maxTurn}`);
  console.log("POP " + stats.population);
  console.log("HAPPY " + stats.happiness);
  console.log("PEAK " + stats.peakPop);
  console.log("BUILDINGS " + stats.buildings);
  console.log("AVG_LEVEL " + stats.averageLevel);
  console.log("TOTAL_SCORE " + stats.totalScore);
  console.log("TOP_SCORE " + stats.topScore);
  console.log("QUESTS " + stats.quests);
}

function printState(town, args) {
  if (args.length !== 0) {
    fail("ARG");
    return;
  }
  console.log("OK STATE");
  console.log(`RES ${town.gold} ${town.wood} ${town.mana}`);
  console.log(`TURN ${town.turn} ${town.maxTurn}`);
  console.log("POP " + town.population);
  console.log("HAPPY " + town.happiness);
  console.log("BUILDINGS " + town.buildings.length);
  const sorted = town.buildings.slice().sort((a, b) => a.id - b.id);
  for (const item of sorted) {
    console.log(`B ${item.id} ${item.type} ${item.slot} ${item.level}`);
  }
}

function handleBuild(town, undo, args) {
  if (args.length !== 3) {
    fail("ARG");
    return;
  }
  const id = parser.parseInteger(args[0], 1, 999999);
  const slot = parser.parseInteger(args[2], 1, store.MAX_SLOTS);
  if (id === null || slot === null) {
    fail("ARG");
    return;
  }
  const snapshot = store.cloneTown(town);
  const result = mutations.build(town, id, args[1], slot);
  if (result === mutations.OK) {
    undo.push(snapshot);
    console.log("OK BUILD " + id);
  } else {
    mappedError(result);
  }
}

function handleUpgrade(town, undo, args) {
  if (args.length !== 1) {
    fail("ARG");
    return;
  }
  const id = parser.parseInteger(args[0], 1, 999999);
  if (id === null) {
    fail("ARG");
    return;
  }
  const snapshot = store.cloneTown(town);
  const result = mutations.upgrade(town, id);
  if (result === mutations.OK) {
    undo.push(snapshot);
    const item = store.findById(town, id);
    console.log(`OK UPGRADE ${id} ${item.level}`);
  } else {
    mappedError(result);
  }
}

function handleDemolish(town, undo, args) {
  if (args.length !== 1) {
    fail("ARG");
    return;
  }
  const id = parser.parseInteger(args[0], 1, 999999);
  if (id === null) {
    fail("ARG");
    return;
  }
  const snapshot = store.cloneTown(town);
  const result = mutations.demolish(town, id);
  if (result.code === mutations.OK) {
    undo.push(snapshot);
    console.log(`OK DEMOLISH ${id} ${result.refund}`);
  } else {
    mappedError(result.code);
  }
}

function handleTick(town, undo, args) {
  if (args.length !== 1) {
    fail("ARG");
    return;
  }
  const turns = parser.parseInteger(args[0], 1, 1000);
  if (turns === null) {
    fail("ARG");
    return;
  }
  const snapshot = store.cloneTown(town);
  const result = mutations.tick(town, turns);
  if (result.code === mutations.OK) {
    undo.push(snapshot);
    const value = result.town;
    console.log(`OK TICK ${turns} G ${value.gold} W ${value.wood} ` +
      `M ${value.mana} P ${value.population} H ${value.happiness}`);
  } else {
    mappedError(result.code);
  }
}

function dispatch(state, undo, cmd, args) {
  if (cmd === "INIT") {
    if (args.length !== 4) {
      fail("ARG");
      return state;
    }
    const gold = parser.parseInteger(args[0], 0, 1000000000);
    const wood = parser.parseInteger(args[1], 0, 1000000000);
    const mana = parser.parseInteger(args[2], 0, 1000000000);
    const maxTurn = parser.parseInteger(args[3], 1, 100000);
    if (gold === null || wood === null || mana === null || maxTurn === null) {
      fail("ARG");
      return state;
    }
    store.resetTown(state, gold, wood, mana, maxTurn);
    undo.clear();
    console.log("OK INIT");
    return state;
  }
  if (!state.initialized) {
    fail("NO_INIT");
    return state;
  }
  if (cmd === "BUILD") {
    handleBuild(state, undo, args);
  } else if (cmd === "UPGRADE") {
    handleUpgrade(state, undo, args);
  } else if (cmd === "DEMOLISH") {
    handleDemolish(state, undo, args);
  } else if (cmd === "TICK") {
    handleTick(state, undo, args);
  } else if (cmd === "QUERY") {
    printQuery(state, args);
  } else if (cmd === "RANK") {
    printRank(state, args);
  } else if (cmd === "STATS") {
    printStats(state, args);
  } else if (cmd === "STATE") {
    printState(state, args);
  } else if (cmd === "UNDO") {
    if (args.length !== 0) {
      fail("ARG");
    } else {
      const snapshot = undo.undo();
      if (snapshot === undefined) {
        fail("EMPTY");
      } else {
        state = snapshot;
        console.log("OK UNDO");
      }
    }
  } else {
    fail("CMD");
  }
  return state;
}

function run() {
  let town = store.makeTown();
  const undo = new historyModule.History();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const cmd = parser.commandKey(tokens);
    if (cmd === "QUIT") {
      break;
    }
    town = dispatch(town, undo, cmd, tokens.slice(1));
  }
}

run();
