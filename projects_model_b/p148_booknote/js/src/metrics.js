"use strict";

const { CommandError, parseIntStrict, validateId, within } = require("./lexer");

function createMetrics() {
  function bookStats(book, notes) {
    let chars = 0;
    let weighted = 0;
    let weights = 0;
    let highlights = 0;
    let maxChapter = 0;
    for (const note of notes) {
      const length = note.text.length;
      chars += length;
      weighted += note.weight * length;
      weights += note.weight;
      if (note.kind === "highlight") highlights += 1;
      if (note.chapter > maxChapter) maxChapter = note.chapter;
    }
    const count = notes.length;
    return {
      notes: count,
      chars,
      highlights,
      avgChars: count ? Math.floor(chars / count) : 0,
      weighted,
      avgWeightBp: count ? Math.floor((weights * 10000) / count) : 0,
      score: Math.floor((weighted * 10000) / book.pages),
      maxChapter,
    };
  }

  function rank(registry, limit) {
    const rows = [];
    for (const book of registry.books) {
      const stats = bookStats(book, registry.notesFor(book.id));
      rows.push({ id: book.id, score: stats.score, notes: stats.notes, chars: stats.chars });
    }
    rows.sort((left, right) => {
      if (left.score !== right.score) return right.score - left.score;
      if (left.id < right.id) return -1;
      if (left.id > right.id) return 1;
      return 0;
    });
    return rows.slice(0, limit);
  }

  function topBook(registry) {
    const rows = rank(registry, 1);
    return rows.length ? { id: rows[0].id, score: rows[0].score } : { id: "NONE", score: 0 };
  }

  return { bookStats, rank, topBook };
}

function report(registry, args) {
  for (const key of Object.keys(args)) {
    if (!["book", "mode", "limit"].includes(key)) throw new CommandError("ARG");
  }
  const mode = (args.mode === undefined ? "summary" : args.mode).toLowerCase();
  if (!["summary", "leaderboard"].includes(mode)) throw new CommandError("ARG");
  const limit = within(parseIntStrict(args.limit === undefined ? "3" : args.limit), 1, 50);
  const calculator = createMetrics();
  if (mode === "leaderboard") {
    if (args.book !== undefined) throw new CommandError("ARG");
    const rows = calculator.rank(registry, limit);
    const lines = [`LEADERBOARD count=${rows.length}`];
    rows.forEach((row, index) => {
      lines.push(`RANK rank=${index + 1} id=${row.id} score=${row.score} notes=${row.notes} chars=${row.chars}`);
    });
    return lines;
  }
  if (args.book !== undefined) {
    const bookId = validateId(args.book, "B");
    const book = registry.findBook(bookId);
    if (book === null) throw new CommandError("NOT_FOUND");
    const stats = calculator.bookStats(book, registry.notesFor(bookId));
    return [`REPORT book=${book.id} pages=${book.pages} notes=${stats.notes} chars=${stats.chars} ` +
      `highlights=${stats.highlights} avg_chars=${stats.avgChars} weighted_chars=${stats.weighted} ` +
      `avg_weight_bp=${stats.avgWeightBp} score=${stats.score} max_chapter=${stats.maxChapter}`];
  }
  const allStats = registry.books.map((book) => calculator.bookStats(book, registry.notesFor(book.id)));
  const notes = allStats.reduce((total, row) => total + row.notes, 0);
  const chars = allStats.reduce((total, row) => total + row.chars, 0);
  const highlights = allStats.reduce((total, row) => total + row.highlights, 0);
  const weighted = allStats.reduce((total, row) => total + row.weighted, 0);
  const top = calculator.topBook(registry);
  return [`REPORT books=${registry.books.length} notes=${notes} chars=${chars} highlights=${highlights} ` +
    `avg_chars=${notes ? Math.floor(chars / notes) : 0} weighted_chars=${weighted} ` +
    `top_book=${top.id} top_score=${top.score}`];
}

module.exports = { createMetrics, report };
