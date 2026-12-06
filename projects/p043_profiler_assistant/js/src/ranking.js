const parser = require("./parser");
const store = require("./store");

const METRICS = ["self", "cpu", "mem", "io", "inclusive"];

function rankRows(session, metric, limit) {
  const rows = [];
  const ids = store.frameIds(session);
  for (let i = 0; i < ids.length; i += 1) {
    const frame = session.frames.get(ids[i]);
    const value = store.metricValue(session, frame, metric);
    if (value === null) {
      return null;
    }
    rows.push({ value: value, fid: frame.fid });
  }
  rows.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.fid - right.fid;
  });
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows.slice();
}

function cmdRank(sessions, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIdent(tokens[1]);
  const limit = parser.parseIntStrict(tokens[2], 1, 1000);
  const metric = tokens[3];
  if (sid === null || limit === null) {
    return ["ERR ARGS"];
  }
  if (METRICS.indexOf(metric) === -1) {
    return ["ERR METRIC"];
  }
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  const rows = rankRows(session, metric, limit);
  if (rows === null) {
    return ["ERR METRIC"];
  }
  const lines = ["RANK " + metric];
  let pos = 0;
  while (pos < rows.length) {
    const row = rows[pos];
    lines.push("R " + String(pos + 1) + " " + String(row.fid) + " " + String(row.value));
    pos += 1;
  }
  return lines;
}

module.exports = { rankRows, cmdRank, METRICS };
