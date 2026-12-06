const { pointsForType } = require("./store");

const ZONE_NAMES = ["PAINT", "MID", "LONG", "DEEP"];

function zoneIndex(distance) {
  if (distance <= 3) {
    return 0;
  }
  if (distance <= 15) {
    return 1;
  }
  if (distance <= 23) {
    return 2;
  }
  return 3;
}

function aggregatePlayers(shots) {
  const players = new Map();
  for (const shot of shots) {
    let agg = players.get(shot.player);
    if (agg === undefined) {
      agg = { player: shot.player, attempts: 0, made: 0, points: 0 };
      players.set(shot.player, agg);
    }
    agg.attempts += 1;
    if (shot.made === 1) {
      agg.made += 1;
      agg.points += pointsForType(shot.type);
    }
  }
  for (const agg of players.values()) {
    agg.acc_bp = agg.attempts > 0 ? Math.floor((agg.made * 10000) / agg.attempts) : 0;
  }
  return players;
}

function shotStats(shots) {
  let attempts = 0;
  let made = 0;
  let points = 0;
  let distanceSum = 0;
  const zones = ZONE_NAMES.map(() => [0, 0]);
  for (const shot of shots) {
    attempts += 1;
    distanceSum += shot.distance;
    const slot = zones[zoneIndex(shot.distance)];
    slot[0] += 1;
    if (shot.made === 1) {
      made += 1;
      points += pointsForType(shot.type);
      slot[1] += 1;
    }
  }
  const ordered = shots.slice().sort((left, right) => left.seq - right.seq);
  let currentStreak = 0;
  let bestStreak = 0;
  for (const shot of ordered) {
    if (shot.made === 1) {
      currentStreak += 1;
      if (currentStreak > bestStreak) {
        bestStreak = currentStreak;
      }
    } else {
      currentStreak = 0;
    }
  }
  const accBp = attempts > 0 ? Math.floor((made * 10000) / attempts) : 0;
  const average = attempts > 0 ? Math.floor((distanceSum * 100) / attempts) : 0;
  return {
    attempts,
    made,
    points,
    distance_sum: distanceSum,
    acc_bp: accBp,
    avg_dist_x100: average,
    streak: bestStreak,
    zones,
  };
}

function statsForScope(store, scope) {
  let shots = store.active();
  if (scope !== "*") {
    shots = shots.filter((shot) => shot.player === scope);
    if (shots.length === 0) {
      return null;
    }
  }
  return shotStats(shots);
}

function printStats(scope, stats) {
  console.log(
    `STATS ${scope} attempts=${stats.attempts} made=${stats.made} points=${stats.points} ` +
      `acc_bp=${stats.acc_bp} avg_dist_x100=${stats.avg_dist_x100} streak=${stats.streak}`
  );
  for (let index = 0; index < ZONE_NAMES.length; index += 1) {
    console.log(`ZONE ${ZONE_NAMES[index]} ${stats.zones[index][0]} ${stats.zones[index][1]}`);
  }
  let best = -1;
  let bestMade = -1;
  let bestAttempts = -1;
  for (let index = 0; index < stats.zones.length; index += 1) {
    const slot = stats.zones[index];
    if (slot[1] > bestMade || (slot[1] === bestMade && slot[0] > bestAttempts)) {
      best = index;
      bestMade = slot[1];
      bestAttempts = slot[0];
    }
  }
  if (stats.attempts === 0) {
    console.log("HOT NONE");
  } else {
    console.log("HOT " + ZONE_NAMES[best]);
  }
}

module.exports = { ZONE_NAMES, zoneIndex, aggregatePlayers, shotStats, statsForScope, printStats };
