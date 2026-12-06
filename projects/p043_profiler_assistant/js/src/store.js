function makeFrame(fid, pid, name, selfMs) {
  return {
    fid: fid,
    pid: pid,
    name: name,
    selfMs: selfMs,
    cpuMs: 0,
    memKb: 0,
    ioOps: 0,
  };
}

function newSession(sid, name) {
  return { sid: sid, name: name, frames: new Map(), undo: [] };
}

function getFrame(session, fid) {
  if (!session.frames.has(fid)) {
    return undefined;
  }
  return session.frames.get(fid);
}

function frameCount(session) {
  return session.frames.size;
}

function frameIds(session) {
  const ids = [];
  for (const fid of session.frames.keys()) {
    ids.push(fid);
  }
  ids.sort((a, b) => a - b);
  return ids;
}

function childrenOf(session, pid) {
  const rows = [];
  for (const fid of frameIds(session)) {
    if (session.frames.get(fid).pid === pid) {
      rows.push(fid);
    }
  }
  return rows;
}

function subtreeIds(session, fid) {
  if (!session.frames.has(fid)) {
    return [];
  }
  const queue = [fid];
  const found = [];
  while (queue.length > 0) {
    const cur = queue.shift();
    found.push(cur);
    const kids = childrenOf(session, cur);
    for (let i = 0; i < kids.length; i += 1) {
      queue.push(kids[i]);
    }
  }
  return found;
}

function depthOf(session, fid) {
  let depth = 0;
  let cur = fid;
  let guard = 0;
  const limit = session.frames.size + 1;
  while (cur !== -1 && guard <= limit) {
    const node = getFrame(session, cur);
    if (node === undefined) {
      break;
    }
    depth += 1;
    cur = node.pid;
    guard += 1;
  }
  return depth;
}

function inclusiveMs(session, fid) {
  let total = 0;
  let cur = fid;
  let guard = 0;
  const limit = session.frames.size + 1;
  while (cur !== -1 && guard <= limit) {
    const node = getFrame(session, cur);
    if (node === undefined) {
      break;
    }
    total += node.selfMs;
    cur = node.pid;
    guard += 1;
  }
  return total;
}

function metricValue(session, frame, metric) {
  if (metric === "self") {
    return frame.selfMs;
  }
  if (metric === "cpu") {
    return frame.cpuMs;
  }
  if (metric === "mem") {
    return frame.memKb;
  }
  if (metric === "io") {
    return frame.ioOps;
  }
  if (metric === "inclusive") {
    return inclusiveMs(session, frame.fid);
  }
  return null;
}

module.exports = { makeFrame, newSession, getFrame, frameCount, frameIds, childrenOf, subtreeIds, depthOf, inclusiveMs, metricValue };
