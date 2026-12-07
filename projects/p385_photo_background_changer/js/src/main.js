const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handleNew(state, args) {
  const header = parser.parseCanvasHeader(args);
  if (typeof header === "string") {
    return ["ERR " + header];
  }
  if (store.canvasCount(state) >= store.MAX_CANVASES) {
    return ["ERR LIMIT"];
  }
  if (store.findCanvas(state, header.cid) !== null) {
    return ["ERR EXISTS"];
  }
  history.record(state, header.cid);
  store.addCanvas(state, header.cid, header.w, header.h, header.bg);
  return ["OK " + header.cid];
}

function handleSubject(state, args) {
  const rect = parser.parseRect(args);
  if (typeof rect === "string") {
    return ["ERR " + rect];
  }
  const err = mutations.cmdSubject(state, rect.cid, rect.x, rect.y, rect.rw, rect.rh);
  if (err !== null) {
    return ["ERR " + err];
  }
  const canvas = store.findCanvas(state, rect.cid);
  return ["OK " + String(canvas.subject)];
}

function handleRefine(state, args) {
  const plan = parser.parseRefine(args);
  if (typeof plan === "string") {
    return ["ERR " + plan];
  }
  const err = mutations.cmdRefine(state, plan.cid, plan.mode, plan.steps);
  if (err !== null) {
    return ["ERR " + err];
  }
  const canvas = store.findCanvas(state, plan.cid);
  return ["OK " + String(canvas.subject)];
}

function handleApply(state, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const cid = parser.parseId(args[0]);
  const color = parser.parseColor(args[1]);
  if (cid === null || color === null) {
    return ["ERR SYNTAX"];
  }
  const err = mutations.cmdApply(state, cid, color);
  if (err !== null) {
    return ["ERR " + err];
  }
  return ["OK " + cid + " " + color];
}

function handleShow(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const cid = parser.parseId(args[0]);
  if (cid === null) {
    return ["ERR SYNTAX"];
  }
  return query.cmdShow(state, cid);
}

function handleRank(state, args) {
  const plan = parser.parseRank(args);
  if (typeof plan === "string") {
    return ["ERR " + plan];
  }
  return ranking.rankLines(state, plan.k, plan.floor);
}

function handleDrop(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const cid = parser.parseId(args[0]);
  if (cid === null) {
    return ["ERR SYNTAX"];
  }
  const err = mutations.cmdDrop(state, cid);
  if (err !== null) {
    return ["ERR " + err];
  }
  return ["OK " + cid];
}

function handleUndo(state, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const result = history.undo(state);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return ["OK " + result.cid];
}

function dispatch(state, line) {
  const tokens = parser.splitLine(line);
  if (tokens.length === 0) {
    return [];
  }
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "QUIT") {
    return ["__QUIT__"];
  }
  if (cmd === "NEW") {
    return handleNew(state, args);
  }
  if (cmd === "SUBJECT") {
    return handleSubject(state, args);
  }
  if (cmd === "REFINE") {
    return handleRefine(state, args);
  }
  if (cmd === "APPLY") {
    return handleApply(state, args);
  }
  if (cmd === "SHOW") {
    return handleShow(state, args);
  }
  if (cmd === "RANK") {
    return handleRank(state, args);
  }
  if (cmd === "DROP") {
    return handleDrop(state, args);
  }
  if (cmd === "UNDO") {
    return handleUndo(state, args);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    return [analytics.statsLine(state)];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const state = store.newStore();
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.replace(/\r\n/g, "\n").split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const out = dispatch(state, lines[i]);
    if (out.length === 1 && out[0] === "__QUIT__") {
      break;
    }
    for (let j = 0; j < out.length; j += 1) {
      process.stdout.write(out[j] + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
