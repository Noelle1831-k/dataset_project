function cmdStats(state, args) {
  if (args.length > 0) {
    return "ERR BAD_ARGS";
  }
  const count = state.cars.length;
  let finished = 0;
  let totalPoints = 0;
  let totalDistance = 0;
  for (const car of state.cars) {
    finished += car.finished;
    totalPoints += car.points;
    totalDistance += car.pos;
  }
  const average = count > 0 ? Math.floor(totalPoints / count) : 0;
  const values = state.cars.map((car) => car.points).sort((a, b) => a - b);
  let median = 0;
  if (count % 2 === 1) {
    median = values[Math.floor(count / 2)];
  } else if (count > 0) {
    const middle = Math.floor(count / 2);
    median = Math.floor((values[middle - 1] + values[middle]) / 2);
  }
  let bestId = "-";
  let bestPoints = 0;
  for (const car of state.cars) {
    if (bestId === "-" || car.points > bestPoints) {
      bestId = car.cid;
      bestPoints = car.points;
    } else if (car.points === bestPoints && car.cid < bestId) {
      bestId = car.cid;
    }
  }
  return `STATS ${count} ${finished} ${state.retired} ${totalPoints} ` +
    `${totalDistance} ${average} ${median} ${bestId} ${bestPoints}`;
}

module.exports = { cmdStats };
