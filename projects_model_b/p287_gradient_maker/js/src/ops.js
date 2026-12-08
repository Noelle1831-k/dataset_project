"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { LexError } = lexer;

const UPDATABLE = ["type", "angle", "opacity"];

function blend(loValue, hiValue, loPos, hiPos, at) {
  /** Weighted integer blend where every numerator term is non-negative. */
  return Math.floor((loValue * (hiPos - at) + hiValue * (at - loPos)) / (hiPos - loPos));
}

function createEngine(registry, journal) {
  /** Stateful command evaluator bound to a registry and its journal. */
  return {
    define(fields) {
      lexer.requireFields(fields, ["id", "type", "angle"]);
      const gid = lexer.parseId(fields);
      const gtype = lexer.parseType(fields);
      const angle = lexer.parseIntField(fields, "angle", 0, 359);
      if (registry.get(gid) !== null) throw new LexError("DUP_ID");
      journal.record();
      registry.add(domain.makeGradient(gid, gtype, angle));
      return `OK DEFINE id=${gid} type=${gtype} angle=${angle} stops=0`;
    },
    stop(fields) {
      lexer.requireFields(fields, ["id", "at", "color", "alpha"]);
      const gid = lexer.parseId(fields);
      const pos = lexer.parseIntField(fields, "at", 0, 10000);
      const rgb = lexer.parseColor(fields);
      const alpha = lexer.parseIntField(fields, "alpha", 0, 255);
      const gradient = registry.get(gid);
      if (gradient === null) throw new LexError("NOT_FOUND");
      if (gradient.find(pos) === null && gradient.stops.length >= domain.MAX_STOPS) {
        throw new LexError("LIMIT");
      }
      journal.record();
      gradient.putStop(domain.makeStop(pos, rgb, alpha));
      return `OK STOP id=${gid} at=${pos} stops=${gradient.stops.length}`;
    },
    update(fields) {
      lexer.requireFields(fields, ["id"]);
      const gid = lexer.parseId(fields);
      let touched = false;
      for (const key of UPDATABLE) {
        if (key in fields) touched = true;
      }
      if (!touched) throw new LexError("BAD_ARG");
      const gradient = registry.get(gid);
      if (gradient === null) throw new LexError("NOT_FOUND");
      let gtype = gradient.type;
      let angle = gradient.angle;
      let opacity = gradient.opacity;
      if ("type" in fields) gtype = lexer.parseType(fields);
      if ("angle" in fields) angle = lexer.parseIntField(fields, "angle", 0, 359);
      if ("opacity" in fields) opacity = lexer.parseIntField(fields, "opacity", 0, 100);
      journal.record();
      gradient.type = gtype;
      gradient.angle = angle;
      gradient.opacity = opacity;
      return `OK UPDATE id=${gid} type=${gtype} angle=${angle} opacity=${opacity}`;
    },
    remove(fields) {
      lexer.requireFields(fields, ["id"]);
      const gid = lexer.parseId(fields);
      if (registry.get(gid) === null) throw new LexError("NOT_FOUND");
      journal.record();
      registry.remove(gid);
      return `OK REMOVE id=${gid}`;
    },
    sample(fields) {
      lexer.requireFields(fields, ["id", "at"]);
      const gid = lexer.parseId(fields);
      const at = lexer.parseIntField(fields, "at", 0, 10000);
      const gradient = registry.get(gid);
      if (gradient === null) throw new LexError("NOT_FOUND");
      const stops = gradient.stops;
      if (stops.length === 0) throw new LexError("EMPTY");
      let rgb;
      let alpha;
      let mode;
      const exact = gradient.find(at);
      if (exact !== null) {
        rgb = exact.rgb;
        alpha = exact.alpha;
        mode = "exact";
      } else if (at < stops[0].pos) {
        rgb = stops[0].rgb;
        alpha = stops[0].alpha;
        mode = "clamp_lo";
      } else if (at > stops[stops.length - 1].pos) {
        rgb = stops[stops.length - 1].rgb;
        alpha = stops[stops.length - 1].alpha;
        mode = "clamp_hi";
      } else {
        let index = 0;
        while (stops[index].pos <= at) {
          index += 1;
        }
        const low = stops[index - 1];
        const high = stops[index];
        rgb = [
          blend(low.rgb[0], high.rgb[0], low.pos, high.pos, at),
          blend(low.rgb[1], high.rgb[1], low.pos, high.pos, at),
          blend(low.rgb[2], high.rgb[2], low.pos, high.pos, at),
        ];
        alpha = blend(low.alpha, high.alpha, low.pos, high.pos, at);
        mode = "between";
      }
      const color = domain.formatColor(rgb);
      return `OK SAMPLE id=${gid} at=${at} color=${color} alpha=${alpha} mode=${mode}`;
    },
    rollback(fields) {
      lexer.requireFields(fields, ["n"]);
      const steps = lexer.parseIntField(fields, "n", 1, 1000);
      const applied = journal.rollback(steps);
      return `OK ROLLBACK applied=${applied} depth=${journal.depth()}`;
    },
  };
}

module.exports = { createEngine, blend, UPDATABLE };
