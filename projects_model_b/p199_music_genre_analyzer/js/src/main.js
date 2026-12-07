"use strict";

const fs = require("fs");
const { GENRES, genreValid } = require("./domain");
const { createJournal } = require("./journal");
const { parseInteger, parseRequest, validId } = require("./lexer");
const { lowerMedian, meanInt, renderSummary, renderTrack, summarize } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { SORT_FIELDS, filterTracks, leaderboard } = require("./search");

const REGISTER_KEYS = ["id", "genre", "confidence", "energy", "tempo"];
const UPDATE_KEYS = ["id", "confidence", "energy", "tempo"];
const FILTER_KEYS = ["genre", "min_confidence", "max_confidence", "min_energy",
  "max_energy", "max_tempo", "sort", "order", "limit"];

function exactKeys(pairs, allowed) {
  const keys = Object.keys(pairs);
  return keys.length === allowed.length && keys.every((key) => allowed.includes(key));
}

function intPairs(pairs, fields) {
  const values = {};
  for (const field of fields) {
    if (pairs[field] !== undefined) {
      const number = parseInteger(pairs[field]);
      if (number === null) {
        return { error: "ERR SYNTAX", values: {} };
      }
      values[field] = number;
    }
  }
  return { error: null, values };
}

function handleFilter(registry, pairs) {
  if (!Object.keys(pairs).every((key) => FILTER_KEYS.includes(key))) {
    return { lines: ["ERR ARG"], stop: false };
  }
  const spec = {};
  if (pairs.genre !== undefined) {
    if (!genreValid(pairs.genre)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    spec.genre = pairs.genre;
  }
  const decoded = intPairs(pairs, ["min_confidence", "max_confidence", "min_energy",
    "max_energy", "max_tempo", "limit"]);
  if (decoded.error !== null) {
    return { lines: [decoded.error], stop: false };
  }
  for (const [key, value] of Object.entries(decoded.values)) {
    if (key === "limit" && !(value >= 1 && value <= 100)) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    if (key === "min_confidence" && !(value >= 0 && value <= 10000)) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    if (key === "max_confidence" && !(value >= 0 && value <= 10000)) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    if ((key === "min_energy" || key === "max_energy") && !(value >= 0 && value <= 100)) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    if (key === "max_tempo" && !(value >= 40 && value <= 300)) {
      return { lines: ["ERR RANGE"], stop: false };
    }
  }
  for (const [key, value] of Object.entries(decoded.values)) {
    if (key !== "limit") {
      spec[key] = value;
    }
  }
  if ((spec.min_confidence || 0) > (spec.max_confidence === undefined ? 10000 : spec.max_confidence)) {
    return { lines: ["ERR ARG"], stop: false };
  }
  if ((spec.min_energy || 0) > (spec.max_energy === undefined ? 100 : spec.max_energy)) {
    return { lines: ["ERR ARG"], stop: false };
  }
  const field = pairs.sort === undefined ? "id" : pairs.sort;
  const direction = pairs.order === undefined ? "asc" : pairs.order;
  if (!SORT_FIELDS.includes(field) || !["asc", "desc"].includes(direction)) {
    return { lines: ["ERR ARG"], stop: false };
  }
  const limit = decoded.values.limit;
  const matched = filterTracks(registry.tracks(), spec, field, direction, limit);
  const summary = summarize(filterTracks(registry.tracks(), spec, field, direction));
  const lines = [`FILTER count=${summary.count} mean_confidence=${summary.meanConfidence} ` +
    `median_confidence=${summary.medianConfidence}`];
  for (const track of matched) {
    lines.push(`ROW ${track.id} ${track.genre} ${track.confidence} ${track.energy} ${track.tempo}`);
  }
  return { lines, stop: false };
}

function handleLeaderboard(registry, pairs) {
  if (!Object.keys(pairs).every((key) => ["metric", "genre", "limit"].includes(key))) {
    return { lines: ["ERR ARG"], stop: false };
  }
  const metric = pairs.metric === undefined ? "confidence" : pairs.metric;
  if (!["confidence", "energy", "tempo"].includes(metric)) {
    return { lines: ["ERR ARG"], stop: false };
  }
  if (pairs.genre !== undefined && !genreValid(pairs.genre)) {
    return { lines: ["ERR ARG"], stop: false };
  }
  let limit = 5;
  if (pairs.limit !== undefined) {
    limit = parseInteger(pairs.limit);
    if (limit === null) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    if (limit < 1 || limit > 100) {
      return { lines: ["ERR RANGE"], stop: false };
    }
  }
  const result = leaderboard(registry.tracks(), metric, pairs.genre === undefined ? null : pairs.genre, limit);
  const values = result.eligible.map((track) => track[metric]);
  const lines = [`LEADERBOARD count=${result.eligible.length} mean=${meanInt(values)} ` +
    `median=${lowerMedian(values)}`];
  result.top.forEach((track, index) => {
    lines.push(`RANK ${index + 1} ${track.id} ${track[metric]}`);
  });
  return { lines, stop: false };
}

function handleInspect(registry, pairs) {
  if (exactKeys(pairs, ["summary"]) && pairs.summary === "1") {
    return { lines: [renderSummary(summarize(registry.tracks()))], stop: false };
  }
  if (exactKeys(pairs, ["id"]) && validId(pairs.id)) {
    const track = registry.get(pairs.id);
    if (track === undefined) {
      return { lines: ["ERR NOT_FOUND"], stop: false };
    }
    return { lines: [renderTrack(track)], stop: false };
  }
  return { lines: ["ERR ARG"], stop: false };
}

function handle(operations, registry, command, pairs) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(pairs).length > 0) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    if (!exactKeys(pairs, REGISTER_KEYS) || !validId(pairs.id) || !genreValid(pairs.genre)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const decoded = intPairs(pairs, ["confidence", "energy", "tempo"]);
    if (decoded.error !== null) {
      return { lines: [decoded.error], stop: false };
    }
    return { lines: [operations.register(pairs.id, pairs.genre, decoded.values.confidence,
      decoded.values.energy, decoded.values.tempo).line], stop: false };
  }
  if (command === "UPDATE") {
    if (pairs.id === undefined || Object.keys(pairs).length < 2) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (!Object.keys(pairs).every((key) => UPDATE_KEYS.includes(key)) || !validId(pairs.id)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const decoded = intPairs(pairs, ["confidence", "energy", "tempo"]);
    if (decoded.error !== null) {
      return { lines: [decoded.error], stop: false };
    }
    return { lines: [operations.update(pairs.id, decoded.values).line], stop: false };
  }
  if (command === "REMOVE") {
    if (!exactKeys(pairs, ["id"]) || !validId(pairs.id)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [operations.remove(pairs.id).line], stop: false };
  }
  if (command === "ROLLBACK") {
    if (Object.keys(pairs).length > 0) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [operations.rollback().line], stop: false };
  }
  if (command === "FILTER") {
    return handleFilter(registry, pairs);
  }
  if (command === "LEADERBOARD") {
    return handleLeaderboard(registry, pairs);
  }
  if (command === "INSPECT") {
    return handleInspect(registry, pairs);
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function main() {
  const registry = createRegistry();
  const operations = createOperations(registry, createJournal());
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const request = parseRequest(line);
    if (!request.ok) {
      console.log("ERR SYNTAX");
      continue;
    }
    if (request.command === "") {
      continue;
    }
    const result = handle(operations, registry, request.command, request.pairs);
    for (const output of result.lines) {
      console.log(output);
    }
    if (result.stop) {
      break;
    }
  }
}

main();
