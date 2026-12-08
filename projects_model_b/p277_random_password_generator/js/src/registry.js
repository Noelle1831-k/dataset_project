"use strict";

function createRegistry() {
  const items = new Map();
  let revision = 0;

  return {
    exists(rid) {
      return items.has(rid);
    },
    get(rid) {
      return items.get(rid);
    },
    put(recipe) {
      items.set(recipe.rid, recipe);
    },
    add(recipe) {
      if (items.has(recipe.rid)) throw new Error("duplicate recipe");
      items.set(recipe.rid, recipe);
    },
    remove(rid) {
      if (!items.has(rid)) return false;
      items.delete(rid);
      return true;
    },
    removeAny(rid) {
      items.delete(rid);
    },
    allRecipes() {
      const result = Array.from(items.values());
      result.sort((left, right) => (left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0));
      return result;
    },
    size() {
      return items.size;
    },
    generatedCount() {
      let total = 0;
      for (const recipe of items.values()) if (recipe.generated) total += 1;
      return total;
    },
    totalVersion() {
      let total = 0;
      for (const recipe of items.values()) total += recipe.version;
      return total;
    },
    getRevision() {
      return revision;
    },
    setRevision(value) {
      revision = value;
    },
  };
}

module.exports = { createRegistry };
