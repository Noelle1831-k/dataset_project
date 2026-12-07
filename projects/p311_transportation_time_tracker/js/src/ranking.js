function sortField(rec) {
  const duration = rec.dur;
  return duration;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankKey(rec) {
  const duration = sortField(rec);
  return [0 - duration, rec.id];
}

function rank(records, k) {
  const ordered = records.slice();
  ordered.sort((a, b) => {
    const ka = rankKey(a);
    const kb = rankKey(b);
    const primary = ka[0] - kb[0];
    if (primary !== 0) {
      return primary;
    }
    return compareIds(ka[1], kb[1]);
  });
  if (k > 0 && ordered.length > k) {
    return ordered.slice(0, k);
  }
  return ordered;
}

function formatRank(ordered) {
  const lines = ["OK " + ordered.length];
  let pos = 0;
  for (let i = 0; i < ordered.length; i += 1) {
    const rec = ordered[i];
    pos += 1;
    lines.push(pos + " " + rec.id + " " + rec.mode + " " + rec.dur);
  }
  return lines.join("\n");
}

module.exports = { sortField, compareIds, rankKey, rank, formatRank };
