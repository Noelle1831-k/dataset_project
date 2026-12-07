"use strict";

const { LexError, decodeId, decodeUint } = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function okResult(lines) {
  return { ok: true, lines, stop: false };
}

function errResult(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function requireArity(args, expected) {
  if (args.length !== expected) {
    throw new LexError("ARGS");
  }
}

function createEngine(registry, journal) {
  const reg = registry === undefined ? createRegistry() : registry;
  const log = journal === undefined ? createJournal() : journal;

  const handlers = {
    LAYOUT: cmdLayout,
    PLACE: cmdPlace,
    MOVE: cmdMove,
    STYLE: cmdStyle,
    REMOVE: cmdRemove,
    ROLLBACK: cmdRollback,
    INSPECT: cmdInspect,
    FIT: cmdFit,
    REPORT: cmdReport,
  };

  function layoutOf(ident) {
    const layout = reg.get(ident);
    if (layout === null) {
      throw new LexError("LAYOUT_NOT_FOUND");
    }
    return layout;
  }

  function frameOf(layout, photo) {
    const frame = reg.frame(layout, photo);
    if (frame === null) {
      throw new LexError("FRAME_NOT_FOUND");
    }
    return frame;
  }

  function snapshot(layout, kind) {
    log.record(layout.ident, kind, domain.snapshotLayout(layout));
  }

  function cmdLayout(args) {
    requireArity(args, 3);
    const ident = decodeId(args[0]);
    const width = decodeUint(args[1], domain.LIMITS.canvasMin, domain.LIMITS.canvasMax);
    const height = decodeUint(args[2], domain.LIMITS.canvasMin, domain.LIMITS.canvasMax);
    if (reg.create(ident, width, height) === null) {
      return errResult("LAYOUT_EXISTS");
    }
    log.forget(ident);
    return okResult(["OK LAYOUT " + ident + " canvas=" + width + "x" + height]);
  }

  function cmdPlace(args) {
    requireArity(args, 6);
    const layoutId = decodeId(args[0]);
    const photo = decodeId(args[1]);
    const x = decodeUint(args[2], domain.LIMITS.coordMin, domain.LIMITS.coordMax);
    const y = decodeUint(args[3], domain.LIMITS.coordMin, domain.LIMITS.coordMax);
    const w = decodeUint(args[4], domain.LIMITS.frameMin, domain.LIMITS.frameMax);
    const h = decodeUint(args[5], domain.LIMITS.frameMin, domain.LIMITS.frameMax);
    const layout = layoutOf(layoutId);
    if (reg.hasFrame(layout, photo)) {
      return errResult("DUPLICATE");
    }
    if (!domain.frameFits(layout, x, y, w, h)) {
      return errResult("BOUNDS");
    }
    const slot = domain.firstFreeZorder(layout);
    if (slot === null) {
      return errResult("ZORDER");
    }
    const frame = domain.createFrame(photo, x, y, w, h, 0, slot);
    snapshot(layout, "PLACE");
    reg.put(layout, frame);
    reg.touch();
    return okResult([
      "OK PLACE " + layoutId + " " + photo + " x=" + x + " y=" + y +
      " w=" + w + " h=" + h + " border=0 z=" + slot + " area=" + domain.frameArea(frame),
    ]);
  }

  function cmdMove(args) {
    requireArity(args, 4);
    const layoutId = decodeId(args[0]);
    const photo = decodeId(args[1]);
    const x = decodeUint(args[2], domain.LIMITS.coordMin, domain.LIMITS.coordMax);
    const y = decodeUint(args[3], domain.LIMITS.coordMin, domain.LIMITS.coordMax);
    const layout = layoutOf(layoutId);
    const frame = frameOf(layout, photo);
    if (!domain.frameFits(layout, x, y, frame.w, frame.h)) {
      return errResult("BOUNDS");
    }
    const moved = domain.createFrame(photo, x, y, frame.w, frame.h, frame.border, frame.zorder);
    snapshot(layout, "MOVE");
    reg.put(layout, moved);
    reg.touch();
    return okResult(["OK MOVE " + layoutId + " " + photo + " x=" + x + " y=" + y]);
  }

  function cmdStyle(args) {
    requireArity(args, 4);
    const layoutId = decodeId(args[0]);
    const photo = decodeId(args[1]);
    const border = decodeUint(args[2], 0, domain.LIMITS.borderMax);
    const zorder = decodeUint(args[3], domain.LIMITS.zorderMin, domain.LIMITS.zorderMax);
    const layout = layoutOf(layoutId);
    const frame = frameOf(layout, photo);
    if (domain.zorderConflict(layout, zorder, photo) !== null) {
      return errResult("ZORDER");
    }
    const styled = domain.createFrame(photo, frame.x, frame.y, frame.w, frame.h, border, zorder);
    snapshot(layout, "STYLE");
    reg.put(layout, styled);
    reg.touch();
    return okResult(["OK STYLE " + layoutId + " " + photo + " border=" + border + " z=" + zorder]);
  }

  function cmdRemove(args) {
    requireArity(args, 2);
    const layoutId = decodeId(args[0]);
    const photo = decodeId(args[1]);
    const layout = layoutOf(layoutId);
    frameOf(layout, photo);
    snapshot(layout, "REMOVE");
    reg.drop(layout, photo);
    reg.touch();
    return okResult(["OK REMOVE " + layoutId + " " + photo + " frames=" + reg.frameCount(layout)]);
  }

  function cmdRollback(args) {
    requireArity(args, 1);
    const layoutId = decodeId(args[0]);
    const layout = layoutOf(layoutId);
    const entry = log.undo(layoutId);
    if (entry === null) {
      return errResult("ROLLBACK_EMPTY");
    }
    layout.frames = entry.frames;
    reg.touch();
    return okResult([
      "OK ROLLBACK " + layoutId + " frames=" + reg.frameCount(layout) + " action=" + entry.kind,
    ]);
  }

  function cmdInspect(args) {
    requireArity(args, 2);
    const layoutId = decodeId(args[0]);
    const photo = decodeId(args[1]);
    const layout = layoutOf(layoutId);
    const frame = frameOf(layout, photo);
    return okResult([metrics.formatFrame(layoutId, frame)]);
  }

  function cmdFit(args) {
    requireArity(args, 2);
    const layoutId = decodeId(args[0]);
    const limit = decodeUint(args[1], 0, 50);
    const layout = layoutOf(layoutId);
    const lines = [metrics.formatFit(layout)];
    const ranked = search.rankFrames(Array.from(layout.frames.values()), limit);
    for (let i = 0; i < ranked.length; i += 1) {
      lines.push(metrics.formatRank(i + 1, ranked[i]));
    }
    return okResult(lines);
  }

  function cmdReport(args) {
    requireArity(args, 1);
    const layoutId = decodeId(args[0]);
    const layout = layoutOf(layoutId);
    const frames = Array.from(layout.frames.values());
    const bordered = search.filterFrames(frames, (frame) => frame.border >= 1).length;
    const hero = search.largestFrame(frames);
    return okResult([metrics.formatReport(layout, bordered, hero)]);
  }

  function handle(verb, args) {
    if (verb === "EXIT" || verb === "QUIT") {
      return { ok: true, lines: [], stop: true };
    }
    const handler = handlers[verb];
    if (handler === undefined) {
      return errResult("SYNTAX");
    }
    try {
      return handler(args);
    } catch (error) {
      return errResult(error instanceof LexError ? error.code : "ARGS");
    }
  }

  return { handle, registry: reg, journal: log };
}

module.exports = { createEngine, okResult, errResult, requireArity };
