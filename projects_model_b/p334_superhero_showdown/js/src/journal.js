"use strict";

const domain = require("./domain");

function createJournal(capacity) {
  const limit = capacity === undefined ? domain.JOURNAL_CAP : capacity;
  const records = [];
  const damages = [];

  function full() {
    return records.length >= limit;
  }

  function size() {
    return records.length;
  }

  function record(hid, vid, energyBefore, hpBefore, damage) {
    records.push({
      hid: hid,
      vid: vid,
      energyBefore: energyBefore,
      hpBefore: hpBefore,
      damage: damage,
    });
    damages.push(damage);
  }

  function rollback(count, registry) {
    if (count <= 0 || count > records.length) return null;
    let undone = 0;
    while (undone < count) {
      const entry = records.pop();
      damages.pop();
      const hero = registry.getHero(entry.hid);
      if (hero !== undefined) {
        hero.energy = entry.energyBefore;
        hero.strikes -= 1;
        hero.totalDamage -= entry.damage;
      }
      const villain = registry.getVillain(entry.vid);
      if (villain !== undefined) {
        villain.hp = entry.hpBefore;
        villain.strikes -= 1;
        villain.totalDamage -= entry.damage;
      }
      undone += 1;
    }
    return undone;
  }

  return {
    full: full,
    size: size,
    record: record,
    rollback: rollback,
    damages: damages,
  };
}

module.exports = { createJournal: createJournal };
