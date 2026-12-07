"use strict";

const { agentLine, rankLine } = require("./domain");
const { readInt, requireKeys } = require("./lexer");
const { sortAgents } = require("./search");

function percentileNearestRank(values, percent) {
  if (!values.length) return 0;
  const ordered = [...values].sort((a, b) => a - b);
  const rank = Math.max(1, Math.floor((percent * ordered.length + 99) / 100));
  return ordered[rank - 1];
}

function medianFloor(values) {
  if (!values.length) return 0;
  const ordered = [...values].sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function scoreRollup(values) {
  const count = values.length;
  const total = values.reduce((accumulator, value) => accumulator + value, 0);
  return {
    count,
    total,
    mean: count ? Math.floor(total / count) : 0,
    median: medianFloor(values),
    p90: percentileNearestRank(values, 90),
  };
}

function createMetrics() {
  function missionReport(repository) {
    const agents = repository.values();
    const counts = repository.statusCounts();
    const stats = scoreRollup(agents.map((agent) => agent.score));
    const kills = agents.reduce((accumulator, agent) => accumulator + agent.kills, 0);
    const shots = agents.reduce((accumulator, agent) => accumulator + agent.shots, 0);
    const engagements = agents.reduce((accumulator, agent) => accumulator + agent.engagements, 0);
    const ammo = agents.reduce((accumulator, agent) => accumulator + agent.ammo, 0);
    return `REPORT agents=${agents.length} active=${counts.active} alert=${counts.alert} ` +
      `critical=${counts.critical} kills=${kills} shots=${shots} engagements=${engagements} ` +
      `score_total=${stats.total} score_mean=${stats.mean} score_median=${stats.median} ` +
      `score_p90=${stats.p90} ammo_total=${ammo}`;
  }

  function leaderboard(repository, args) {
    requireKeys(args, ["limit"], []);
    const limit = readInt(args, "limit", 0, 100, false);
    const shownLimit = limit === null ? 3 : limit;
    const agents = repository.values();
    const stats = scoreRollup(agents.map((agent) => agent.score));
    const ordered = sortAgents(agents, "score_desc").slice(0, shownLimit);
    const lines = [
      `LEADERBOARD count=${ordered.length} total=${agents.length} avg_score=${stats.mean} ` +
      `median_score=${stats.median} p90=${stats.p90}`,
    ];
    ordered.forEach((agent, index) => lines.push(rankLine(index + 1, agent)));
    return lines;
  }

  function report(repository, args) {
    requireKeys(args, ["id"], []);
    const agentId = readInt(args, "id", 1, 999999, false);
    if (agentId === null) return [missionReport(repository)];
    const agent = repository.get(agentId);
    if (agent === undefined) {
      const error = new Error("NOT_FOUND");
      error.code = "NOT_FOUND";
      throw error;
    }
    return [agentLine(agent)];
  }

  return { missionReport, leaderboard, report };
}

module.exports = { createMetrics, percentileNearestRank, medianFloor, scoreRollup };
