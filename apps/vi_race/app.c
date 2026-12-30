// VI Race: driving the race and the rivals of VIREE VI.
#include <stdio.h>
#include <string.h>
#include "../viree/viree.h"
const struct vi_row vi_rows[] = {
    {VI_DO, "Drive the Race", "/api/car?c=race", 0, 0, "On the grid or in the middle of the race", 0, 0},
    {VI_DO, "Stop", "/api/car?c=stop", 0, 0, "You drive again", 0, 0},
    {VI_CAR, "Race Driver", "race_driver", "AutoDrive Race|Aggressive|Speed it up Race", 0, "Who drives the race for you", "racer", 0},
    {VI_CAR, "Race Difficulty", "race_difficulty", "Very Easy|Easy|Medium|Normal|Hard", 0, "How fast your rivals are. Also in the middle of a race", "rival", 0},
    {VI_CAR, "Fair Races", "fair_races", VI_OFFON, "The game does not help your rivals catch up", "fair", 0},
    {VI_RACE, "Nitrous with Jason", "partner_nitro", VI_OFFON, "He uses it on straights and to get past others", 0, 0},
    {VI_HELP, "Gearbox", "gearbox", "The car's own|Sport", 0, "Sport holds each gear longer", 0, 0},
    {VI_HELP, "Traction Control", "traction_control", "Off|Normal|Sport", 0, "Less engine power while the wheels spin", 0, 0},
    {VI_HELP, "Stability Control", "stability_control", "Off|Normal|Sport", 0, "Less engine power while the car slides", 0, 0},
    {VI_HELP, "Launch Control", "launch_control", VI_OFFON, "Stand still, hold L2 and R2, let go of L2 to launch", 0, 0},
    {VI_HELP, "Launch Revs", "launch_revs", "45 %|60 %|75 %|90 %", 0, "Of the fastest the engine turns", 0, 0},
    {VI_HELP, "Driving Times", "driving_times", VI_OFFON, "A notification with the time of each launch and hard stop", 0, 0},
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "";
void vi_now(char *out, size_t n, const char *st, const char *extra) {
    char v[8], say[120];
    (void)extra;
    if (vi_json(st, "game", v, sizeof v)[0] != '1') { snprintf(out, n, "The game is not running"); return; }
    vi_json(st, "drive", say, sizeof say);
    if (vi_json(st, "driving", v, sizeof v)[0] == '1') snprintf(out, n, "Auto Drive: %s", say);
    else snprintf(out, n, "%s", say[0] ? say : "You drive");
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) { (void)row; (void)out; (void)n; (void)st; (void)extra; }
