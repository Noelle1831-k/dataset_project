const store = require("./store");

function globalStats(state) {
  const [exerciseCount, userCount, planCount, completed, minutes, calories] = store.globalCounts(state);
  return `STATS ex=${exerciseCount} users=${userCount} plans=${planCount} completed=${completed} minutes=${minutes} calories=${calories}`;
}

function userStats(state, uid) {
  const user = store.getUser(state, uid);
  if (user === undefined) {
    return null;
  }
  let plans = 0;
  for (const plan of Object.values(state.plans)) {
    if (plan.userId === uid) {
      plans += 1;
    }
  }
  return `STATS uid=${uid} sessions=${user.sessions} plans=${plans} minutes=${user.totalMinutes} calories=${user.totalCalories}`;
}

function topLines(items) {
  const lines = [`TOP ${items.length}`];
  let position = 1;
  for (const item of items) {
    lines.push(`RANK ${position} ${item.id} ${item.popularity} ${item.intensity} ${item.calories}`);
    position += 1;
  }
  return lines;
}

module.exports = { globalStats, userStats, topLines };
