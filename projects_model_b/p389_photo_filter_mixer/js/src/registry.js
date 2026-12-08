"use strict";

function createRegistry() {
  const filters = Object.create(null);
  const images = Object.create(null);

  function getFilter(filterId) {
    return filters[filterId];
  }

  function getImage(imageId) {
    return images[imageId];
  }

  function putFilter(preset) {
    filters[preset.filterId] = preset;
  }

  function putImage(image) {
    images[image.imageId] = image;
  }

  function dropFilter(filterId) {
    if (filters[filterId] !== undefined) {
      delete filters[filterId];
      return true;
    }
    return false;
  }

  function dropImage(imageId) {
    if (images[imageId] !== undefined) {
      delete images[imageId];
      return true;
    }
    return false;
  }

  function filterValues() {
    return Object.keys(filters).map((key) => filters[key]);
  }

  function filterMap() {
    return filters;
  }

  function imageValues() {
    return Object.keys(images).map((key) => images[key]);
  }

  function filterCount() {
    return Object.keys(filters).length;
  }

  function imageCount() {
    return Object.keys(images).length;
  }

  function usage(filterId) {
    let total = 0;
    imageValues().forEach((image) => {
      image.layers.forEach((layer) => {
        if (layer.filterId === filterId) {
          total += 1;
        }
      });
    });
    return total;
  }

  function totalLayers() {
    return imageValues().reduce((total, image) => total + image.layers.length, 0);
  }

  function categoryCounts() {
    const result = Object.create(null);
    filterValues().forEach((preset) => {
      result[preset.category] = (result[preset.category] || 0) + 1;
    });
    return result;
  }

  return {
    getFilter,
    getImage,
    putFilter,
    putImage,
    dropFilter,
    dropImage,
    filterValues,
    filterMap,
    imageValues,
    filterCount,
    imageCount,
    usage,
    totalLayers,
    categoryCounts,
  };
}

module.exports = { createRegistry };
