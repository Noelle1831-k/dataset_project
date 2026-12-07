const store = require("./store");

function buildStats(game) {
  if (!game.ready) {
    return "ERR STATE";
  }
  const unexplored = store.countStatus(game, store.STATUS_UNEXPLORED);
  const cleared = store.countStatus(game, store.STATUS_CLEARED);
  const failed = store.countStatus(game, store.STATUS_FAILED);
  let loot = 0;
  let bestDepth = 0;
  for (let i = 0; i < game.rooms.length; i += 1) {
    const room = game.rooms[i];
    if (room.status === store.STATUS_CLEARED) {
      loot += room.reward + room.depth * 10;
      if (room.depth > bestDepth) {
        bestDepth = room.depth;
      }
    }
  }
  const average = cleared > 0 ? Math.floor(loot / cleared) : 0;
  const deadFlag = game.dead ? 1 : 0;
  return "STATS rooms=" + game.rooms.length + " unexplored=" + unexplored
    + " cleared=" + cleared + " failed=" + failed + " gold=" + game.gold
    + " hp=" + game.hp + " loot=" + loot + " avg_reward=" + average
    + " best_depth=" + bestDepth + " actions=" + game.history.length
    + " dead=" + deadFlag;
}

module.exports = { buildStats };
