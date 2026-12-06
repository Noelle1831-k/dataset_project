"use strict";

class Store {
  constructor() {
    this.restaurants = [];
    this.dishes = [];
    this.users = [];
    this.orders = [];
    this.ordersPlaced = 0;
    this.ordersCancelled = 0;
  }

  find(bucket, key, value) {
    for (const item of bucket) {
      if (item[key] === value) {
        return item;
      }
    }
    return null;
  }

  restaurant(rid) {
    return this.find(this.restaurants, "rid", rid);
  }

  dish(did) {
    return this.find(this.dishes, "did", did);
  }

  user(uid) {
    return this.find(this.users, "uid", uid);
  }

  order(oid) {
    return this.find(this.orders, "oid", oid);
  }

  activeAt(rid) {
    let count = 0;
    for (const record of this.orders) {
      if (record.rid === rid) {
        count += 1;
      }
    }
    return count;
  }

  ordersOfDish(did) {
    const hits = [];
    for (const record of this.orders) {
      if (record.did === did) {
        hits.push(record);
      }
    }
    return hits;
  }

  ordersOfUser(uid) {
    const hits = [];
    for (const record of this.orders) {
      if (record.uid === uid) {
        hits.push(record);
      }
    }
    return hits;
  }

  dropOrder(oid) {
    const kept = [];
    let removed = null;
    for (const record of this.orders) {
      if (record.oid === oid && removed === null) {
        removed = record;
        continue;
      }
      kept.push(record);
    }
    this.orders = kept;
    return removed;
  }

  totals() {
    let revenue = 0;
    for (const record of this.orders) {
      revenue += record.total;
    }
    return revenue;
  }
}

module.exports = { Store };
