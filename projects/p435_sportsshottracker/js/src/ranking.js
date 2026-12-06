const { aggregatePlayers } = require("./analytics");

function compareName(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankPlayers(store, metric, topN) {
  const eligible = Array.from(aggregatePlayers(store.active()).values()).filter(
    (agg) => agg.attempts >= 3
  );
  eligible.sort((left, right) => {
    if (metric === 0) {
      if (right.acc_bp !== left.acc_bp) {
        return right.acc_bp - left.acc_bp;
      }
      if (right.attempts !== left.attempts) {
        return right.attempts - left.attempts;
      }
    } else if (metric === 1) {
      if (right.points !== left.points) {
        return right.points - left.points;
      }
      if (right.acc_bp !== left.acc_bp) {
        return right.acc_bp - left.acc_bp;
      }
      if (right.attempts !== left.attempts) {
        return right.attempts - left.attempts;
      }
    } else {
      if (right.attempts !== left.attempts) {
        return right.attempts - left.attempts;
      }
      if (right.points !== left.points) {
        return right.points - left.points;
      }
    }
    return compareName(left.player, right.player);
  });
  const shown = Math.min(topN, eligible.length);
  for (let index = 0; index < shown; index += 1) {
    const agg = eligible[index];
    console.log(`RANK ${index + 1} ${agg.player} ${agg.acc_bp} ${agg.points} ${agg.attempts}`);
  }
  console.log("RANK_END " + shown);
  return shown;
}

module.exports = { rankPlayers };
