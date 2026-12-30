// The VIREE VI apps: what an app.c gives viree.c, which does the rest. An app is a table of rows. Everything goes through
// VIREE VI's own web page on this console (127.0.0.1:4206), as a browser would: nothing here touches the game.
#pragma once
#include <stddef.h>
enum vi_kind {
    VI_DO,      // starts something: POST path (key)
    VI_CAR,     // /api/car?c=set&<param>=
    VI_HELP,    // one of the driving helps: /api/car?c=set&help=, a digit for each of them (viree.c HELPS)
    VI_RACE,    // /api/race?k=<key>&v=
    VI_CFG,     // a line of config.txt: POST /api/config
    VI_RADIO    // a line of config.txt that the player hears of at once: POST /api/radio?<param>=, or without param as VI_CFG
};
struct vi_row {
    unsigned char kind;
    const char *title, *key;      // key: its name in config.txt; VI_DO: the path
    const char *names, *vals;     // "Off|On"; vals: what config.txt has for each of them (NULL: 0, 1, 2, ...)
    const char *hint, *param;
    const char *also;             // VI_CFG: written with it when it is turned on, e.g. "weather_markov=0"
};
#define VI_OFFON "Off|On", 0
#define VI_PAGE 7                 // rows on the screen at once: L1 and R1 move the selector by so many
extern const struct vi_row vi_rows[];
extern const int vi_nrows;
extern const char vi_extra[];     // one more path that is read with the settings ("" none)
void vi_now(char *out, size_t n, const char *status, const char *extra);          // the strip's first line
void vi_hint(int row, char *out, size_t n, const char *status, const char *extra); // more about a row, after its hint (out: empty)
// a value out of VIREE VI's JSON: a string without its quotes, or a number as it stands; "" when it is not there
const char *vi_json(const char *json, const char *key, char *out, size_t n);
