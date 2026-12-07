#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_mean(const vector<i64> &values)
{
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median(vector<i64> values)
{
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::met_percentile90(vector<i64> values)
{
    sort(values.begin(), values.end());
    size_t index = (9 * values.size() + 9) / 10 - 1;
    return values[index];
}

string engine::met_render_state(const Race &race, const Registry &registry,
                                size_t history)
{
    ostringstream out;
    out << "OK STATE initialized=" << (race.initialized ? 1 : 0)
        << " track=" << race.track << " laps=" << race.laps
        << " tick=" << race.tick << " cars=" << registry.count()
        << " gridded=" << registry.gridded_count()
        << " history=" << history;
    return out.str();
}

string engine::met_render_row(size_t position, const Car &car)
{
    ostringstream out;
    out << "ROW pos=" << position << " car=" << car.car_id
        << " laps=" << srch_laps_of(car)
        << " progress=" << car.dist % TRACK_LEN
        << " energy=" << car.energy
        << " status=" << dom_status_name(car.status);
    return out.str();
}

string engine::met_render_standings(const vector<Car *> &cars, size_t top_k)
{
    size_t shown = min(cars.size(), top_k);
    ostringstream out;
    out << "OK STANDINGS count=" << shown;
    for (size_t index = 0; index < shown; ++index) {
        out << '\n' << met_render_row(index + 1, *cars[index]);
    }
    return out.str();
}

string engine::met_render_stats(const vector<Car *> &cars)
{
    vector<i64> values;
    for (const Car *car : cars) {
        values.push_back(car->dist);
    }
    i64 mean = met_mean(values);
    i64 outliers = 0;
    for (i64 value : values) {
        if (value < mean / 2) {
            ++outliers;
        }
    }
    vector<Car *> ranked = srch_sort_cars(cars, "total");
    ostringstream out;
    out << "OK STAT cars=" << cars.size()
        << " active=" << count_if(cars.begin(), cars.end(), [](const Car *car) {
               return car->status == CarStatus::Active;
           })
        << " finished=" << count_if(cars.begin(), cars.end(), [](const Car *car) {
               return car->status == CarStatus::Finished;
           })
        << " retired=" << count_if(cars.begin(), cars.end(), [](const Car *car) {
               return car->status == CarStatus::Retired;
           })
        << " mean=" << mean << " median=" << met_median(values)
        << " min=" << *min_element(values.begin(), values.end())
        << " max=" << *max_element(values.begin(), values.end())
        << " p90=" << met_percentile90(values) << " outliers=" << outliers
        << " leader=" << ranked.front()->car_id;
    return out.str();
}
