"use strict";

class Store {
  constructor() {
    this.vendors = new Map();
  }

  count() {
    return this.vendors.size;
  }

  has(id) {
    return this.vendors.has(id);
  }

  get(id) {
    return this.vendors.get(id);
  }

  put(vendor) {
    this.vendors.set(vendor.id, vendor);
  }

  remove(id) {
    return this.vendors.delete(id);
  }

  allIds() {
    const ids = Array.from(this.vendors.keys());
    ids.sort(function (left, right) {
      return left - right;
    });
    return ids;
  }

  cloneItems() {
    const items = [];
    const ids = this.allIds();
    for (let index = 0; index < ids.length; index++) {
      const source = this.vendors.get(ids[index]);
      items.push({
        id: source.id,
        name: source.name,
        tier: source.tier,
        score: source.score,
        spend: source.spend,
      });
    }
    return items;
  }

  loadItems(items) {
    this.vendors = new Map();
    for (let index = 0; index < items.length; index++) {
      const source = items[index];
      this.vendors.set(source.id, {
        id: source.id,
        name: source.name,
        tier: source.tier,
        score: source.score,
        spend: source.spend,
      });
    }
  }

  tierCount(tier) {
    let total = 0;
    const ids = this.allIds();
    for (let index = 0; index < ids.length; index++) {
      if (this.vendors.get(ids[index]).tier === tier) {
        total += 1;
      }
    }
    return total;
  }
}

module.exports = { Store };
