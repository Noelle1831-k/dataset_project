"use strict";

const ranking = require("./ranking");
const parser = require("./parser");

function formatCars(store) {
  const entries = store.sortedCars();
  if (entries.length === 0) {
    return "CARS 0";
  }
  const parts = ["CARS", String(entries.length)];
  for (const car of entries) {
    parts.push(`${car.cid}:${car.speed}:${car.handling}`);
  }
  return parts.join(" ");
}

function formatTracks(store) {
  const entries = store.sortedTracks();
  if (entries.length === 0) {
    return "TRACKS 0";
  }
  const parts = ["TRACKS", String(entries.length)];
  for (const track of entries) {
    parts.push(`${track.tid}:${track.length}:${track.grip}`);
  }
  return parts.join(" ");
}

function formatRace(race) {
  const parts = ["RACE", race.rid, String(race.tick), race.track, String(race.cars.length)];
  for (const rc of race.cars) {
    const flag = rc.finished ? 1 : 0;
    parts.push(`${rc.cid}:${rc.progress}:${rc.damage}:${flag}`);
  }
  return parts.join(" ");
}

function formatBest(race, k) {
  const board = ranking.topK(race, k);
  const parts = ["BEST", String(board.length)];
  for (const rc of board) {
    parts.push(`${rc.cid}:${rc.progress}`);
  }
  return parts.join(" ");
}

function handleQuery(store, tokens) {
  if (tokens.length === 0) {
    return "ERR ARG";
  }
  const kind = tokens[0].toUpperCase();
  if (kind === "CARS") {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    return formatCars(store);
  }
  if (kind === "TRACKS") {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    return formatTracks(store);
  }
  if (kind === "RACE") {
    if (tokens.length !== 2) {
      return "ERR ARG";
    }
    const race = store.races[tokens[1]];
    if (race === undefined) {
      return "ERR NOENT";
    }
    return formatRace(race);
  }
  if (kind === "LEADER") {
    if (tokens.length !== 2) {
      return "ERR ARG";
    }
    const race = store.races[tokens[1]];
    if (race === undefined) {
      return "ERR NOENT";
    }
    const [leader, progress] = ranking.leaderPair(race);
    if (leader === null) {
      return "ERR STATE";
    }
    return `LEADER ${leader} ${progress}`;
  }
  if (kind === "BEST") {
    if (tokens.length !== 3) {
      return "ERR ARG";
    }
    const race = store.races[tokens[1]];
    if (race === undefined) {
      return "ERR NOENT";
    }
    const k = parser.toInt(tokens[2]);
    if (k === null) {
      return "ERR ARG";
    }
    if (k < 1 || k > 8) {
      return "ERR ARG";
    }
    return formatBest(race, k);
  }
  return "ERR ARG";
}

module.exports = { formatCars, formatTracks, formatRace, formatBest, handleQuery };
