"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const SORT_KEYS = ["SCORE", "GOLD", "HP", "NAME", "ID"];

function compareByName(a, b) {
  // Name ascending, then gold descending, then id ascending.
  if (a.name < b.name) {
    return -1;
  }
  if (a.name > b.name) {
    return 1;
  }
  return b.gold - a.gold || a.hid - b.hid;
}

function makeComparator(sortToken) {
  // Numeric keys sort descending; id is the final deterministic tie-break.
  if (sortToken === "NAME") {
    return compareByName;
  }
  const field = { GOLD: "gold", HP: "hp", ID: "hid" }[sortToken];
  if (field === "hid") {
    return (a, b) => a.hid - b.hid || b.gold - a.gold;
  }
  const primary = field === undefined ? "score" : field;
  return (a, b) => b[primary] - a[primary] || b.gold - a.gold || a.hid - b.hid;
}

function evaluateFilter(registry, pairs) {
  // Predicate scan plus deterministic ordering for REPORT mode=filter.
  let klass = null;
  if (pairs.class !== undefined) {
    const decoded = lexer.asUpper(pairs.class);
    if (decoded.error !== null || !domain.isClass(decoded.value)) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    klass = decoded.value;
  }
  let minGold = 0;
  if (pairs.min_gold !== undefined) {
    const decoded = lexer.asInt(pairs.min_gold);
    if (decoded.error !== null || !lexer.inRange(decoded.value, 0, 1000000)) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    minGold = decoded.value;
  }
  let limit = domain.MAX_HEROES;
  if (pairs.limit !== undefined) {
    const decoded = lexer.asInt(pairs.limit);
    if (decoded.error !== null || !lexer.inRange(decoded.value, 1, domain.MAX_HEROES)) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    limit = decoded.value;
  }
  let sortToken = "SCORE";
  if (pairs.sort !== undefined) {
    const decoded = lexer.asUpper(pairs.sort);
    if (decoded.error !== null || SORT_KEYS.indexOf(decoded.value) < 0) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    sortToken = decoded.value;
  }

  const candidates = registry.all().filter((hero) => {
    if (klass !== null && hero.klass !== klass) {
      return false;
    }
    return hero.gold >= minGold;
  });
  candidates.sort(makeComparator(sortToken));
  const shown = candidates.slice(0, limit);
  const lines = ["OK REPORT mode=filter matched=" + candidates.length
    + " shown=" + shown.length];
  shown.forEach((hero) => {
    lines.push(domain.matchLine(hero));
  });
  return { ok: true, lines };
}

function topK(registry, k) {
  // Highest scores with gold descending, then id ascending.
  const heroes = registry.all();
  heroes.sort((a, b) => b.score - a.score || b.gold - a.gold || a.hid - b.hid);
  return heroes.slice(0, k);
}

function renderBoard(registry, pairs) {
  // REPORT mode=board: ranked leaderboard.
  let k = 3;
  if (pairs.k !== undefined) {
    const decoded = lexer.asInt(pairs.k);
    if (decoded.error !== null || !lexer.inRange(decoded.value, 1, domain.MAX_HEROES)) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    k = decoded.value;
  }
  const rows = topK(registry, k);
  const lines = ["OK REPORT mode=board k=" + k + " total=" + registry.count()];
  rows.forEach((hero, index) => {
    lines.push("RANK " + (index + 1) + " id=" + hero.hid + " name="
      + hero.name + " score=" + hero.score);
  });
  return { ok: true, lines };
}

module.exports = { evaluateFilter, topK, renderBoard };
