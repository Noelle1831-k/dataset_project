#include "common.h"

static const char *CLASSES[] = {"buggy", "truck", "rally"};
static const char *WEATHERS[] = {"dry", "wet", "mud", "snow"};
static const int64_t WEATHER_PENALTY[] = {0, 3500, 7000, 11000};

StatusCode dom_class(const char *text, char *out, size_t cap)
{
    char value[CLASS_SIZE];
    if (text == NULL || strlen(text) >= sizeof(value)) {
        return ST_BAD_CLASS;
    }
    snprintf(value, sizeof(value), "%s", text);
    for (char *p = value; *p != '\0'; ++p) {
        *p = (char)tolower((unsigned char)*p);
    }
    for (int i = 0; i < 3; ++i) {
        if (strcmp(value, CLASSES[i]) == 0) {
            snprintf(out, cap, "%s", value);
            return ST_OK;
        }
    }
    return ST_BAD_CLASS;
}

int dom_weather(const char *text)
{
    char value[WEATHER_SIZE];
    if (text == NULL || strlen(text) >= sizeof(value)) {
        return -1;
    }
    snprintf(value, sizeof(value), "%s", text);
    for (char *p = value; *p != '\0'; ++p) {
        *p = (char)tolower((unsigned char)*p);
    }
    for (int i = 0; i < 4; ++i) {
        if (strcmp(value, WEATHERS[i]) == 0) {
            return i;
        }
    }
    return -1;
}

static int64_t dom_ascii_sum(const char *text)
{
    int64_t total = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        total += (unsigned char)*p;
    }
    return total;
}

static int64_t dom_class_penalty(const char *klass)
{
    if (strcmp(klass, "buggy") == 0) {
        return 1000;
    }
    if (strcmp(klass, "truck") == 0) {
        return 2500;
    }
    return 0;
}

StatusCode dom_simulate(const Vehicle *car, int stage, const char *weather,
                        int64_t surface, Attempt *out)
{
    int code = dom_weather(weather);
    if (code < 0) {
        return ST_BAD_WEATHER;
    }
    int64_t wear = surface * 8 + code * 5 + car->mass / 10;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", car->id);
    snprintf(out->weather, sizeof(out->weather), "%s", WEATHERS[code]);
    out->stage = stage;
    out->wear = wear;
    if (wear > car->durability) {
        out->time_ms = 0;
        snprintf(out->status, sizeof(out->status), "%s", "dnf");
        return ST_OK;
    }
    int64_t jitter = (dom_ascii_sum(car->id) * 37 + stage * 97 + surface * 53) % 900;
    out->time_ms = 54000 + surface * 2600 + (100 - car->grip) * 150
        + (100 - car->power) * 110 + car->mass * 80
        + WEATHER_PENALTY[code] + dom_class_penalty(car->klass) + jitter;
    snprintf(out->status, sizeof(out->status), "%s", "finished");
    return ST_OK;
}
