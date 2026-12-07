"""Indexed in-memory device repository with aggregate counters."""
from __future__ import annotations

from domain import Device, build_device


class Repository:
    """Primary key index for registered devices."""

    def __init__(self) -> None:
        self._devices: dict[str, Device] = {}

    def size(self) -> int:
        return len(self._devices)

    def contains(self, identifier: str) -> bool:
        return identifier in self._devices

    def get(self, identifier: str) -> Device | None:
        return self._devices.get(identifier)

    def add(self, device: Device) -> None:
        self._devices[device.id] = device

    def replace(self, device: Device) -> None:
        self._devices[device.id] = device

    def remove(self, identifier: str) -> Device | None:
        return self._devices.pop(identifier, None)

    def restore(self, snapshot: dict[str, object]) -> None:
        """Put a previously captured device snapshot back into the index."""
        device = Device.restore(snapshot)
        self._devices[device.id] = device

    def all_devices(self) -> list[Device]:
        return list(self._devices.values())

    def status_counts(self) -> dict[str, int]:
        counts = {"active": 0, "quarantined": 0, "offline": 0}
        for device in self._devices.values():
            counts[device.status] += 1
        return counts
