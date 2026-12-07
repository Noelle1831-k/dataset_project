const { ownedCount, ownedSum } = require("./store");

function incomeOf(game) {
  let total = 0;
  for (const territory of game.terr) {
    if (territory.owner === 1) {
      total += territory.value;
    }
  }
  return total;
}

function statsText(game) {
  const owned = ownedCount(game);
  const neutral = game.n - owned;
  let garrison = 0;
  for (const territory of game.terr) {
    garrison += territory.garrison;
  }
  const values = incomeOf(game);
  const parts = ["STATS", "owned=" + owned, "neutral=" + neutral, "garrison=" + garrison,
    "gold=" + game.gold, "value=" + values, "income=" + values, "turn=" + game.turn];
  return parts.join(" ");
}

function scoreValue(game) {
  const owned = ownedCount(game);
  const garrison = ownedSum(game, "garrison");
  const levels = ownedSum(game, "level");
  return owned * 100 + garrison * 3 + levels * 20 + Math.floor(game.gold / 2);
}

function reportLine(game) {
  return "SCORE " + scoreValue(game);
}

module.exports = { incomeOf, statsText, scoreValue, reportLine };
