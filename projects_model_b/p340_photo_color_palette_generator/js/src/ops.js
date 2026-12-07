"use strict";

const { createPhoto, clonePhoto, addSamples, validMode, MAX_COLORS, MAX_PHOTOS, MAX_TOTAL } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, argInteger, parseHex, validId, validName } = require("./lexer");
const { evaluateMetrics } = require("./metrics");
const { createRegistry } = require("./registry");
const { topColors, filterColors, leaderboard } = require("./search");

function createOps() {
  const registry = createRegistry();
  const journal = createJournal();
  const metrics = evaluateMetrics();

  function identity(args) {
    const id = args.id;
    if (!validId(id)) throw new LexError("BAD_ARG");
    return id;
  }

  function load(args) {
    const id = identity(args);
    const name = args.name;
    if (!validName(name)) throw new LexError("BAD_ARG");
    const before = registry.get(id);
    if (before === null && registry.size() >= MAX_PHOTOS) throw new LexError("LIMIT");
    journal.record(id, before === null ? null : clonePhoto(before));
    registry.put(createPhoto(id, name));
    return [`OK LOAD id=${id} name=${name}`];
  }

  function pixel(args) {
    const id = identity(args);
    const photo = registry.requirePhoto(id);
    const code = parseHex(args.hex);
    const amount = argInteger(args, "count", 1, 100000, 1);
    if (!photo.colors.has(code) && photo.colors.size >= MAX_COLORS) throw new LexError("LIMIT");
    if (photo.total + amount > MAX_TOTAL) throw new LexError("LIMIT");
    journal.record(id, clonePhoto(photo));
    addSamples(photo, code, amount);
    const alert = photo.colors.size >= MAX_COLORS ? "capacity" : "none";
    return [`OK PIXEL id=${id} hex=#${code} added=${amount} total=${photo.total} colors=${photo.colors.size} alert=${alert}`];
  }

  function generate(args) {
    const photo = registry.requirePhoto(identity(args));
    const top = argInteger(args, "top", 1, 32, 5);
    const mode = (args.mode || "dominant").toLowerCase();
    if (!validMode(mode)) throw new LexError("BAD_ARG");
    if (photo.colors.size === 0) throw new LexError("EMPTY");
    return metrics.renderPalette(photo, topColors(photo, top), mode);
  }

  function filter(args) {
    const photo = registry.requirePhoto(identity(args));
    const low = argInteger(args, "min_lum", 0, 255, 0);
    const high = argInteger(args, "max_lum", 0, 255, 255);
    if (low > high) throw new LexError("BAD_ARG");
    const order = (args.sort || "hex").toLowerCase();
    if (!["count", "lum", "hue", "hex"].includes(order)) throw new LexError("BAD_ARG");
    const top = argInteger(args, "top", 1, 64, 10);
    const scan = filterColors(photo, low, high, order, top);
    return metrics.renderFilter(photo, scan.matched, scan.rows, order);
  }

  function inspect(args) {
    return metrics.renderInspect(registry.requirePhoto(identity(args)));
  }

  function rollback(args) {
    const id = identity(args);
    const steps = argInteger(args, "steps", 1, 64, 1);
    if (journal.pending(id) === 0) throw new LexError("EMPTY");
    const result = journal.rollback(id, steps, registry);
    const active = registry.has(id) ? "yes" : "no";
    return [`OK ROLLBACK id=${id} applied=${result.applied} remaining=${result.remaining} active=${active}`];
  }

  function top(args) {
    return metrics.renderLeaderboard(leaderboard(registry, argInteger(args, "top", 1, 64, 5)));
  }

  function dispatch(command) {
    const handlers = {
      LOAD: load, PIXEL: pixel, GENERATE: generate, FILTER: filter,
      INSPECT: inspect, ROLLBACK: rollback, LEADERBOARD: top,
    };
    const handler = handlers[command.verb];
    if (!handler) throw new LexError("SYNTAX");
    return handler(command.args);
  }

  return { registry, journal, load, pixel, generate, filter, inspect, rollback, top, dispatch };
}

module.exports = { createOps };
