const { parseIntStrict } = require("./parser");

function aggregateSources(engine) {
  const stats = new Map();
  const eventSources = new Map();
  for (const event of engine.events) {
    const source = event.src;
    eventSources.set(event.id, source);
    if (!stats.has(source)) {
      stats.set(source, {
        src: source,
        bytes: 0,
        denied: 0,
        alerts: 0,
        pending: 0,
        severity: 0,
      });
    }
    const row = stats.get(source);
    row.bytes += event.bytes;
    if (event.action === "deny") {
      row.denied += 1;
    }
  }
  for (const alert of engine.alerts) {
    const source = eventSources.get(alert.event_id);
    if (source === undefined || !stats.has(source)) {
      continue;
    }
    const row = stats.get(source);
    row.alerts += 1;
    row.severity += alert.severity;
    if (!alert.acked) {
      row.pending += 1;
    }
  }
  const rows = [];
  for (const row of stats.values()) {
    let score = Math.floor(row.bytes / 1000);
    score += row.denied * 20;
    score += row.pending * 10;
    score += row.severity * 25;
    row.score = score;
    rows.push(row);
  }
  return rows;
}

function rankRows(rows) {
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.pending !== right.pending) {
      return right.pending - left.pending;
    }
    if (left.src < right.src) {
      return -1;
    }
    return left.src > right.src ? 1 : 0;
  });
  return rows;
}

function cmdRank(engine, tokens, out) {
  if (tokens.length !== 2) {
    out.push("ERR SYNTAX");
    return;
  }
  const limit = parseIntStrict(tokens[1], 1, 1000000);
  if (limit === null) {
    out.push("ERR ARG");
    return;
  }
  const rows = rankRows(aggregateSources(engine));
  const count = Math.min(limit, rows.length);
  out.push("OK RANK " + count);
  for (let position = 0; position < count; position += 1) {
    const row = rows[position];
    out.push(
      "R " + (position + 1) + " " + row.src + " " + row.score + " " +
      row.alerts + " " + row.pending + " " + row.bytes
    );
  }
}

module.exports = { aggregateSources, rankRows, cmdRank };
