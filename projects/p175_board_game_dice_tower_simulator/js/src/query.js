// Read-only filtering, range scans and STATE reporting.
const parser = require("./parser");

function cmdQuery(game, args) {
  if (args.length !== 1) {
    return parser.ERR_ARGS;
  }
  const pid = parser.requireRange(args[0], 1, 100000);
  if (pid === null) {
    return parser.ERR_NUM;
  }
  const player = game.getPlayer(pid);
  if (player === undefined) {
    return parser.ERR_NOT_FOUND;
  }
  return "OK QUERY " + player.pid + " " + player.name + " " +
    player.tokens + " " + player.score + " " + player.rolls;
}

function filterByScore(players, minimum) {
  const selected = [];
  for (let i = 0; i < players.length; i += 1) {
    if (players[i].score < minimum) {
      continue;
    }
    selected.push(players[i]);
  }
  return selected;
}

function tierReport(game) {
  if (game.tiers.length === 0) {
    return null;
  }
  const parts = ["TIERS"];
  for (let i = 0; i < game.tiers.length; i += 1) {
    parts.push(String(game.tiers[i]));
  }
  return parts.join(" ");
}

function reportState(game, hist) {
  const head = "OK STATE " + game.seed + " " + game.tiers.length + " " +
    game.players.length + " " + game.rolls.length + " " + hist.depth();
  const detail = tierReport(game);
  if (detail === null) {
    return head;
  }
  return head + "\n" + detail;
}

module.exports = { cmdQuery, filterByScore, tierReport, reportState };
