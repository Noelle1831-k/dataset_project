"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");

function initLine(state) {
  return "OK INIT planet=" + state.planet + " pop=" + state.pop
    + " cap=" + store.totalCapacity(state) + " metal=" + state.metal
    + " energy=" + state.energy + " food=" + state.food
    + " science=" + state.science;
}

function applyMutation(state, historyList, action, callback) {
  history.record(historyList, state, action);
  const error = callback();
  if (error !== null) {
    historyList.pop();
    console.log(error);
    return false;
  }
  return true;
}

function handleQuery(state, tokens) {
  if (tokens.length < 2) {
    console.log("ERR ARGS");
    return;
  }
  const mode = parser.normalizeWord(tokens[1]);
  if (mode === "STATE") {
    if (tokens.length !== 2) {
      console.log("ERR ARGS");
    } else {
      console.log(query.stateLine(state));
    }
  } else if (mode === "ALL") {
    if (tokens.length !== 2) {
      console.log("ERR ARGS");
    } else {
      for (const line of query.listLines(state, null)) {
        console.log(line);
      }
    }
  } else if (mode === "TYPE") {
    if (tokens.length !== 3) {
      console.log("ERR ARGS");
      return;
    }
    const typeId = parser.typeIndex(tokens[2]);
    if (typeId < 0) {
      console.log("ERR TYPE");
    } else {
      for (const line of query.listLines(state, typeId)) {
        console.log(line);
      }
    }
  } else if (mode === "GET") {
    if (tokens.length !== 3) {
      console.log("ERR ARGS");
      return;
    }
    const structureId = parser.parseInteger(tokens[2]);
    if (structureId === null) {
      console.log("ERR ARGS");
      return;
    }
    const item = query.lookup(state, structureId);
    if (item === null) {
      console.log("ERR ID");
    } else {
      console.log(query.formatStructure(item));
    }
  } else if (mode === "TOP") {
    if (tokens.length !== 3) {
      console.log("ERR ARGS");
      return;
    }
    const limit = parser.parseInteger(tokens[2]);
    if (limit === null) {
      console.log("ERR ARGS");
      return;
    }
    if (limit < 1 || limit > store.MAX_STRUCTURES) {
      console.log("ERR RANGE");
      return;
    }
    for (const line of query.topLines(state, limit)) {
      console.log(line);
    }
  } else if (mode === "STATS") {
    if (tokens.length !== 2) {
      console.log("ERR ARGS");
    } else {
      console.log(query.statsLine(state));
    }
  } else {
    console.log("ERR ARGS");
  }
}

function run() {
  let state = null;
  const historyList = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = parser.tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const command = parser.commandName(tokens);
    if (command === "QUIT") {
      return;
    }
    if (command === "INIT") {
      if (tokens.length !== 2) {
        console.log("ERR ARGS");
        continue;
      }
      const planet = parser.normalizeWord(tokens[1]);
      if (!parser.isPlanet(planet)) {
        console.log("ERR PLANET");
        continue;
      }
      state = store.createState(planet);
      history.clear(historyList);
      console.log(initLine(state));
      continue;
    }
    if (state === null) {
      console.log("ERR INIT");
      continue;
    }
    if (command === "BUILD") {
      if (tokens.length !== 2) {
        console.log("ERR ARGS");
        continue;
      }
      const typeId = parser.typeIndex(tokens[1]);
      if (typeId < 0) {
        console.log("ERR TYPE");
        continue;
      }
      const ok = applyMutation(state, historyList, "BUILD",
        () => mutations.build(state, typeId));
      if (ok) {
        const item = state.structures[state.structures.length - 1];
        console.log("OK BUILD id=" + item.id + " type=" + store.typeName(item.type)
          + " metal=" + state.metal + " energy=" + state.energy
          + " food=" + state.food);
      }
    } else if (command === "UPGRADE") {
      if (tokens.length !== 2) {
        console.log("ERR ARGS");
        continue;
      }
      const structureId = parser.parseInteger(tokens[1]);
      if (structureId === null) {
        console.log("ERR ARGS");
        continue;
      }
      const item = store.findStructure(state, structureId);
      const ok = applyMutation(state, historyList, "UPGRADE",
        () => mutations.upgrade(state, structureId));
      if (ok) {
        console.log("OK UPGRADE id=" + structureId + " type=" + store.typeName(item.type)
          + " level=" + item.level + " metal=" + state.metal
          + " energy=" + state.energy);
      }
    } else if (command === "DEMOLISH") {
      if (tokens.length !== 2) {
        console.log("ERR ARGS");
        continue;
      }
      const structureId = parser.parseInteger(tokens[1]);
      if (structureId === null) {
        console.log("ERR ARGS");
        continue;
      }
      const item = store.findStructure(state, structureId);
      const kind = item === null ? "NONE" : store.typeName(item.type);
      const ok = applyMutation(state, historyList, "DEMOLISH",
        () => mutations.demolish(state, structureId));
      if (ok) {
        console.log("OK DEMOLISH id=" + structureId + " type=" + kind
          + " metal=" + state.metal + " energy=" + state.energy
          + " food=" + state.food);
      }
    } else if (command === "STEP") {
      if (tokens.length !== 2) {
        console.log("ERR ARGS");
        continue;
      }
      const ticks = parser.parseInteger(tokens[1]);
      if (ticks === null) {
        console.log("ERR ARGS");
        continue;
      }
      if (ticks < 1 || ticks > 50) {
        console.log("ERR RANGE");
        continue;
      }
      history.record(historyList, state, "STEP");
      mutations.advance(state, ticks);
      console.log("OK STEP ticks=" + ticks + " tick=" + state.tick
        + " pop=" + state.pop + " cap=" + store.totalCapacity(state)
        + " metal=" + state.metal + " energy=" + state.energy
        + " food=" + state.food + " science=" + state.science
        + " alerts=" + state.alerts);
    } else if (command === "QUERY") {
      handleQuery(state, tokens);
    } else if (command === "UNDO") {
      if (tokens.length !== 1) {
        console.log("ERR ARGS");
        continue;
      }
      const result = history.undo(historyList);
      if (result === null) {
        console.log("ERR UNDO");
        continue;
      }
      state = result.snapshot;
      console.log("OK UNDO action=" + result.action);
    } else {
      console.log("ERR CMD");
    }
  }
}

run();
