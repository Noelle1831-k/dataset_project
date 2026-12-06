const TYPE_NAMES = ["2PT", "3PT", "FT"];

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function selectShots(store, player, status) {
  const chosen = [];
  for (const shot of store.active()) {
    if (player !== "*" && shot.player !== player) {
      continue;
    }
    if (status === 1 && shot.made !== 1) {
      continue;
    }
    if (status === 2 && shot.made !== 0) {
      continue;
    }
    chosen.push(shot);
  }
  chosen.sort((left, right) => {
    if (left.distance !== right.distance) {
      return left.distance - right.distance;
    }
    return compareId(left.id, right.id);
  });
  return chosen;
}

function listShots(store, player, status) {
  const chosen = selectShots(store, player, status);
  for (const shot of chosen) {
    console.log(`SHOT ${shot.id} ${shot.player} ${TYPE_NAMES[shot.type]} ${shot.distance} ${shot.made}`);
  }
  console.log("TOTAL " + chosen.length);
  return chosen.length;
}

module.exports = { TYPE_NAMES, compareId, selectShots, listShots };
