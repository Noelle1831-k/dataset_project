"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MAX_UNDO = 20000;

function emit(text) {
  process.stdout.write(text + "\n");
}

function readId(text) {
  const value = parser.parseInteger(text);
  if (value === null) {
    return [null, "ERR PARSE"];
  }
  if (value < 1 || value > parser.MAX_ID) {
    return [null, "ERR ARGS"];
  }
  return [value, null];
}

function rejectStatus(status, nid) {
  if (status === mutations.M_DUP) {
    return "ERR DUP " + nid;
  }
  if (status === mutations.M_NOTFOUND) {
    return "ERR NOTFOUND " + nid;
  }
  if (status === mutations.M_FULL) {
    return "ERR FULL";
  }
  return "ERR ARGS";
}

function handleAdd(store, history, tokens) {
  if (tokens.length !== 5) {
    emit("ERR PARSE");
    return;
  }
  const idResult = readId(tokens[1]);
  if (idResult[1] !== null) {
    emit(idResult[1]);
    return;
  }
  const nid = idResult[0];
  const name = tokens[2];
  if (!parser.isName(name)) {
    emit("ERR ARGS");
    return;
  }
  const kind = parser.parseKind(tokens[3]);
  if (kind === null) {
    emit("ERR KIND " + tokens[3]);
    return;
  }
  const rawLoc = parser.parseInteger(tokens[4]);
  if (rawLoc === null) {
    emit("ERR PARSE");
    return;
  }
  if (rawLoc < 0 || rawLoc > parser.MAX_LOC) {
    emit("ERR ARGS");
    return;
  }
  const status = mutations.insertNode(store, history, nid, name, kind, rawLoc);
  if (status === mutations.M_OK) {
    emit("OK ADDED " + nid);
  } else {
    emit(rejectStatus(status, nid));
  }
}

function handleDep(store, history, tokens, linked) {
  if (tokens.length !== 3) {
    emit("ERR PARSE");
    return;
  }
  const srcResult = readId(tokens[1]);
  if (srcResult[1] !== null) {
    emit(srcResult[1]);
    return;
  }
  const src = srcResult[0];
  const dstResult = readId(tokens[2]);
  if (dstResult[1] !== null) {
    emit(dstResult[1]);
    return;
  }
  const dst = dstResult[0];
  if (src === dst) {
    emit("ERR SELF " + src);
    return;
  }
  if (!store.hasNode(src)) {
    emit("ERR NOTFOUND " + src);
    return;
  }
  if (!store.hasNode(dst)) {
    emit("ERR NOTFOUND " + dst);
    return;
  }
  const status = linked
    ? mutations.linkNodes(store, history, src, dst)
    : mutations.unlinkNodes(store, history, src, dst);
  if (status === mutations.M_OK) {
    emit(linked ? "OK DEP " + src + " " + dst : "OK UNDEP " + src + " " + dst);
  } else if (status === mutations.M_NOEDGE) {
    emit("ERR NOEDGE " + src + " " + dst);
  } else {
    emit(rejectStatus(status, src));
  }
}

function handleDel(store, history, tokens) {
  if (tokens.length !== 2) {
    emit("ERR PARSE");
    return;
  }
  const idResult = readId(tokens[1]);
  if (idResult[1] !== null) {
    emit(idResult[1]);
    return;
  }
  const nid = idResult[0];
  const outcome = mutations.deleteNode(store, history, nid);
  if (outcome[0] === mutations.M_OK) {
    emit("OK DEL " + nid + " " + outcome[1]);
  } else {
    emit("ERR NOTFOUND " + nid);
  }
}

function handleImpact(store, tokens) {
  if (tokens.length !== 2) {
    emit("ERR PARSE");
    return;
  }
  const idResult = readId(tokens[1]);
  if (idResult[1] !== null) {
    emit(idResult[1]);
    return;
  }
  const nid = idResult[0];
  if (!store.hasNode(nid)) {
    emit("ERR NOTFOUND " + nid);
    return;
  }
  emit(analytics.impactLine(nid, query.reverseReach(store, nid)));
}

function handleCycle(store, tokens) {
  if (tokens.length !== 1) {
    emit("ERR PARSE");
    return;
  }
  emit(analytics.cycleLine(query.findCycle(store)));
}

function handleRank(store, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    emit("ERR PARSE");
    return;
  }
  const count = parser.parseInteger(tokens[1]);
  if (count === null) {
    emit("ERR PARSE");
    return;
  }
  if (count < 1 || count > parser.MAX_ID) {
    emit("ERR ARGS");
    return;
  }
  let kind = null;
  if (tokens.length === 3) {
    kind = parser.parseKind(tokens[2]);
    if (kind === null) {
      emit("ERR KIND " + tokens[2]);
      return;
    }
  }
  emit(analytics.rankLine(count, ranking.rank(store, count, kind)));
}

function handleStats(store, tokens) {
  if (tokens.length !== 1) {
    emit("ERR PARSE");
    return;
  }
  emit(analytics.statsLine(store));
}

function handleUndo(store, history, tokens) {
  if (tokens.length !== 2) {
    emit("ERR PARSE");
    return;
  }
  const count = parser.parseInteger(tokens[1]);
  if (count === null) {
    emit("ERR PARSE");
    return;
  }
  if (count < 1 || count > MAX_UNDO) {
    emit("ERR ARGS");
    return;
  }
  const applied = history.undo(store, count);
  emit("OK UNDO " + applied);
}

function dispatch(store, history, tokens) {
  const command = tokens[0];
  if (command === "ADD") {
    handleAdd(store, history, tokens);
  } else if (command === "DEP") {
    handleDep(store, history, tokens, true);
  } else if (command === "UNDEP") {
    handleDep(store, history, tokens, false);
  } else if (command === "DEL") {
    handleDel(store, history, tokens);
  } else if (command === "IMPACT") {
    handleImpact(store, tokens);
  } else if (command === "CYCLE") {
    handleCycle(store, tokens);
  } else if (command === "RANK") {
    handleRank(store, tokens);
  } else if (command === "STATS") {
    handleStats(store, tokens);
  } else if (command === "UNDO") {
    handleUndo(store, history, tokens);
  } else {
    emit("ERR UNKNOWN " + command);
  }
}

function run(text) {
  const lines = text.split("\n");
  const store = new Store();
  const history = new History();
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length !== 1) {
        emit("ERR PARSE");
        continue;
      }
      emit("OK BYE");
      return 0;
    }
    dispatch(store, history, tokens);
  }
  return 0;
}

run(fs.readFileSync(0, "utf8"));
