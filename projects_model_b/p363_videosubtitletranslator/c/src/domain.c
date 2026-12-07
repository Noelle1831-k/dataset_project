#include "common.h"

const char *const FORMAT_NAMES[2] = {"srt", "vtt"};
const char *const LANG_NAMES[10] = {
    "en", "es", "fr", "de", "ja", "ko", "zh", "pt", "ru", "it"
};
const char *const STATUS_NAMES[4] = {"open", "partial", "complete", "locked"};

int64_t dom_unit_cost(int64_t cues, int64_t chars)
{
    return cues * 7 + (chars + 3) / 4;
}

int64_t dom_coverage_bps(int64_t segs, int64_t cues)
{
    if (cues <= 0) {
        return 0;
    }
    return segs * 10000 / cues;
}

void dom_classify(int64_t segs, int64_t cues, char *out, size_t out_size)
{
    if (cues > 0 && segs >= cues) {
        snprintf(out, out_size, "complete");
    } else if (segs <= 0) {
        snprintf(out, out_size, "open");
    } else {
        snprintf(out, out_size, "partial");
    }
}

void dom_build(Project *project, const char *pid, const char *video,
               const char *src, const char *dst, const char *fmt,
               int64_t cues, int64_t chars)
{
    memset(project, 0, sizeof(*project));
    snprintf(project->pid, sizeof(project->pid), "%s", pid);
    snprintf(project->video, sizeof(project->video), "%s", video);
    snprintf(project->src, sizeof(project->src), "%s", src);
    snprintf(project->dst, sizeof(project->dst), "%s", dst);
    snprintf(project->fmt, sizeof(project->fmt), "%s", fmt);
    project->cues = cues;
    project->chars = chars;
    project->cost = dom_unit_cost(cues, chars);
    project->rev = 0;
    snprintf(project->status, sizeof(project->status), "open");
    project->coverage = 0;
    project->segs = 0;
}

void dom_snapshot(const Project *project, Snapshot *snap)
{
    snap->cues = project->cues;
    snap->chars = project->chars;
    snap->cost = project->cost;
    snap->rev = project->rev;
    snprintf(snap->fmt, sizeof(snap->fmt), "%s", project->fmt);
    snprintf(snap->status, sizeof(snap->status), "%s", project->status);
    snap->coverage = project->coverage;
    snap->segs = project->segs;
}

void dom_restore(Project *project, const Snapshot *snap)
{
    project->cues = snap->cues;
    project->chars = snap->chars;
    project->cost = snap->cost;
    project->rev = snap->rev;
    snprintf(project->fmt, sizeof(project->fmt), "%s", snap->fmt);
    snprintf(project->status, sizeof(project->status), "%s", snap->status);
    project->coverage = snap->coverage;
    project->segs = snap->segs;
}

void dom_refresh_cost(Project *project)
{
    project->cost = dom_unit_cost(project->cues, project->chars);
}
