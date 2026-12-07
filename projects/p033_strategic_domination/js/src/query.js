"use strict";

const {
  TERRAINS,
  provinceScore,
  ownerName,
  terrainIndex,
  getProvince,
  validId,
} = require("./store");

function listLine(ids) {
  if (ids.length === 0) {
    return "LIST 0";
  }
  return `LIST ${ids.length} ${ids.join(" ")}`;
}

function queryId(state, pid) {
  if (!validId(state, pid)) {
    return "ERR ID";
  }
  const province = getProvince(state, pid);
  return [
    "PROV",
    province.pid,
    province.owner,
    TERRAINS[province.terrain],
    province.garrison,
    province.fort,
    province.value,
    provinceScore(province),
  ].join(" ");
}

function queryOwner(state, token) {
  const owner = ownerName(token);
  if (owner === null) {
    return "ERR ARG";
  }
  const ids = [];
  for (const province of state.provinces) {
    if (province.owner === owner) {
      ids.push(province.pid);
    }
  }
  return listLine(ids);
}

function queryTerrain(state, token) {
  const terrain = terrainIndex(token);
  if (terrain === null) {
    return "ERR ARG";
  }
  const ids = [];
  for (const province of state.provinces) {
    if (province.terrain === terrain) {
      ids.push(province.pid);
    }
  }
  return listLine(ids);
}

function dispatchQuery(state, args) {
  if (state.n === 0) {
    return "ERR STATE";
  }
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const mode = args[0].toUpperCase();
  if (mode === "ID") {
    if (!/^\d+$/.test(args[1])) {
      return "ERR ARG";
    }
    const pid = Number(args[1]);
    if (!Number.isSafeInteger(pid)) {
      return "ERR ARG";
    }
    return queryId(state, pid);
  }
  if (mode === "OWNER") {
    return queryOwner(state, args[1]);
  }
  if (mode === "TERRAIN") {
    return queryTerrain(state, args[1]);
  }
  return "ERR SYNTAX";
}

module.exports = { listLine, queryId, queryOwner, queryTerrain, dispatchQuery };
