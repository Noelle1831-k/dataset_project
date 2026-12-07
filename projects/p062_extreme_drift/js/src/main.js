const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(parts, session) {
  const command = parts[0];
  if (command === "INIT") {
    if (parts.length !== 3) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const track = parser.parseBounded(parts[1], 1000, 9000);
    const level = parser.parseBounded(parts[2], 1, 5);
    if (track === null || level === null) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    return { lines: ["OK INIT"], session: store.newSession(track, level) };
  }
  if (command === "QUIT") {
    return { lines: null, session };
  }
  if (session === null) {
    return { lines: ["ERR NO_INIT"], session };
  }
  if (command === "ADD") {
    if (parts.length !== 5 || !parser.validId(parts[1])) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const power = parser.parseBounded(parts[2], 100, 900);
    const grip = parser.parseBounded(parts[3], 100, 900);
    const weight = parser.parseBounded(parts[4], 800, 2000);
    if (power === null || grip === null || weight === null) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    return { lines: [mutations.add(session, parts[1], power, grip, weight)], session };
  }
  if (command === "TUNE") {
    if (parts.length !== 5 || !parser.validId(parts[1])) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const power = parser.parseBounded(parts[2], 100, 900);
    const grip = parser.parseBounded(parts[3], 100, 900);
    const weight = parser.parseBounded(parts[4], 800, 2000);
    if (power === null || grip === null || weight === null) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    return { lines: [mutations.tune(session, parts[1], power, grip, weight)], session };
  }
  if (command === "DEL") {
    if (parts.length !== 2 || !parser.validId(parts[1])) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    return { lines: [mutations.deleteCar(session, parts[1])], session };
  }
  if (command === "RUN") {
    if (parts.length < 3 || parts.length > 7) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    if (!parser.validId(parts[1]) || !parser.validId(parts[2])) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const angles = [];
    for (const token of parts.slice(3)) {
      const angle = parser.parseBounded(token, -180, 180);
      if (angle === null || angle === 0) {
        return { lines: ["ERR BAD_ARGS"], session };
      }
      angles.push(angle);
    }
    return { lines: [mutations.runDrift(session, parts[1], parts[2], angles)], session };
  }
  if (command === "UNDO") {
    if (parts.length !== 2) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const steps = parser.parseBounded(parts[1], 1, 100);
    if (steps === null) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const count = history.undo(session, steps);
    return { lines: ["OK UNDO " + String(count)], session };
  }
  if (command === "TOP") {
    if (parts.length !== 2 && parts.length !== 3) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    const limit = parser.parseBounded(parts[1], 1, 100);
    let minimum = 0;
    if (parts.length === 3) {
      minimum = parser.parseBounded(parts[2], 0, 1000000);
    }
    if (limit === null || minimum === null) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    return { lines: ranking.topLines(session, limit, minimum), session };
  }
  if (command === "STATS") {
    if (parts.length !== 1) {
      return { lines: ["ERR BAD_ARGS"], session };
    }
    return { lines: [analytics.statsLine(session)], session };
  }
  return { lines: ["ERR UNKNOWN_CMD"], session };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  let session = null;
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const parts = parser.splitLine(raw);
    if (parts.length === 0) {
      continue;
    }
    const result = dispatch(parts, session);
    session = result.session;
    if (result.lines === null) {
      break;
    }
    for (const line of result.lines) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
