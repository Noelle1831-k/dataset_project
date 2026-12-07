"""Indexed in-memory asset and clip repository."""
import copy
from domain import (MAX_ASSETS, MAX_CLIPS, DomainError, build_clip)


class Registry:
    """Owns the current timeline and its generated clip identifier counter."""

    def __init__(self):
        self.assets = {}
        self.clips = {}
        self.order = []
        self.next_clip = 1

    def clone(self):
        """Return an independent deep copy suitable for a journal snapshot."""
        other = Registry()
        other.assets = copy.deepcopy(self.assets)
        other.clips = copy.deepcopy(self.clips)
        other.order = list(self.order)
        other.next_clip = self.next_clip
        return other

    def asset_count(self):
        return len(self.assets)

    def clip_count(self):
        return len(self.clips)

    def add_asset(self, asset):
        """Insert a unique asset or raise the matching domain error."""
        if asset.ident in self.assets:
            raise DomainError("EXISTS")
        if len(self.assets) >= MAX_ASSETS:
            raise DomainError("FULL")
        self.assets[asset.ident] = asset

    def get_asset(self, ident):
        asset = self.assets.get(ident)
        if asset is None:
            raise DomainError("NOT_FOUND")
        return asset

    def add_clip(self, asset, track, start, in_ms, out_ms, effect, strength, gain):
        """Allocate the next clip id, validate and insert the new clip."""
        if len(self.clips) >= MAX_CLIPS:
            raise DomainError("FULL")
        ident = "c" + str(self.next_clip)
        clip = build_clip(ident, asset, track, start, in_ms, out_ms,
                          effect, strength, gain)
        self.next_clip += 1
        self.clips[ident] = clip
        self.order.append(ident)
        return clip

    def get_clip(self, ident):
        clip = self.clips.get(ident)
        if clip is None:
            raise DomainError("NOT_FOUND")
        return clip

    def replace_clip(self, clip):
        self.clips[clip.ident] = clip

    def remove_clip(self, ident):
        self.get_clip(ident)
        del self.clips[ident]
