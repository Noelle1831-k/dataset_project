function recordFrame(session, fid) {
  session.undo.push({ kind: "FRAME", fid: fid });
}

function recordRec(session, fid, before) {
  session.undo.push({ kind: "REC", fid: fid, cpu: before.cpu, mem: before.mem, io: before.io });
}

function recordDel(session, copies, root) {
  session.undo.push({ kind: "DEL", frames: copies, root: root });
}

function undoDepth(session) {
  return session.undo.length;
}

function undoFrame(session, action) {
  session.frames.delete(action.fid);
}

function undoRec(session, action) {
  const frame = session.frames.get(action.fid);
  if (frame === undefined) {
    return;
  }
  frame.cpuMs = action.cpu;
  frame.memKb = action.mem;
  frame.ioOps = action.io;
}

function undoDel(session, action) {
  for (let i = 0; i < action.frames.length; i += 1) {
    const copy = Object.assign({}, action.frames[i]);
    session.frames.set(copy.fid, copy);
  }
}

function undoLast(session) {
  if (session.undo.length === 0) {
    return null;
  }
  const action = session.undo.pop();
  const kind = action.kind;
  if (kind === "FRAME") {
    undoFrame(session, action);
  } else if (kind === "REC") {
    undoRec(session, action);
  } else if (kind === "DEL") {
    undoDel(session, action);
  } else {
    return null;
  }
  return kind;
}

function cmdUndo(sessions, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const sid = tokens[1];
  const session = sessions.get(sid);
  if (session === undefined) {
    return ["ERR NO_SESSION"];
  }
  const kind = undoLast(session);
  if (kind === null) {
    return ["ERR EMPTY_UNDO"];
  }
  return ["OK UNDO " + kind];
}

module.exports = { recordFrame, recordRec, recordDel, undoDepth, undoLast, cmdUndo };
