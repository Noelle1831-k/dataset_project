// Deterministic multi-key ranking with stable tie-breaking.
const parser = require("./parser");

function compare(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.rolls !== b.rolls) {
    return a.rolls - b.rolls;
  }
  return a.pid - b.pid;
}

function rankPlayers(players) {
  const ordered = players.slice();
  ordered.sort(compare);
  return ordered;
}

function topK(players, k) {
  const ordered = rankPlayers(players);
  if (k <= 0) {
    return [];
  }
  if (k >= ordered.length) {
    return ordered;
  }
  const picked = [];
  for (let i = 0; i < k; i += 1) {
    picked.push(ordered[i]);
  }
  return picked;
}

function upsertBest(players, candidate) {
  if (players.length === 0) {
    return candidate;
  }
  const best = players[0];
  if (compare(candidate, best) < 0) {
    return candidate;
  }
  return best;
}

function cmdRank(game, args) {
  let k = 0;
  if (args.length === 1) {
    k = parser.requireRange(args[0], 1, 1000);
    if (k === null) {
      return parser.ERR_NUM;
    }
  } else if (args.length > 1) {
    return parser.ERR_ARGS;
  }
  const shown = k === 0 ? rankPlayers(game.players) : topK(game.players, k);
  if (shown.length === 0) {
    return "OK RANK 0";
  }
  const lines = [];
  let pos = 1;
  for (let i = 0; i < shown.length; i += 1) {
    const p = shown[i];
    lines.push("RANK " + pos + " " + p.pid + " " + p.name + " " + p.score);
    pos += 1;
  }
  lines.push("OK RANK " + shown.length);
  return lines.join("\n");
}

module.exports = { compare, rankPlayers, topK, upsertBest, cmdRank };
