"use strict";

const domain = require("./domain");
const lex = require("./lexer");

function evaluateStats(books, notes) {
  const values = notes.map((note) => note.words).sort((left, right) => left - right);
  const count = values.length;
  const total = values.reduce((accumulator, value) => accumulator + value, 0);
  const mean = count === 0 ? 0 : Math.floor(total / count);
  const median = count === 0 ? 0 : values[Math.floor((count - 1) / 2)];
  const rank = count === 0 ? 0 : Math.floor((9 * count + 9) / 10);
  const p90 = count === 0 ? 0 : values[rank - 1];
  const subjects = new Map();
  notes.forEach((note) => {
    const book = books.get(note.book);
    const subject = book === undefined ? "-" : book.subject;
    subjects.set(subject, (subjects.get(subject) || 0) + note.words);
  });
  let topSubject = "-";
  let bestWords = -1;
  subjects.forEach((words, subject) => {
    if (words > bestWords || (words === bestWords && subject < topSubject)) {
      bestWords = words;
      topSubject = subject;
    }
  });
  let topNid = "-";
  let bestScore = -1;
  notes.forEach((note) => {
    const score = domain.noteScore(note);
    if (score > bestScore || (score === bestScore && (topNid === "-" || note.nid < topNid))) {
      bestScore = score;
      topNid = note.nid;
    }
  });
  return { count, total, mean, median, p90, topSubject, topNid };
}

function queryStats(repo, args) {
  lex.allowKeys(args, ["mode", "book"]);
  const raw = args.book === undefined ? "*" : args.book;
  let notes;
  let bookCount;
  if (raw === "*") {
    notes = Array.from(repo.notes.values());
    bookCount = repo.bookCount();
  } else {
    const book = lex.asToken(args, "book", "*");
    if (repo.findBook(book) === undefined) throw lex.inputFault("NOT_FOUND");
    notes = Array.from(repo.notes.values()).filter((note) => note.book === book);
    bookCount = 1;
  }
  const stats = evaluateStats(repo.books, notes);
  return [`STATS notes=${stats.count} books=${bookCount} words_total=${stats.total} ` +
    `mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
    `top_subject=${stats.topSubject} top_nid=${stats.topNid}`];
}

module.exports = { evaluateStats, queryStats };
