"use strict";

// Integer aggregate helpers and canonical line renderers.
function meanScore(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function videoRollup(video) {
  const total = video.totalScore();
  const count = video.count();
  return { total, count, average: meanScore(total, count) };
}

function formatRegistered(video) {
  return [`OK REGISTERED ${video.videoId} ${video.duration} 0`];
}

function formatAdded(video, segment) {
  return [`OK ADDED ${video.videoId} ${segment.sid} ${video.count()}`];
}

function formatUpdated(video, segment) {
  return [`OK UPDATED ${video.videoId} ${segment.sid} ${segment.score}`];
}

function formatRemoved(video, sid) {
  return [`OK REMOVED ${video.videoId} ${sid} ${video.count()}`];
}

function formatRollback(steps, registry) {
  return [`OK ROLLBACK ${steps} ${registry.videoCount()} ${registry.segmentCount()}`];
}

function formatReel(video, selected, used) {
  let total = 0;
  for (let index = 0; index < selected.length; index += 1) {
    total += selected[index].score;
  }
  const parts = ["REEL", video.videoId, String(used), String(total), String(selected.length)];
  selected.forEach((segment) => parts.push(segment.sid));
  return [parts.join(" ")];
}

function formatLeaderboard(rows) {
  if (rows.length === 0) {
    return ["OK EMPTY"];
  }
  const lines = [];
  rows.forEach((row, index) => {
    const average = meanScore(row.total, row.count);
    lines.push(
      `RANK ${index + 1} ${row.video.videoId} ${row.total} ${row.count} ` +
        `${row.video.duration} ${average}`
    );
  });
  return lines;
}

module.exports = {
  meanScore,
  videoRollup,
  formatRegistered,
  formatAdded,
  formatUpdated,
  formatRemoved,
  formatRollback,
  formatReel,
  formatLeaderboard
};
