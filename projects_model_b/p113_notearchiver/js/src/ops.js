"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const MUTATION_LIMIT = 1000;

function createEngine(registry, journal) {
  function known(request, allowed) {
    for (let i = 0; i < request.keys.length; i += 1) {
      if (allowed.indexOf(request.keys[i]) < 0) {
        return false;
      }
    }
    return true;
  }

  function register(request) {
    if (!known(request, ["id", "book", "title", "words", "tags"])) {
      return ["ERR KEY"];
    }
    const nid = lexer.decodeIdent(request.pairs.id);
    const book = lexer.decodeIdent(request.pairs.book);
    const title = lexer.decodeIdent(request.pairs.title);
    const words = lexer.decodeInt(request.pairs.words, 0, lexer.MAX_WORDS);
    if (nid === null || book === null || title === null || words === null) {
      return ["ERR ARG"];
    }
    let tags = [];
    if (request.pairs.tags !== undefined) {
      tags = lexer.decodeTags(request.pairs.tags);
      if (tags === null) {
        return ["ERR ARG"];
      }
    }
    if (registry.has(nid)) {
      return ["ERR DUP"];
    }
    const note = domain.buildNote(nid, book, title, words, tags);
    registry.add(note);
    journal.record(null, note);
    return ["OK REGISTER id=" + nid + " rev=" + note.rev];
  }

  function update(request) {
    if (!known(request, ["id", "book", "title", "words", "tags", "tag"])) {
      return ["ERR KEY"];
    }
    const nid = lexer.decodeIdent(request.pairs.id);
    if (nid === null) {
      return ["ERR ARG"];
    }
    const note = registry.get(nid);
    if (note === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const fields = request.keys.filter((key) => key !== "id");
    if (fields.length === 0) {
      return ["ERR ARG"];
    }
    let book = note.book;
    if (request.pairs.book !== undefined) {
      book = lexer.decodeIdent(request.pairs.book);
    }
    let title = note.title;
    if (request.pairs.title !== undefined) {
      title = lexer.decodeIdent(request.pairs.title);
    }
    let words = note.words;
    if (request.pairs.words !== undefined) {
      words = lexer.decodeInt(request.pairs.words, 0, lexer.MAX_WORDS);
    }
    let tags = note.tags.slice();
    if (request.pairs.tags !== undefined) {
      tags = lexer.decodeTags(request.pairs.tags);
    }
    if (request.pairs.tag !== undefined) {
      const extra = lexer.decodeTags(request.pairs.tag);
      if (extra === null) {
        return ["ERR ARG"];
      }
      extra.forEach((item) => {
        if (tags.indexOf(item) < 0) {
          tags.push(item);
        }
      });
    }
    if (book === null || title === null || words === null || tags === null) {
      return ["ERR ARG"];
    }
    if (tags.length > 8) {
      return ["ERR ARG"];
    }
    const before = domain.cloneNote(note);
    note.book = book;
    note.title = title;
    note.words = words;
    note.tags = tags;
    note.rev += 1;
    journal.record(before, note);
    return ["OK UPDATE id=" + nid + " rev=" + note.rev];
  }

  function transition(request, target, verb) {
    if (!known(request, ["id"])) {
      return ["ERR KEY"];
    }
    const nid = lexer.decodeIdent(request.pairs.id);
    if (nid === null) {
      return ["ERR ARG"];
    }
    const note = registry.get(nid);
    if (note === undefined) {
      return ["ERR NOT_FOUND"];
    }
    if (note.status === target) {
      return ["ERR STATE"];
    }
    const before = domain.cloneNote(note);
    note.status = target;
    note.rev += 1;
    journal.record(before, note);
    return ["OK " + verb + " id=" + nid + " status=" + target + " rev=" + note.rev];
  }

  function archive(request) {
    return transition(request, domain.ARCHIVED, "ARCHIVE");
  }

  function restore(request) {
    return transition(request, domain.ACTIVE, "RESTORE");
  }

  function rollback(request) {
    if (!known(request, ["n"])) {
      return ["ERR KEY"];
    }
    const count = lexer.decodeInt(request.pairs.n, 1, MUTATION_LIMIT);
    if (count === null) {
      return ["ERR ARG"];
    }
    const undone = journal.undo(count, registry);
    if (undone === 0) {
      return ["ERR EMPTY"];
    }
    return ["OK ROLLBACK undone=" + undone + " live=" + registry.size()];
  }

  return { register, update, archive, restore, rollback };
}

module.exports = { MUTATION_LIMIT, createEngine };
