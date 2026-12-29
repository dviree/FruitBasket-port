// VI Weather: the weather and the snow of VIREE VI.
#include <stdio.h>
#include <string.h>
#include "../viree/viree.h"
const struct vi_row vi_rows[] = {
    {VI_CFG, "Weather", "weather_lock", "The game's own|Sunny|Clouds|Overcast|Dark Overcast|Misty|Fog|Drizzle|Shower|Rain|Thunder|Thunderstorm|Hurricane|Sandstorm",
     "off|sunny|clouds|overcast|dark_overcast|misty|fog|drizzle|shower|rain|thunder|thunderstorm|hurricane|sandstorm", "Always this weather. Changes while you play", 0, 0},
    {VI_CFG, "Snow", "weather_snow", VI_OFFON, "Snowfall and snow on the ground. The weather stands still with it", 0, "weather_markov=0"},
    {VI_CFG, "Amount of Snow", "snow_intensity", "Light|Normal|Heavy", "1|2|3", "", 0, 0},
    {VI_CFG, "Changing Weather", "weather_markov", VI_OFFON, "VIREE VI chooses the weather. From the next start of the game", 0, "weather_snow=0"},
    {VI_CFG, "Game Hours per Weather", "weather_hold_hours", "By minutes|1|2|3|4|6|8|12|24|48", "0|1|2|3|4|6|8|12|24|48", "For Changing Weather. From the next start of the game", 0, 0},
    {VI_CFG, "Minutes per Weather", "weather_interval_min", "5|10|15|20|30|45|60", "5|10|15|20|30|45|60", "For Changing Weather, with hours set to By minutes", 0, 0},
    {VI_CFG, "Leonida Weather Fix", "leonida_weather_fix", VI_OFFON, "Frees weather that is stuck, the season follows the story", 0, 0},
    {VI_CFG, "Rain Fix", "rain_fix", VI_OFFON, "Rainy days really rain", 0, 0},
    {VI_CFG, "Heavy Thunder", "heavy_thunder", VI_OFFON, "Heavier rain in thunderstorms", 0, 0},
    {VI_CFG, "Full Weather Fix (181 Days)", "full_weather_fix_181_days", VI_OFFON, "From the next start of the game", 0, 0},
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "";
void vi_now(char *out, size_t n, const char *st, const char *extra) {
    char g[8], l[32], s[8];
    (void)extra;
    vi_json(st, "weather_lock", l, sizeof l); vi_json(st, "snow", s, sizeof s); vi_json(st, "game", g, sizeof g);
    for (char *p = l; *p; p++) if (*p == '_') *p = ' ';
    snprintf(out, n, "%s%s%s", !strcmp(l, "off") ? "The game's own weather" : "Always ", !strcmp(l, "off") ? "" : l, s[0] == '1' ? ", snow" : "");
    if (g[0] != '1') snprintf(out + strlen(out), n - strlen(out), ". The game is not running");
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) { (void)row; (void)out; (void)n; (void)st; (void)extra; }
