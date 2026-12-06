const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");

function dispatch(sessions, tokens) {
  const name = tokens[0];
  if (name === "OPEN") {
    return mutations.cmdOpen(sessions, tokens);
  }
  if (name === "FRAME") {
    return mutations.cmdFrame(sessions, tokens);
  }
  if (name === "REC") {
    return mutations.cmdRec(sessions, tokens);
  }
  if (name === "DEL") {
    return mutations.cmdDel(sessions, tokens);
  }
  if (name === "LIST") {
    return query.cmdList(sessions, tokens);
  }
  if (name === "RANK") {
    return ranking.cmdRank(sessions, tokens);
  }
  if (name === "STATS") {
    return analytics.cmdStats(sessions, tokens);
  }
  if (name === "HOT") {
    return analytics.cmdHot(sessions, tokens);
  }
  if (name === "UNDO") {
    return history.cmdUndo(sessions, tokens);
  }
  return ["ERR BAD_CMD"];
}

function runStream(lines, out) {
  const sessions = new Map();
  for (let i = 0; i < lines.length; i += 1) {
    const raw = lines[i];
    if (parser.isBlank(raw)) {
      continue;
    }
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = dispatch(sessions, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  const out = [];
  runStream(lines, out);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
