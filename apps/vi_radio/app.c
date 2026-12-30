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
    {VI_DO, "Next Playlist", "/api/radio?c=nextlist", 0, 0, "One folder is one playlist, each keeps its place", 0, 0},
    {VI_DO, "Previous Playlist", "/api/radio?c=prevlist", 0, 0, "", 0, 0},
    {VI_RADIO, "Volume", "radio_volume", "0 %|10 %|20 %|30 %|40 %|50 %|60 %|70 %|80 %|90 %|100 %", "0|10|20|30|40|50|60|70|80|90|100", "", "vol", 0},
    {VI_RADIO, "Shuffle", "radio_shuffle", VI_OFFON, "The songs in a random order. The player starts anew", "shuffle", 0},
    {VI_CFG, "Station on the Radio Wheel", "radio_station", VI_OFFON, "Your music is the station VIREE VI, last on the wheel", 0, 0},
    {VI_RADIO, "Plays", "radio_mode", "In a car|Everywhere", "car|always", "Without the station: turn the game's radio off", "mode", 0},
    {VI_CFG, "Radio On", "custom_radio", VI_OFFON, "The player starts 15 seconds after the game", 0, 0},
    {VI_DO, "Restart the Player", "/api/radio?c=start", 0, 0, "After you have added songs: web page, port 4206", 0, 0},
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "";
void vi_now(char *out, size_t n, const char *st, const char *extra) {   // "playing 3/100 vol 83 mode always <title>"
    char r[300], v[8], how[12], title[200] = "", pl[60] = "";
    int at, of;
    (void)extra;
    if (sscanf(vi_json(st, "radio", r, sizeof r), "%11s %d/%d vol %*d mode %*s %199[^\n]", how, &at, &of, title) >= 3 && (!strcmp(how, "playing") || !strcmp(how, "paused")))
    {
        if (atoi(vi_json(st, "playlists", v, sizeof v)) > 1) vi_json(st, "playlist", pl, sizeof pl);
        snprintf(out, n, "%s%.70s (%d of %d%s%.40s)", !strcmp(how, "paused") ? "Paused: " : "", title[0] ? title : "Playing", at, of, pl[0] ? ", " : "", pl);
    }
    else if (vi_json(st, "radio_on", v, sizeof v)[0] != '1') snprintf(out, n, "The radio is off");
    else if (atoi(vi_json(st, "radio_running", v, sizeof v))) snprintf(out, n, "The player is starting");
    else snprintf(out, n, "%s", atoi(vi_json(st, "songs", v, sizeof v)) ? "The player starts with the game" : "No songs yet");
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) {
    char s[60], c[8];
    (void)extra;
    if (strstr(vi_rows[row].key, "list")) {
        if (atoi(vi_json(st, "playlists", c, sizeof c)) > 0) { char k[8]; snprintf(out, n, "Now: %s, %d of %s", vi_json(st, "playlist", s, sizeof s), atoi(vi_json(st, "list", k, sizeof k)) + 1, c); }
        return;
    }
    if (strcmp(vi_rows[row].key, "radio_station")) return;
    vi_json(st, "station", s, sizeof s);
    snprintf(out, n, "%s", !strcmp(s, "playing") ? "Playing" : !strcmp(s, "ready") ? "Ready" : !strcmp(s, "waiting") ? "Waits for the game" : !strcmp(s, "nomusic") ? "No songs yet" : "");
}
