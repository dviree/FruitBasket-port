// VI Patches: the patches of VIREE VI, and whether each is in the game now.
#include <stdio.h>
#include <string.h>
#include "../viree/viree.h"
#define P(title, key, hint) {VI_CFG, title, key, VI_OFFON, hint, 0, 0}
const struct vi_row vi_rows[] = {
    P("Sky and Side Light Fix", "sky_and_side_lighting_fix", "Not together with No Dark Edges"),
    P("No Dark Edges", "no_dark_edges", "Not together with Sky and Side Light Fix"),
    P("PSSR Sky Flash Fix (Pro)", "pssr_sky_flash_fix_ps5_pro", ""),
    P("Water Sun Fix", "water_sun_fix", "Clouds dim the sun on the water"),
    P("No Motion Blur", "no_motion_blur", ""),
    P("No Depth of Field", "no_depth_of_field", ""),
    P("No Vignette", "no_vignette", ""),
    P("No Lens Flare", "no_lens_flare", ""),
    P("First Person", "first_person", ""),
    P("Smooth Steering", "smooth_steering", ""),
    P("Skip Intro Logos", "skip_intro_logos", ""),
    P("Autosave Every 5 Minutes", "autosave_every_5_minutes", ""),
    P("Close Game Fix", "close_game_fix", ""),
    P("Remote Play Vibration Fix", "remote_play_vibration_fix", ""),
    P("Max Focus", "max_focus_save", "4/4 in the save. Off gives your own level back"),
    P("Max Relationship", "max_relationship", ""),
    P("Max Criminal Profile", "max_criminal_profile", ""),
    P("Remove Regional Censorship", "remove_regional_censorship", ""),
    P("Coke Baggie", "coke_baggie", "Needs Remove Regional Censorship"),
    P("Manifesticks", "manifesticks", "In the shops, 5 dollars. Needs Remove Regional Censorship"),
    P("Sprint Indoors", "sprint_indoors", "Hotels, houses and shops"),
    P("Hotel Teleport", "hotel_travel", "D-pad at the door"),
    P("Mandy Replaces Lucia", "mandy_replaces_lucia", ""),
    P("Updates by Itself", "auto_update", "Through Payload Manager, when the game is closed"),
};
const int vi_nrows = sizeof vi_rows / sizeof *vi_rows;
const char vi_extra[] = "/api/patches";
void vi_now(char *out, size_t n, const char *st, const char *extra) {
    char v[24], p[8], g[8];
    (void)extra;
    vi_json(st, "version", v, sizeof v); vi_json(st, "patches", p, sizeof p);
    if (vi_json(st, "game", g, sizeof g)[0] != '1') snprintf(out, n, "VIREE VI %s. The game is not running", v);
    else snprintf(out, n, "VIREE VI %s. %s patches in the game", v, p);
}
void vi_hint(int row, char *out, size_t n, const char *st, const char *extra) {   // "key":["state","why","with"]
    static const struct { const char *is, *say; } S[] = {{"on", "In the game now"}, {"wait", "Goes in with the game"}, {"off", "Off"},
        {"restart", "Restart the game to get it"}, {"stays", "Restart the game to take it out"}, {"skip", "Left out"}};
    static const struct { const char *is, *say; } W[] = {{"conflict", "does not go with another one"}, {"later", "goes in 45 seconds after the start"},
        {"busy", "another mod uses its place"}, {"code", "the game's code looks different"}, {"write", "restart the game"}, {"unmapped", "not for this version of the game"},
        {"build", "unknown version of the game"}, {"region", "start VIREE VI before the game"}, {"search", "looks for its place"}};
    char k[60], s[12] = "", w[16] = "";
    (void)st;
    snprintf(k, sizeof k, "\"%s\":[\"", vi_rows[row].key);
    const char *p = strstr(extra, k);
    if (!p || sscanf(p + strlen(k), "%11[a-z]\",\"%15[a-z]", s, w) < 1) return;
    for (size_t i = 0; i < sizeof S / sizeof *S; i++) if (!strcmp(S[i].is, s)) snprintf(out, n, "%s", S[i].say);
    for (size_t i = 0; i < sizeof W / sizeof *W && strcmp(s, "on"); i++) if (!strcmp(W[i].is, w)) snprintf(out + strlen(out), n - strlen(out), ": %s", W[i].say);
}
