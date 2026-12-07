"use strict";

const lex = require("./parser");

function winnerOf(st) {
  const red = st.teamScore("RED");
  const blue = st.teamScore("BLUE");
  if (red > blue) {
    return "RED";
  }
  if (blue > red) {
    return "BLUE";
  }
  return "DRAW";
}

function doStats(st, toks) {
  if (toks.length !== 1) {
    return [lex.err("ARGS")];
  }
  const red = st.teamScore("RED");
  const blue = st.teamScore("BLUE");
  let best = 0;
  for (const unit of st.fighters) {
    if (unit.score > best) {
      best = unit.score;
    }
  }
  return ["STATS " + st.tick + " " + st.aliveCount("RED") + " " + st.aliveCount("BLUE")
    + " " + st.redCaps + " " + st.blueCaps + " " + st.totalDmg
    + " " + red + " " + blue + " " + winnerOf(st) + " " + best];
}

module.exports = { winnerOf, doStats };
