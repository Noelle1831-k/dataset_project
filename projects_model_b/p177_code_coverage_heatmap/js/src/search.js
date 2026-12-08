"use strict";

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function inRange(record, minimum, maximum) {
  return record.bps >= minimum && record.bps <= maximum;
}

function filterRecords(records, minimum, maximum) {
  const selected = records.filter((record) => inRange(record, minimum, maximum));
  selected.sort((left, right) => {
    if (left.bps !== right.bps) return right.bps - left.bps;
    const pathOrder = compareText(left.path, right.path);
    return pathOrder !== 0 ? pathOrder : compareText(left.fileId, right.fileId);
  });
  return selected;
}

function riskOrder(records) {
  const ordered = records.slice();
  ordered.sort((left, right) => {
    if (left.bps !== right.bps) return left.bps - right.bps;
    const pathOrder = compareText(left.path, right.path);
    return pathOrder !== 0 ? pathOrder : compareText(left.fileId, right.fileId);
  });
  return ordered;
}

function topK(records, k) {
  if (k <= 0) return [];
  return riskOrder(records).slice(0, k);
}

function formatFilter(records) {
  const lines = ["RESULT " + records.length];
  records.forEach((record) => {
    lines.push(record.fileId + " " + record.path + " " + record.bps + " " + record.heat);
  });
  return lines;
}

function formatLeaderboard(records) {
  const lines = ["LEADERBOARD " + records.length];
  records.forEach((record, index) => {
    lines.push(
      (index + 1) + " " + record.fileId + " " + record.path + " " +
      record.bps + " " + record.heat
    );
  });
  return lines;
}

module.exports = { compareText, inRange, filterRecords, riskOrder, topK, formatFilter, formatLeaderboard };
