// Graphic element entities, grid template, and invariant checks.
const { CliError, decodeInt, decodeWord } = require("./lexer");
const KINDS = ["shape", "icon", "image", "label"];
const STYLES = ["flat", "outline", "shadow", "accent"];
const CANVAS = 10000;

function makeElement(id, kind, x, y, w, h, layer, style, label) {
  return { id, kind, x, y, w, h, layer, style, label };
}

function areaOf(element) {
  return element.w * element.h;
}

function validateRect(x, y, w, h, layer) {
  if (x < 0 || y < 0 || w < 1 || h < 1 || layer < 0 || layer > 99) {
    throw new CliError("ARG");
  }
  if (x + w > CANVAS || y + h > CANVAS) throw new CliError("BOUNDS");
}

function choose(value, allowed) {
  const word = decodeWord(value);
  if (!allowed.includes(word)) throw new CliError("ARG");
  return word;
}

function buildElement(fields) {
  const entry = makeElement(
    decodeWord(fields.id, "id"),
    choose(fields.kind, KINDS),
    decodeInt(fields.x, 0, CANVAS),
    decodeInt(fields.y, 0, CANVAS),
    decodeInt(fields.w, 1, CANVAS),
    decodeInt(fields.h, 1, CANVAS),
    decodeInt(fields.layer, 0, 99),
    choose(fields.style, STYLES),
    decodeWord(fields.label || "none", "label")
  );
  validateRect(entry.x, entry.y, entry.w, entry.h, entry.layer);
  return entry;
}

function updateElement(entry, fields) {
  const candidate = Object.assign({}, entry);
  let changed = 0;
  for (const key of Object.keys(fields)) {
    if (key === "id") continue;
    changed += 1;
    if (key === "kind") candidate.kind = choose(fields[key], KINDS);
    else if (key === "style") candidate.style = choose(fields[key], STYLES);
    else if (key === "label") candidate.label = decodeWord(fields[key], "label");
    else candidate[key] = decodeInt(fields[key], 0, key === "layer" ? 99 : CANVAS);
  }
  if (changed === 0) throw new CliError("ARG");
  validateRect(candidate.x, candidate.y, candidate.w, candidate.h, candidate.layer);
  return candidate;
}

function buildGrid(fields) {
  return {
    cols: decodeInt(fields.cols, 1, 100),
    rows: decodeInt(fields.rows, 1, 100),
    cell: decodeInt(fields.cell, 1, 500),
    gap: decodeInt(fields.gap, 0, 100),
  };
}

function defaultGrid() {
  return { cols: 8, rows: 6, cell: 100, gap: 0 };
}

module.exports = { KINDS, STYLES, CANVAS, buildElement, updateElement, buildGrid, defaultGrid, areaOf };
