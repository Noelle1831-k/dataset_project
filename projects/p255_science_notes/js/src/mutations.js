const { scoreArg, textArg, validKey } = require("./parser");
const { addBook, addNote, findBook, findNote, removeNote } = require("./store");

function createBook(store, args) {
  if (args.length !== 2) {
    return "ERR BAD_ARGS";
  }
  const [bookId, subject] = args;
  if (!validKey(bookId) || !validKey(subject)) {
    return "ERR BAD_KEY";
  }
  if (findBook(store, bookId) !== undefined) {
    return "ERR DUP_BOOK";
  }
  addBook(store, bookId, subject);
  return "OK BOOK " + bookId;
}

function createNote(store, args) {
  if (args.length < 5) {
    return "ERR BAD_ARGS";
  }
  const noteId = args[0];
  const bookId = args[1];
  const tag = args[2];
  if (!validKey(noteId) || !validKey(bookId) || !validKey(tag)) {
    return "ERR BAD_KEY";
  }
  const parsed = scoreArg(args[3]);
  if (parsed.error !== null) {
    return parsed.error;
  }
  if (findBook(store, bookId) === undefined) {
    return "ERR NO_BOOK";
  }
  if (findNote(store, noteId) !== undefined) {
    return "ERR DUP_NOTE";
  }
  addNote(store, noteId, bookId, tag, parsed.value, textArg(args, 4));
  return "OK ADD " + noteId;
}

function updateNote(store, args) {
  if (args.length < 4) {
    return "ERR BAD_ARGS";
  }
  const note = findNote(store, args[0]);
  if (note === undefined) {
    return "ERR NO_NOTE";
  }
  if (!validKey(args[2])) {
    return "ERR BAD_KEY";
  }
  const parsed = scoreArg(args[1]);
  if (parsed.error !== null) {
    return parsed.error;
  }
  note.score = parsed.value;
  note.tag = args[2];
  note.text = textArg(args, 3);
  return "OK UPD " + note.id;
}

function deleteNote(store, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  if (findNote(store, args[0]) === undefined) {
    return "ERR NO_NOTE";
  }
  removeNote(store, args[0]);
  return "OK DEL " + args[0];
}

function toggleMark(store, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  const note = findNote(store, args[0]);
  if (note === undefined) {
    return "ERR NO_NOTE";
  }
  note.marked = 1 - note.marked;
  return `OK MARK ${note.id} ${note.marked}`;
}

module.exports = { createBook, createNote, updateNote, deleteNote, toggleMark };
