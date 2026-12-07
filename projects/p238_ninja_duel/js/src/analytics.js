const st = require("./store");

function intMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function foldTotals(store) {
  let hpSum = 0;
  let stamSum = 0;
  let atkSum = 0;
  let alive = 0;
  const ids = Object.keys(store.ninjas);
  for (let i = 0; i < ids.length; i += 1) {
    const ninja = store.ninjas[ids[i]];
    hpSum += ninja.hp;
    stamSum += ninja.stamina;
    atkSum += ninja.atk;
    if (ninja.hp > 0) {
      alive += 1;
    }
  }
  return { hpSum, stamSum, atkSum, alive };
}

function handleStats(store, hist) {
  const totals = foldTotals(store);
  const count = st.count(store);
  const avgHp = intMean(totals.hpSum, count);
  let line = "STATS ninjas=" + count + " alive=" + totals.alive +
    " hp_sum=" + totals.hpSum + " stam_sum=" + totals.stamSum +
    " atk_sum=" + totals.atkSum;
  line += " duels=" + store.duels + " history=" + hist.stack.length +
    " strikes=" + store.strikes + " dmg_sum=" + store.dmgSum +
    " avg_hp=" + avgHp;
  return line;
}

module.exports = { intMean, foldTotals, handleStats };
