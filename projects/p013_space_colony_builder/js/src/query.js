"use strict";

const store = require("./store");
const ranking = require("./ranking");
const analytics = require("./analytics");

function orderedStructures(state) {
  return state.structures.slice().sort((left, right) => left.id - right.id);
}

function listByType(state, typeId) {
  return orderedStructures(state).filter((item) => item.type === typeId);
}

function lookup(state, structureId) {
  return store.findStructure(state, structureId);
}

function formatStructure(item) {
  return "S id=" + item.id + " type=" + store.typeName(item.type)
    + " level=" + item.level + " score=" + ranking.structureScore(item);
}

function listLines(state, typeId) {
  let items = orderedStructures(state);
  if (typeId !== null && typeId !== undefined) {
    items = items.filter((item) => item.type === typeId);
  }
  const lines = items.map(formatStructure);
  lines.push("END count=" + items.length);
  return lines;
}

function topLines(state, limit) {
  const items = ranking.rankStructures(state);
  const lines = [];
  const count = Math.min(limit, items.length);
  for (let position = 1; position <= count; position += 1) {
    const item = items[position - 1];
    lines.push("R rank=" + position + " id=" + item.id + " type="
      + store.typeName(item.type) + " level=" + item.level
      + " score=" + ranking.structureScore(item));
  }
  lines.push("END count=" + count);
  return lines;
}

function stateLine(state) {
  return "STATE planet=" + state.planet + " tick=" + state.tick
    + " pop=" + state.pop + " cap=" + store.totalCapacity(state)
    + " metal=" + state.metal + " energy=" + state.energy
    + " food=" + state.food + " science=" + state.science
    + " alerts=" + state.alerts;
}

function statsLine(state) {
  const summary = analytics.computeStats(state);
  return "STATS structures=" + summary.count + " levels=" + summary.levels
    + " cap=" + summary.capacity + " mean=" + summary.mean
    + " median=" + summary.median + " top=" + summary.dominant
    + " score=" + summary.score + " alerts=" + state.alerts;
}

module.exports = {
  orderedStructures, listByType, lookup, formatStructure, listLines,
  topLines, stateLine, statsLine
};
