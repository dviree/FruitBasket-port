// The VIREE VI apps on a PC, against a small stand-in for VIREE VI's web page with its real config.txt (test_config.txt:
// what VIREE VI writes by itself). Every setting is stepped all the way round and each value has to arrive there.
#pragma once
#undef NDEBUG
#include <arpa/inet.h>
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "phone_desktop.h"
#include "app_gen.h"
#include "viree.h"
extern int vi_port;
static char T_cfg[40000], T_last[256];
static const char *T_status = "{\"version\":\"v9.9.9\",\"game\":1,\"patches\":14,\"radio_on\":1,\"station\":\"ready\",\"songs\":3,\"playlists\":3,\"playlist\":\"Jul\",\"list\":1,\"radio_running\":1,\"radio\":\"playing 3/100 vol 83 mode always A ~ \\\"B\\\"\","
    "\"weather_lock\":\"dark_overcast\",\"snow\":1,\"armour\":\"on 3 3\",\"drive\":\"on the way\",\"driving\":1,\"money\":\"+$100000, cash now $100500\",\"travel\":\"\"}";
static const char *T_extra = "{\"on\":1,\"drives\":1,\"speed\":120,\"target\":150,\"state\":\"drives\",\"game\":1,\"p\":{\"no_dark_edges\":[\"skip\",\"conflict\",\"sky_and_side_lighting_fix\"],\"first_person\":[\"restart\",\"\",\"\"]}}";
static volatile int T_refuse, T_quit, T_ls;
static pthread_mutex_t T_mx = PTHREAD_MUTEX_INITIALIZER;

