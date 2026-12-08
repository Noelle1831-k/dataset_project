"use strict";

const {
  ProtocolError,
  decodeCommand,
  decodeIntIn,
  decodeWord,
  expectArity,
  tokenizeLine,
} = require("./lexer");
const {
  KINDS,
  MIN_INK,
  MAX_INK,
  MIN_SCALE,
  MAX_SCALE,
  MIN_SIDE,
  MAX_SIDE,
  MAX_SLOTS,
  areaBps,
  createMotif,
  createPlacement,
  effHeight,
  effWidth,
  fits,
} = require("./domain");
const { filterMotifs } = require("./search");
const { renderMotif, reportLines } = require("./metrics");

function createEngine(registry, journal) {
  function doDefine(args) {
    expectArity(args, 5);
    const ident = decodeWord(args[0]);
    const kind = decodeWord(args[1], 8).toUpperCase();
    if (!KINDS.includes(kind)) {
      throw new ProtocolError("BAD_ARG");
    }
    const width = decodeIntIn(args[2], MIN_SIDE, MAX_SIDE);
    const height = decodeIntIn(args[3], MIN_SIDE, MAX_SIDE);
    const ink = decodeIntIn(args[4], MIN_INK, MAX_INK);
    const motif = registry.addMotif(createMotif(ident, kind, width, height, ink));
    return {
      status: "OK",
      lines: [`OK DEFINE id=${ident} kind=${kind} w=${width} h=${height} ink=${ink} area=${motif.area}`],
    };
  }

  function doFrame(args) {
    expectArity(args, 3);
    const name = decodeWord(args[0]);
    const width = decodeIntIn(args[1], MIN_SIDE, MAX_SIDE);
    const height = decodeIntIn(args[2], MIN_SIDE, MAX_SIDE);
    const panel = registry.addPanel(name, width, height);
    return {
      status: "OK",
      lines: [`OK FRAME panel=${name} w=${width} h=${height} area=${width * height}`],
    };
  }

  function doApply(args) {
    expectArity(args, 5);
    const panel = registry.getPanel(decodeWord(args[0]));
    const motif = registry.getMotif(decodeWord(args[1]));
    const x = decodeIntIn(args[2], 0, MAX_SIDE);
    const y = decodeIntIn(args[3], 0, MAX_SIDE);
    const scale = decodeIntIn(args[4], MIN_SCALE, MAX_SCALE);
    const width = effWidth({ width: motif.width, scale });
    const height = effHeight({ height: motif.height, scale });
    if (!fits(panel.width, panel.height, x, y, width, height)) {
      throw new ProtocolError("BAD_ARG");
    }
    if (panel.placements.length >= MAX_SLOTS) {
      throw new ProtocolError("LIMIT");
    }
    journal.record(panel);
    const placement = createPlacement(panel.nextSlot, motif, x, y, scale, motif.ink);
    panel.placements.push(placement);
    panel.nextSlot += 1;
    registry.bump("applies");
    const panelArea = panel.width * panel.height;
    const cov = Math.floor(areaBps(placement) / panelArea);
    return {
      status: "OK",
      lines: [`OK APPLY panel=${panel.name} slot=${placement.slot} motif=${motif.ident} `
        + `x=${x} y=${y} scale=${scale} eff_w=${width} eff_h=${height} cov_bps=${cov}`],
    };
  }

  function doCustomize(args) {
    expectArity(args, 4);
    const panel = registry.getPanel(decodeWord(args[0]));
    const slot = decodeIntIn(args[1], 1, MAX_SIDE);
    const field = decodeWord(args[2], 8).toLowerCase();
    const index = registry.slotIndex(panel, slot);
    const placement = panel.placements[index];
    if (field === "remove") {
      journal.record(panel);
      panel.placements.splice(index, 1);
      registry.bump("removes");
      return {
        status: "OK",
        lines: [`OK CUSTOMIZE panel=${panel.name} slot=${slot} field=remove remaining=${panel.placements.length}`],
      };
    }
    if (!["ink", "scale", "x", "y"].includes(field)) {
      throw new ProtocolError("BAD_ARG");
    }
    let value = 0;
    if (field === "ink") {
      value = decodeIntIn(args[3], MIN_INK, MAX_INK);
    } else if (field === "scale") {
      value = decodeIntIn(args[3], MIN_SCALE, MAX_SCALE);
    } else {
      value = decodeIntIn(args[3], 0, MAX_SIDE);
    }
    const updated = Object.freeze({ ...placement, [field]: value });
    if (!fits(panel.width, panel.height, updated.x, updated.y,
      effWidth(updated), effHeight(updated))) {
      throw new ProtocolError("BAD_ARG");
    }
    journal.record(panel);
    panel.placements[index] = updated;
    registry.bump("customizes");
    return {
      status: "OK",
      lines: [`OK CUSTOMIZE panel=${panel.name} slot=${slot} field=${field} value=${value} `
        + `eff_w=${effWidth(updated)} eff_h=${effHeight(updated)}`],
    };
  }

  function doRollback(args) {
    expectArity(args, 2);
    const panel = registry.getPanel(decodeWord(args[0]));
    const steps = decodeIntIn(args[1], 1, MAX_SIDE);
    const reverted = journal.rollback(panel, steps);
    registry.bump("rollbacks");
    return {
      status: "OK",
      lines: [`OK ROLLBACK panel=${panel.name} reverted=${reverted} `
        + `depth=${journal.levels(panel.name)} placements=${panel.placements.length}`],
    };
  }

  function doFilter(args) {
    expectArity(args, 1, 3);
    const kind = decodeWord(args[0], 8).toUpperCase();
    if (kind !== "ANY" && !KINDS.includes(kind)) {
      throw new ProtocolError("BAD_ARG");
    }
    const low = args.length > 1 ? decodeIntIn(args[1], MIN_INK, MAX_INK) : MIN_INK;
    const high = args.length > 2 ? decodeIntIn(args[2], MIN_INK, MAX_INK) : MAX_INK;
    if (low > high) {
      throw new ProtocolError("BAD_ARG");
    }
    const motifs = filterMotifs(registry.library(), kind, low, high);
    const lines = [`OK FILTER kind=${kind} min_ink=${low} max_ink=${high} count=${motifs.length}`];
    for (const motif of motifs) {
      lines.push(renderMotif(motif));
    }
    return { status: motifs.length === 0 ? "EMPTY" : "OK", lines };
  }

  function doReport(args) {
    expectArity(args, 1, 2);
    const panel = registry.getPanel(decodeWord(args[0]));
    let topK = 3;
    if (args.length > 1) {
      topK = Math.min(10, Math.max(1, decodeIntIn(args[1], -MAX_SIDE, MAX_SIDE)));
    }
    const lines = reportLines(panel, topK);
    return { status: panel.placements.length === 0 ? "EMPTY" : "OK", lines };
  }

  const handlers = {
    DEFINE: doDefine,
    FRAME: doFrame,
    APPLY: doApply,
    CUSTOMIZE: doCustomize,
    ROLLBACK: doRollback,
    FILTER: doFilter,
    REPORT: doReport,
  };

  function run(line) {
    try {
      const tokens = tokenizeLine(line);
      if (tokens.length === 0) {
        return { status: "OK", lines: [] };
      }
      const handler = handlers[decodeCommand(tokens[0])];
      if (handler === undefined) {
        return { status: "UNKNOWN_CMD", lines: [] };
      }
      return handler(tokens.slice(1));
    } catch (err) {
      const code = err instanceof ProtocolError ? err.code : "BAD_SYNTAX";
      return { status: code, lines: [] };
    }
  }

  return { run };
}

module.exports = { createEngine };
