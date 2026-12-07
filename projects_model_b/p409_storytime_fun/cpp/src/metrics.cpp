#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 mean_floor(i64 total, i64 count) {
    return count == 0 ? 0 : total / count;
}

i64 median_pages(vector<i64> pages) {
    if (pages.empty()) return 0;
    sort(pages.begin(), pages.end());
    return pages[(pages.size() - 1) / 2];
}

i64 p90_pages(vector<i64> pages) {
    if (pages.empty()) return 0;
    sort(pages.begin(), pages.end());
    return pages[(pages.size() - 1) * 90 / 100];
}

string top_theme(const vector<Story>& stories) {
    if (stories.empty()) return "-";
    const string themes[] = {"castle", "fable", "forest", "ocean", "space"};
    map<string, i64> counts;
    for (const Story& story : stories) counts[story.theme] += 1;
    string best = themes[0];
    for (const string& theme : themes) {
        if (counts[theme] > counts[best]
            || (counts[theme] == counts[best] && theme < best)) {
            best = theme;
        }
    }
    return best;
}
}  // namespace

string engine::met_format_story(const Story& story, const string& prefix) {
    return prefix + " id=" + story.story_id + " title=" + story.title
        + " theme=" + story.theme + " pages=" + to_string(story.pages)
        + " min_age=" + to_string(story.min_age) + " max_age=" + to_string(story.max_age)
        + " status=" + story.status + " score=" + to_string(dom_score(story))
        + " ratings=" + to_string(story.rating_count);
}

string engine::met_format_rank(i64 position, const Story& story) {
    return "RANK pos=" + to_string(position) + " id=" + story.story_id
        + " score=" + to_string(dom_score(story))
        + " ratings=" + to_string(story.rating_count);
}

string engine::met_build_report(const vector<Story>& stories) {
    vector<i64> pages;
    i64 draft = 0, published = 0, archived = 0, rated = 0;
    i64 stars = 0, ratings = 0, pages_total = 0;
    for (const Story& story : stories) {
        pages.push_back(story.pages);
        pages_total += story.pages;
        stars += story.rating_total;
        ratings += story.rating_count;
        if (story.rating_count > 0) ++rated;
        if (story.status == "draft") ++draft;
        if (story.status == "published") ++published;
        if (story.status == "archived") ++archived;
    }
    const i64 rating_mean = ratings == 0 ? 0 : stars * 10000 / ratings;
    return "REPORT active=" + to_string(static_cast<i64>(stories.size()))
        + " draft=" + to_string(draft) + " published=" + to_string(published)
        + " archived=" + to_string(archived) + " rated=" + to_string(rated)
        + " pages_total=" + to_string(pages_total)
        + " pages_mean=" + to_string(mean_floor(pages_total, static_cast<i64>(pages.size())))
        + " pages_median=" + to_string(median_pages(pages))
        + " pages_p90=" + to_string(p90_pages(pages))
        + " rating_mean=" + to_string(rating_mean)
        + " top_theme=" + top_theme(stories);
}
