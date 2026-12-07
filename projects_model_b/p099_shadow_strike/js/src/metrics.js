"use strict";

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function evaluateMetrics(registry, mission) {
  const scores = registry.agentList().map((agent) => agent.score);
  const totalTargets = registry.targetCount();
  const eliminated = registry.eliminatedTargets();
  const agentCount = registry.agentCount();
  return {
    agents: agentCount,
    targets: totalTargets,
    activeTargets: registry.activeTargets(),
    eliminated,
    silentHits: mission.silentHits,
    completionBp: Math.floor((eliminated * 10000) / Math.max(totalTargets, 1)),
    averageScore: Math.floor(registry.totalScore() / Math.max(agentCount, 1)),
    medianScore: medianOf(scores),
    maxScore: scores.length === 0 ? 0 : Math.max(...scores),
    efficiencyBp: Math.floor((mission.silentHits * 10000) / Math.max(mission.turn, 1)),
  };
}

function formatState(registry, mission) {
  return (
    `STATE mission=${mission.missionId} status=${mission.status} ` +
    `security=${mission.security} alert=${mission.alert} ` +
    `alert_limit=${mission.alertLimit} turn=${mission.turn} ` +
    `turn_limit=${mission.turnLimit} agents=${registry.agentCount()} ` +
    `targets=${registry.activeTargets()}/${registry.targetCount()} ` +
    `score=${registry.totalScore()}`
  );
}

function formatMetrics(registry, mission) {
  const values = evaluateMetrics(registry, mission);
  return (
    `METRICS agents=${values.agents} targets=${values.targets} ` +
    `active_targets=${values.activeTargets} eliminated=${values.eliminated} ` +
    `silent_hits=${values.silentHits} completion_bp=${values.completionBp} ` +
    `average_score=${values.averageScore} median_score=${values.medianScore} ` +
    `max_score=${values.maxScore} efficiency_bp=${values.efficiencyBp}`
  );
}

function formatLeaderboard(rows) {
  const lines = [`LEADERBOARD count=${rows.length}`];
  let rank = 1;
  for (const agent of rows) {
    lines.push(
      `RANK ${rank} id=${agent.agentId} score=${agent.score} ` +
        `strikes=${agent.strikes} detections=${agent.detections}`
    );
    rank += 1;
  }
  return lines;
}

module.exports = {
  medianOf,
  evaluateMetrics,
  formatState,
  formatMetrics,
  formatLeaderboard,
};
