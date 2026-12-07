#include "common.hpp"
using namespace std;
using namespace engine;

string engine::renderRow(const Trip &trip) {
    ostringstream out;
    out << "ROW id=" << trip.id << " dest=" << trip.dest << " year=" << trip.year
        << " status=" << tripStatus(trip) << " days=" << trip.days << " cost=" << trip.cost
        << " rating=" << trip.rating << " activity=" << trip.activity << " photos=" << trip.photos;
    return out.str();
}

string engine::renderRank(int rank, const Trip &trip, const string &metric) {
    i64 value = metric == "rating" ? trip.rating : metric == "cost" ? trip.cost
               : metric == "days" ? trip.days : trip.photos;
    ostringstream out;
    out << "RANK rank=" << rank << " id=" << trip.id << " " << metric << "=" << value;
    return out.str();
}

Status engine::computeReport(const vector<Trip> &trips, const map<string, string> &fields,
                             string &line) {
    for (const auto &entry : fields) if (entry.first != "scope") return Status::BadArg;
    string scope = fields.count("scope") ? fields.at("scope") : "all";
    if (scope != "all" && scope != "past" && scope != "future") return Status::BadArg;
    vector<Trip> selected;
    for (const Trip &trip : trips) if (scope == "all" || tripStatus(trip) == scope) selected.push_back(trip);
    vector<i64> ratings;
    i64 totalDays = 0;
    i64 totalCost = 0;
    for (const Trip &trip : selected) {
        ratings.push_back(trip.rating);
        totalDays += trip.days;
        totalCost += trip.cost;
    }
    sort(ratings.begin(), ratings.end());
    i64 count = static_cast<i64>(ratings.size());
    i64 totalRating = 0;
    for (i64 value : ratings) totalRating += value;
    i64 avgRating = count ? totalRating / count : 0;
    i64 medianRating = count ? ratings[static_cast<size_t>((count - 1) / 2)] : 0;
    i64 p90Index = count ? (9 * count + 9) / 10 - 1 : 0;
    i64 p90Rating = count ? ratings[static_cast<size_t>(p90Index)] : 0;
    i64 outliers = 0;
    for (i64 value : ratings) if (value >= 9000) ++outliers;
    ostringstream out;
    out << "REPORT scope=" << scope << " count=" << count << " total_days=" << totalDays
        << " total_cost=" << totalCost << " avg_rating=" << avgRating
        << " median_rating=" << medianRating << " p90_rating=" << p90Rating
        << " outliers=" << outliers;
    line = out.str();
    return Status::Ok;
}
