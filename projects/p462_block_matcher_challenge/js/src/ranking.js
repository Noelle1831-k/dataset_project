"use strict";

function compareRecords(left, right) {
  if (left.gain !== right.gain) {
    return right.gain - left.gain;
  }
  if (left.combo !== right.combo) {
    return right.combo - left.combo;
  }
  if (left.cleared !== right.cleared) {
    return right.cleared - left.cleared;
  }
  return left.move - right.move;
}

function topRecords(game, limit) {
  const ordered = game.cascades.slice();
  ordered.sort(compareRecords);
  return ordered.slice(0, limit);
}

function formatRank(records) {
  if (records.length === 0) {
    return "RANK 0";
  }
  const parts = [];
  for (let i = 0; i < records.length; i += 1) {
    const record = records[i];
    parts.push(record.move + ":" + record.combo + ":" +
      record.cleared + ":" + record.gain);
  }
  return "RANK " + records.length + " " + parts.join(" ");
}

function rankQuery(game, limit) {
  return formatRank(topRecords(game, limit));
}

module.exports = {
  compareRecords,
  topRecords,
  formatRank,
  rankQuery
};
