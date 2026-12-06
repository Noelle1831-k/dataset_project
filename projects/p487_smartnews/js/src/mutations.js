"use strict";
const parser = require("./parser");
const st = require("./store");

function cmdAdd(catalog, args) {
  if (args.length !== 5) {
    return "ERR ARGS ADD";
  }
  const [aid, topic, qualityText, freshText, author] = args;
  if (!parser.isIdentifier(aid) || !parser.isIdentifier(topic)) {
    return "ERR ARG ADD";
  }
  if (!parser.isIdentifier(author)) {
    return "ERR ARG ADD";
  }
  const quality = parser.parseInteger(qualityText);
  if (quality === null) {
    return "ERR ARG ADD";
  }
  if (quality < 0 || quality > 10000) {
    return "ERR RANGE quality";
  }
  const fresh = parser.parseInteger(freshText);
  if (fresh === null) {
    return "ERR ARG ADD";
  }
  if (fresh < 0 || fresh > 10000) {
    return "ERR RANGE freshness";
  }
  if (st.findArticle(catalog, aid) !== null) {
    return "ERR DUP " + aid;
  }
  if (st.articleCount(catalog) >= st.MAX_ARTICLES) {
    return "ERR CAP articles";
  }
  catalog.articles.set(aid, {
    id: aid,
    topic,
    quality,
    freshness: fresh,
    author,
    reads: 0,
  });
  return "OK ADD " + aid;
}

function cmdDel(catalog, args) {
  if (args.length !== 1) {
    return "ERR ARGS DEL";
  }
  const aid = args[0];
  if (!parser.isIdentifier(aid)) {
    return "ERR ARG DEL";
  }
  if (st.findArticle(catalog, aid) === null) {
    return "ERR NOENT " + aid;
  }
  catalog.articles.delete(aid);
  return "OK DEL " + aid;
}

function cmdPref(catalog, args) {
  if (args.length !== 3) {
    return "ERR ARGS PREF";
  }
  const [user, topic, weightText] = args;
  if (!parser.isIdentifier(user) || !parser.isIdentifier(topic)) {
    return "ERR ARG PREF";
  }
  const weight = parser.parseInteger(weightText);
  if (weight === null) {
    return "ERR ARG PREF";
  }
  if (weight < 0 || weight > 10000) {
    return "ERR RANGE weight";
  }
  if (st.findPref(catalog, user, topic) === null && st.prefCount(catalog) >= st.MAX_PREFS) {
    return "ERR CAP prefs";
  }
  catalog.prefs.set(st.prefKey(user, topic), st.makePref(user, topic, weight));
  return "OK PREF " + user + " " + topic + " " + weight;
}

function cmdTouch(catalog, args) {
  if (args.length !== 1) {
    return "ERR ARGS TOUCH";
  }
  const aid = args[0];
  if (!parser.isIdentifier(aid)) {
    return "ERR ARG TOUCH";
  }
  const article = st.findArticle(catalog, aid);
  if (article === null) {
    return "ERR NOENT " + aid;
  }
  article.reads += 1;
  let fresh = article.freshness + 250;
  if (fresh > st.FRESH_CAP) {
    fresh = st.FRESH_CAP;
  }
  article.freshness = fresh;
  return "OK TOUCH " + aid + " reads=" + article.reads + " fresh=" + fresh;
}

function cmdTick(catalog, args) {
  if (args.length !== 1) {
    return "ERR ARGS TICK";
  }
  const delta = parser.parseInteger(args[0]);
  if (delta === null) {
    return "ERR ARG TICK";
  }
  if (delta < 0 || delta > parser.INT_MAX) {
    return "ERR RANGE delta";
  }
  const drop = Math.floor(delta / 100);
  catalog.articles.forEach((article) => {
    if (drop >= article.freshness) {
      article.freshness = 0;
    } else {
      article.freshness -= drop;
    }
  });
  catalog.nowMs += delta;
  return "OK TICK now=" + catalog.nowMs + " articles=" + st.articleCount(catalog);
}

module.exports = { cmdAdd, cmdDel, cmdPref, cmdTouch, cmdTick };
