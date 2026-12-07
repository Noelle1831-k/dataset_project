"use strict";

const { CommandError, parseIntStrict, validateId, within } = require("./lexer");

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new CommandError("ARG");
  }
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortNotes(notes, field, descending) {
  const keyOf = {
    id: (note) => note.id,
    chapter: (note) => note.chapter,
    chars: (note) => note.text.length,
    weight: (note) => note.weight,
  }[field];
  notes.sort((a, b) => compareText(a.id, b.id));
  notes.sort((a, b) => {
    const av = keyOf(a);
    const bv = keyOf(b);
    if (av < bv) return descending ? 1 : -1;
    if (av > bv) return descending ? -1 : 1;
    return 0;
  });
  return notes;
}

function searchNotes(registry, args) {
  rejectUnknown(args, ["book", "chapter_min", "chapter_max", "kind", "q", "sort", "order", "limit"]);
  const kind = (args.kind === undefined ? "" : args.kind).toLowerCase();
  if (kind && !["note", "highlight"].includes(kind)) throw new CommandError("ARG");
  const sort = (args.sort === undefined ? "id" : args.sort).toLowerCase();
  if (!["id", "chapter", "chars", "weight"].includes(sort)) throw new CommandError("ARG");
  const order = (args.order === undefined ? "asc" : args.order).toLowerCase();
  if (!["asc", "desc"].includes(order)) throw new CommandError("ARG");
  const limit = within(parseIntStrict(args.limit === undefined ? "100" : args.limit), 1, 100);
  const low = args.chapter_min === undefined ? 0 : parseIntStrict(args.chapter_min);
  const high = args.chapter_max === undefined ? 5000 : parseIntStrict(args.chapter_max);
  if (low < 0 || high < 0 || low > high) throw new CommandError("RANGE");
  const query = (args.q === undefined ? "" : args.q).toLowerCase();
  if (query.length > 64) throw new CommandError("RANGE");
  let bookId = null;
  if (args.book !== undefined) {
    bookId = validateId(args.book, "B");
    if (registry.findBook(bookId) === null) throw new CommandError("NOT_FOUND");
  }
  const matches = [];
  for (const note of registry.notes) {
    if (bookId !== null && note.book !== bookId) continue;
    if (kind && note.kind !== kind) continue;
    if (low && note.chapter < low) continue;
    if (note.chapter > high) continue;
    if (query && !note.text.toLowerCase().includes(query)) continue;
    matches.push(note);
  }
  sortNotes(matches, sort, order === "desc");
  const shown = matches.slice(0, limit);
  const lines = [`SEARCH count=${matches.length} shown=${shown.length}`];
  for (const note of shown) {
    lines.push(`SNOTE id=${note.id} book=${note.book} chapter=${note.chapter} ` +
      `kind=${note.kind} chars=${note.text.length} weight=${note.weight}`);
  }
  return lines;
}

module.exports = { searchNotes, sortNotes };
