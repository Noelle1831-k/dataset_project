"use strict";

const domain = require("./domain");
const { ProtocolError, decodeArgs, parseIntStrict, parseClipId } = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function resolveClip(registry, rawId) {
  const clipId = parseClipId(rawId);
  const clip = registry.get(clipId);
  if (clip === null) {
    throw new ProtocolError("NO_CLIP", clipId);
  }
  return clip;
}

function windowFor(clip, args) {
  const startText = args.start === undefined ? "0" : args.start;
  const endText = args.end === undefined ? String(clip.frames - 1) : args.end;
  const start = parseIntStrict(startText, 0, clip.frames - 1);
  const end = parseIntStrict(endText, 0, clip.frames - 1);
  if (start > end) {
    throw new ProtocolError("RANGE", `${start}:${end}`);
  }
  return [start, end];
}

function createEngine(registry, journal) {
  function add(tokens) {
    const args = decodeArgs(tokens, ["id", "frames", "duration_ms"]);
    const clipId = parseClipId(args.id);
    const frames = parseIntStrict(args.frames, 1, domain.MAX_FRAMES);
    const duration = parseIntStrict(args.duration_ms, 0, domain.MAX_DURATION_MS);
    if (registry.get(clipId) !== null) {
      throw new ProtocolError("DUP_ID", clipId);
    }
    registry.add(domain.createClip(clipId, frames, duration));
    journal.recordAdd(clipId);
    return [`OK ADD ${clipId} frames=${frames}`];
  }

  function mark(tokens) {
    const args = decodeArgs(tokens, ["clip", "frame", "bps"]);
    const clip = resolveClip(registry, args.clip);
    const frame = parseIntStrict(args.frame, 0, clip.frames - 1);
    const bps = parseIntStrict(args.bps, 0, domain.MAX_BPS);
    const previous = domain.applyMark(clip, frame, bps);
    journal.recordMark(clip.clipId, frame, previous);
    registry.note("marks");
    return [`OK MARK ${clip.clipId} frame=${frame} bps=${bps}`];
  }

  function track(tokens) {
    const args = decodeArgs(tokens, ["clip", "start", "end"]);
    const clip = resolveClip(registry, args.clip);
    const [start, end] = windowFor(clip, args);
    const stats = search.trackWindow(clip, start, end);
    return [
      `OK TRACK ${clip.clipId} start=${start} end=${end} count=${stats.count}` +
        ` mean=${stats.mean} peak=${stats.peak} peak_bps=${stats.peakBps} span=${stats.span}`,
    ];
  }

  function filter(tokens) {
    const args = decodeArgs(tokens, ["clip", "min_bps"], ["start", "end"]);
    const clip = resolveClip(registry, args.clip);
    const [start, end] = windowFor(clip, args);
    const threshold = parseIntStrict(args.min_bps, 0, domain.MAX_BPS);
    const rows = search.filterFrames(clip, threshold, start, end);
    return metrics.renderFrameLines(clip.clipId, rows);
  }

  function leaderboard(tokens) {
    const args = decodeArgs(tokens, ["clip", "k"]);
    const clip = resolveClip(registry, args.clip);
    const k = parseIntStrict(args.k, 1, domain.MAX_LEADERBOARD_K);
    return search.renderRankLines(clip, k).lines;
  }

  function report(tokens) {
    const args = decodeArgs(tokens, ["clip"]);
    const clip = resolveClip(registry, args.clip);
    return metrics.renderReport(clip);
  }

  function rollback(tokens) {
    decodeArgs(tokens, []);
    if (journal.empty()) {
      throw new ProtocolError("EMPTY_JOURNAL");
    }
    journal.replayLast(registry);
    return [`OK ROLLBACK depth=${journal.depth()}`];
  }

  const handlers = { ADD: add, MARK: mark, TRACK: track, FILTER: filter, LEADERBOARD: leaderboard, REPORT: report, ROLLBACK: rollback };

  return {
    dispatch(cmd, tokens) {
      const handler = handlers[cmd];
      if (handler === undefined) {
        throw new ProtocolError("UNKNOWN_CMD");
      }
      return handler(tokens);
    },
  };
}

module.exports = { createEngine, resolveClip, windowFor };
