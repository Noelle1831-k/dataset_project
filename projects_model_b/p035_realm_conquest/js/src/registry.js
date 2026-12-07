"use strict";
const { ACTIVE, HOME, DESTROYED } = require("./domain");

function createRegistry() {
  const realms = [];
  const armies = [];

  function cloneRealms(source) {
    return source.map((realm) => Object.assign({}, realm));
  }

  function cloneArmies(source) {
    return source.map((army) => Object.assign({}, army));
  }

  return {
    realms,
    armies,
    addRealm(realm) {
      realms.push(realm);
    },
    addArmy(army) {
      armies.push(army);
    },
    findRealm(name) {
      return realms.find((realm) => realm.name === name);
    },
    findArmy(ident) {
      return armies.find((army) => army.ident === ident);
    },
    countRealmArmies(realmName) {
      return armies.filter((army) => army.realm === realmName).length;
    },
    livingTroops(realmName) {
      let total = 0;
      for (const army of armies) {
        if (army.realm === realmName && army.status === HOME) {
          total += army.troops;
        }
      }
      return total;
    },
    activeArmies() {
      return armies.filter((army) => army.status !== DESTROYED);
    },
    activeRealms() {
      return realms.filter((realm) => realm.status === ACTIVE);
    },
    snapshot() {
      return { realms: cloneRealms(realms), armies: cloneArmies(armies) };
    },
    restore(state) {
      realms.splice(0, realms.length, ...cloneRealms(state.realms));
      armies.splice(0, armies.length, ...cloneArmies(state.armies));
    },
  };
}

module.exports = { createRegistry };
