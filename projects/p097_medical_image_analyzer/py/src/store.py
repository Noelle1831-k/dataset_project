"""Entity containers, identifier indexing and state initialization."""

from parser import severity_bp, is_malignant


class Study:
    def __init__(self, sid, modality, age, region):
        self.sid = sid
        self.modality = modality
        self.age = age
        self.region = region
        self.lesions = []


class Lesion:
    def __init__(self, lid, sid, area, contrast, margin, count):
        self.lid = lid
        self.sid = sid
        self.area = area
        self.contrast = contrast
        self.margin = margin
        self.count = count
        self.recompute()

    def recompute(self):
        self.sev_bp = severity_bp(self.area, self.contrast, self.margin, self.count)
        self.malignant = is_malignant(self.area, self.contrast, self.margin)

    def snapshot(self):
        return {
            "lid": self.lid,
            "sid": self.sid,
            "area": self.area,
            "contrast": self.contrast,
            "margin": self.margin,
            "count": self.count,
        }


class Store:
    def __init__(self):
        self.reset()

    def reset(self):
        self.studies = {}
        self.lesions = {}
        self.order = []
        self.undo = []

    def add_study(self, study):
        self.studies[study.sid] = study
        self.order.append(study.sid)

    def add_lesion(self, lesion):
        self.lesions[lesion.lid] = lesion
        parent = self.studies.get(lesion.sid)
        if parent is not None:
            parent.lesions.append(lesion.lid)

    def remove_lesion(self, lid):
        lesion = self.lesions.pop(lid, None)
        if lesion is None:
            return None
        parent = self.studies.get(lesion.sid)
        if parent is not None and lid in parent.lesions:
            parent.lesions.remove(lid)
        return lesion

    def lesions_of(self, sid):
        study = self.studies.get(sid)
        if study is None:
            return []
        found = []
        for lid in study.lesions:
            lesion = self.lesions.get(lid)
            if lesion is not None:
                found.append(lesion)
        return found

    def all_lesions(self):
        found = []
        for lid in sorted(self.lesions.keys()):
            found.append(self.lesions[lid])
        return found

    def has_study(self, sid):
        return sid in self.studies

    def has_lesion(self, lid):
        return lid in self.lesions
