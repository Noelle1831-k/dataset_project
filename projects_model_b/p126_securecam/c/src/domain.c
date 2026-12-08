#include "common.h"

static int64_t status_penalty(CameraStatus status) {
    if (status == CAM_OFFLINE) {
        return 40;
    }
    if (status == CAM_TAMPERED) {
        return 120;
    }
    return 0;
}

static int64_t kind_weight(CameraKind kind) {
    if (kind == KIND_TAMPER) {
        return 5;
    }
    if (kind == KIND_ACCESS) {
        return 3;
    }
    if (kind == KIND_NETWORK) {
        return 2;
    }
    return 1;
}

Camera dom_build_camera(const char *id, const char *zone, int priority) {
    Camera camera;
    memset(&camera, 0, sizeof(camera));
    snprintf(camera.id, sizeof(camera.id), "%s", id);
    snprintf(camera.zone, sizeof(camera.zone), "%s", zone);
    camera.priority = priority;
    camera.status = CAM_ONLINE;
    camera.load = 0;
    camera.events = 0;
    camera.alerts = 0;
    return camera;
}

int64_t dom_risk(const Camera *camera) {
    int64_t raw = camera->load + status_penalty(camera->status);
    raw += (int64_t)(camera->priority - 1) * 3;
    return raw > SC_MAX_RISK ? SC_MAX_RISK : raw;
}

bool dom_normalize_status(const char *token, CameraStatus *status) {
    char upper[16];
    lex_upper(token, upper, sizeof(upper));
    if (strcmp(upper, "ONLINE") == 0) {
        *status = CAM_ONLINE;
        return true;
    }
    if (strcmp(upper, "OFFLINE") == 0) {
        *status = CAM_OFFLINE;
        return true;
    }
    if (strcmp(upper, "TAMPERED") == 0) {
        *status = CAM_TAMPERED;
        return true;
    }
    return false;
}

bool dom_normalize_kind(const char *token, CameraKind *kind) {
    char upper[16];
    lex_upper(token, upper, sizeof(upper));
    if (strcmp(upper, "MOTION") == 0) {
        *kind = KIND_MOTION;
        return true;
    }
    if (strcmp(upper, "NETWORK") == 0) {
        *kind = KIND_NETWORK;
        return true;
    }
    if (strcmp(upper, "ACCESS") == 0) {
        *kind = KIND_ACCESS;
        return true;
    }
    if (strcmp(upper, "TAMPER") == 0) {
        *kind = KIND_TAMPER;
        return true;
    }
    return false;
}

const char *dom_status_text(CameraStatus status) {
    if (status == CAM_OFFLINE) {
        return "OFFLINE";
    }
    if (status == CAM_TAMPERED) {
        return "TAMPERED";
    }
    return "ONLINE";
}

const char *dom_kind_text(CameraKind kind) {
    if (kind == KIND_NETWORK) {
        return "NETWORK";
    }
    if (kind == KIND_ACCESS) {
        return "ACCESS";
    }
    if (kind == KIND_TAMPER) {
        return "TAMPER";
    }
    return "MOTION";
}

int64_t dom_event_delta(int64_t severity, CameraKind kind) {
    return severity * kind_weight(kind);
}

bool dom_is_high_risk(const Camera *camera) {
    return dom_risk(camera) >= SC_ALERT_LEVEL;
}
