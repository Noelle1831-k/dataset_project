"use strict";

const domain = require("./domain");
const lex = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine(repository, log) {
  const state = {
    repo: repository || createRegistry(),
    journal: log || createJournal(),
    rev: 0,
  };

  function create(args) {
    lex.allowKeys(args, ["book", "subject", "title"]);
    const book = domain.makeBook(lex.requireArg(args, "book"),
      lex.requireArg(args, "subject"), lex.requireArg(args, "title"));
    if (state.repo.findBook(book.book) !== undefined) throw lex.inputFault("DUPLICATE");
    state.journal.record(state.repo);
    state.repo.addBook(book);
    state.rev += 1;
    return [`OK BOOK book=${book.book} subject=${book.subject} title=${book.title} rev=${state.rev}`];
  }

  function note(args) {
    lex.allowKeys(args, ["nid", "book", "kind", "words", "tags", "bookmark", "highlight"]);
    const nid = lex.asToken(args, "nid");
    const bookId = lex.asToken(args, "book");
    if (state.repo.findBook(bookId) === undefined) throw lex.inputFault("NOT_FOUND");
    if (state.repo.findNote(nid) !== undefined) throw lex.inputFault("DUPLICATE");
    const kind = args.kind;
    if (!domain.KINDS.includes(kind)) throw lex.inputFault("BAD_ARG");
    const words = lex.asInt(args, "words", null, 0, domain.MAX_WORDS);
    const tags = domain.parseTags(args.tags === undefined ? "-" : args.tags);
    const bookmark = lex.asInt(args, "bookmark", 0, 0, 1);
    const highlight = lex.asInt(args, "highlight", 0, 0, 1);
    const item = domain.makeNote(nid, bookId, kind, words, tags, bookmark, highlight);
    state.journal.record(state.repo);
    state.repo.addNote(item);
    state.rev += 1;
    return [`OK NOTE nid=${item.nid} book=${item.book} kind=${item.kind} words=${item.words} rev=${state.rev}`];
  }

  function update(args) {
    lex.allowKeys(args, ["nid", "words", "tags", "bookmark", "highlight"]);
    const nid = lex.asToken(args, "nid");
    const old = state.repo.findNote(nid);
    if (old === undefined) throw lex.inputFault("NOT_FOUND");
    const fields = ["words", "tags", "bookmark", "highlight"];
    if (!fields.some((key) => args[key] !== undefined)) throw lex.inputFault("BAD_ARG");
    const words = lex.asInt(args, "words", old.words, 0, domain.MAX_WORDS);
    const tags = args.tags === undefined ? old.tags.slice() : domain.parseTags(args.tags);
    const bookmark = lex.asInt(args, "bookmark", old.bookmark, 0, 1);
    const highlight = lex.asInt(args, "highlight", old.highlight, 0, 1);
    const item = domain.makeNote(nid, old.book, old.kind, words, tags, bookmark, highlight);
    state.journal.record(state.repo);
    state.repo.addNote(item);
    state.rev += 1;
    return [`OK UPDATE nid=${item.nid} words=${item.words} bookmark=${item.bookmark} highlight=${item.highlight} rev=${state.rev}`];
  }

  function remove(args) {
    lex.allowKeys(args, ["nid"]);
    const nid = lex.asToken(args, "nid");
    if (state.repo.findNote(nid) === undefined) throw lex.inputFault("NOT_FOUND");
    state.journal.record(state.repo);
    state.repo.removeNote(nid);
    state.rev += 1;
    return [`OK REMOVE nid=${nid} rev=${state.rev}`];
  }

  function rollback(args) {
    lex.allowKeys(args, ["steps"]);
    const steps = lex.asInt(args, "steps", null, 0, 100000);
    const reverted = state.journal.undo(state.repo, steps);
    state.rev += 1;
    return [`OK ROLLBACK reverted=${reverted} rev=${state.rev}`];
  }

  return {
    get repo() { return state.repo; },
    get rev() { return state.rev; },
    create,
    note,
    update,
    remove,
    rollback,
  };
}

module.exports = { createEngine };
