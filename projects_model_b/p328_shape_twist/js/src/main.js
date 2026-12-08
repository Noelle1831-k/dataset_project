/* Command router and deterministic stdin-to-stdout game loop. */
const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createEngine } = require("./ops");

function guarded(pairs, allowed, required) {
  if (pairs === null) {
    return false;
  }
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return false;
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return false;
    }
  }
  return true;
}

function has(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function dispatchInit(engine, pairs) {
  if (!guarded(pairs, ["rows", "cols", "mask"], ["rows", "cols", "mask"])) {
    return ["ERR ARG"];
  }
  const rows = lexer.parseInteger(pairs.rows, 1, 12);
  const cols = lexer.parseInteger(pairs.cols, 1, 12);
  if (rows === null || cols === null) {
    return ["ERR ARG"];
  }
  const mask = domain.parseMask(pairs.mask, rows, cols);
  return mask === null ? ["ERR MASK"] : [engine.initialize(rows, cols, mask)];
}

function dispatchPlace(engine, pairs) {
  if (!guarded(pairs, ["id", "kind", "rot", "flip", "x", "y"],
      ["id", "kind", "x", "y"])) {
    return ["ERR ARG"];
  }
  const pieceId = lexer.parseId(pairs.id);
  if (pieceId === null) {
    return ["ERR ID"];
  }
  const x = lexer.parseInteger(pairs.x, 0, engine.getCols() - 1);
  const y = lexer.parseInteger(pairs.y, 0, engine.getRows() - 1);
  const rot = lexer.parseInteger(has(pairs, "rot") ? pairs.rot : "0", 0, 3);
  const flip = lexer.parseInteger(has(pairs, "flip") ? pairs.flip : "0", 0, 1);
  if (x === null || y === null || rot === null || flip === null) {
    return ["ERR ARG"];
  }
  return [engine.place(pieceId, pairs.kind, rot, flip, x, y)];
}

function dispatchTwist(engine, pairs) {
  if (!guarded(pairs, ["id", "rot", "flip"], ["id"])) {
    return ["ERR ARG"];
  }
  if (!has(pairs, "rot") && !has(pairs, "flip")) {
    return ["ERR ARG"];
  }
  const pieceId = lexer.parseId(pairs.id);
  if (pieceId === null) {
    return ["ERR ID"];
  }
  const rot = has(pairs, "rot") ? lexer.parseInteger(pairs.rot, 0, 3) : undefined;
  const flip = has(pairs, "flip") ? lexer.parseInteger(pairs.flip, 0, 1) : undefined;
  if ((has(pairs, "rot") && rot === null) || (has(pairs, "flip") && flip === null)) {
    return ["ERR ARG"];
  }
  return [engine.twist(pieceId, rot, flip)];
}

function dispatchRemove(engine, pairs) {
  if (!guarded(pairs, ["id"], ["id"])) {
    return ["ERR ARG"];
  }
  const pieceId = lexer.parseId(pairs.id);
  return pieceId === null ? ["ERR ID"] : [engine.remove(pieceId)];
}

function dispatchUndo(engine, pairs) {
  if (!guarded(pairs, ["steps"], [])) {
    return ["ERR ARG"];
  }
  const steps = lexer.parseInteger(has(pairs, "steps") ? pairs.steps : "1", 1, 1000);
  return steps === null ? ["ERR ARG"] : [engine.undo(steps)];
}

function handleLine(engine, line) {
  const tokens = lexer.tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0];
  if (command.includes("=")) {
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    return tokens.length === 1 ? { lines: [], stop: true } :
      { lines: ["ERR ARG"], stop: false };
  }
  if (!["INIT", "PLACE", "TWIST", "REMOVE", "EVAL", "UNDO", "STATE"].includes(command)) {
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  }
  const pairs = lexer.decodePairs(tokens.slice(1));
  if (command === "INIT") {
    return { lines: dispatchInit(engine, pairs), stop: false };
  }
  if (!engine.isInitialized()) {
    return { lines: ["ERR NO_INIT"], stop: false };
  }
  if (command === "PLACE") {
    return { lines: dispatchPlace(engine, pairs), stop: false };
  }
  if (command === "TWIST") {
    return { lines: dispatchTwist(engine, pairs), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: dispatchRemove(engine, pairs), stop: false };
  }
  if (command === "UNDO") {
    return { lines: dispatchUndo(engine, pairs), stop: false };
  }
  if (command === "EVAL") {
    return { lines: pairs === null || Object.keys(pairs).length > 0 ?
      ["ERR ARG"] : [engine.evaluate()], stop: false };
  }
  if (command === "STATE") {
    return { lines: pairs === null || Object.keys(pairs).length > 0 ?
      ["ERR ARG"] : engine.stateLines(), stop: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  for (const line of input.split("\n")) {
    const result = handleLine(engine, line);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
