"use strict";

const { KINDS, cloneBook, cloneNote, createBook, createNote } = require("./domain");
const { CommandError, parseIntStrict, requireArg, validateId, validateWord, within } = require("./lexer");

const BOOK_FIELDS = ["title", "author", "topic", "pages"];
const NOTE_FIELDS = ["text", "chapter", "kind", "weight"];

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new CommandError("ARG");
  }
}

function intersects(args, fields) {
  return fields.some((field) => args[field] !== undefined);
}

function createOperations(registry, journal) {
  function reserve() {
    if (journal.full()) throw new CommandError("RANGE");
  }

  function register(args) {
    rejectUnknown(args, ["id", "title", "author", "pages", "topic"]);
    const book = createBook(args);
    if (registry.findBook(book.id) !== null) throw new CommandError("EXISTS");
    reserve();
    journal.record("book_add", book, null);
    registry.addBook(book);
    return [`OK REGISTER id=${book.id} pages=${book.pages}`];
  }

  function addNote(args) {
    rejectUnknown(args, ["id", "book", "chapter", "text", "kind", "weight"]);
    const bookId = validateId(requireArg(args, "book"), "B");
    const book = registry.findBook(bookId);
    if (book === null) throw new CommandError("NO_BOOK");
    const note = createNote(args, book);
    if (registry.findNote(note.id) !== null) throw new CommandError("EXISTS");
    reserve();
    journal.record("note_add", null, note);
    registry.addNote(note);
    return [`OK NOTE id=${note.id} book=${note.book} chapter=${note.chapter} chars=${note.text.length} weight=${note.weight}`];
  }

  function updateBook(bookId, args) {
    rejectUnknown(args, ["id", ...BOOK_FIELDS]);
    if (intersects(args, NOTE_FIELDS)) throw new CommandError("ARG");
    if (!intersects(args, BOOK_FIELDS)) throw new CommandError("ARG");
    const old = registry.findBook(bookId);
    if (old === null) throw new CommandError("NOT_FOUND");
    const next = cloneBook(old);
    if (args.title !== undefined) next.title = validateWord(args, "title");
    if (args.author !== undefined) next.author = validateWord(args, "author");
    if (args.topic !== undefined) next.topic = validateWord(args, "topic", null, 32);
    if (args.pages !== undefined) next.pages = within(parseIntStrict(args.pages), 1, 5000);
    if (next.pages < registry.maxChapter(bookId)) throw new CommandError("RANGE");
    reserve();
    journal.record("book_update", old, null);
    registry.replaceBook(next);
    return [`OK UPDATE id=${bookId} kind=book`];
  }

  function updateNote(noteId, args) {
    rejectUnknown(args, ["id", ...NOTE_FIELDS]);
    if (intersects(args, BOOK_FIELDS)) throw new CommandError("ARG");
    if (!intersects(args, NOTE_FIELDS)) throw new CommandError("ARG");
    const old = registry.findNote(noteId);
    if (old === null) throw new CommandError("NOT_FOUND");
    const book = registry.findBook(old.book);
    const next = cloneNote(old);
    if (args.text !== undefined) next.text = validateWord(args, "text", null, 120);
    if (args.chapter !== undefined) next.chapter = within(parseIntStrict(args.chapter), 1, book.pages);
    if (args.kind !== undefined) {
      next.kind = args.kind.toLowerCase();
      if (!KINDS.includes(next.kind)) throw new CommandError("ARG");
    }
    if (args.weight !== undefined) next.weight = within(parseIntStrict(args.weight), 1, 5);
    reserve();
    journal.record("note_update", null, old);
    registry.replaceNote(next);
    return [`OK UPDATE id=${noteId} kind=note`];
  }

  function update(args) {
    const rawId = requireArg(args, "id");
    if (rawId.startsWith("B")) return updateBook(validateId(rawId, "B"), args);
    if (rawId.startsWith("N")) return updateNote(validateId(rawId, "N"), args);
    throw new CommandError("ARG");
  }

  function removeBook(bookId) {
    const book = registry.findBook(bookId);
    if (book === null) throw new CommandError("NOT_FOUND");
    if (registry.notesFor(bookId).length > 0) throw new CommandError("HAS_NOTES");
    reserve();
    journal.record("book_remove", book, null);
    registry.dropBook(bookId);
    return [`OK REMOVE id=${bookId} kind=book`];
  }

  function removeNote(noteId) {
    const note = registry.findNote(noteId);
    if (note === null) throw new CommandError("NOT_FOUND");
    reserve();
    journal.record("note_remove", null, note);
    registry.dropNote(noteId);
    return [`OK REMOVE id=${noteId} kind=note`];
  }

  function remove(args) {
    rejectUnknown(args, ["id"]);
    const rawId = requireArg(args, "id");
    if (rawId.startsWith("B")) return removeBook(validateId(rawId, "B"));
    if (rawId.startsWith("N")) return removeNote(validateId(rawId, "N"));
    throw new CommandError("ARG");
  }

  function rollback(args) {
    rejectUnknown(args, ["steps"]);
    const steps = within(parseIntStrict(args.steps === undefined ? "1" : args.steps), 1, 100);
    const depth = journal.depth();
    if (depth === 0) throw new CommandError("EMPTY_JOURNAL");
    if (steps > depth) throw new CommandError("RANGE");
    journal.replay(registry, steps);
    const counts = registry.counts();
    return [`OK ROLLBACK steps=${steps} depth=${journal.depth()} books=${counts.books} notes=${counts.notes}`];
  }

  return { registry, journal, register, addNote, update, remove, rollback };
}

module.exports = { createOperations };
