class Asset {
  constructor(assetId, name, kind, risk, baselineHash) {
    this.assetId = assetId;
    this.name = name;
    this.kind = kind;
    this.risk = risk;
    this.baselineHash = baselineHash;
    this.lastHash = baselineHash;
    this.verifyCount = 0;
    this.drift = 0;
    this.tampered = 0;
    this.findings = 0;
    this.threatPoints = 0;
    this.maxSeverity = 0;
  }

  clone() {
    const copy = new Asset(this.assetId, this.name, this.kind, this.risk, this.baselineHash);
    copy.lastHash = this.lastHash;
    copy.verifyCount = this.verifyCount;
    copy.drift = this.drift;
    copy.tampered = this.tampered;
    copy.findings = this.findings;
    copy.threatPoints = this.threatPoints;
    copy.maxSeverity = this.maxSeverity;
    return copy;
  }
}

class Alert {
  constructor(alertId, assetId, kind, severity, detail) {
    this.alertId = alertId;
    this.assetId = assetId;
    this.kind = kind;
    this.severity = severity;
    this.detail = detail;
  }

  clone() {
    return new Alert(this.alertId, this.assetId, this.kind, this.severity, this.detail);
  }
}

class Store {
  constructor() {
    this.assets = new Map();
    this.alerts = [];
    this.nextAlertId = 1;
  }

  addAsset(asset) {
    this.assets.set(asset.assetId, asset);
  }

  find(assetId) {
    return this.assets.get(assetId);
  }

  remove(assetId) {
    const asset = this.assets.get(assetId);
    this.assets.delete(assetId);
    return asset;
  }

  addAlert(assetId, kind, severity, detail) {
    const alert = new Alert(this.nextAlertId, assetId, kind, severity, detail);
    this.nextAlertId += 1;
    this.alerts.push(alert);
    return alert;
  }

  snapshot() {
    const assets = new Map();
    for (const [key, value] of this.assets) {
      assets.set(key, value.clone());
    }
    return {
      assets,
      alerts: this.alerts.map((alert) => alert.clone()),
      nextAlertId: this.nextAlertId,
    };
  }

  restore(snapshot) {
    this.assets = snapshot.assets;
    this.alerts = snapshot.alerts;
    this.nextAlertId = snapshot.nextAlertId;
  }

  assetCount() {
    return this.assets.size;
  }
}

module.exports = { Asset, Alert, Store };
