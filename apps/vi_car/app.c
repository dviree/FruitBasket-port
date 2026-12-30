// VI Car: Auto Drive, the car's cheats, the armour and money of VIREE VI (32 rows at most).
#include <stdio.h>
#include <string.h>
#include "../viree/viree.h"
const struct vi_row vi_rows[] = {
    {VI_CAR, "Driving Type", "autodrive_type", "AutoDrive 2.0|Speed it up (Jason)|Leonida|Rival AI (test)", "racing|partner|leonida|rival", "Who drives in Auto Drive. In a race it is always Rival AI", "type", 0},
    {VI_DO, "Drive to Waypoint", "/api/car?c=way", 0, 0, "Set a waypoint on the map first", 0, 0},
    {VI_DO, "Drive Around", "/api/car?c=around", 0, 0, "Drives with no goal", 0, 0},
    {VI_DO, "Flee the Cops", "/api/car?c=flee", 0, 0, "Rival AI drives away from the police", 0, 0},
    {VI_DO, "Skip Trip", "/api/car?c=skip", 0, 0, "Puts the car on the road by your waypoint", 0, 0},
    {VI_DO, "Stop", "/api/car?c=stop", 0, 0, "You drive again", 0, 0},
    {VI_CAR, "Semi Auto Drive", "semi_auto_drive", VI_OFFON, "Help it without turning it off: a second after you let go it drives on", "semi", 0},
    {VI_CAR, "Flee by Itself", "police_evasion", VI_OFFON, "With stars, Auto Drive flees first, with Rival AI, and then drives on", "flee", 0},
    {VI_CAR, "Traffic Makes Way", "give_way", "Off|Auto Drive|Always", 0, "Not during missions", "way", 0},
    {VI_CAR, "Flash at Cars Ahead", "auto_flash", "Off|Headlights|And indicators", 0, "When the traffic is to make way", "flash", 0},
    {VI_CAR, "Quiet Siren", "quiet_siren", VI_OFFON, "The traffic reacts as to a police car. No sound, no blue lights", "quiet", 0},
    {VI_CAR, "Cinematic Camera", "cinematic_drive", "The game's own|After Speed 3|At once", 0, "When Speed it up (Jason) drives there", "cine", 0},
    {VI_RACE, "Leonida: Speed", "leonida_speed", "80 km/h|120 km/h|150 km/h|180 km/h|250 km/h|320 km/h|432 km/h", "80|120|150|180|250|320|432", "With driving type Leonida", 0, 0},
    {VI_RACE, "Leonida: Style", "leonida_style", "By the rules|Hurried|As Jason", 0, "With driving type Leonida. Hurried: through red lights", 0, 0},
    {VI_RACE, "Leonida: Nitrous", "leonida_nitro", VI_OFFON, "With driving type Leonida, on straights", 0, 0},
    {VI_HELP, "Acceleration", "engine_power", "The car's own|x1.25|x1.5|x2|x3|Max (x5)", 0, "Cheat: more engine power", 0, 0},
    {VI_HELP, "Speed", "top_speed", "The car's own|+10 %|+20 %|+30 %|Max (+40 %)", 0, "Cheat: for every car you drive", 0, 0},
    {VI_HELP, "Asphalt Handling", "grip", "The car's own|x1.5|x2|Max (x3)", 0, "Cheat: grip on the road, the faster the more", 0, 0},
    {VI_HELP, "Off-Road Handling", "grip_offroad", "The car's own|x1.5|x2|Max (x3)", 0, "Cheat: the same beside the road", 0, 0},
    {VI_HELP, "Brake Strength", "brake_strength", "The car's own|x1.25|x1.5|x2|x2.5|x3", 0, "Cheat: your own braking, stronger", 0, 0},
    {VI_RACE, "Unlimited Nitrous", "unlimited_nitrous", VI_OFFON, "Cheat: in every vehicle you drive, fitted when it has none", 0, 0},
    {VI_HELP, "Strength", "sturdy_vehicle", VI_OFFON, "Cheat: axles hold, wheels stay on, the engine does not wear", 0, 0},
    {VI_HELP, "Tyres Never Burst", "tyres_never_burst", VI_OFFON, "Cheat: bullets and kerbs do not take the tyres", 0, 0},
    {VI_DO, "Fit Armour", "/api/car?c=armour", 0, 0, "Bulletproof glass, tyres and body", 0, 0},
    {VI_DO, "Remove Armour", "/api/car?c=unarmour", 0, 0, "", 0, 0},
    {VI_DO, "Add $100,000 Cash", "/api/car?c=cash&n=100000", 0, 0, "The game puts it in itself, as often as you like", 0, 0},
    {VI_DO, "Add $300,000 to Bank", "/api/car?c=bank&n=300000", 0, 0, "The bank holds $2,000,000 at most", 0, 0},
    {VI_HELP, "Seat Belt", "seatbelt", VI_OFFON, "You are never thrown out", 0, 0},
    {VI_HELP, "Indicators", "auto_indicators", VI_OFFON, "AutoDrive 2.0 signals its turns", 0, 0},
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
