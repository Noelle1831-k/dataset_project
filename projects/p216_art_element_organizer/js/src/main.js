"use strict";

const fs = require("fs");
const { statsLines } = require("./analytics");
const { canUndo, capture, push, undo } = require("./history");
const { addAsset, attachTag, removeAsset, updateAsset } = require("./mutations");
const {
  MAX_ID_LEN,
  MAX_LABEL_LEN,
  parseAssetFields,
  parseInteger,
  tokenize,
  validIdentifier,
} = require("./parser");
const { filterAssets } = require("./query");
const { rankLines } = require("./ranking");
const { Store } = require("./store");

function listLines(store, category, tag) {
  const selected = filterAssets(store, category, tag);
  const lines = [`OK LIST ${selected.length}`];
  for (const asset of selected) {
    const labels = asset.tags.length > 0 ? asset.tags.join(",") : "-";
    lines.push(`ASSET ${asset.assetId} ${asset.category} ${asset.weight} ${labels}`);
  }
  return lines;
}

function mutationResponse(store, stack, action, fields) {
  const snapshot = capture(store);
  const result = action(...fields);
  if (result[0]) {
    push(stack, snapshot);
    return result[1];
  }
  return result[1];
}

function execute(store, stack, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  if (command === "QUIT") {
    return "QUIT";
  }
  const args = tokens.slice(1);
  if (command === "ADD") {
    const parsed = parseAssetFields(args, 1);
    if (parsed.error) {
      return `ERR ${parsed.error}`;
    }
    return mutationResponse(store, stack, addAsset, [
      store, parsed.assetId, parsed.category, parsed.weight, parsed.tags,
    ]);
  }
  if (command === "UPDATE") {
    const parsed = parseAssetFields(args, 0);
    if (parsed.error) {
      return `ERR ${parsed.error}`;
    }
    return mutationResponse(store, stack, updateAsset, [
      store, parsed.assetId, parsed.category, parsed.weight, parsed.tags,
    ]);
  }
  if (command === "TAG") {
    if (args.length !== 2) {
      return "ERR ARGS";
    }
    if (!validIdentifier(args[0], MAX_ID_LEN) || !validIdentifier(args[1], MAX_LABEL_LEN)) {
      return "ERR INPUT";
    }
    return mutationResponse(store, stack, attachTag, [store, args[0], args[1]]);
  }
  if (command === "REMOVE") {
    if (args.length !== 1) {
      return "ERR ARGS";
    }
    if (!validIdentifier(args[0], MAX_ID_LEN)) {
      return "ERR INPUT";
    }
    return mutationResponse(store, stack, removeAsset, [store, args[0]]);
  }
  if (command === "LIST") {
    if (args.length > 2) {
      return "ERR ARGS";
    }
    const category = args.length >= 1 ? args[0] : "*";
    const tag = args.length >= 2 ? args[1] : "*";
    if (category !== "*" && !validIdentifier(category, MAX_LABEL_LEN)) {
      return "ERR INPUT";
    }
    if (tag !== "*" && !validIdentifier(tag, MAX_LABEL_LEN)) {
      return "ERR INPUT";
    }
    return listLines(store, category, tag).join("\n");
  }
  if (command === "RANK") {
    if (args.length < 1 || args.length > 2) {
      return "ERR ARGS";
    }
    const limit = parseInteger(args[0]);
    if (limit === null) {
      return "ERR WEIGHT";
    }
    if (limit < 0 || limit > 10000) {
      return "ERR RANGE";
    }
    const tag = args.length === 2 ? args[1] : "*";
    if (tag !== "*" && !validIdentifier(tag, MAX_LABEL_LEN)) {
      return "ERR INPUT";
    }
    return rankLines(store, limit, tag).join("\n");
  }
  if (command === "STATS") {
    if (args.length > 1) {
      return "ERR ARGS";
    }
    const category = args.length === 1 ? args[0] : "*";
    if (category !== "*" && !validIdentifier(category, MAX_LABEL_LEN)) {
      return "ERR INPUT";
    }
    return statsLines(store, category).join("\n");
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return "ERR ARGS";
    }
    if (!canUndo(stack)) {
      return "ERR NO_UNDO";
    }
    return undo(store, stack)[1];
  }
  return "ERR UNKNOWN_CMD";
}

function main() {
  const store = new Store();
  const stack = [];
  const input = fs.readFileSync(0, "utf8");
  const sourceLines = input.split(/\r?\n/);
  const responses = [];
  for (const source of sourceLines) {
    const response = execute(store, stack, source);
    if (response === "QUIT") {
      break;
    }
    if (response !== null) {
      responses.push(response);
    }
  }
  if (responses.length > 0) {
    process.stdout.write(responses.join("\n") + "\n");
  }
}

main();
