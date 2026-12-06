function progressBps(totalMinutes, target) {
  if (target <= 0) {
    return 0;
  }
  const raw = Math.floor((totalMinutes * 10000) / target);
  return raw < 10000 ? raw : 10000;
}

function allMinutes(state, gid) {
  let total = 0;
  for (const session of state.sessions) {
    if (session.gid === gid) {
      total += session.minutes;
    }
  }
  return total;
}

function wordAverage(state, gid) {
  let count = 0;
  let total = 0;
  for (const word of state.words) {
    if (word.gid === gid) {
      count += 1;
      total += word.mastery;
    }
  }
  if (count === 0) {
    return [0, 0];
  }
  return [count, Math.floor(total / count)];
}

module.exports = { progressBps, allMinutes, wordAverage };
