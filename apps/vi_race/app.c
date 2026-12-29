// VI Race: driving the race, the rivals and Race Assist of VIREE VI.
#include <stdio.h>
#include <string.h>
#include "../viree/viree.h"
const struct vi_row vi_rows[] = {
    {VI_DO, "Drive the Race", "/api/car?c=race", 0, 0, "On the grid or in the middle of the race", 0, 0},
    {VI_DO, "Stop", "/api/car?c=stop", 0, 0, "You drive again", 0, 0},
    {VI_CAR, "Driving Type", "autodrive_type", "AutoDrive 2.0|Speed it up (Jason)|AutoDrive V", "racing|partner|five", "Who drives the race for you", "type", 0},
    {VI_CAR, "Race Difficulty", "race_difficulty", "Very Easy|Easy|Medium|Normal|Hard", 0, "How fast your rivals are. Also in the middle of a race", "rival", 0},
    {VI_CAR, "Fair Races", "fair_races", VI_OFFON, "The game does not help your rivals catch up", "fair", 0},
    {VI_RACE, "Race Assist", "race_assist", VI_OFFON, "You only steer, gas and brakes are done for you. L2 lets go at once", 0, 0},
    {VI_RACE, "Assist: Mode", "race_assist_mode", "Comfort|Sport|Racing|Aggressive", "1|2|3|4", "How hard it takes the bends", 0, 0},
    {VI_RACE, "Assist: Top Speed", "race_assist_max_speed", "No limit|120 km/h|160 km/h|200 km/h|250 km/h|300 km/h", "0|120|160|200|250|300", "", 0, 0},
    {VI_RACE, "Assist: Gas", "race_assist_auto_throttle", VI_OFFON, "", 0, 0},
    {VI_RACE, "Assist: Brakes", "race_assist_auto_brake", VI_OFFON, "", 0, 0},
    {VI_RACE, "Assist: Grip", "race_assist_corner_grip", "70 %|80 %|85 %|90 %|95 %|100 %|105 %|110 %", "70|80|85|90|95|100|105|110", "Lower if the car slides out of bends", 0, 0},
    {VI_RACE, "Assist: Brakes Earlier", "race_assist_brake_margin", "0 %|5 %|10 %|15 %|20 %|30 %|40 %", "0|5|10|15|20|30|40", "Raise if it brakes too late", 0, 0},
    {VI_RACE, "Assist: Avoids Cars", "race_assist_collision_avoidance", VI_OFFON, "Brakes for a car it can no longer get past", 0, 0},
    {VI_RACE, "Assist: Racing Line", "race_assist_racing_line", VI_OFFON, "The practised line, on the 18 courses that have one", 0, 0},
    {VI_RACE, "Assist: Learns Your Car", "race_assist_adaptive_learning", VI_OFFON, "Kept for each car", 0, 0},
    {VI_RACE, "Assist: Slower in Rain", "race_assist_rain_adjustment", VI_OFFON, "", 0, 0},
    {VI_RACE, "Assist: Your Gas Counts", "race_assist_manual_override", VI_OFFON, "While you press R2 it is your gas", 0, 0},
    {VI_RACE, "Race Advantage", "race_advantage", VI_OFFON, "Only in races: engine x1.25, brakes x1.5, traction and stability control", 0, 0},
    {VI_RACE, "Nitrous with Jason", "partner_nitro", VI_OFFON, "He uses it on straights and to get past others", 0, 0},
    {VI_HELP, "Launch Control", "launch_control", VI_OFFON, "Stand still, hold L2 and R2, let go of L2 to launch", 0, 0},
    {VI_HELP, "Launch Revs", "launch_revs", "45 %|60 %|75 %|90 %", 0, "Of the fastest the engine turns", 0, 0},
    {VI_HELP, "Driving Times", "driving_times", VI_OFFON, "A notification with the time of each launch and hard stop", 0, 0},
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "/api/race";
void vi_now(char *out, size_t n, const char *st, const char *ra) {
    char v[8], say[120], sp[16], to[16];
    if (vi_json(st, "game", v, sizeof v)[0] != '1') { snprintf(out, n, "The game is not running"); return; }
    if (vi_json(st, "driving", v, sizeof v)[0] == '1') { snprintf(out, n, "Auto Drive: %s", vi_json(st, "drive", say, sizeof say)); return; }
    if (vi_json(ra, "on", v, sizeof v)[0] != '1') { vi_json(st, "drive", say, sizeof say); snprintf(out, n, "%s", say[0] ? say : "Race Assist is off"); return; }
    if (vi_json(ra, "drives", v, sizeof v)[0] == '1') snprintf(out, n, "Race Assist: %s of %s km/h", vi_json(ra, "speed", sp, sizeof sp), vi_json(ra, "target", to, sizeof to));
    else snprintf(out, n, "Race Assist: %s", vi_json(ra, "state", say, sizeof say));
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) { (void)row; (void)out; (void)n; (void)st; (void)extra; }
