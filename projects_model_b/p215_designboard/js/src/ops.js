"use strict";

const { LexError, decodeEnum, decodeId, decodeInt, decodeNote, hasKey,
  rejectExtra, requireKey } = require("./lexer");
const { KINDS, LABELS, STYLES, buildElement, applyMove, applyScale,
  elementFields } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { runFilter } = require("./search");
const { renderReport } = require("./metrics");

const DEFINE_KEYS = ["id", "kind", "x", "y", "w", "h", "style", "note"];
const UPDATE_KEYS = ["id", "dx", "dy", "scale", "style", "note"];
const UPDATE_FIELDS = ["dx", "dy", "scale", "style", "note"];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = {
    registry,
    journal,

    execute(cmd, pairs) {
      const route = engine.routes[cmd];
      if (route === undefined) {
        throw new LexError("UNKNOWN_CMD");
      }
      const snapshot = route.mutates ? registry.snapshot() : null;
      if (route.mutates) {
        registry.rev += 1;
      }
      let lines;
      try {
        lines = route.handler(pairs);
      } catch (error) {
        if (route.mutates) {
          registry.rev -= 1;
        }
        throw error;
      }
      if (route.mutates) {
        journal.record(snapshot);
      }
      return lines;
    },

    handleDefine(pairs) {
      rejectExtra(pairs, DEFINE_KEYS);
      const eid = decodeId(requireKey(pairs, "id"));
      const kind = decodeEnum(requireKey(pairs, "kind"), KINDS);
      const x = decodeInt(hasKey(pairs, "x") ? pairs.x : "0", 0, 1000);
      const y = decodeInt(hasKey(pairs, "y") ? pairs.y : "0", 0, 1000);
      const w = decodeInt(hasKey(pairs, "w") ? pairs.w : "100", 1, 1000);
      const h = decodeInt(hasKey(pairs, "h") ? pairs.h : "100", 1, 1000);
      const style = decodeEnum(hasKey(pairs, "style") ? pairs.style : "solid", STYLES);
      const note = hasKey(pairs, "note") ? decodeNote(pairs.note) : "";
      const element = buildElement(eid, kind, x, y, w, h, style, note);
      registry.add(element);
      return [`OK DEFINE ${elementFields(element)} total=${registry.count()}`];
    },

    handleUpdate(pairs) {
      rejectExtra(pairs, UPDATE_KEYS);
      const eid = decodeId(requireKey(pairs, "id"));
      const touched = UPDATE_FIELDS.filter((key) => hasKey(pairs, key));
      if (touched.length === 0) {
        throw new LexError("BAD_ARG");
      }
      const element = registry.get(eid);
      const dx = decodeInt(hasKey(pairs, "dx") ? pairs.dx : "0", -2000, 2000);
      const dy = decodeInt(hasKey(pairs, "dy") ? pairs.dy : "0", -2000, 2000);
      if (hasKey(pairs, "scale")) {
        applyScale(element, decodeInt(pairs.scale, 100, 40000));
      }
      if (hasKey(pairs, "dx") || hasKey(pairs, "dy")) {
        applyMove(element, dx, dy);
      }
      if (hasKey(pairs, "style")) {
        element.style = decodeEnum(pairs.style, STYLES);
      }
      if (hasKey(pairs, "note")) {
        element.note = decodeNote(pairs.note);
      }
      return [`OK UPDATE id=${element.eid} x=${element.x} y=${element.y} ` +
        `w=${element.w} h=${element.h} style=${element.style} rev=${registry.rev}`];
    },

    handleLink(pairs) {
      rejectExtra(pairs, ["from", "to", "label"]);
      const source = decodeId(requireKey(pairs, "from"));
      const target = decodeId(requireKey(pairs, "to"));
      const label = decodeEnum(hasKey(pairs, "label") ? pairs.label : "flow", LABELS);
      registry.link(source, target, label);
      return [`OK LINK from=${source} to=${target} label=${label} edges=${registry.edgeCount()}`];
    },

    handleInspect(pairs) {
      rejectExtra(pairs, ["id"]);
      const eid = decodeId(requireKey(pairs, "id"));
      const element = registry.get(eid);
      const lines = [`OK INSPECT ${elementFields(element)} area=${element.w * element.h} ` +
        `rev=${registry.rev}`];
      if (element.note) {
        lines.push(`NOTE text=${element.note}`);
      }
      const outgoing = registry.outgoing(eid).slice().sort((left, right) => {
        if (left.to !== right.to) {
          return left.to < right.to ? -1 : 1;
        }
        if (left.label === right.label) {
          return 0;
        }
        return left.label < right.label ? -1 : 1;
      });
      for (const edge of outgoing) {
        lines.push(`EDGE to=${edge.to} label=${edge.label}`);
      }
      return lines;
    },

    handleFilter(pairs) {
      return runFilter(registry, pairs);
    },

    handleRollback(pairs) {
      rejectExtra(pairs, ["n"]);
      const count = decodeInt(requireKey(pairs, "n"), 1, 1000);
      const outcome = journal.rollback(count);
      registry.restore(outcome.base);
      return [`OK ROLLBACK undone=${outcome.undone} rev=${registry.rev} ` +
        `elements=${registry.count()}`];
    },

    handleReport(pairs) {
      rejectExtra(pairs, []);
      return renderReport(registry);
    },
  };
  engine.routes = {
    DEFINE: { handler: engine.handleDefine, mutates: true },
    UPDATE: { handler: engine.handleUpdate, mutates: true },
    LINK: { handler: engine.handleLink, mutates: true },
    FILTER: { handler: engine.handleFilter, mutates: false },
    INSPECT: { handler: engine.handleInspect, mutates: false },
    ROLLBACK: { handler: engine.handleRollback, mutates: false },
    REPORT: { handler: engine.handleReport, mutates: false },
  };
  return engine;
}

module.exports = { createEngine };
