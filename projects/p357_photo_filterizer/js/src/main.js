"use strict";

// Command router and stdin -> stdout execution loop for the Photo Filterizer.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storage = require("./store");

const QUIT = "__quit__";

function handleLoad(state, tokens) {
  if (!parser.arity(tokens, 5)) {
    return "ERR BAD_ARGS";
  }
  if (!parser.validId(tokens[1])) {
    return "ERR BAD_ID";
  }
  if (state.has(tokens[1])) {
    return "ERR DUP_IMAGE";
  }
  const width = parser.parseRange(tokens[2], 1, storage.MAX_DIM);
  const height = parser.parseRange(tokens[3], 1, storage.MAX_DIM);
  const seed = parser.parseRange(tokens[4], 0, 255);
  if (width === null || height === null || seed === null) {
    return "ERR BAD_RANGE";
  }
  if (state.full()) {
    return "ERR LIMIT";
  }
  const image = state.add(tokens[1], width, height, seed);
  if (image === null) {
    return "ERR LIMIT";
  }
  return "OK LOADED " + image.ident + " " + width + " " + height + " " + image.count;
}

function handleFilter(state, tokens) {
  if (!parser.arity(tokens, 4)) {
    return "ERR BAD_ARGS";
  }
  if (!parser.validId(tokens[1])) {
    return "ERR BAD_ID";
  }
  const name = parser.parseFilter(tokens[2]);
  if (name === null) {
    return "ERR BAD_FILTER";
  }
  const intensity = parser.parseRange(tokens[3], mutations.INTENSITY_MIN, mutations.INTENSITY_MAX);
  if (intensity === null) {
    return "ERR BAD_RANGE";
  }
  const image = state.get(tokens[1]);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  return mutations.applyFilter(state, image, name, intensity);
}

function handleUndo(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return "ERR BAD_ARGS";
  }
  if (!parser.validId(tokens[1])) {
    return "ERR BAD_ID";
  }
  const image = state.get(tokens[1]);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  const depth = history.undo(state, image);
  if (depth === null) {
    return "ERR EMPTY_HISTORY";
  }
  return "OK UNDO " + image.ident + " " + depth;
}

function handlePreview(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return "ERR BAD_ARGS";
  }
  if (!parser.validId(tokens[1])) {
    return "ERR BAD_ID";
  }
  const image = state.get(tokens[1]);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  return analytics.previewLine(image);
}

function handleHist(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR BAD_ARGS";
  }
  if (!parser.validId(tokens[1])) {
    return "ERR BAD_ID";
  }
  const image = state.get(tokens[1]);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  const bucket = parser.parseRange(tokens[2], 0, query.BUCKETS - 1);
  if (bucket === null) {
    return "ERR BAD_RANGE";
  }
  const count = query.histogram(image, bucket);
  return "OK HIST " + image.ident + " " + bucket + " " + count + " " + image.count;
}

function selector(tokens, index) {
  if (tokens.length <= index) {
    return { state: "all", name: null };
  }
  const name = tokens[index];
  if (name === "-") {
    return { state: "ok", name: "-" };
  }
  if (parser.parseFilter(name) === null) {
    return { state: "bad", name: null };
  }
  return { state: "ok", name: name };
}

function handleList(state, tokens) {
  if (tokens.length < 1 || tokens.length > 2) {
    return "ERR BAD_ARGS";
  }
  const picked = selector(tokens, 1);
  if (picked.state === "bad") {
    return "ERR BAD_FILTER";
  }
  const ids = query.selectedIds(state, picked.name);
  return ranking.listLine(ids);
}

function handleRank(state, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return "ERR BAD_ARGS";
  }
  const limit = parser.parseRange(tokens[1], 0, storage.MAX_IMAGES);
  if (limit === null) {
    return "ERR BAD_RANGE";
  }
  const picked = selector(tokens, 2);
  if (picked.state === "bad") {
    return "ERR BAD_FILTER";
  }
  const ids = query.selectedIds(state, picked.name);
  return ranking.rankLine(state, ids, limit);
}

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "LOAD") {
    return handleLoad(state, tokens);
  }
  if (command === "FILTER") {
    return handleFilter(state, tokens);
  }
  if (command === "UNDO") {
    return handleUndo(state, tokens);
  }
  if (command === "PREVIEW") {
    return handlePreview(state, tokens);
  }
  if (command === "HIST") {
    return handleHist(state, tokens);
  }
  if (command === "LIST") {
    return handleList(state, tokens);
  }
  if (command === "RANK") {
    return handleRank(state, tokens);
  }
  if (command === "QUIT") {
    return QUIT;
  }
  return "ERR UNKNOWN_COMMAND";
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split("\n");
  const state = new storage.Store();
  for (let idx = 0; idx < lines.length; idx += 1) {
    const tokens = parser.tokenize(lines[idx]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(state, tokens);
    if (result === QUIT) {
      break;
    }
    console.log(result);
  }
  return 0;
}

process.exitCode = main();
