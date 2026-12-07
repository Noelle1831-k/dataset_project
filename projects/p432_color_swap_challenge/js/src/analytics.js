"use strict";

const ranking = require("./ranking");

const STATUS_NAMES = ["READY", "WON", "GAMEOVER"];

function statusName(code) {
  if (code >= 0 && code < STATUS_NAMES.length) {
    return STATUS_NAMES[code];
  }
  return "UNKNOWN";
}

function stateLines(game) {
  const lines = [];
  lines.push("STATE " + game.w + " " + game.h + " " + game.movesLeft + " " +
    game.score + " " + game.cleared + " " + game.target + " " +
    statusName(game.status));
  for (let r = 0; r < game.h; r += 1) {
    const row = [];
    for (let c = 0; c < game.w; c += 1) {
      row.push(String(game.get(r, c)));
    }
    lines.push("ROW " + r + " " + row.join(" "));
  }
  return lines;
}

function statsLines(game) {
  const counts = game.colorCounts();
  const top = ranking.topColor(counts);
  const colors = [];
  for (let i = 0; i < game.colors; i += 1) {
    colors.push(i + ":" + counts[i]);
  }
  const header = "STATS cells=" + (game.w * game.h) + " moves=" +
    game.movesLeft + " score=" + game.score + " cleared=" + game.cleared +
    " combo=" + game.combo + " max_combo=" + game.maxCombo + " target=" +
    game.target + " status=" + statusName(game.status);
  return [header, "COLORS " + colors.join(" "), "TOP " + top + " " +
    counts[top]];
}

function scanLine(candidates) {
  if (candidates.length === 0) {
    return "SCAN 0 -1 -1 -1 -1 0";
  }
  const best = ranking.bestSwap(candidates);
  return "SCAN " + candidates.length + " " + best.r1 + " " + best.c1 + " " +
    best.r2 + " " + best.c2 + " " + best.matches;
}

module.exports = { statusName, stateLines, statsLines, scanLine };
