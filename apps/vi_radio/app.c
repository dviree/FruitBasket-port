// VI Radio: your own music, played by VIREE VI.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../viree/viree.h"
const struct vi_row vi_rows[] = {
    {VI_DO, "Next Song", "/api/radio?c=next", 0, 0, "", 0, 0},
    {VI_DO, "Previous Song", "/api/radio?c=prev", 0, 0, "", 0, 0},
    {VI_DO, "Pause", "/api/radio?c=pause", 0, 0, "", 0, 0},
    {VI_DO, "Play", "/api/radio?c=resume", 0, 0, "", 0, 0},
    {VI_RADIO, "Volume", "radio_volume", "0 %|10 %|20 %|30 %|40 %|50 %|60 %|70 %|80 %|90 %|100 %", "0|10|20|30|40|50|60|70|80|90|100", "", "vol", 0},
    {VI_CFG, "Station on the Radio Wheel", "radio_station", VI_OFFON, "Your music is the station VIREE VI, last on the wheel", 0, 0},
    {VI_RADIO, "Plays", "radio_mode", "In a car|Everywhere", "car|always", "Without the station: turn the game's radio off", "mode", 0},
    {VI_CFG, "Custom Radio", "custom_radio", VI_OFFON, "Upload songs on the web page, port 4206", 0, 0},
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "";
void vi_now(char *out, size_t n, const char *st, const char *extra) {   // "playing 3/100 vol 83 mode always <title>"
    char r[300], v[8], how[12], title[200] = "";
    int at, of;
    (void)extra;
    if (sscanf(vi_json(st, "radio", r, sizeof r), "%11s %d/%d vol %*d mode %*s %199[^\n]", how, &at, &of, title) >= 3 && (!strcmp(how, "playing") || !strcmp(how, "paused")))
        snprintf(out, n, "%s%s", !strcmp(how, "paused") ? "Paused: " : "", title[0] ? title : "Playing");
    else if (vi_json(st, "radio_on", v, sizeof v)[0] != '1') snprintf(out, n, "The radio is off");
    else snprintf(out, n, "%s", atoi(vi_json(st, "songs", v, sizeof v)) ? "The player starts with the game" : "No songs yet");
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) {
    char s[24];
    (void)extra;
    if (strcmp(vi_rows[row].key, "radio_station")) return;
    vi_json(st, "station", s, sizeof s);
    snprintf(out, n, "%s", !strcmp(s, "playing") ? "Playing" : !strcmp(s, "ready") ? "Ready" : !strcmp(s, "waiting") ? "Waits for the game" : "");
}
