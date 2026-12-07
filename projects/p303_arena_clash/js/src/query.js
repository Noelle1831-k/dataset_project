"use strict";

const lex = require("./parser");

function doQuery(st, toks) {
  if (toks.length !== 3) {
    return [lex.err("ARGS")];
  }
  const teamword = lex.upperWord(toks[1]);
  if (teamword !== "ALL" && teamword !== "RED" && teamword !== "BLUE") {
    return [lex.err("TEAM")];
  }
  let zone = 0;
  if (lex.upperWord(toks[2]) !== "ANY") {
    const parsed = lex.parseInteger(toks[2], 1, 4);
    if (!parsed.ok) {
      return [lex.err("RANGE")];
    }
    zone = parsed.value;
  }
  const rows = [];
  for (const unit of st.fighters) {
    if (!unit.alive()) {
      continue;
    }
    if (teamword !== "ALL" && unit.team !== teamword) {
      continue;
    }
    if (zone !== 0 && unit.zone !== zone) {
      continue;
    }
    rows.push(unit);
  }
  rows.sort((left, right) => left.id - right.id);
  const lines = ["LIST " + rows.length];
  for (const unit of rows) {
    lines.push("F " + unit.id + " " + unit.team + " " + unit.hp + " " + unit.maxhp
      + " " + unit.atk + " " + unit.armor + " " + unit.speed + " " + unit.zone
      + " " + unit.score + " " + unit.elims);
  }
  return lines;
}

function doState(st, toks) {
  if (toks.length !== 1) {
    return [lex.err("ARGS")];
  }
  const flagText = st.flag > 0 ? String(st.flag) : "-";
  return ["STATE " + st.mode + " " + st.tick + " " + st.budget + " " + st.fighters.length + " " + flagText];
}

module.exports = { doQuery, doState };
