const parser = require("./parser");
const store = require("./store");

const SELF_HI = 100000;

function selectBySelf(session, lo, hi) {
  const rows = [];
  const ids = store.frameIds(session);
  for (let i = 0; i < ids.length; i += 1) {
    const frame = session.frames.get(ids[i]);
    if (frame.selfMs < lo) {
      continue;
    }
    if (frame.selfMs > hi) {
      continue;
    }
    rows.push(frame);
  }
  rows.sort((left, right) => {
    if (left.selfMs !== right.selfMs) {
      return right.selfMs - left.selfMs;
    }
    return left.fid - right.fid;
  });
  return rows;
}

function formatFrame(frame) {
  return "F " + frame.fid + " " + frame.pid + " " + frame.name + " " + frame.selfMs + " " + frame.cpuMs + " " + frame.memKb + " " + frame.ioOps;
}

function cmdList(sessions, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIdent(tokens[1]);
  const bounds = parser.boundedPair(tokens[2], tokens[3], 0, SELF_HI);
  if (sid === null || bounds === null) {
    return ["ERR ARGS"];
  }
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  const rows = selectBySelf(session, bounds[0], bounds[1]);
  const lines = ["LIST " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(formatFrame(rows[i]));
  }
  return lines;
}

module.exports = { selectBySelf, formatFrame, cmdList };
