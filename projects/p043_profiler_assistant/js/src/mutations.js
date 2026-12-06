const history = require("./history");
const parser = require("./parser");
const store = require("./store");

const FID_LO = 0;
const FID_HI = 1000000;
const SELF_HI = 100000;
const CPU_HI = 100000;
const MEM_HI = 1000000;
const IO_HI = 100000;

function cmdOpen(sessions, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIdent(tokens[1]);
  const name = parser.parseIdent(tokens[2]);
  if (sid === null || name === null) {
    return ["ERR ARGS"];
  }
  if (sessions.has(sid)) {
    return ["ERR EXISTS"];
  }
  sessions.set(sid, store.newSession(sid, name));
  return ["OK OPEN " + sid + " " + name];
}

function cmdFrame(sessions, tokens) {
  if (tokens.length !== 6) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIdent(tokens[1]);
  const fid = parser.parseIntStrict(tokens[2], FID_LO, FID_HI);
  const pid = parser.parseIntStrict(tokens[3], -1, FID_HI);
  const name = parser.parseIdent(tokens[4]);
  const selfMs = parser.parseIntStrict(tokens[5], 0, SELF_HI);
  if (sid === null || fid === null || pid === null || name === null || selfMs === null) {
    return ["ERR ARGS"];
  }
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  if (session.frames.has(fid)) {
    return ["ERR DUP_FRAME"];
  }
  if (pid !== -1 && !session.frames.has(pid)) {
    return ["ERR NO_PARENT"];
  }
  session.frames.set(fid, store.makeFrame(fid, pid, name, selfMs));
  history.recordFrame(session, fid);
  return ["OK FRAME " + String(fid)];
}

function cmdRec(sessions, tokens) {
  if (tokens.length !== 6) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIdent(tokens[1]);
  const fid = parser.parseIntStrict(tokens[2], FID_LO, FID_HI);
  const cpu = parser.parseIntStrict(tokens[3], 0, CPU_HI);
  const mem = parser.parseIntStrict(tokens[4], 0, MEM_HI);
  const ioOps = parser.parseIntStrict(tokens[5], 0, IO_HI);
  if (sid === null || fid === null || cpu === null || mem === null || ioOps === null) {
    return ["ERR ARGS"];
  }
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  const frame = store.getFrame(session, fid);
  if (frame === undefined) {
    return ["ERR NO_FRAME"];
  }
  const before = { cpu: frame.cpuMs, mem: frame.memKb, io: frame.ioOps };
  history.recordRec(session, fid, before);
  frame.cpuMs = before.cpu + cpu;
  frame.memKb = before.mem + mem;
  frame.ioOps = before.io + ioOps;
  return ["OK REC " + String(fid) + " " + String(frame.cpuMs)];
}

function cmdDel(sessions, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIdent(tokens[1]);
  const fid = parser.parseIntStrict(tokens[2], FID_LO, FID_HI);
  if (sid === null || fid === null) {
    return ["ERR ARGS"];
  }
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  if (!session.frames.has(fid)) {
    return ["ERR NO_FRAME"];
  }
  const doomed = store.subtreeIds(session, fid);
  const copies = [];
  for (let i = 0; i < doomed.length; i += 1) {
    const node = session.frames.get(doomed[i]);
    copies.push(Object.assign({}, node));
  }
  history.recordDel(session, copies, fid);
  for (let i = 0; i < doomed.length; i += 1) {
    session.frames.delete(doomed[i]);
  }
  return ["OK DEL " + String(doomed.length)];
}

module.exports = { cmdOpen, cmdFrame, cmdRec, cmdDel, FID_LO, FID_HI, SELF_HI };
