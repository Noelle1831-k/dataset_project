"use strict";

const { questPct } = require("./domain");

function summaryLines(engine) {
  const state = engine.state;
  const quests = engine.repo.questRows();
  const counts = engine.repo.statusCounts();
  const pcts = Object.keys(state.quests).map((key) => questPct(engine.repo.quest(key)));
  pcts.sort((left, right) => left - right);
  let totalPct = 0;
  for (let i = 0; i < pcts.length; i += 1) {
    totalPct += pcts[i];
  }
  const meanPct = pcts.length === 0 ? 0 : Math.floor(totalPct / pcts.length);
  let medianPct = 0;
  if (pcts.length > 0) {
    const middle = Math.floor(pcts.length / 2);
    if (pcts.length % 2 === 1) {
      medianPct = pcts[middle];
    } else {
      medianPct = Math.floor((pcts[middle - 1] + pcts[middle]) / 2);
    }
  }
  const total = quests.length;
  const completion = total === 0 ? 0 : Math.floor((counts.done * 10000) / total);
  let rewardTotal = 0;
  for (let i = 0; i < quests.length; i += 1) {
    if (quests[i].status === "done") {
      rewardTotal += quests[i].reward;
    }
  }
  const meanReward = counts.done === 0 ? 0 : Math.floor(rewardTotal / counts.done);
  let pointsTotal = 0;
  for (const member of Object.values(state.members)) {
    pointsTotal += member.points;
  }
  const roles = engine.repo.roleCounts();
  return [
    `REPORT SUMMARY party=${state.party} capacity=${state.capacity} members=${Object.keys(state.members).length} quests=${total} active=${counts.active} done=${counts.done} tick=${state.tick}`,
    `METRIC completion_bp=${completion} mean_progress_bp=${meanPct} median_progress_bp=${medianPct}`,
    `METRIC reward_total=${rewardTotal} mean_reward=${meanReward} points_total=${pointsTotal}`,
    `METRIC roles tank=${roles.tank} healer=${roles.healer} dps=${roles.dps} support=${roles.support} journal=${engine.journal.historyRows(null).length}`,
  ];
}

function teamText(team) {
  return team.length > 0 ? team.join(",") : "-";
}

function questLines(rows, title = "QUESTS") {
  const lines = [`REPORT ${title} count=${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(`QUEST id=${row.id} status=${row.status} difficulty=${row.difficulty} progress=${row.progress}/${row.required} pct=${row.pct} team=${teamText(row.team)} reward=${row.reward}`);
  }
  return lines;
}

function memberLines(rows) {
  const lines = [`REPORT MEMBERS count=${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(`MEMBER id=${row.id} name=${row.name} role=${row.role} slot=${row.slot} points=${row.points} completed=${row.completed} active=${row.active}`);
  }
  return lines;
}

function questDetailLines(row) {
  return [
    `REPORT QUEST id=${row.id} title=${row.title} status=${row.status} difficulty=${row.difficulty} reward=${row.reward} progress=${row.progress}/${row.required} pct=${row.pct} team=${teamText(row.team)}`,
  ];
}

function historyLines(rows) {
  const lines = [`REPORT HISTORY count=${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(`JOURNAL seq=${row.seq} tick=${row.tick} command=${row.command} note=${row.note}`);
  }
  return lines;
}

module.exports = {
  summaryLines,
  teamText,
  questLines,
  memberLines,
  questDetailLines,
  historyLines,
};
