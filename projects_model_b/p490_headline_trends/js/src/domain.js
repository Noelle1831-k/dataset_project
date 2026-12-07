"use strict";

const CATEGORIES = ["politics", "business", "tech", "sports", "science", "culture"];
const SENT_MIN = -100;
const SENT_MAX = 100;
const READS_MAX = 1000000;
const SHARES_MAX = 1000000;
const STATE_ACTIVE = "active";

function computeHeat(article) {
  const engagement = article.reads + 3 * article.shares;
  const bias = 10000 + 50 * article.sent;
  return Math.floor((engagement * bias) / 10000);
}

function createArticle(hid, cat, sent, reads, shares) {
  return { hid, cat, sent, reads, shares, state: STATE_ACTIVE };
}

function snapshotOf(article) {
  return {
    hid: article.hid,
    cat: article.cat,
    sent: article.sent,
    reads: article.reads,
    shares: article.shares,
    state: article.state
  };
}

function restoreFrom(article, snap) {
  article.cat = snap.cat;
  article.sent = snap.sent;
  article.reads = snap.reads;
  article.shares = snap.shares;
  article.state = snap.state;
}

function formatRow(article) {
  const heat = computeHeat(article);
  return [article.hid, article.cat, String(article.sent), String(article.reads),
    String(article.shares), String(heat)].join(" ");
}

function isValidId(hid) {
  if (typeof hid !== "string") return false;
  if (hid.length < 2 || hid.length > 24) return false;
  const first = hid.charCodeAt(0);
  const firstOk = (first >= 48 && first <= 57) || (first >= 65 && first <= 90)
    || (first >= 97 && first <= 122);
  if (!firstOk) return false;
  for (let i = 0; i < hid.length; i += 1) {
    const code = hid.charCodeAt(i);
    const alnum = (code >= 48 && code <= 57) || (code >= 65 && code <= 90)
      || (code >= 97 && code <= 122);
    if (!alnum && code !== 45 && code !== 95) return false;
  }
  return true;
}

function isValidBounds(sent, reads, shares) {
  if (sent < SENT_MIN || sent > SENT_MAX) return false;
  if (reads < 0 || reads > READS_MAX) return false;
  if (shares < 0 || shares > SHARES_MAX) return false;
  return true;
}

function buildArticle(hid, cat, sent, reads, shares) {
  if (!isValidId(hid)) return { article: null, error: "BAD_ARG" };
  if (CATEGORIES.indexOf(cat) < 0) return { article: null, error: "BAD_ARG" };
  if (!isValidBounds(sent, reads, shares)) return { article: null, error: "BAD_ARG" };
  return { article: createArticle(hid, cat, sent, reads, shares), error: null };
}

module.exports = {
  CATEGORIES,
  SENT_MIN,
  SENT_MAX,
  READS_MAX,
  SHARES_MAX,
  STATE_ACTIVE,
  computeHeat,
  createArticle,
  snapshotOf,
  restoreFrom,
  formatRow,
  isValidId,
  isValidBounds,
  buildArticle
};
