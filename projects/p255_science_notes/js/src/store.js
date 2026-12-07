function newStore() {
  return { books: {}, notes: {} };
}

function findBook(store, bookId) {
  return store.books[bookId];
}

function findNote(store, noteId) {
  return store.notes[noteId];
}

function addBook(store, bookId, subject) {
  store.books[bookId] = { id: bookId, subject: subject, count: 0 };
  return store.books[bookId];
}

function addNote(store, noteId, bookId, tag, score, text) {
  const note = { id: noteId, book: bookId, tag, score, marked: 0, text };
  store.notes[noteId] = note;
  store.books[bookId].count += 1;
  return note;
}

function removeNote(store, noteId) {
  const note = store.notes[noteId];
  delete store.notes[noteId];
  if (store.books[note.book]) {
    store.books[note.book].count -= 1;
  }
  return note;
}

function cloneStore(store) {
  return JSON.parse(JSON.stringify(store));
}

function formatNote(note) {
  return `NOTE ${note.id} ${note.book} ${note.score} ${note.tag} ${note.marked} ${note.text}`;
}

module.exports = { newStore, findBook, findNote, addBook, addNote, removeNote, cloneStore, formatNote };
