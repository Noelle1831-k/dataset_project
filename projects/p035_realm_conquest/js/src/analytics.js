const { scoreOf } = require("./ranking");

function stats(store, args) {
  if (!store.active) {
    return ["ERR UNINIT"];
  }
  if (args.length !== 0) {
    return ["ERR ARG"];
  }
  const count = store.realms.length;
  const owners = [0, 0, 0];
  let troops = 0;
  let gold = 0;
  let defense = 0;
  const troopValues = [];
  let best = null;
  let bestScore = -1;
  for (const realm of store.realms) {
    if (realm.owner >= 0 && realm.owner < 3) {
      owners[realm.owner] += 1;
    }
    troops += realm.troops;
    gold += realm.gold;
    defense += realm.defense;
    troopValues.push(realm.troops);
    const current = scoreOf(realm);
    if (current > bestScore || (current === bestScore && realm.rid < best.rid)) {
      best = realm;
      bestScore = current;
    }
  }
  const mean = count ? Math.floor(troops / count) : 0;
  troopValues.sort((left, right) => left - right);
  const median = count ? troopValues[Math.floor((count - 1) / 2)] : 0;
  const bestId = best !== null ? best.rid : 0;
  const bestValue = bestScore > 0 ? bestScore : 0;
  let line = "STATS " + store.turn + " " + count;
  line += " " + owners[1] + " " + owners[2] + " " + owners[0];
  line += " " + troops + " " + gold + " " + defense;
  line += " " + mean + " " + median;
  line += " " + bestId + " " + bestValue;
  return [line];
}

function summaryCounts(store) {
  const result = { player: 0, enemy: 0, neutral: 0 };
  for (const realm of store.realms) {
    if (realm.owner === 1) {
      result.player += 1;
    } else if (realm.owner === 2) {
      result.enemy += 1;
    } else {
      result.neutral += 1;
    }
  }
  return result;
}

module.exports = { stats, summaryCounts };
