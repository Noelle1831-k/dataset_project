"use strict";

const GOALS_MAX = 99;
const ASSISTS_MAX = 99;
const SHOTS_MAX = 999;
const POSSESSION_MAX = 100;
const SCORE_CAP = 10000;

function createGame(gid, goals, assists, shots, possession) {
  if (goals > shots) throw new Error("CONFLICT");
  return { gid, goals, assists, shots, possession };
}

function createTeam(teamId, name) {
  return { teamId, name, nextGid: 1, games: [] };
}

function cloneTeam(source) {
  const games = source.games.map((game) => ({ ...game }));
  return { teamId: source.teamId, name: source.name, nextGid: source.nextGid, games };
}

function accuracyBp(goals, shots) {
  if (shots <= 0) return 0;
  return Math.min(10000, Math.floor(10000 * goals / shots));
}

function scoreValues(goals, assists, shots, possession) {
  let total = possession * 55 + Math.floor(accuracyBp(goals, shots) * 2 / 5);
  total += goals * 300 + assists * 200 + Math.floor(shots / 5);
  return Math.min(SCORE_CAP, total);
}

function scoreTotals(games, totals) {
  const count = games.length;
  if (count === 0) return 0;
  const goals = totals[0];
  const assists = totals[1];
  const shots = totals[2];
  const possession = totals[3];
  const goalsAvg = Math.floor(100 * goals / count);
  const assistsAvg = Math.floor(100 * assists / count);
  const shotsAvg = Math.floor(100 * shots / count);
  const possessionAvg = Math.floor(possession / count);
  let total = possessionAvg * 55 + Math.floor(accuracyBp(goals, shots) * 2 / 5);
  total += goalsAvg * 3 + assistsAvg * 2 + Math.floor(shotsAvg / 5);
  return Math.min(SCORE_CAP, total);
}

function gradeFor(score) {
  if (score >= 7000) return "ELITE";
  if (score >= 5000) return "STRONG";
  if (score >= 3000) return "SOLID";
  if (score >= 1500) return "DEVELOPING";
  return "WEAK";
}

function totalsFor(games) {
  let goals = 0;
  let assists = 0;
  let shots = 0;
  let possession = 0;
  for (const game of games) {
    goals += game.goals;
    assists += game.assists;
    shots += game.shots;
    possession += game.possession;
  }
  return [goals, assists, shots, possession];
}

function insightFor(games, accuracy, possessionAvg, goalsAvg) {
  if (games.length === 0) return "NO_SHOTS";
  let shots = 0;
  for (const game of games) shots += game.shots;
  if (shots === 0) return "NO_SHOTS";
  if (accuracy < 3500 && Math.floor(100 * shots / games.length) >= 500) return "FINISHING";
  if (possessionAvg < 50) return "POSSESSION";
  if (goalsAvg < 100) return "ATTACK";
  return "BALANCED";
}

function trendFor(games) {
  if (games.length <= 1) return "FLAT";
  let earlier = 0;
  for (let index = 0; index < games.length - 1; index += 1) {
    const game = games[index];
    earlier += scoreValues(game.goals, game.assists, game.shots, game.possession);
  }
  const previousMean = Math.floor(earlier / (games.length - 1));
  const latestGame = games[games.length - 1];
  const latest = scoreValues(latestGame.goals, latestGame.assists,
    latestGame.shots, latestGame.possession);
  if (latest > previousMean) return "UP";
  if (latest < previousMean) return "DOWN";
  return "FLAT";
}

module.exports = {
  GOALS_MAX, ASSISTS_MAX, SHOTS_MAX, POSSESSION_MAX, SCORE_CAP,
  createGame, createTeam, cloneTeam, accuracyBp, scoreValues,
  scoreTotals, gradeFor, totalsFor, insightFor, trendFor,
};
