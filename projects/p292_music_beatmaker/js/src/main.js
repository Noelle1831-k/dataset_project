const fs = require("fs");
const {
  tokenize, bounded, isId, isSound, isField,
} = require("./parser");
const { makeState, findHit } = require("./store");
const {
  addHit, setHit, deleteHit, changeConfig,
} = require("./mutations");
const { undoLast } = require("./history");
const { queryHits } = require("./query");
const { topRanked } = require("./ranking");
const { computeStats, formatStats } = require("./analytics");

function error(code) {
  return [`ERR ${code}`];
}

function handleConfig(state, tokens) {
  if (tokens.length !== 4) {
    return error("ARGS");
  }
  const values = [];
  for (const token of tokens.slice(1)) {
    const [value, code] = bounded(token, 0, 300);
    if (code) {
      return error(code);
    }
    values.push(value);
  }
  const [bpm, swing, grid] = values;
  if (bpm < 40 || bpm > 300 || swing > 100 || grid < 1 || grid > 16) {
    return error("RANGE");
  }
  changeConfig(state, bpm, swing, grid);
  return [`OK CONFIG bpm=${bpm} swing=${swing} grid=${grid}`];
}

function handleAdd(state, tokens) {
  if (tokens.length !== 5) {
    return error("ARGS");
  }
  const hitId = tokens[1];
  const sound = tokens[2];
  if (!isId(hitId)) {
    return error("ID");
  }
  if (!isSound(sound)) {
    return error("SOUND");
  }
  const [step, stepCode] = bounded(tokens[3], 0, 63);
  if (stepCode) {
    return error(stepCode);
  }
  const [velocity, velCode] = bounded(tokens[4], 1, 127);
  if (velCode) {
    return error(velCode);
  }
  const code = addHit(state, hitId, sound, step, velocity);
  if (code) {
    return error(code);
  }
  return [`OK ADD ${hitId}`];
}

function handleSet(state, tokens) {
  if (tokens.length !== 4) {
    return error("ARGS");
  }
  const hitId = tokens[1];
  const field = tokens[2];
  const raw = tokens[3];
  if (!isId(hitId)) {
    return error("ID");
  }
  if (!isField(field)) {
    return error("FIELD");
  }
  if (!findHit(state, hitId)) {
    return error("NOTFOUND");
  }
  let value = raw;
  if (field === "sound") {
    if (!isSound(raw)) {
      return error("SOUND");
    }
  } else {
    const [number, code] = bounded(raw, 0, field === "step" ? 63 : 127);
    if (code) {
      return error(code);
    }
    if (field === "vel" && number < 1) {
      return error("RANGE");
    }
    value = number;
  }
  const code = setHit(state, hitId, field, value);
  if (code) {
    return error(code);
  }
  return [`OK SET ${hitId} ${field} ${value}`];
}

function handleDel(state, tokens) {
  if (tokens.length !== 2) {
    return error("ARGS");
  }
  const hitId = tokens[1];
  if (!isId(hitId)) {
    return error("ID");
  }
  const code = deleteHit(state, hitId);
  if (code) {
    return error(code);
  }
  return [`OK DEL ${hitId}`];
}

function handleUndo(state, tokens) {
  if (tokens.length !== 1) {
    return error("ARGS");
  }
  const record = undoLast(state);
  if (!record) {
    return error("EMPTY");
  }
  return [`OK UNDO ${record.kind} ${record.id}`];
}

function handleQuery(state, tokens) {
  if (tokens.length !== 4) {
    return error("ARGS");
  }
  const sound = tokens[1];
  if (sound !== "*" && !isSound(sound)) {
    return error("SOUND");
  }
  const [low, lowCode] = bounded(tokens[2], 0, 63);
  if (lowCode) {
    return error(lowCode);
  }
  const [high, highCode] = bounded(tokens[3], 0, 63);
  if (highCode) {
    return error(highCode);
  }
  if (low > high) {
    return error("RANGE");
  }
  const hits = queryHits(state, sound, low, high);
  const lines = [`Q ${hits.length}`];
  for (const hit of hits) {
    lines.push(`H ${hit.id} ${hit.sound} ${hit.step} ${hit.vel}`);
  }
  return lines;
}

function handleRank(state, tokens) {
  if (tokens.length !== 2) {
    return error("ARGS");
  }
  const [limit, code] = bounded(tokens[1], 1, 100);
  if (code) {
    return error(code);
  }
  const ranked = topRanked(state, limit);
  const lines = [`K ${ranked.length}`];
  for (const entry of ranked) {
    lines.push(`R ${entry.rank} ${entry.id} ${entry.score}`);
  }
  return lines;
}

function handleStats(state, tokens) {
  if (tokens.length !== 1) {
    return error("ARGS");
  }
  return [formatStats(computeStats(state))];
}

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "CONFIG") {
    return handleConfig(state, tokens);
  }
  if (command === "ADD") {
    return handleAdd(state, tokens);
  }
  if (command === "SET") {
    return handleSet(state, tokens);
  }
  if (command === "DEL") {
    return handleDel(state, tokens);
  }
  if (command === "UNDO") {
    return handleUndo(state, tokens);
  }
  if (command === "QUERY") {
    return handleQuery(state, tokens);
  }
  if (command === "RANK") {
    return handleRank(state, tokens);
  }
  if (command === "STATS") {
    return handleStats(state, tokens);
  }
  return error("CMD");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const state = makeState();
  for (const rawLine of input.split(/\r?\n/)) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const line of dispatch(state, tokens)) {
      console.log(line);
    }
  }
  return 0;
}

main();
