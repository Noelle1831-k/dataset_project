"""Indexed repositories for presets and images."""


class Repository:
    """Dictionary-backed entity registry with computed aggregate counters."""

    def __init__(self):
        self.filters = {}
        self.images = {}

    def get_filter(self, filter_id):
        return self.filters.get(filter_id)

    def get_image(self, image_id):
        return self.images.get(image_id)

    def put_filter(self, preset):
        self.filters[preset.filter_id] = preset

    def put_image(self, image):
        self.images[image.image_id] = image

    def drop_filter(self, filter_id):
        if filter_id in self.filters:
            del self.filters[filter_id]
            return True
        return False

    def drop_image(self, image_id):
        if image_id in self.images:
            del self.images[image_id]
            return True
        return False

    def filter_count(self):
        return len(self.filters)

    def image_count(self):
        return len(self.images)

    def usage(self, filter_id):
        """Count live layers across all images referencing one preset."""
        total = 0
        for image in self.images.values():
            for layer in image.layers:
                if layer.filter_id == filter_id:
                    total += 1
        return total

    def total_layers(self):
        return sum(len(image.layers) for image in self.images.values())

    def category_counts(self):
        result = {}
        for preset in self.filters.values():
            result[preset.category] = result.get(preset.category, 0) + 1
        return result
