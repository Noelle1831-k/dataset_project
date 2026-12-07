"use strict";

const { ensureKeys, readInt, readWord, failure } = require("./lexer");
const { ARTICLE_FIELDS, buildArticle, buildPref, patchArticle, parseLimit, parseStatus } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { filterArticles, rankRecommendations } = require("./search");
const { formatArticle, reportLines } = require("./metrics");

function success(lines) {
  return { ok: true, lines };
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  return {
    register(fields) {
      const built = buildArticle(fields);
      if (!built.ok) return built;
      if (registry.has(built.article.id)) return failure("DUPLICATE");
      journal.capture(registry);
      registry.add(built.article);
      return success([`OK REGISTER id=${built.article.id} articles=${registry.articleCount()}`]);
    },
    update(fields) {
      const keyError = ensureKeys(fields, ARTICLE_FIELDS, ["id"]);
      if (keyError) return failure(keyError);
      const idRead = readWord(fields, "id");
      if (!idRead.ok) return idRead;
      const found = registry.get(idRead.value);
      if (!found.ok) return found;
      const patched = patchArticle(found.article, fields);
      if (!patched.ok) return patched;
      journal.capture(registry);
      registry.replace(patched.article);
      return success([`OK UPDATE id=${patched.article.id}`]);
    },
    remove(fields) {
      const keyError = ensureKeys(fields, ["id"], ["id"]);
      if (keyError) return failure(keyError);
      const idRead = readWord(fields, "id");
      if (!idRead.ok) return idRead;
      const found = registry.get(idRead.value);
      if (!found.ok) return found;
      journal.capture(registry);
      registry.remove(found.article.id);
      return success([`OK REMOVE id=${found.article.id} articles=${registry.articleCount()}`]);
    },
    pref(fields) {
      const built = buildPref(fields);
      if (!built.ok) return built;
      journal.capture(registry);
      registry.setPref(built.pref);
      return success([
        `OK PREF user=${built.pref.user} topic=${built.pref.topic} weight=${built.pref.weight}`,
      ]);
    },
    recommend(fields) {
      const keyError = ensureKeys(fields, ["user", "limit"], ["user"]);
      if (keyError) return failure(keyError);
      const userRead = readWord(fields, "user");
      if (!userRead.ok) return userRead;
      if (!registry.hasUser(userRead.value)) return failure("EMPTY");
      const limitRead = parseLimit(fields);
      if (!limitRead.ok) return limitRead;
      const ranked = rankRecommendations(
        registry.articles(), registry.prefs(), userRead.value, limitRead.value,
      );
      const lines = [`RECOMMEND count=${ranked.length}`];
      ranked.forEach((pair, index) => {
        lines.push(`RANK rank=${index + 1} id=${pair.article.id} relevance=${pair.relevance}`);
      });
      return success(lines);
    },
    filter(fields) {
      const keyError = ensureKeys(fields, ["topic", "source", "status", "min_score"], []);
      if (keyError) return failure(keyError);
      const topicRead = readWord(fields, "topic", 24, false);
      const sourceRead = readWord(fields, "source", 24, false);
      const scoreRead = readInt(fields, "min_score", 0, 100, false, 0);
      const readings = [topicRead, sourceRead, scoreRead];
      const bad = readings.find((item) => !item.ok);
      if (bad) return bad;
      let status = null;
      if ("status" in fields) {
        const statusRead = parseStatus(fields.status);
        if (!statusRead.ok) return statusRead;
        status = statusRead.value;
      }
      const rows = filterArticles(registry.articles(), {
        topic: topicRead.value,
        source: sourceRead.value,
        status,
        min_score: scoreRead.value,
      });
      const lines = [`FILTER count=${rows.length}`];
      for (const article of rows) {
        lines.push(`ITEM id=${article.id} topic=${article.topic} source=${article.source} ` +
          `score=${article.score} quality=${article.quality} ` +
          `freshness=${article.freshness} status=${article.status}`);
      }
      return success(lines);
    },
    inspect(fields) {
      const keyError = ensureKeys(fields, ["id"], ["id"]);
      if (keyError) return failure(keyError);
      const idRead = readWord(fields, "id");
      if (!idRead.ok) return idRead;
      const found = registry.get(idRead.value);
      if (!found.ok) return found;
      return success([formatArticle(found.article)]);
    },
    report(fields) {
      const keyError = ensureKeys(fields, [], []);
      if (keyError) return failure(keyError);
      return success(reportLines(registry));
    },
    rollback(fields) {
      const keyError = ensureKeys(fields, ["n"], []);
      if (keyError) return failure(keyError);
      const nRead = readInt(fields, "n", 1, 64, false, 1);
      if (!nRead.ok) return nRead;
      const replay = journal.rollback(nRead.value);
      if (!replay.ok) return replay;
      registry.restore(replay.state);
      return success([
        `OK ROLLBACK restored=${replay.restored} remaining=${journal.size()} ` +
        `articles=${registry.articleCount()} prefs=${registry.prefCount()}`,
      ]);
    },
  };
}

module.exports = { createEngine };
