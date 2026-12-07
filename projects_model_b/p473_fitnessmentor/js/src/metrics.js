// Integer statistical rollups and output renderers.
function medianEffort(profile) {
  if (profile.sessions === 0) {
    return 0;
  }
  const target = Math.floor((profile.sessions - 1) / 2);
  let seen = 0;
  for (let effort = 1; effort <= 5; effort += 1) {
    seen += profile.effortHist[effort];
    if (seen > target) {
      return effort;
    }
  }
  return 0;
}

function leadingMuscle(profile) {
  let best = "none";
  let bestValue = -1;
  for (const muscle of ["cardio", "core", "full", "lower", "upper"]) {
    const value = profile.musclePoints[muscle];
    if (value > bestValue) {
      best = muscle;
      bestValue = value;
    }
  }
  return bestValue > 0 ? best : "none";
}

function reportLines(profile) {
  let average = 0;
  if (profile.sessions > 0) {
    average = Math.floor(profile.totalEffort * 10 / profile.sessions);
  }
  const line = `REPORT user=${profile.user} sessions=${profile.sessions} points=${profile.points} minutes=${profile.totalMinutes} reps=${profile.totalReps} avg_effort_x10=${average} median_effort=${medianEffort(profile)} top_muscle=${leadingMuscle(profile)}`;
  return [line];
}

function leaderboardLines(metric, rows) {
  const lines = [`LEADERBOARD metric=${metric} count=${rows.length}`];
  for (const row of rows) {
    lines.push(`RANK pos=${row.position} user=${row.profile.user} value=${row.value}`);
  }
  return lines;
}

module.exports = { medianEffort, leadingMuscle, reportLines, leaderboardLines };
