"use strict";

const fs = require("fs");
const { splitLine, parseIntToken, validId, arity, commandOf } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addClip, editClip, deleteClip, undoClip } = require("./mutations");
const { listClips, formatListing } = require("./query");
const { rankedClips, scoreOf } = require("./ranking");
const { buildStats, formatStats } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = commandOf(tokens);
  if (command === "ADD") {
    if (!arity(tokens, 5)) {
      return ["ERR SYNTAX"];
    }
    const duration = parseIntToken(tokens[2], 1000, 86400000);
    const quality = parseIntToken(tokens[3], 0, 100);
    const cuts = parseIntToken(tokens[4], 0, 1000);
    if (!validId(tokens[1]) || duration === null || quality === null || cuts === null) {
      return ["ERR ARG"];
    }
    return [addClip(store, history, tokens[1], duration, quality, cuts)];
  }
  if (command === "EDIT") {
    if (!arity(tokens, 5)) {
      return ["ERR SYNTAX"];
    }
    const clip = tokens.length > 1 ? store.find(tokens[1]) : undefined;
    const cutMs = parseIntToken(tokens[2], 0, 86400000);
    const transition = parseIntToken(tokens[3], 0, 2000);
    const boost = parseIntToken(tokens[4], 0, 100);
    if (!validId(tokens[1]) || cutMs === null || transition === null || boost === null) {
      return ["ERR ARG"];
    }
    if (clip !== undefined && cutMs > clip.duration_ms - 1000) {
      return ["ERR ARG"];
    }
    return [editClip(store, history, tokens[1], cutMs, transition, boost)];
  }
  if (command === "DEL") {
    if (!arity(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    if (!validId(tokens[1])) {
      return ["ERR ARG"];
    }
    return [deleteClip(store, history, tokens[1])];
  }
  if (command === "UNDO") {
    if (!arity(tokens, 1)) {
      return ["ERR SYNTAX"];
    }
    return [undoClip(store, history)];
  }
  if (command === "LIST") {
    if (!arity(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    const threshold = parseIntToken(tokens[1], 0, 10000);
    if (threshold === null) {
      return ["ERR ARG"];
    }
    return formatListing(listClips(store, threshold));
  }
  if (command === "RANK") {
    if (!arity(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    const wanted = parseIntToken(tokens[1], 1, 2048);
    if (wanted === null) {
      return ["ERR ARG"];
    }
    const clips = rankedClips(store, wanted);
    const lines = [`RANK ${clips.length}`];
    let position = 1;
    for (const item of clips) {
      lines.push(`${position} ${item.id} ${scoreOf(item)}`);
      position += 1;
    }
    return lines;
  }
  if (command === "STATS") {
    if (!arity(tokens, 1)) {
      return ["ERR SYNTAX"];
    }
    return [formatStats(buildStats(store))];
  }
  return ["ERR SYNTAX"];
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const inputLines = text.split(/\r?\n/);
  const store = new Store();
  const history = new History();
  for (const rawLine of inputLines) {
    const tokens = splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT" && tokens.length === 1) {
      break;
    }
    const outputs = dispatch(tokens, store, history);
    for (const output of outputs) {
      console.log(output);
    }
  }
}

run();
