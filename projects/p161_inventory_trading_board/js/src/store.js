"use strict";

class Player {
  constructor(pid, gold) {
    this.pid = pid;
    this.gold = gold;
    this.revenue = 0;
    this.spent = 0;
    this.trades = 0;
    this.ratingSum = 0;
    this.ratingCount = 0;
  }

  avgX100() {
    if (this.ratingCount === 0) {
      return 0;
    }
    return Math.floor((this.ratingSum * 100) / this.ratingCount);
  }

  clone() {
    const copy = new Player(this.pid, this.gold);
    copy.revenue = this.revenue;
    copy.spent = this.spent;
    copy.trades = this.trades;
    copy.ratingSum = this.ratingSum;
    copy.ratingCount = this.ratingCount;
    return copy;
  }
}

class Listing {
  constructor(itemId, owner, name, category, price, qty) {
    this.itemId = itemId;
    this.owner = owner;
    this.name = name;
    this.category = category;
    this.price = price;
    this.qty = qty;
  }

  active() {
    return this.qty > 0;
  }

  clone() {
    return new Listing(this.itemId, this.owner, this.name,
      this.category, this.price, this.qty);
  }
}

class Board {
  constructor(startGold = 1000) {
    this.startGold = startGold;
    this.players = new Map();
    this.listings = new Map();
    this.nextTrade = 1;
    this.tradeCount = 0;
    this.volume = 0;
  }

  reset(startGold) {
    this.startGold = startGold;
    this.players = new Map();
    this.listings = new Map();
    this.nextTrade = 1;
    this.tradeCount = 0;
    this.volume = 0;
  }

  ensurePlayer(pid) {
    let player = this.players.get(pid);
    if (player === undefined) {
      player = new Player(pid, this.startGold);
      this.players.set(pid, player);
    }
    return player;
  }

  getListing(itemId) {
    return this.listings.get(itemId);
  }

  addListing(listing) {
    this.listings.set(listing.itemId, listing);
  }

  removeListing(itemId) {
    return this.listings.delete(itemId);
  }

  activeListings() {
    const result = [];
    for (const listing of this.listings.values()) {
      if (listing.active()) {
        result.push(listing);
      }
    }
    return result;
  }

  snapshot() {
    const players = new Map();
    for (const [pid, player] of this.players.entries()) {
      players.set(pid, player.clone());
    }
    const listings = new Map();
    for (const [itemId, listing] of this.listings.entries()) {
      listings.set(itemId, listing.clone());
    }
    return {
      players,
      listings,
      nextTrade: this.nextTrade,
      tradeCount: this.tradeCount,
      volume: this.volume,
    };
  }

  restore(snap) {
    this.players = new Map();
    for (const [pid, player] of snap.players.entries()) {
      this.players.set(pid, player.clone());
    }
    this.listings = new Map();
    for (const [itemId, listing] of snap.listings.entries()) {
      this.listings.set(itemId, listing.clone());
    }
    this.nextTrade = snap.nextTrade;
    this.tradeCount = snap.tradeCount;
    this.volume = snap.volume;
  }
}

module.exports = { Player, Listing, Board };
