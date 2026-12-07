#include "common.h"

bool dom_valid_token(const char *text)
{
    if (text == NULL || text[0] == '\0' || strlen(text) > DOM_TOKEN_LIMIT) {
        return false;
    }
    for (size_t index = 0; text[index] != '\0'; index++) {
        char character = text[index];
        bool lower = character >= 'a' && character <= 'z';
        bool upper = character >= 'A' && character <= 'Z';
        bool digit = character >= '0' && character <= '9';
        if (!lower && !upper && !digit && character != '_' && character != '-') {
            return false;
        }
    }
    return true;
}

bool dom_valid_sport(const char *sport)
{
    return strcmp(sport, "soccer") == 0 || strcmp(sport, "basketball") == 0 ||
           strcmp(sport, "hockey") == 0 || strcmp(sport, "tennis") == 0 ||
           strcmp(sport, "rugby") == 0;
}

bool dom_is_field(const char *field)
{
    return strcmp(field, "goals") == 0 || strcmp(field, "assists") == 0 ||
           strcmp(field, "minutes") == 0 || strcmp(field, "rating") == 0;
}

bool dom_field_in_range(const char *field, i64 value)
{
    if (strcmp(field, "goals") == 0 || strcmp(field, "assists") == 0) {
        return value >= 0 && value <= 20;
    }
    if (strcmp(field, "minutes") == 0) {
        return value >= 0 && value <= 120;
    }
    if (strcmp(field, "rating") == 0) {
        return value >= 0 && value <= 100;
    }
    return false;
}

bool dom_is_filter_sort(const char *sort)
{
    return strcmp(sort, "goals") == 0 || strcmp(sort, "assists") == 0 ||
           strcmp(sort, "minutes") == 0 || strcmp(sort, "rating") == 0 ||
           strcmp(sort, "rec") == 0;
}

bool dom_is_rank_metric(const char *metric)
{
    return dom_is_filter_sort(metric) || strcmp(metric, "score") == 0;
}

i64 dom_impact(const Record *record)
{
    return record->goals * 100 + record->assists * 60 + record->minutes +
           record->rating * 10;
}

i64 dom_metric(const Record *record, const char *metric)
{
    if (strcmp(metric, "goals") == 0) {
        return record->goals;
    }
    if (strcmp(metric, "assists") == 0) {
        return record->assists;
    }
    if (strcmp(metric, "minutes") == 0) {
        return record->minutes;
    }
    if (strcmp(metric, "rating") == 0) {
        return record->rating;
    }
    if (strcmp(metric, "rec") == 0) {
        return record->rec;
    }
    return dom_impact(record);
}

bool dom_make_athlete(Athlete *out, const char *athlete, const char *sport,
                      const char *position)
{
    if (!dom_valid_token(athlete) || !dom_valid_token(position) ||
        !dom_valid_sport(sport)) {
        return false;
    }
    strcpy(out->athlete, athlete);
    strcpy(out->sport, sport);
    strcpy(out->position, position);
    return true;
}

bool dom_make_record(Record *out, i64 rec, const char *athlete, const char *match,
                     i64 goals, i64 assists, i64 minutes, i64 rating)
{
    if (!dom_valid_token(match) || !dom_field_in_range("goals", goals) ||
        !dom_field_in_range("assists", assists) ||
        !dom_field_in_range("minutes", minutes) ||
        !dom_field_in_range("rating", rating)) {
        return false;
    }
    out->rec = rec;
    strcpy(out->athlete, athlete);
    strcpy(out->match, match);
    out->goals = goals;
    out->assists = assists;
    out->minutes = minutes;
    out->rating = rating;
    return true;
}
