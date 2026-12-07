"use strict";

const { CommandError, parseIntStrict, requireArg, validateId, validateWord, within } = require("./lexer");
const KINDS = ["note", "highlight"];

function cloneBook(book) {
  return book === null || book === undefined ? null : { ...book };
}

function cloneNote(note) {
  return note === null || note === undefined ? null : { ...note };
}

function createBook(args) {
  const id = validateId(requireArg(args, "id"), "B");
  const title = validateWord(args, "title");
  const author = validateWord(args, "author");
  const topic = validateWord(args, "topic", "general", 32);
  const pages = within(parseIntStrict(requireArg(args, "pages")), 1, 5000);
  return { id, title, author, topic, pages };
}

function createNote(args, book) {
  const id = validateId(requireArg(args, "id"), "N");
  const chapter = within(parseIntStrict(requireArg(args, "chapter")), 1, book.pages);
  const text = validateWord(args, "text", null, 120);
  const kind = (args.kind === undefined ? "note" : args.kind).toLowerCase();
  if (!KINDS.includes(kind)) throw new CommandError("ARG");
  const weight = within(parseIntStrict(args.weight === undefined ? "3" : args.weight), 1, 5);
  return { id, book: book.id, chapter, kind, text, weight };
}

function noteChars(note) {
  return note.text.length;
}

function noteScore(note) {
  return note.weight * note.text.length;
}

module.exports = { KINDS, cloneBook, cloneNote, createBook, createNote, noteChars, noteScore };
