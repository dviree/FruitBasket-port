// VI Car: Auto Drive, the armour, money and the driving helps of VIREE VI.
#include <stdio.h>
#include <string.h>
#include "../viree/viree.h"
#define LEVELS "Off|Light|Strong", 0
const struct vi_row vi_rows[] = {
    {VI_DO, "Drive to Waypoint", "/api/car?c=way", 0, 0, "Set a waypoint on the map first", 0, 0},
    {VI_DO, "Drive Around", "/api/car?c=around", 0, 0, "Drives with no goal", 0, 0},
    {VI_DO, "Flee the Cops", "/api/car?c=flee", 0, 0, "Drives away from the police", 0, 0},
    {VI_DO, "Skip Trip", "/api/car?c=skip", 0, 0, "Puts the car on the road by your waypoint", 0, 0},
    {VI_DO, "Stop", "/api/car?c=stop", 0, 0, "You drive again", 0, 0},
    {VI_DO, "Fit Armour", "/api/car?c=armour", 0, 0, "Bulletproof glass, tyres and body", 0, 0},
    {VI_DO, "Remove Armour", "/api/car?c=unarmour", 0, 0, "", 0, 0},
    {VI_DO, "Add $100,000 Cash", "/api/car?c=cash&n=100000", 0, 0, "The game puts it in itself, as often as you like", 0, 0},
    {VI_DO, "Add $300,000 to Bank", "/api/car?c=bank&n=300000", 0, 0, "The bank holds $2,000,000 at most", 0, 0},
    {VI_CAR, "Driving Type", "autodrive_type", "AutoDrive 2.0|Speed it up (Jason)|AutoDrive V|Follow", "racing|partner|five|follow", "Who drives in Auto Drive", "type", 0},
    {VI_CAR, "Semi Auto Drive", "semi_auto_drive", VI_OFFON, "Help it without turning it off: a second after you let go it drives on", "semi", 0},
    {VI_CAR, "Traffic Makes Way", "give_way", "Off|Auto Drive|Always", 0, "Not during missions", "way", 0},
    {VI_CAR, "Flee by Itself", "police_evasion", VI_OFFON, "With stars, Auto Drive flees first and then drives on", "flee", 0},
    {VI_CAR, "Flash at Cars Ahead", "auto_flash", "Off|Headlights|And indicators", 0, "When the traffic is to make way", "flash", 0},
    {VI_CAR, "Quiet Siren", "quiet_siren", VI_OFFON, "The traffic reacts as to a police car. No sound, no blue lights", "quiet", 0},
    {VI_CAR, "Cinematic Camera", "cinematic_drive", "The game's own|After Speed 3|At once", 0, "When Speed it up (Jason) drives there", "cine", 0},
    {VI_HELP, "Engine Power", "engine_power", "The car's own|x1.25|x1.5|x2", 0, "More pull", 0, 0},
    {VI_HELP, "Brake Strength", "brake_strength", "The car's own|x1.25|x1.5|x2|x2.5|x3", 0, "Your own braking, stronger", 0, 0},
    {VI_HELP, "Faster Reversing", "fast_reverse", "The car's own|To 60 km/h|To 90 km/h", 0, "Hold L2", 0, 0},
    {VI_HELP, "Brake for Bends", "brake_for_bends", LEVELS, "You drive, the car brakes before a bend you take too fast", 0, 0},
    {VI_HELP, "Gearbox", "gearbox", "The car's own|Sport", 0, "Sport holds each gear longer", 0, 0},
    {VI_HELP, "Traction Control", "traction_control", "Off|Normal|Sport", 0, "Less engine power while the wheels spin", 0, 0},
    {VI_HELP, "Stability Control", "stability_control", "Off|Normal|Sport", 0, "Less engine power while the car slides", 0, 0},
    {VI_HELP, "Catch Slides", "catch_slides", LEVELS, "When the back steps out it is pushed back in", 0, 0},
    {VI_HELP, "Steady Start", "steady_launch", LEVELS, "Catches the rear end when you floor it", 0, 0},
    {VI_HELP, "Steady in Corners", "steady_corner", LEVELS, "Takes the snap out of small slides", 0, 0},
    {VI_HELP, "Motorcycles Too", "steady_bikes", VI_OFFON, "Half the help a car gets", 0, 0},
    {VI_HELP, "More Help in Rain", "steady_rain", VI_OFFON, "Up to half as much again", 0, 0},
    {VI_HELP, "Sturdy Car", "sturdy_vehicle", VI_OFFON, "Axles hold, wheels stay on, the engine does not wear", 0, 0},
    {VI_HELP, "Tyres Never Burst", "tyres_never_burst", VI_OFFON, "", 0, 0},
    {VI_HELP, "Seat Belt", "seatbelt", VI_OFFON, "You are never thrown out", 0, 0},
    {VI_HELP, "Indicators", "auto_indicators", VI_OFFON, "AutoDrive 2.0 and V signal their turns", 0, 0},
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "";
void vi_now(char *out, size_t n, const char *st, const char *extra) {
    char game[8], say[120], on[8];
    (void)extra;
    if (vi_json(st, "game", game, sizeof game)[0] != '1') { snprintf(out, n, "The game is not running"); return; }
    vi_json(st, "driving", on, sizeof on); vi_json(st, "drive", say, sizeof say);
    snprintf(out, n, "%s%s", on[0] == '1' ? "Auto Drive: " : "", say[0] ? say : "You are driving");
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) {
    char a[60];
    (void)extra;
    if (strstr(vi_rows[row].key, "c=cash") || strstr(vi_rows[row].key, "c=bank")) { vi_json(st, "money", out, n); return; }
    if (!strstr(vi_rows[row].key, "armour")) { if (!strcmp(vi_rows[row].key, "/api/car?c=skip")) vi_json(st, "travel", out, n); return; }
    vi_json(st, "armour", a, sizeof a);
    if (a[0]) snprintf(out, n, "Now: %s", !strncmp(a, "on 3", 4) ? "armoured" : !strncmp(a, "on ", 3) ? "not all parts are on" : a);
}
