"use strict";

const { BPM_MIN, BPM_MAX, GAIN_MIN, GAIN_MAX, blendTrack, makeTrack } = require("./domain");
const { intArg, validId } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { rankTracks } = require("./search");
const { metricValue, renderAction, renderRank, renderTrack, summaryLine } = require("./metrics");

function fail(code) {
  return [`ERR ${code}`];
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function load(args) {
    if (!validId(args.id)) return fail("ARG");
    const bpm = intArg(args, "bpm", BPM_MIN, BPM_MAX);
    const gain = intArg(args, "gain", GAIN_MIN, GAIN_MAX);
    const beats = intArg(args, "beats", 1, 512);
    if (bpm === undefined || gain === undefined || beats === undefined) return fail("ARG");
    if (registry.contains(args.id)) return fail("EXISTS");
    const track = makeTrack(args.id, bpm, gain, beats);
    journal.checkpoint(registry);
    registry.put(track);
    return [renderAction("LOAD", track)];
  }

  function update(args) {
    if (!validId(args.id)) return fail("ARG");
    const bpm = intArg(args, "bpm", BPM_MIN, BPM_MAX);
    const gain = intArg(args, "gain", GAIN_MIN, GAIN_MAX);
    if (bpm === undefined || gain === undefined) return fail("ARG");
    const old = registry.get(args.id);
    if (old === undefined) return fail("NOT_FOUND");
    const track = makeTrack(old.id, bpm, gain, old.beats);
    journal.checkpoint(registry);
    registry.put(track);
    return [renderAction("UPDATE", track)];
  }

  function remove(args) {
    if (!validId(args.id)) return fail("ARG");
    if (!registry.contains(args.id)) return fail("NOT_FOUND");
    journal.checkpoint(registry);
    registry.remove(args.id);
    return [`OK REMOVE id=${args.id}`];
  }

  function blend(args) {
    if (!validId(args.out) || !validId(args.a) || !validId(args.b)) return fail("ARG");
    const fade = intArg(args, "fade", 0, 1000);
    const shift = intArg(args, "shift", -12, 12);
    if (fade === undefined || shift === undefined) return fail("ARG");
    const left = registry.get(args.a);
    const right = registry.get(args.b);
    if (left === undefined || right === undefined) return fail("NOT_FOUND");
    if (registry.contains(args.out)) return fail("EXISTS");
    const track = blendTrack(args.out, left, right, fade, shift);
    journal.checkpoint(registry);
    registry.put(track);
    return [renderAction("BLEND", track)];
  }

  function rollback(args) {
    const steps = intArg(args, "steps", 1, 100);
    if (steps === undefined) return fail("ARG");
    const undone = journal.rollback(registry, steps);
    if (undone === 0) return fail("EMPTY");
    return [`OK ROLLBACK undone=${undone} active=${registry.count()}`];
  }

  function inspect(args) {
    if (!validId(args.id)) return fail("ARG");
    const track = registry.get(args.id);
    if (track === undefined) return fail("NOT_FOUND");
    return [renderTrack(track)];
  }

  function leaderboard(args) {
    const metric = args.metric;
    const limit = intArg(args, "n", 1, 20);
    if (metric === undefined || !["bpm", "gain", "beats", "energy"].includes(metric) || limit === undefined) {
      return fail("ARG");
    }
    const tracks = registry.all();
    if (tracks.length === 0) return fail("EMPTY");
    const lines = rankTracks(tracks, metric, limit)
      .map((row) => renderRank(row.position, row.track, row.value));
    lines.push(summaryLine(tracks));
    return lines;
  }

  return { load, update, remove, blend, rollback, inspect, leaderboard,
    metricValue, registry };
}

module.exports = { createEngine };
