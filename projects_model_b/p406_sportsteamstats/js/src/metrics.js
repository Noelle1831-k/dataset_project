"use strict";

const {
  accuracyBp, gradeFor, insightFor, scoreTotals, totalsFor, trendFor,
} = require("./domain");

function aggregate(team) {
  const games = team.games;
  const count = games.length;
  const totals = totalsFor(games);
  const goals = totals[0];
  const assists = totals[1];
  const shots = totals[2];
  const possession = totals[3];
  const data = {
    id: team.teamId,
    name: team.name,
    games: count,
    goals,
    assists,
    shots,
    accuracy: accuracyBp(goals, shots),
  };
  data.possession_avg = count === 0 ? 0 : Math.floor(possession / count);
  data.goals_avg = count === 0 ? 0 : Math.floor(100 * goals / count);
  data.assists_avg = count === 0 ? 0 : Math.floor(100 * assists / count);
  data.shots_avg = count === 0 ? 0 : Math.floor(100 * shots / count);
  data.score = scoreTotals(games, totals);
  data.grade = gradeFor(data.score);
  data.trend = trendFor(games);
  data.insight = insightFor(games, data.accuracy, data.possession_avg, data.goals_avg);
  return data;
}

function renderTeam(data) {
  return "TEAM id=" + data.id + " name=" + data.name +
    " games=" + String(data.games) + " goals=" + String(data.goals) +
    " assists=" + String(data.assists) + " shots=" + String(data.shots) +
    " possession_avg=" + String(data.possession_avg) +
    " goals_avg=" + String(data.goals_avg) +
    " assists_avg=" + String(data.assists_avg) +
    " shots_avg=" + String(data.shots_avg) +
    " accuracy_bp=" + String(data.accuracy) +
    " score=" + String(data.score) + " grade=" + data.grade +
    " trend=" + data.trend + " insight=" + data.insight;
}

function renderAll(registry) {
  const teams = registry.allTeams();
  const lines = ["REPORT teams=" + String(teams.length)];
  for (const team of teams) {
    const data = aggregate(team);
    lines.push("TEAM id=" + data.id + " name=" + data.name +
      " games=" + String(data.games) + " score=" + String(data.score) +
      " grade=" + data.grade);
  }
  return lines;
}

function renderRank(metric, rows) {
  const lines = ["RANK metric=" + metric + " count=" + String(rows.length)];
  let index = 1;
  for (const row of rows) {
    lines.push("RANK rank=" + String(index) + " team=" + row.id +
      " value=" + String(row.value) + " score=" + String(row.score) +
      " games=" + String(row.games) + " grade=" + row.grade);
    index += 1;
  }
  return lines;
}

module.exports = { aggregate, renderTeam, renderAll, renderRank };
