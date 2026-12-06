const mutations = require("./mutations");
const parser = require("./parser");

function compare_candidates(a, b) {
  if (a.gain !== b.gain) {
    return b.gain - a.gain;
  }
  if (a.steps !== b.steps) {
    return a.steps - b.steps;
  }
  if (a.r1 !== b.r1) {
    return a.r1 - b.r1;
  }
  if (a.c1 !== b.c1) {
    return a.c1 - b.c1;
  }
  if (a.r2 !== b.r2) {
    return a.r2 - b.r2;
  }
  return a.c2 - b.c2;
}

function collect_candidates(game) {
  const result = [];
  const total = game.rows * game.cols;
  for (let first = 0; first < total; first += 1) {
    const r1 = Math.floor(first / game.cols);
    const c1 = first % game.cols;
    const color = game.board[r1][c1];
    if (color === 0) {
      continue;
    }
    for (let second = first + 1; second < total; second += 1) {
      const r2 = Math.floor(second / game.cols);
      const c2 = second % game.cols;
      if (game.board[r2][c2] !== color) {
        continue;
      }
      const steps = mutations.shortest_path(game, r1, c1, r2, c2);
      if (steps === 0) {
        continue;
      }
      result.push({
        r1: r1 + 1,
        c1: c1 + 1,
        r2: r2 + 1,
        c2: c2 + 1,
        color: color,
        steps: steps,
        gain: 100 + 5 * color + 10 * (steps - 1),
      });
    }
  }
  return result;
}

function rank_links(game, tokens) {
  if (tokens.length !== 2) {
    return [parser.fail("ARGS")];
  }
  const limit = parser.parse_int(tokens[1]);
  if (limit === null) {
    return [parser.fail("ARG")];
  }
  if (!game.initialized) {
    return [parser.fail("NOSTATE")];
  }
  if (limit < 1 || limit > 20) {
    return [parser.fail("K")];
  }
  const candidates = collect_candidates(game).sort(compare_candidates);
  const chosen = candidates.slice(0, limit);
  const lines = ["RANK " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    const item = chosen[i];
    lines.push("CAND " + (i + 1) + " " + item.r1 + " " + item.c1 + " " +
      item.r2 + " " + item.c2 + " " + item.color + " " + item.steps + " " + item.gain);
  }
  return lines;
}

module.exports = { compare_candidates, collect_candidates, rank_links };
