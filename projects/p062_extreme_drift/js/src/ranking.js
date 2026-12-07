const query = require("./query");

function compareRows(left, right) {
  if (left.best !== right.best) {
    if (left.best > right.best) {
      return -1;
    }
    return 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rank(session, minScore) {
  const rows = query.collect(session, minScore);
  const ordered = [];
  for (const row of rows) {
    let position = 0;
    while (position < ordered.length && compareRows(ordered[position], row) < 0) {
      position += 1;
    }
    ordered.splice(position, 0, row);
  }
  return ordered;
}

function topLines(session, limit, minScore) {
  const rows = rank(session, minScore);
  const visible = rows.slice(0, limit);
  const lines = ["TOP " + String(visible.length)];
  for (const row of visible) {
    lines.push(row.id + " " + String(row.best) + " " + String(row.count));
  }
  return lines;
}

module.exports = { compareRows, rank, topLines };
