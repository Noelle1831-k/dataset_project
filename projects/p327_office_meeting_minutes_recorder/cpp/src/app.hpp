#pragma once

#include <string>
#include <vector>

struct Attendee {
    std::string name;
    std::string role;
    int weight;
};

struct Note {
    std::string topic;
    int minutes;
    int duration;
};

struct Meeting {
    std::string id;
    int date;
    std::string title;
    bool closed;
    std::vector<Attendee> attendees;
    std::vector<Note> notes;
};

struct Catalog {
    std::vector<Meeting> meetings;
};

struct History {
    std::vector<Catalog> snapshots;
};

struct MutationResult {
    std::string err;
    bool created = false;
    int count = 0;
    long long score = 0;
};

struct MeetingRow {
    std::string id;
    int date;
    std::string status;
    int attendees;
    int notes;
    int minutes;
    int duration;
    long long score;
};

struct RankRow {
    std::string id;
    int date;
    long long score;
};

struct Stats {
    int count = 0;
    int closed = 0;
    int attendees = 0;
    int notes = 0;
    int minutes = 0;
    long long mean_score = 0;
};

std::vector<std::string> tokenize(const std::string &line);
std::string parse_integer(const std::string &token, long long &value);
std::string check_range(long long value, long long low, long long high);
bool valid_id(const std::string &token);
bool valid_word(const std::string &token);
bool valid_title(const std::string &token);
bool valid_scope(const std::string &token);

Catalog new_catalog();
Catalog clone_catalog(const Catalog &catalog);
Meeting *find_meeting(Catalog &catalog, const std::string &meeting_id);
Meeting *create_meeting(Catalog &catalog, const std::string &meeting_id, int date, const std::string &title);
long long attendee_total(const Meeting &meeting);
void note_totals(const Meeting &meeting, long long &minutes, long long &duration);
std::string status_text(const Meeting &meeting);

void history_record(History &history, const Catalog &catalog);
bool history_undo(History &history, Catalog &restored);
int history_depth(const History &history);

MutationResult set_meeting(Catalog &catalog, const std::string &meeting_id, int date, const std::string &title);
MutationResult join_meeting(Catalog &catalog, const std::string &meeting_id, const std::string &name, const std::string &role, int weight);
MutationResult add_note(Catalog &catalog, const std::string &meeting_id, const std::string &topic, int minutes, int duration);
MutationResult close_meeting(Catalog &catalog, const std::string &meeting_id);

std::vector<MeetingRow> list_meetings(const Catalog &catalog, const std::string &scope);
std::vector<const Meeting *> filter_dates(const Catalog &catalog, int date_from, int date_to);

long long meeting_score(const Meeting &meeting);
std::vector<RankRow> rank_rows(const Catalog &catalog);
std::vector<RankRow> top_meetings(const Catalog &catalog, int limit);

Stats compute_stats(const Catalog &catalog, int date_from, int date_to);
