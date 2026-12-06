const parser = require("./parser");

function stats_lines(game) {
  const filled = game.filled();
  const average = game.moves > 0 ? Math.floor(game.score / game.moves) : 0;
  const counts = game.colorCounts();
  const distinct = Object.keys(counts).length;
  const lines = ["STATS score=" + game.score + " moves=" + game.moves +
    " adds=" + game.adds + " links=" + game.links + " filled=" + filled +
    " empty=" + game.empty() + " colors=" + distinct + " avg_gain=" + average];
  const ordered = Object.entries(counts).map((entry) => {
    return { color: Number(entry[0]), count: entry[1] };
  });
  ordered.sort((a, b) => {
    if (a.count !== b.count) {
      return b.count - a.count;
    }
    return a.color - b.color;
  });
  for (let i = 0; i < ordered.length; i += 1) {
    const item = ordered[i];
    const share = filled > 0 ? Math.floor(item.count * 10000 / filled) : 0;
    lines.push("HIST " + item.color + " " + item.count + " " + share);
  }
  return lines;
}

function handle_stats(game, tokens) {
  if (tokens.length !== 1) {
    return [parser.fail("ARGS")];
  }
  if (!game.initialized) {
    return [parser.fail("NOSTATE")];
  }
  return stats_lines(game);
}

module.exports = { stats_lines, handle_stats };
