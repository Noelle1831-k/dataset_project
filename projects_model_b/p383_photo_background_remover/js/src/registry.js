// Indexed photo repository with insertion order and aggregate helpers.

function createRegistry() {
  const photos = [];
  const index = new Map();

  function add(photo) {
    if (index.has(photo.pid)) {
      return false;
    }
    index.set(photo.pid, photos.length);
    photos.push(photo);
    return true;
  }

  function find(pid) {
    if (pid === null || pid === undefined || !index.has(pid)) {
      return undefined;
    }
    return photos[index.get(pid)];
  }

  function all() {
    return photos.slice();
  }

  function ids() {
    return Array.from(index.keys()).sort();
  }

  function count() {
    return photos.length;
  }

  return { add, find, all, ids, count };
}

module.exports = { createRegistry };
