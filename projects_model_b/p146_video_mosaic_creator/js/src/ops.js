"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

const ALERT_MOTION = 900;

function createOperationEngine(registry, journal) {
  function register(args) {
    if (args.length !== 4) {
      return ["ERR ARGS"];
    }
    const clipId = lexer.decodeClipId(args[0]);
    const duration = lexer.decodeInt(args[1]);
    const motion = lexer.decodeInt(args[2]);
    const tag = lexer.decodeTag(args[3]);
    if (clipId === null || duration === null || motion === null || tag === null) {
      return ["ERR SYNTAX"];
    }
    if (!lexer.inRange(duration, domain.MIN_DURATION_MS, domain.MAX_DURATION_MS)) {
      return ["ERR RANGE"];
    }
    if (!lexer.inRange(motion, domain.MIN_MOTION, domain.MAX_MOTION)) {
      return ["ERR RANGE"];
    }
    if (registry.hasClip(clipId)) {
      return ["ERR DUPLICATE"];
    }
    if (registry.clipCount() >= domain.MAX_CLIPS) {
      return ["ERR LIMIT"];
    }
    journal.record(registry.snapshot());
    registry.addClip(domain.createClip(clipId, duration, motion, tag));
    const lines = [`OK REGISTER id=${clipId} clips=${registry.clipCount()}`];
    if (motion >= ALERT_MOTION) {
      lines.push(`ALERT HIGH_MOTION id=${clipId} motion=${motion} band=${domain.motionBand(motion)}`);
    }
    return lines;
  }

  function remove(args) {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    const clipId = lexer.decodeClipId(args[0]);
    if (clipId === null) {
      return ["ERR SYNTAX"];
    }
    if (!registry.hasClip(clipId)) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry.snapshot());
    registry.dropClip(clipId);
    return [`OK REMOVE id=${clipId} clips=${registry.clipCount()} cells=${registry.cellCount()}`];
  }

  function grid(args) {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    const rows = lexer.decodeInt(args[0]);
    const cols = lexer.decodeInt(args[1]);
    if (rows === null || cols === null) {
      return ["ERR SYNTAX"];
    }
    if (!domain.fitsGrid(rows, cols)) {
      return ["ERR RANGE"];
    }
    journal.record(registry.snapshot());
    const dropped = registry.resize(rows, cols);
    return [
      `OK GRID rows=${rows} cols=${cols} cells=${registry.capacity()} filled=${registry.cellCount()} dropped=${dropped}`,
    ];
  }

  function layer(args) {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    const index = lexer.decodeInt(args[0]);
    const clipId = lexer.decodeClipId(args[1]);
    if (index === null || clipId === null) {
      return ["ERR SYNTAX"];
    }
    if (index >= registry.capacity()) {
      return ["ERR RANGE"];
    }
    if (!registry.hasClip(clipId)) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry.snapshot());
    const previous = registry.place(index, clipId);
    const moved = previous !== null && previous !== index ? 1 : 0;
    return [`OK LAYER cell=${index} id=${clipId} filled=${registry.cellCount()} moved=${moved}`];
  }

  function filter(args) {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    const floor = lexer.decodeInt(args[0]);
    if (floor === null) {
      return ["ERR SYNTAX"];
    }
    if (!lexer.inRange(floor, domain.MIN_MOTION, domain.MAX_MOTION)) {
      return ["ERR RANGE"];
    }
    let tag = args[1];
    if (tag !== domain.TAG_ANY) {
      tag = lexer.decodeTag(tag);
      if (tag === null) {
        return ["ERR SYNTAX"];
      }
    }
    const found = search.filterClips(registry.getClips(), floor, tag);
    if (found.length === 0) {
      return [`EMPTY FILTER min_motion=${floor} tag=${tag} matched=0`];
    }
    const lines = [metrics.formatFilter(floor, tag, found.length)];
    for (let i = 0; i < found.length; i += 1) {
      const clip = found[i];
      lines.push(metrics.formatMatch(clip, registry.cellOf(clip.clipId)));
    }
    return lines;
  }

  function render(args) {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    const speed = lexer.decodeInt(args[0]);
    if (speed === null) {
      return ["ERR SYNTAX"];
    }
    if (!lexer.inRange(speed, domain.MIN_SPEED_BP, domain.MAX_SPEED_BP)) {
      return ["ERR RANGE"];
    }
    if (registry.cellCount() === 0) {
      return ["ERR EMPTY"];
    }
    const effects = search.cellEffects(registry, speed);
    const stats = metrics.summarize(effects, registry.capacity());
    const lines = [metrics.formatRender(stats, speed)];
    const rows = search.topRows(effects, 3);
    for (let i = 0; i < rows.length; i += 1) {
      lines.push(metrics.formatTop(i + 1, rows[i]));
    }
    return lines;
  }

  function rollback(args) {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    const steps = lexer.decodeInt(args[0]);
    if (steps === null) {
      return ["ERR SYNTAX"];
    }
    if (steps < 1) {
      return ["ERR RANGE"];
    }
    const snapshotValue = journal.rollback(steps);
    if (snapshotValue === null) {
      return ["ERR EMPTY"];
    }
    registry.restore(snapshotValue);
    return [
      `OK ROLLBACK steps=${steps} depth=${journal.depth()} clips=${registry.clipCount()} cells=${registry.cellCount()}`,
    ];
  }

  return { register, remove, grid, layer, filter, render, rollback };
}

module.exports = { ALERT_MOTION, createOperationEngine };
