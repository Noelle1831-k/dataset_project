const store = require("./store");

function sortedSelfValues(session) {
  const values = [];
  const ids = store.frameIds(session);
  for (let i = 0; i < ids.length; i += 1) {
    values.push(session.frames.get(ids[i]).selfMs);
  }
  values.sort((a, b) => a - b);
  return values;
}

function medianLower(values) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((values.length - 1) / 2);
  return values[index];
}

function cmdStats(sessions, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const sid = tokens[1];
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  const count = store.frameCount(session);
  if (count === 0) {
    return ["STATS 0 0 0 0 0 0 0 0"];
  }
  let total = 0;
  let maxSelf = 0;
  let maxDepth = 0;
  let sumMem = 0;
  let sumIo = 0;
  const ids = store.frameIds(session);
  for (let i = 0; i < ids.length; i += 1) {
    const frame = session.frames.get(ids[i]);
    total += frame.selfMs;
    if (frame.selfMs > maxSelf) {
      maxSelf = frame.selfMs;
    }
    const depth = store.depthOf(session, frame.fid);
    if (depth > maxDepth) {
      maxDepth = depth;
    }
    sumMem += frame.memKb;
    sumIo += frame.ioOps;
  }
  const mean = Math.floor(total / count);
  const median = medianLower(sortedSelfValues(session));
  return ["STATS " + count + " " + total + " " + mean + " " + median + " " + maxSelf + " " + maxDepth + " " + sumMem + " " + sumIo];
}

function findHot(session) {
  let bestFid = -1;
  let bestValue = 0;
  let bestDepth = 0;
  const ids = store.frameIds(session);
  for (let i = 0; i < ids.length; i += 1) {
    const fid = ids[i];
    const value = store.inclusiveMs(session, fid);
    if (bestFid === -1) {
      bestFid = fid;
      bestValue = value;
      bestDepth = store.depthOf(session, fid);
      continue;
    }
    if (value > bestValue) {
      bestFid = fid;
      bestValue = value;
      bestDepth = store.depthOf(session, fid);
    }
  }
  return { fid: bestFid, value: bestValue, depth: bestDepth };
}

function cmdHot(sessions, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const sid = tokens[1];
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  const hot = findHot(session);
  return ["HOT " + hot.fid + " " + hot.value + " " + hot.depth];
}

module.exports = { sortedSelfValues, medianLower, cmdStats, findHot, cmdHot };
