const { allMinutes, progressBps, wordAverage } = require("./analytics");

function sessionOrder(left, right) {
  if (left.day !== right.day) {
    return left.day - right.day;
  }
  return left.id - right.id;
}

function uniqueDays(sessions) {
  return new Set(sessions.map((session) => session.day)).size;
}

function sessionBounds(sessions) {
  if (!sessions.length) {
    return [0, 0];
  }
  let low = sessions[0].minutes;
  let high = sessions[0].minutes;
  for (const session of sessions) {
    if (session.minutes < low) {
      low = session.minutes;
    }
    if (session.minutes > high) {
      high = session.minutes;
    }
  }
  return [low, high];
}

function filteredSessions(state, gid, low, high) {
  return state.sessions.filter((session) => session.gid === gid && low <= session.day && session.day <= high);
}

function queryGoal(state, gid, low, high) {
  const goal = state.goals.find((item) => item.id === gid);
  const selected = filteredSessions(state, gid, low, high).sort(sessionOrder);
  const lines = selected.map((session) => `SESSION ${session.id} ${session.day} ${session.minutes}`);
  const total = selected.reduce((sum, session) => sum + session.minutes, 0);
  const days = uniqueDays(selected);
  const [lowMin, highMin] = sessionBounds(selected);
  lines.push(`SESSIONS ${selected.length} ${total} ${days} ${lowMin} ${highMin}`);
  lines.push(`PROGRESS ${progressBps(allMinutes(state, gid), goal.target)}`);
  const [count, average] = wordAverage(state, gid);
  lines.push(`WORDS ${count} ${average}`);
  return lines;
}

module.exports = { sessionOrder, uniqueDays, sessionBounds, filteredSessions, queryGoal };
