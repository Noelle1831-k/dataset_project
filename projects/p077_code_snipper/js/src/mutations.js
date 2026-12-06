"use strict";

const { decodeBody, parseTags, validLang, validTitle } = require("./parser");
const { Snippet } = require("./store");

const FIELDS = ["lang", "tags", "title", "body"];

function addSnippet(store, history, id, lang, tagsText, title, bodyText) {
  if (store.has(id)) {
    return { payload: null, err: "DUP_ID" };
  }
  if (store.isFull()) {
    return { payload: null, err: "FULL" };
  }
  const tags = parseTags(tagsText);
  if (tags === null) {
    return { payload: null, err: "TAGS" };
  }
  if (!validTitle(title)) {
    return { payload: null, err: "TITLE" };
  }
  const lines = decodeBody(bodyText);
  if (lines === null) {
    return { payload: null, err: "BODY" };
  }
  const snippet = new Snippet(id, lang, tags, lines, title);
  store.put(snippet);
  history.recordAdd(id);
  return { payload: { id: id, lines: snippet.lineCount() }, err: null };
}

function updateSnippet(store, history, id, field, value) {
  const snippet = store.get(id);
  if (snippet === null) {
    return { payload: null, err: "NO_ID" };
  }
  if (FIELDS.indexOf(field) < 0) {
    return { payload: null, err: "FIELD" };
  }
  const before = snippet.snapshot();
  const oldLang = snippet.lang;
  if (field === "lang") {
    if (!validLang(value)) {
      return { payload: null, err: "LANG" };
    }
    snippet.lang = value;
    store.reindex(snippet, oldLang);
  } else if (field === "tags") {
    const tags = parseTags(value);
    if (tags === null) {
      return { payload: null, err: "TAGS" };
    }
    snippet.tags = tags;
  } else if (field === "title") {
    if (!validTitle(value)) {
      return { payload: null, err: "TITLE" };
    }
    snippet.title = value;
  } else {
    const lines = decodeBody(value);
    if (lines === null) {
      return { payload: null, err: "BODY" };
    }
    snippet.body = lines;
  }
  snippet.revs = before.revs + 1;
  history.recordUpdate(id, before);
  return { payload: { id: id, field: field }, err: null };
}

function deleteSnippet(store, history, id) {
  const snippet = store.get(id);
  if (snippet === null) {
    return { payload: null, err: "NO_ID" };
  }
  const before = snippet.snapshot();
  store.remove(id);
  history.recordDelete(id, before);
  return { payload: { id: id }, err: null };
}

module.exports = {
  addSnippet: addSnippet,
  updateSnippet: updateSnippet,
  deleteSnippet: deleteSnippet,
};
