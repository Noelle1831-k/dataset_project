class Asset:
    def __init__(self, asset_id, name, kind, risk, baseline_hash):
        self.asset_id = asset_id
        self.name = name
        self.kind = kind
        self.risk = risk
        self.baseline_hash = baseline_hash
        self.last_hash = baseline_hash
        self.verify_count = 0
        self.drift = 0
        self.tampered = 0
        self.findings = 0
        self.threat_points = 0
        self.max_severity = 0

    def clone(self):
        copy = Asset(self.asset_id, self.name, self.kind, self.risk, self.baseline_hash)
        copy.last_hash = self.last_hash
        copy.verify_count = self.verify_count
        copy.drift = self.drift
        copy.tampered = self.tampered
        copy.findings = self.findings
        copy.threat_points = self.threat_points
        copy.max_severity = self.max_severity
        return copy


class Alert:
    def __init__(self, alert_id, asset_id, kind, severity, detail):
        self.alert_id = alert_id
        self.asset_id = asset_id
        self.kind = kind
        self.severity = severity
        self.detail = detail

    def clone(self):
        return Alert(self.alert_id, self.asset_id, self.kind, self.severity, self.detail)


class Store:
    def __init__(self):
        self.assets = {}
        self.alerts = []
        self.next_alert_id = 1

    def add_asset(self, asset):
        self.assets[asset.asset_id] = asset

    def find(self, asset_id):
        return self.assets.get(asset_id)

    def remove(self, asset_id):
        return self.assets.pop(asset_id, None)

    def add_alert(self, asset_id, kind, severity, detail):
        alert = Alert(self.next_alert_id, asset_id, kind, severity, detail)
        self.next_alert_id += 1
        self.alerts.append(alert)
        return alert

    def snapshot(self):
        return (
            {key: value.clone() for key, value in self.assets.items()},
            [alert.clone() for alert in self.alerts],
            self.next_alert_id,
        )

    def restore(self, snapshot):
        assets, alerts, next_alert_id = snapshot
        self.assets = assets
        self.alerts = alerts
        self.next_alert_id = next_alert_id

    def asset_count(self):
        return len(self.assets)
