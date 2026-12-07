"""Indexed in-memory story repository."""
from domain import Story


class Repository:
    """Dictionary-backed entity store with aggregate counters."""

    def __init__(self):
        self.items = {}

    def get(self, story_id):
        return self.items.get(story_id)

    def add(self, story):
        self.items[story.story_id] = story

    def remove(self, story_id):
        return self.items.pop(story_id, None)

    def restore(self, story):
        self.items[story.story_id] = story.clone()

    def active_count(self):
        return len(self.items)

    def all_stories(self):
        return sorted(self.items.values(), key=lambda item: item.story_id)

    def rated_count(self):
        total = 0
        for story in self.items.values():
            if story.rating_count > 0:
                total += 1
        return total

    def status_counts(self):
        counts = {"archived": 0, "draft": 0, "published": 0}
        for story in self.items.values():
            counts[story.status] += 1
        return counts
