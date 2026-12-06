"use strict";

const parser = require("./parser");
const store = require("./store");

function uncheckedOf(listId) {
  const picked = [];
  for (const entry of store.db.items) {
    if (entry.list_id === listId && entry.done === 0) {
      picked.push(entry);
    }
  }
  return picked;
}

function compareKey(dzA, zoneA, prioA, idA, dzB, zoneB, prioB, idB) {
  if (dzA !== dzB) {
    return dzA < dzB ? -1 : 1;
  }
  if (zoneA !== zoneB) {
    return zoneA < zoneB ? -1 : 1;
  }
  if (prioA !== prioB) {
    return prioA > prioB ? -1 : 1;
  }
  if (idA !== idB) {
    return idA < idB ? -1 : 1;
  }
  return 0;
}

function planRoute(listId) {
  const pending = uncheckedOf(listId);
  const ordered = [];
  let current = 0;
  let distance = 0;
  while (pending.length > 0) {
    let bestPos = 0;
    let best = pending[0];
    for (let pos = 1; pos < pending.length; pos += 1) {
      const cand = pending[pos];
      const cmp = compareKey(
        Math.abs(cand.zone - current), cand.zone, cand.priority, cand.id,
        Math.abs(best.zone - current), best.zone, best.priority, best.id
      );
      if (cmp < 0) {
        best = cand;
        bestPos = pos;
      }
    }
    distance += Math.abs(best.zone - current);
    current = best.zone;
    ordered.push(best);
    pending.splice(bestPos, 1);
  }
  distance += Math.abs(current);
  return { ordered: ordered, distance: distance };
}

function handleRoute(tokens) {
  if (tokens.length !== 2) {
    console.log("ERR ARG");
    return;
  }
  const listId = parser.requireInt(tokens[1], 1, 1000000);
  if (listId === null) {
    return;
  }
  if (store.findList(listId) === null) {
    console.log("ERR NO_LIST");
    return;
  }
  const plan = planRoute(listId);
  const parts = ["ROUTE", listId, plan.ordered.length, plan.distance];
  for (const entry of plan.ordered) {
    parts.push(entry.id);
  }
  console.log(parts.join(" "));
}

function handleFilter(tokens) {
  if (tokens.length !== 3) {
    console.log("ERR ARG");
    return;
  }
  const listId = parser.requireInt(tokens[1], 1, 1000000);
  if (listId === null) {
    return;
  }
  if (store.findList(listId) === null) {
    console.log("ERR NO_LIST");
    return;
  }
  const category = tokens[2];
  if (category !== "*" && !parser.validWord(category, 16)) {
    console.log("ERR NAME");
    return;
  }
  const hits = [];
  for (const entry of uncheckedOf(listId)) {
    if (category === "*" || entry.category === category) {
      hits.push(entry.id);
    }
  }
  hits.sort((left, right) => left - right);
  const parts = ["FILTER", hits.length];
  for (const itemId of hits) {
    parts.push(itemId);
  }
  console.log(parts.join(" "));
}

module.exports = {
  uncheckedOf,
  compareKey,
  planRoute,
  handleRoute,
  handleFilter,
};
