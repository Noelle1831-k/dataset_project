"use strict";

const history = require("./history");
const ranking = require("./ranking");
const storeMod = require("./store");

function fail(code) {
  return "ERR " + code;
}

function addArticle(store, hist, aid, topic, source, score, words, bookmarked) {
  if (store.has(aid)) {
    return fail("DUP");
  }
  const art = new storeMod.Article(aid, topic, source, score, words, bookmarked);
  store.insert(art);
  hist.push(new history.Record(history.KIND_ADD, { aid: aid }));
  return "OK ADDED " + aid;
}

function updateArticle(store, hist, aid, score, words) {
  const art = store.get(aid);
  if (art === null) {
    return fail("NOENT");
  }
  hist.push(new history.Record(history.KIND_UPDATE, {
    aid: aid,
    score: art.score,
    words: art.words,
  }));
  art.score = score;
  art.words = words;
  return "OK UPDATE " + aid + " " + ranking.relevance(store, art);
}

function deleteArticle(store, hist, aid) {
  const art = store.remove(aid);
  if (art === null) {
    return fail("NOENT");
  }
  hist.push(new history.Record(history.KIND_DEL, { article: art.clone() }));
  return "OK DEL " + aid;
}

function setBookmark(store, hist, aid, flag) {
  const art = store.get(aid);
  if (art === null) {
    return fail("NOENT");
  }
  const old = art.bookmarked;
  if (old !== flag) {
    hist.push(new history.Record(history.KIND_BOOK, { aid: aid, old: old }));
    art.bookmarked = flag;
    if (flag) {
      store.bookmarkCount += 1;
    } else {
      store.bookmarkCount -= 1;
    }
  }
  return "OK BOOK " + aid + " " + art.bookmarked;
}

function setPreference(store, hist, kind, key, weight) {
  let old = null;
  if (kind === "T") {
    old = store.setTopicWeight(key, weight);
  } else {
    old = store.setSourceWeight(key, weight);
  }
  hist.push(new history.Record(history.KIND_PREF, { kind: kind, key: key, old: old }));
  return "OK PREF " + key + " " + weight;
}

function dropPreference(store, hist, kind, key) {
  let old = null;
  if (kind === "T") {
    old = store.dropTopicWeight(key);
  } else {
    old = store.dropSourceWeight(key);
  }
  if (old === null) {
    return fail("NOENT");
  }
  hist.push(new history.Record(history.KIND_DROP, { kind: kind, key: key, old: old }));
  return "OK DROP " + key;
}

function replay(store, record) {
  const kind = record.kind;
  const data = record.payload;
  if (kind === history.KIND_ADD) {
    store.remove(data.aid);
    return true;
  }
  if (kind === history.KIND_DEL) {
    store.insert(data.article.clone());
    return true;
  }
  if (kind === history.KIND_UPDATE) {
    const art = store.get(data.aid);
    if (art === null) {
      return false;
    }
    art.score = data.score;
    art.words = data.words;
    return true;
  }
  if (kind === history.KIND_BOOK) {
    const art = store.get(data.aid);
    if (art === null) {
      return false;
    }
    if (art.bookmarked !== data.old) {
      art.bookmarked = data.old;
      if (data.old) {
        store.bookmarkCount += 1;
      } else {
        store.bookmarkCount -= 1;
      }
    }
    return true;
  }
  if (kind === history.KIND_PREF) {
    if (data.kind === "T") {
      if (data.old === null) {
        store.dropTopicWeight(data.key);
      } else {
        store.setTopicWeight(data.key, data.old);
      }
    } else if (data.old === null) {
      store.dropSourceWeight(data.key);
    } else {
      store.setSourceWeight(data.key, data.old);
    }
    return true;
  }
  if (kind === history.KIND_DROP) {
    if (data.kind === "T") {
      store.setTopicWeight(data.key, data.old);
    } else {
      store.setSourceWeight(data.key, data.old);
    }
    return true;
  }
  return false;
}

function undo(store, hist, count) {
  if (!hist.canUndo()) {
    return fail("EMPTY");
  }
  const taken = hist.take(count);
  let applied = 0;
  for (const record of taken) {
    if (replay(store, record)) {
      applied += 1;
    }
  }
  return "OK UNDO " + applied;
}

module.exports = {
  fail,
  addArticle,
  updateArticle,
  deleteArticle,
  setBookmark,
  setPreference,
  dropPreference,
  replay,
  undo,
};
