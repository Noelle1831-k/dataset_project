"use strict";

const { MAX_TEXT_LEN, fmt2 } = require("./algo");
const { statsLines } = require("./analytics");
const { applyUndo, historyLines } = require("./history");
const { parseCount, splitHead, words } = require("./parser");
const { rankLines } = require("./ranking");
const { cloneEntry, makeEntry, nextAvailable, touchEntry, trimBody } = require("./store");

const RULES = [
  ["R1_long_line", 2, "line length over 60 characters"],
  ["R2_forbidden", 3, "forbidden token for the language"],
  ["R3_duplicate", 1, "token repeated three or more times"],
  ["R4_deep_nest", 2, "brace depth of four or more"],
  ["R5_group_missing", 2, "missing identifier inside a group range"],
  ["R6_naming", 1, "identifier without lowercase letters"],
];

const LANG = "py";

const HELP_LINES = [
  "HELP",
  "  ADD <text...>",
  "  UPDATE <id> <text...>",
  "  DEL <id>",
  "  REVIEW <id>",
  "  SCORE <id>",
  "  RULES",
  "  TOP <n>",
  "  HISTORY <id>",
  "  UNDO <k>",
  "  STATS",
  "  QUIT",
];

class EngineError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

class Engine {
  constructor() {
    this.entries = new Map();
    this.history = [];
    this.nextHint = 1;
  }

  allocId() {
    const cand = nextAvailable(this.entries, this.nextHint);
    this.nextHint = cand + 1;
    return cand;
  }

  get(rawId) {
    const eid = parseCount(rawId);
    if (eid < 1) {
      throw new EngineError("BAD_ID");
    }
    const ent = this.entries.get(eid);
    if (ent === undefined) {
      throw new EngineError("NO_ENTRY");
    }
    return ent;
  }

  push(op, eid, before) {
    this.history.push({ op, id: eid, before });
  }

  add(text) {
    const body = trimBody(text);
    if (body.length === 0) {
      throw new EngineError("MISSING_TEXT");
    }
    if (body.length > MAX_TEXT_LEN) {
      throw new EngineError("TEXT_TOO_LONG");
    }
    const eid = this.allocId();
    const ent = makeEntry(eid, body);
    this.entries.set(eid, ent);
    this.push("ADD", eid, cloneEntry(ent));
    return [`OK ${eid}`];
  }

  update(rawId, text) {
    const eid = parseCount(rawId);
    if (eid < 1) {
      throw new EngineError("BAD_ID");
    }
    const ent = this.entries.get(eid);
    if (ent === undefined) {
      throw new EngineError("NO_ENTRY");
    }
    const body = trimBody(text);
    if (body.length === 0) {
      throw new EngineError("MISSING_TEXT");
    }
    if (body.length > MAX_TEXT_LEN) {
      throw new EngineError("TEXT_TOO_LONG");
    }
    const snapshot = cloneEntry(ent);
    touchEntry(ent, body);
    this.push("UPDATE", eid, snapshot);
    return [`OK ${eid} r${ent.rev}`];
  }

  del(rawId) {
    const eid = parseCount(rawId);
    if (eid < 1) {
      throw new EngineError("BAD_ID");
    }
    const ent = this.entries.get(eid);
    if (ent === undefined) {
      throw new EngineError("NO_ENTRY");
    }
    const snapshot = cloneEntry(ent);
    this.entries.delete(eid);
    if (eid < this.nextHint) {
      this.nextHint = eid;
    }
    this.push("DEL", eid, snapshot);
    return [`OK ${eid}`];
  }

  undo(rawK) {
    const k = parseCount(rawK);
    if (k < 1) {
      throw new EngineError("BAD_COUNT");
    }
    return applyUndo(this, k);
  }

  review(rawId) {
    const ent = this.get(rawId);
    const rep = ent.report;
    const head = `REVIEW ${ent.id} score=${fmt2(rep.millis)} grade=${rep.grade} lines=${rep.lines} viol=${rep.violations.length}`;
    const out = [head];
    for (const v of rep.violations) {
      out.push(`  ${v.rule} line=${v.line} ${v.detail}`);
    }
    return out;
  }

  score(rawId) {
    const ent = this.get(rawId);
    const rep = ent.report;
    return [`SCORE ${ent.id} score=${fmt2(rep.millis)} grade=${rep.grade} total=${rep.total}`];
  }

  top(rawN) {
    const n = parseCount(rawN);
    if (n < 1) {
      throw new EngineError("BAD_COUNT");
    }
    if (this.entries.size === 0) {
      throw new EngineError("EMPTY");
    }
    return rankLines(this.entries, n);
  }

  historyOf(rawId) {
    return historyLines(this.get(rawId));
  }

  stats() {
    const result = statsLines(this.entries);
    if (result === null) {
      throw new EngineError("EMPTY");
    }
    return result;
  }
}

function dispatch(engine, line) {
  const trimmed = line.trim();
  const first = words(trimmed);
  if (first.length === 0) {
    return [];
  }
  const cmd = first[0];
  const rest = trimmed.slice(cmd.length).trim();
  switch (cmd) {
    case "ADD":
      return engine.add(rest);
    case "UPDATE": {
      const head = splitHead(rest);
      if (head === null) {
        throw new EngineError("SYNTAX");
      }
      if (head[1].length === 0) {
        throw new EngineError("MISSING_TEXT");
      }
      return engine.update(head[0], head[1]);
    }
    case "DEL":
    case "REVIEW":
    case "SCORE":
    case "TOP":
    case "HISTORY":
    case "UNDO": {
      if (words(rest).length !== 1) {
        throw new EngineError("SYNTAX");
      }
      if (cmd === "DEL") {
        return engine.del(rest);
      } else if (cmd === "REVIEW") {
        return engine.review(rest);
      } else if (cmd === "SCORE") {
        return engine.score(rest);
      } else if (cmd === "TOP") {
        return engine.top(rest);
      } else if (cmd === "HISTORY") {
        return engine.historyOf(rest);
      }
      return engine.undo(rest);
    }
    case "RULES":
    case "STATS":
    case "HELP": {
      if (rest.length > 0) {
        throw new EngineError("SYNTAX");
      }
      if (cmd === "RULES") {
        return rulesLines();
      } else if (cmd === "STATS") {
        return engine.stats();
      }
      return HELP_LINES.slice();
    }
    default:
      throw new EngineError("SYNTAX");
  }
}

function rulesLines() {
  const out = [`RULES ${RULES.length}`];
  for (const [code, sev, desc] of RULES) {
    out.push(`  ${code} sev=${sev} ${desc}`);
  }
  return out;
}

module.exports = { Engine, EngineError, dispatch, RULES };
