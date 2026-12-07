"use strict";

// Deterministic candidate ordering: progression ranks and SUGGEST lists.

const parser = require("./parser");
const query = require("./query");
const analytics = require("./analytics");

const KINDS = ["EXT", "SUB", "INV"];

function compareRows(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function opRank(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const k = parser.parseInteger(args[0]);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k < 1) {
    return ["ERR RANGE"];
  }
  const rows = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const prog = store.get(ids[i]);
    rows.push({ id: ids[i], score: analytics.progressionScore(prog) });
  }
  rows.sort(compareRows);
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = ["RANK " + String(limit)];
  let i = 0;
  while (i < limit) {
    lines.push("ROW " + String(i + 1) + " " + rows[i].id + " " + String(rows[i].score));
    i += 1;
  }
  return lines;
}

function extCandidates(ch) {
  const out = [];
  const cur = ch.ext;
  for (let e = 1; e < parser.EXTS.length; e += 1) {
    if (e === cur) {
      continue;
    }
    const alt = { deg: ch.deg, minor: ch.minor, ext: e, bass: ch.bass };
    if (e === 5) {
      alt.minor = true;
    }
    out.push({ cost: parser.EXTS_ADD[e] - parser.EXTS_ADD[cur], key: e, token: parser.renderChord(alt) });
  }
  out.sort(function (a, b) {
    if (a.cost !== b.cost) {
      return a.cost - b.cost;
    }
    return a.key - b.key;
  });
  return out;
}

function subCandidates(ch, mode) {
  const table = query.baseTable(mode);
  const out = [];
  const steps = [2, 3, 4];
  for (let s = 0; s < steps.length; s += 1) {
    const deg = (ch.deg + steps[s]) % 7;
    const minor = query.diatonicMinor(mode, deg);
    const alt = { deg: deg, minor: minor, ext: 0, bass: ch.bass };
    let cost = Math.abs(table[deg] - table[ch.deg]);
    if (minor !== ch.minor) {
      cost += 6;
    }
    out.push({ cost: cost, key: deg, token: parser.renderChord(alt) });
  }
  out.sort(function (a, b) {
    if (a.cost !== b.cost) {
      return a.cost - b.cost;
    }
    return a.key - b.key;
  });
  return out;
}

function invCandidates(ch) {
  const out = [];
  for (let b = 1; b < 4; b += 1) {
    if (b === ch.bass) {
      continue;
    }
    const alt = { deg: ch.deg, minor: ch.minor, ext: ch.ext, bass: b };
    out.push({ cost: Math.abs(b - ch.bass) * 12, key: b, token: parser.renderChord(alt) });
  }
  out.sort(function (a, b) {
    if (a.cost !== b.cost) {
      return a.cost - b.cost;
    }
    return a.key - b.key;
  });
  return out;
}

function opSuggest(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  const kind = args[2];
  if (!parser.validId(pid)) {
    return ["ERR ID"];
  }
  const prog = store.get(pid);
  if (prog === null) {
    return ["ERR NO_PROGRESSION"];
  }
  const pos = parser.parseInteger(args[1]);
  if (pos === null) {
    return ["ERR ARG"];
  }
  if (KINDS.indexOf(kind) < 0) {
    return ["ERR ARG"];
  }
  const n = prog.chords.length;
  if (pos < 1 || pos > n) {
    return ["ERR RANGE"];
  }
  const ch = prog.chords[pos - 1];
  let cands = [];
  let keep = 3;
  if (kind === "EXT") {
    cands = extCandidates(ch);
    keep = 4;
  } else if (kind === "SUB") {
    cands = subCandidates(ch, prog.mode);
  } else {
    cands = invCandidates(ch);
  }
  if (keep > cands.length) {
    keep = cands.length;
  }
  const lines = ["SUGGEST " + pid + " " + String(pos) + " " + kind + " " + String(keep)];
  let i = 0;
  while (i < keep) {
    lines.push("CAND " + String(i + 1) + " " + cands[i].token + " " + String(cands[i].cost));
    i += 1;
  }
  return lines;
}

module.exports = {
  KINDS: KINDS,
  opRank: opRank,
  opSuggest: opSuggest,
  extCandidates: extCandidates,
  subCandidates: subCandidates,
  invCandidates: invCandidates,
};
