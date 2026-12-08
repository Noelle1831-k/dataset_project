"use strict";

const fs = require("fs");
const { buildImage, pixelChecksum } = require("./domain");
const { splitTokens, parseIntToken, validId } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { applyMode } = require("./ops");
const { formatInspect } = require("./metrics");
const { METRICS, ORDERS, rankImages, formatRows } = require("./search");

function error(code) {
  return { lines: ["ERR " + code], stop: false };
}

function handleCreate(tokens, registry) {
  if (tokens.length !== 5 || !validId(tokens[1])) return error("SYNTAX");
  const width = parseIntToken(tokens[2], 1, 64);
  const height = parseIntToken(tokens[3], 1, 64);
  const seed = parseIntToken(tokens[4], 0, 64);
  if (width === null || height === null || seed === null) return error("BAD_ARG");
  if (registry.has(tokens[1])) return error("EXISTS");
  const image = buildImage(tokens[1], width, height, seed);
  if (!image) return error("BAD_ARG");
  registry.add(image);
  return { lines: [`OK CREATE ${image.id} ${image.w} ${image.h}`], stop: false };
}

function handleApply(tokens, registry, journal) {
  if (tokens.length < 4 || !validId(tokens[1])) return error("SYNTAX");
  const image = registry.get(tokens[1]);
  if (!image) return error("NOT_FOUND");
  const mode = tokens[2];
  let args = null;
  if (mode === "adjust" && tokens.length === 5) {
    const brightness = parseIntToken(tokens[3], -100, 100);
    const contrast = parseIntToken(tokens[4], -100, 100);
    if (brightness === null || contrast === null) return error("BAD_ARG");
    args = [brightness, contrast];
  } else if (mode === "filter" && tokens.length === 4) {
    if (!["invert", "solarize", "posterize", "threshold"].includes(tokens[3])) {
      return error("BAD_ARG");
    }
    args = [tokens[3]];
  } else if (mode === "crop" && tokens.length === 7) {
    const values = tokens.slice(3).map((text) => parseIntToken(text, 0, 64));
    if (values.some((value) => value === null)) return error("BAD_ARG");
    if (values[2] < 1 || values[3] < 1
      || values[0] + values[2] > image.w || values[1] + values[3] > image.h) {
      return error("BAD_ARG");
    }
    args = values;
  } else if (mode === "resize" && tokens.length === 5) {
    const width = parseIntToken(tokens[3], 1, 64);
    const height = parseIntToken(tokens[4], 1, 64);
    if (width === null || height === null) return error("BAD_ARG");
    args = [width, height];
  } else {
    return error("SYNTAX");
  }
  const updated = applyMode(image, mode, args);
  if (!updated) return error("BAD_ARG");
  journal.record(image);
  registry.put(updated);
  return { lines: [`OK APPLY ${updated.id} ${mode} ${updated.w} ${updated.h} ${pixelChecksum(updated)}`], stop: false };
}

function handleInspect(tokens, registry) {
  if (tokens.length !== 2 || !validId(tokens[1])) return error("SYNTAX");
  const image = registry.get(tokens[1]);
  if (!image) return error("NOT_FOUND");
  return { lines: [formatInspect(image)], stop: false };
}

function handleRank(tokens, registry) {
  if (tokens.length !== 4 && tokens.length !== 6) return error("SYNTAX");
  const metric = tokens[1];
  const order = tokens[2];
  const top = parseIntToken(tokens[3], 1, 64);
  if (!METRICS.includes(metric) || !ORDERS.includes(order) || top === null) {
    return error("BAD_ARG");
  }
  let minWidth = 0;
  let maxWidth = 64;
  if (tokens.length === 6) {
    const low = parseIntToken(tokens[4], 0, 64);
    const high = parseIntToken(tokens[5], 0, 64);
    if (low === null || high === null || low > high) return error("BAD_ARG");
    minWidth = low;
    maxWidth = high;
  }
  if (registry.count() === 0) return error("EMPTY");
  const selected = rankImages(registry.allImages(), metric, order, top, minWidth, maxWidth);
  if (selected.length === 0) return error("EMPTY");
  const lines = [`OK RANK ${metric} ${order} ${selected.length} ${selected.length}`];
  return { lines: lines.concat(formatRows(selected, metric)), stop: false };
}

function handleRollback(tokens, registry, journal) {
  if (tokens.length !== 3 || !validId(tokens[1])) return error("SYNTAX");
  const image = registry.get(tokens[1]);
  if (!image) return error("NOT_FOUND");
  const steps = parseIntToken(tokens[2], 1, 64);
  if (steps === null) return error("BAD_ARG");
  const snapshot = journal.take(tokens[1], steps);
  if (!snapshot) return error("HISTORY");
  registry.put(snapshot);
  return { lines: [`OK ROLLBACK ${snapshot.id} ${steps} ${journal.depth(snapshot.id)}`], stop: false };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const tokens = splitTokens(raw);
    if (tokens.length === 0) continue;
    const command = tokens[0];
    if (command === "EXIT" || command === "QUIT") break;
    let result;
    if (command === "CREATE") result = handleCreate(tokens, registry);
    else if (command === "APPLY") result = handleApply(tokens, registry, journal);
    else if (command === "INSPECT") result = handleInspect(tokens, registry);
    else if (command === "RANK") result = handleRank(tokens, registry);
    else if (command === "ROLLBACK") result = handleRollback(tokens, registry, journal);
    else result = error("SYNTAX");
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
