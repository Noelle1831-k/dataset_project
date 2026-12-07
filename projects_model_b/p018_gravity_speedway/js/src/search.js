/* Predicate selection, canonical records, and ranked standings. */

function filterRacers(racers, craft, status) {
  return racers.filter((racer) => {
    if (craft !== undefined && racer.craft !== craft) {
      return false;
    }
    if (status !== undefined && racer.status !== status) {
      return false;
    }
    return true;
  });
}

function rankRacers(racers, limit) {
  const ordered = racers.slice();
  ordered.sort((left, right) => {
    if (left.distance !== right.distance) {
      return right.distance - left.distance;
    }
    if (left.bestGain !== right.bestGain) {
      return right.bestGain - left.bestGain;
    }
    if (left.runs !== right.runs) {
      return left.runs - right.runs;
    }
    if (left.racerId < right.racerId) {
      return -1;
    }
    if (left.racerId > right.racerId) {
      return 1;
    }
    return 0;
  });
  return ordered.slice(0, limit);
}

function renderRacer(racer) {
  return (
    `RACER id=${racer.racerId} craft=${racer.craft} status=${racer.status} ` +
    `distance=${racer.distance} energy=${racer.energy} ` +
    `accel=${racer.accel} handling=${racer.handling}`
  );
}

module.exports = { filterRacers, rankRacers, renderRacer };
