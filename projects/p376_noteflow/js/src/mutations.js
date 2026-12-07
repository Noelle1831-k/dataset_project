const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function fail(code) {
  console.log(`ERR ${code}`);
}

function cmdAdd(state, args) {
  if (args.length !== 6) {
    return fail("SYNTAX");
  }
  const [noteId, title, template, color, font, priorityText] = args;
  if (!parser.validId(noteId)) {
    return fail("ID");
  }
  if (!parser.validTitle(title)) {
    return fail("TITLE");
  }
  const templateId = parser.enumIndex(template, parser.TEMPLATES);
  if (templateId < 0) {
    return fail("TEMPLATE");
  }
  const colorId = parser.enumIndex(color, parser.COLORS);
  if (colorId < 0) {
    return fail("COLOR");
  }
  const fontId = parser.enumIndex(font, parser.FONTS);
  if (fontId < 0) {
    return fail("FONT");
  }
  const priority = parser.parseIntRange(priorityText, 1, 100);
  if (priority === null) {
    return fail("PRIORITY");
  }
  if (store.hasNote(state, noteId)) {
    return fail("DUP");
  }
  const note = {
    id: noteId,
    title,
    template: templateId,
    color: colorId,
    font: fontId,
    priority,
  };
  history.record(state, { act: "ADD", id: noteId });
  store.addNoteRaw(state, note);
  console.log(`OK ADD ${noteId}`);
}

function cmdEdit(state, args) {
  if (args.length !== 3) {
    return fail("SYNTAX");
  }
  const [noteId, field, value] = args;
  if (!parser.validId(noteId)) {
    return fail("ID");
  }
  if (!store.hasNote(state, noteId)) {
    return fail("NO_NOTE");
  }
  if (!parser.FIELDS.includes(field)) {
    return fail("FIELD");
  }
  const parsed = parser.validateField(field, value);
  if (parsed.error !== null) {
    return fail(parsed.error);
  }
  const previous = store.cloneNote(store.getNote(state, noteId));
  history.record(state, { act: "EDIT", id: noteId, note: previous });
  state.notes.get(noteId)[field] = parsed.value;
  console.log(`OK EDIT ${noteId} ${field}`);
}

function cmdRemove(state, args) {
  if (args.length !== 1) {
    return fail("SYNTAX");
  }
  const noteId = args[0];
  if (!parser.validId(noteId)) {
    return fail("ID");
  }
  const note = store.getNote(state, noteId);
  if (note === undefined) {
    return fail("NO_NOTE");
  }
  history.record(state, {
    act: "REMOVE",
    id: noteId,
    note: store.cloneNote(note),
    neighbors: store.neighbors(state, noteId),
  });
  store.removeNoteRaw(state, noteId);
  console.log(`OK REMOVE ${noteId}`);
}

function cmdLink(state, args) {
  if (args.length !== 3) {
    return fail("SYNTAX");
  }
  const [first, second, modeText] = args;
  if (!parser.validId(first) || !parser.validId(second)) {
    return fail("ID");
  }
  const mode = parser.parseMode(modeText);
  if (mode === null) {
    return fail("MODE");
  }
  if (first === second) {
    return fail("SELF_LINK");
  }
  if (!store.hasNote(state, first) || !store.hasNote(state, second)) {
    return fail("NO_NOTE");
  }
  const linked = store.areLinked(state, first, second);
  if (mode === 1 && linked) {
    return fail("ALREADY_LINKED");
  }
  if (mode === 0 && !linked) {
    return fail("NOT_LINKED");
  }
  history.record(state, {
    act: "LINK", a: first, b: second, prev: linked ? 1 : 0,
  });
  store.setLinkRaw(state, first, second, mode);
  console.log(`OK LINK ${first} ${second} ${mode}`);
}

module.exports = { fail, cmdAdd, cmdEdit, cmdRemove, cmdLink };