static int t_get(const char *key, char *out) {
    char q[64]; snprintf(q, sizeof q, "\n%s=", key);
    char *p = strstr(T_cfg, q);
    if (!p) return 0;
    sscanf(p + strlen(q), "%31[^\n]", out);
    return 1;
}
static void t_set(const char *key, const char *v) {
    char q[64]; static char b[40000]; snprintf(q, sizeof q, "\n%s=", key);
    char *p = strstr(T_cfg, q);
    if (!p) { printf("no such key: %s\n", key); return; }
    p += strlen(q);
    snprintf(b, sizeof b, "%s%s", v, strchr(p, '\n'));
    strcpy(p, b);
}
static int t_do(char *path, char *body, const char **out) {
    static const char *const CAR[][2] = {{"type", "autodrive_type"}, {"semi", "semi_auto_drive"}, {"way", "give_way"}, {"flee", "police_evasion"}, {"flash", "auto_flash"},
        {"quiet", "quiet_siren"}, {"cine", "cinematic_drive"}, {"rival", "race_difficulty"}, {"racer", "race_driver"}, {"fair", "fair_races"}};
    static const char *const H[] = {"steady_launch", "steady_corner", "steady_bikes", "steady_rain", "engine_power", "sturdy_vehicle", "tyres_never_burst", "seatbelt", "auto_indicators",
        "brake_for_bends", "traction_control", "stability_control", "brake_strength", "launch_control", "launch_revs", "driving_times", "fast_reverse", "catch_slides", "gearbox", "grip", "top_speed", "max_performance", "grip_offroad", "steering_lock", "slide_grip", "stick_to_ground"};
    char k[64], v[64];
    snprintf(T_last, sizeof T_last, "%s", path);
    *out = "ok";
    if (T_refuse) { *out = "The game is not running"; return 400; }
    if (!strcmp(path, "/api/config")) { for (char *l = strtok(body, "\n"); l; l = strtok(NULL, "\n")) if (sscanf(l, "%63[^=]=%63s", k, v) == 2) t_set(k, v); }
    else if (sscanf(path, "/api/race?k=%63[^&]&v=%63s", k, v) == 2) t_set(k, v);
    else if (sscanf(path, "/api/car?c=set&%63[^=]=%63s", k, v) == 2) {
        if (!strcmp(k, "help")) { char d[2] = ""; if (strlen(v) != 26) return 400; for (int i = 0; i < 26; i++) { d[0] = v[i]; t_set(H[i], d); } }
        else for (size_t i = 0; i < sizeof CAR / sizeof *CAR; i++) if (!strcmp(CAR[i][0], k)) t_set(CAR[i][1], v);
    } else if (sscanf(path, "/api/radio?%63[^=]=%63s", k, v) == 2) { if (!strcmp(k, "vol")) t_set("radio_volume", v); else if (!strcmp(k, "mode")) t_set("radio_mode", v); else if (!strcmp(k, "shuffle")) t_set("radio_shuffle", v); }
    return 200;
}
static void *t_serve(void *arg) {
    (void)arg;
    while (!T_quit) {
        int c = accept(T_ls, NULL, NULL); if (c < 0) break;
        static char req[8192], head[200]; char method[8] = "", path[256] = ""; size_t n = 0, want = 0; char *e = NULL;
        while (n < sizeof req - 1) {
            ssize_t r = read(c, req + n, sizeof req - 1 - n); if (r <= 0) break;
            n += (size_t)r; req[n] = 0;
            if ((e = strstr(req, "\r\n\r\n"))) { char *l = strstr(req, "Content-Length: "); want = l ? strtoul(l + 16, NULL, 10) : 0; if (n >= (size_t)(e + 4 - req) + want) break; }
        }
        sscanf(req, "%7s %255s", method, path);
        const char *out = ""; int code = 200;
        pthread_mutex_lock(&T_mx);
        if (!strcmp(method, "POST")) code = t_do(path, e + 4, &out);
        else out = !strcmp(path, "/api/config") ? T_cfg : !strcmp(path, "/api/status") ? T_status : T_extra;
        int h = snprintf(head, sizeof head, "HTTP/1.1 %d x\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n", code, strlen(out));
        if (write(c, head, h) != h || write(c, out, strlen(out)) < 0) {}
        pthread_mutex_unlock(&T_mx);
        close(c);
    }
    return NULL;
}
static void t_run(int ms) { for (; ms > 0; ms -= 100) { desktop_advance(100); assert(!desktop_wait_jobs(3000)); desktop_advance(0); } }
static const struct desktop_screen *t_start(pthread_t *th) {
    struct sockaddr_in a = {.sin_family = AF_INET, .sin_addr.s_addr = htonl(0x7f000001)}; socklen_t al = sizeof a;
    FILE *f = fopen("../../viree/test_config.txt", "r"); assert(f);
    T_cfg[fread(T_cfg, 1, sizeof T_cfg - 1, f)] = 0; fclose(f);
    T_ls = socket(AF_INET, SOCK_STREAM, 0);
    assert(!bind(T_ls, (struct sockaddr *)&a, sizeof a) && !listen(T_ls, 8) && !getsockname(T_ls, (struct sockaddr *)&a, &al));
    desktop_start(); desktop_caps(PH_CAP_EXT | PH_CAP_SHOWN);
    const struct desktop_screen *s = desktop_screen();
    vi_port = 1; desktop_phone(1, 1, 1); t_run(3000);
    assert(!s->row_count && strstr(s->texts[0], "does not answer"));
    vi_port = ntohs(a.sin_port); pthread_create(th, NULL, t_serve, NULL); t_run(3000);
    return s;
}
static void t_all(void) {
    pthread_t th; const struct desktop_screen *s = t_start(&th);
    assert(s->row_count == vi_nrows && vi_nrows <= PHONE_ROWS_MAX);
    { FILE *f = fopen("../layout.py", "r"); assert(f); char b[4000]; b[fread(b, 1, sizeof b - 1, f)] = 0; fclose(f); char *p = strstr(b, "rows="); assert(p);   // the page has a place for each
      if (atoi(p + 5) != vi_nrows) { printf("layout.py: %s, app.c has %d\n", p, vi_nrows); abort(); } }
    for (int i = 0; i < vi_nrows; i++) {
        const struct vi_row *r = &vi_rows[i]; char was[32], v[32], first[64];
        desktop_event(PHONE_EV_ROW_FOCUS(i));
        if (r->kind == VI_DO) {
            desktop_event(PHONE_EV_ROW_LEFT(i)); t_run(200); assert(strcmp(T_last, r->key));
            desktop_event(PHONE_EV_ROW(i)); t_run(300); assert(!strcmp(T_last, r->key)); continue;
        }
        if (!t_get(r->key, was)) { printf("not in config.txt: %s\n", r->key); abort(); }
        int n = 1; for (const char *p = r->names; *p; p++) n += *p == '|';
        if (r->vals) { int m = 1; for (const char *p = r->vals; *p; p++) m += *p == '|'; assert(m == n); }
        snprintf(first, sizeof first, "%s", s->rows[i].subtitle);
        size_t fl = strlen(first); const char *at = strstr(r->names, first);
        if (!at || !fl) { printf("%s=%s shows \"%s\"\n", r->key, was, first); abort(); }
        for (int k = 0; k < n; k++) {
            desktop_event(PHONE_EV_ROW(i)); t_run(800);
            assert(t_get(r->key, v));
            if (n > 1 && !strcmp(v, was) != (k == n - 1)) { printf("%s: %s after %d of %d steps from %s\n", r->key, v, k + 1, n, was); abort(); }
            if (strstr(s->texts[1], "did not") || strstr(s->texts[1], "update it")) { printf("%s: %s\n", r->key, s->texts[1]); abort(); }
        }
        assert(!strcmp(first, s->rows[i].subtitle));
        desktop_event(PHONE_EV_ROW_LEFT(i)); desktop_event(PHONE_EV_ROW(i)); t_run(800); assert(t_get(r->key, v) && !strcmp(v, was));   // back and on again: one value sent
        if (strlen(s->rows[i].title) + strlen(first) > 44) { printf("too long: %s %s\n", s->rows[i].title, first); abort(); }
    }
    desktop_event(PHONE_EV_ROW_FOCUS(0)); desktop_event(PHONE_EV_TAB_R1);   // L1 / R1: a page on and back
    assert(s->row_focus == (vi_nrows > VI_PAGE ? VI_PAGE : vi_nrows - 1)); desktop_event(PHONE_EV_TAB_L1); assert(!s->row_focus); desktop_event(PHONE_EV_TAB_L1); assert(!s->row_focus);
    for (int i = 0; i < 6; i++) desktop_event(PHONE_EV_TAB_R1);
    assert(s->row_focus == vi_nrows - 1);
    int k = 0; while (vi_rows[k].kind == VI_DO) k++;   // refused: it says so, and shows what is really set
    char was[64]; snprintf(was, sizeof was, "%s", s->rows[k].subtitle);
    T_refuse = 1; desktop_event(PHONE_EV_ROW(k)); t_run(600); assert(!strcmp(s->texts[1], "The game is not running")); t_run(2500); assert(!strcmp(was, s->rows[k].subtitle)); T_refuse = 0;
    T_quit = 1; shutdown(T_ls, SHUT_RDWR); close(T_ls); pthread_join(th, NULL); t_run(6000);
    assert(!s->row_count && strstr(s->texts[0], "does not answer"));   // VIREE VI is gone
    desktop_stop();
}
