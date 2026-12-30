// The VIREE VI apps' own code: see viree.h. Reading and writing happen in jobs, so the phone never waits for the network.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include "phone.h"
#include "app_gen.h"
#include "viree.h"

int vi_port = 4206;       // VIREE VI's web page (the tests have their own)
#define MAXROWS 32
#define READ_S 2.0       // while the app is on the screen
#define SETTLE_S .35     // a value that is stepped through is sent once it stands still
enum { K_ON = 1, K_OFF, K_DO };

// VIREE VI's driving helps in the order of its web page (HPK there, HP_CFG in its main.c): one digit each. New ones come last there: an older VIREE VI gets as many as it knows
static const char *const HELPS[] = {"steady_launch", "steady_corner", "steady_bikes", "steady_rain", "engine_power", "sturdy_vehicle",
    "tyres_never_burst", "seatbelt", "auto_indicators", "brake_for_bends", "traction_control", "stability_control", "brake_strength",
    "launch_control", "launch_revs", "driving_times", "fast_reverse", "catch_slides", "gearbox", "grip", "top_speed", "max_performance",
    "grip_offroad", "steering_lock", "slide_grip", "stick_to_ground"};
#define NHELPS ((int)(sizeof HELPS / sizeof *HELPS))

struct state { int ok; char cfg[40000], status[3000], extra[9000]; };
struct post { int row, code; char path[200], body[160], said[200]; };

static struct state *g_s;                    // the last that was read (NULL: never)
static char g_val[MAXROWS][32];              // what each row shows, as config.txt has it
static unsigned char g_dirty[MAXROWS], g_sent[MAXROWS];
static double g_touch, g_read = -9, g_note_t = -9, g_now;
static int g_reading, g_posting, g_focus, g_seq, g_read_seq, g_failed;
static char g_note[220];

// ---- HTTP: one request, one answer ----
static int http(const char *method, const char *path, const char *body, char *out, size_t n) {   // the status code, -1: nobody there
    char req[600];
    struct sockaddr_in a;
    struct timeval tv = {4, 0};
    size_t k = 0;
    int code = -1, s = socket(AF_INET, SOCK_STREAM, 0);
    out[0] = 0;
    if (s < 0) return -1;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET; a.sin_port = htons((uint16_t)vi_port); a.sin_addr.s_addr = htonl(0x7f000001);
    int len = snprintf(req, sizeof req, "%s %s HTTP/1.1\r\nHost: 127.0.0.1\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n%s", method, path, strlen(body), body);
    if (len < (int)sizeof req && !connect(s, (struct sockaddr *)&a, sizeof a) && send(s, req, (size_t)len, 0) == len) {
        size_t cap = n + 512;
        char *b = malloc(cap + 1);
        while (b && k < cap && !phone_job_cancelled()) {
            ssize_t r = recv(s, b + k, cap - k, 0);
            if (r <= 0) break;
            k += (size_t)r;
        }
        if (b) {
            b[k] = 0;
            char *e = strstr(b, "\r\n\r\n"), *l = strstr(b, "Content-Length: ");
            if (e && l && l < e && sscanf(b, "HTTP/1.%*d %d", &code) == 1) {
                size_t want = strtoul(l + 16, NULL, 10), have = k - (size_t)(e + 4 - b);
                if (have < want || want >= n) code = -1;   // cut short
                else { memcpy(out, e + 4, want); out[want] = 0; }
            } else code = -1;
        }
        free(b);
    }
    close(s);
    return code;
}

// ---- reading what it gave ----
static int cfg_value(const char *cfg, const char *key, char *out, size_t n) {
    size_t kl = strlen(key);
    out[0] = 0;
    for (const char *l = cfg; l && *l; l = strchr(l, '\n'), l = l ? l + 1 : NULL)
        if (!strncmp(l, key, kl) && l[kl] == '=') {
            size_t v = strcspn(l + kl + 1, "\r\n");
            snprintf(out, n, "%.*s", (int)v, l + kl + 1);
            return 1;
        }
    return 0;
}
const char *vi_json(const char *json, const char *key, char *out, size_t n) {
    char q[48];
    size_t k = 0;
    snprintf(q, sizeof q, "\"%s\":", key);
    const char *p = json ? strstr(json, q) : NULL;
    out[0] = 0;
    if (!p) return out;
    p += strlen(q);
    if (*p != '"') { snprintf(out, n, "%.*s", (int)strcspn(p, ",}]"), p); return out; }
    for (p++; *p && *p != '"' && k + 1 < n; p++) {
        if (*p == '\\' && p[1]) p++;
        out[k++] = *p == '~' ? '-' : *p;   // (a ~ is a code in the game's text)
    }
    out[k] = 0;
    return out;
}
static int part(const char *list, int i, char *out, size_t n) {   // "Off|On": the i-th; 0: there is none
    while (i > 0 && list) { list = strchr(list, '|'); if (list) list++; i--; }
    out[0] = 0;
    if (!list || i < 0) return 0;
    snprintf(out, n, "%.*s", (int)strcspn(list, "|"), list);
    return 1;
}
static int choice(const struct vi_row *r, const char *val) {   // which of its choices that is, -1: none of them
    char a[48], b[32];
    for (int i = 0; part(r->names, i, a, sizeof a); i++) {
        if (r->vals) part(r->vals, i, b, sizeof b); else snprintf(b, sizeof b, "%d", i);
        if (!strcmp(b, val)) return i;
    }
    return -1;
}

// ---- the screen ----
static void note(const char *s) { snprintf(g_note, sizeof g_note, "%s", s); g_note_t = g_now; }
static void show(void) {
    char t[400] = "", h[400] = "";
    int n = g_s && g_s->ok ? vi_nrows : 0;
    for (int i = 0; i < n; i++) {
        const struct vi_row *r = &vi_rows[i];
        char v[48] = "";
        int c = -1;
        if (r->kind == VI_DO) snprintf(v, sizeof v, ">");
        else if (!g_val[i][0]) snprintf(v, sizeof v, "-");
        else if ((c = choice(r, g_val[i])) < 0 || !part(r->names, c, v, sizeof v)) snprintf(v, sizeof v, "%s", g_val[i]);
        phone_list_row(0, i, r->kind == VI_DO ? K_DO : !g_val[i][0] || !strcmp(g_val[i], "0") || !strcmp(g_val[i], "off") ? K_OFF : K_ON, r->title, v);
    }
    phone_list_count(0, n);
    if (!n) { phone_text(0, g_failed ? "VIREE VI does not answer. Start VIREE_VI.elf." : "Asking VIREE VI..."); phone_text(1, " "); return; }
    vi_now(t, sizeof t, g_s->status, g_s->extra);
    phone_text(0, t[0] ? t : " ");
    if (g_now - g_note_t < 5) { phone_text(1, g_note); return; }
    if (g_focus < 0 || g_focus >= n) g_focus = 0;
    vi_hint(g_focus, t, (t[0] = 0, sizeof t), g_s->status, g_s->extra);
    snprintf(h, sizeof h, "%s%s%s", vi_rows[g_focus].hint, t[0] && vi_rows[g_focus].hint[0] ? ". " : "", t);
    phone_text(1, h[0] ? h : " ");
}

// ---- reading ----
static void *read_all(void *arg) {
    struct state *s = calloc(1, sizeof *s);
    (void)arg;
    if (!s) return NULL;
    s->ok = http("GET", "/api/config", "", s->cfg, sizeof s->cfg) == 200 && http("GET", "/api/status", "", s->status, sizeof s->status) == 200 &&
            (!vi_extra[0] || http("GET", vi_extra, "", s->extra, sizeof s->extra) == 200);
    return s;
}
static void on_read(void *res, int status, void *arg) {
    struct state *s = res;
    (void)arg;
    g_reading = 0;
    if (status != PHONE_JOB_DONE || !s) { free(s); return; }
    if (g_read_seq != g_seq) { free(s); g_read = -9; return; }   // something was changed since it was asked for
    if (!s->ok) { if (!g_failed++) phone_log("VIREE VI does not answer on port %d", vi_port); }
    else {
        if (g_failed) phone_log("VIREE VI answers again");
        g_failed = 0;
        for (int i = 0; i < vi_nrows; i++) {
            char was[32];
            if (vi_rows[i].kind == VI_DO) continue;
            snprintf(was, sizeof was, "%s", g_val[i]);
            int there = cfg_value(s->cfg, vi_rows[i].key, g_val[i], sizeof g_val[i]);
            if (g_sent[i] && (!there || strcmp(was, g_val[i]))) {
                note(there ? "VIREE VI did not take that" : "This VIREE VI does not have it: update it");
                phone_log("%s: asked for %s, it says %s", vi_rows[i].key, was, there ? g_val[i] : "nothing");
            }
            g_sent[i] = 0;
        }
    }
    // it not answering once is no reason to take the list away; twice is
    if (s->ok || g_failed > 1 || !g_s) { free(g_s); g_s = s; } else free(s);
    show();
}

// ---- writing ----
static void *send_one(void *arg) {
    struct post *p = arg;
    p->code = http("POST", p->path, p->body, p->said, sizeof p->said);
    return p;
}
static void on_sent(void *res, int status, void *arg) {
    struct post *p = arg;
    (void)res;
    g_posting = 0; g_seq++; g_read = -9;   // read again, to see what it made of it
    if (status == PHONE_JOB_DONE) {
        phone_log("%s %s: %d %s", p->path, p->body, p->code, p->said);
        if (p->code != 200) { if (p->row >= 0) g_sent[p->row] = 0; note(p->code < 0 ? "VIREE VI does not answer" : p->said[0] ? p->said : "VIREE VI did not take that"); show(); }
    }
    free(p);
}
static int post(int row, const char *path, const char *body) {
    struct post *p = calloc(1, sizeof *p);
    if (!p) return -1;
    p->row = row;
    snprintf(p->path, sizeof p->path, "%s", path);
    snprintf(p->body, sizeof p->body, "%s", body);
    if (phone_job(send_one, p, on_sent) <= 0) { free(p); return -1; }
    g_posting = 1; g_seq++;
    return 0;
}
static int send_row(int i) {
    const struct vi_row *r = &vi_rows[i];
    char path[200], body[160] = "";
    switch (r->kind) {
    case VI_CAR: snprintf(path, sizeof path, "/api/car?c=set&%s=%s", r->param, g_val[i]); break;
    case VI_RACE: snprintf(path, sizeof path, "/api/race?k=%s&v=%s", r->key, g_val[i]); break;
    case VI_HELP: {
        char all[NHELPS + 1], v[32];
        int k = 0;
        for (; k < NHELPS; k++) {
            if (k >= 18 && !cfg_value(g_s->cfg, HELPS[k], v, sizeof v)) break;
            if (!cfg_value(g_s->cfg, HELPS[k], v, sizeof v) || v[0] < '0' || v[0] > '9' || v[1]) { note("This VIREE VI does not have it: update it"); g_read = -9; return 0; }
            all[k] = v[0];
            for (int j = 0; j < vi_nrows; j++) if (vi_rows[j].kind == VI_HELP && !strcmp(vi_rows[j].key, HELPS[k]) && g_val[j][0]) all[k] = g_val[j][0];
        }
        all[k] = 0;
        snprintf(path, sizeof path, "/api/car?c=set&help=%s", all);
        break; }
    default:
        if (r->kind == VI_RADIO && r->param) { snprintf(path, sizeof path, "/api/radio?%s=%s", r->param, g_val[i]); break; }
        snprintf(path, sizeof path, "/api/config");
        snprintf(body, sizeof body, "%s=%s\n%s%s", r->key, g_val[i], r->also && strcmp(g_val[i], "0") && strcmp(g_val[i], "off") ? r->also : "", r->also ? "\n" : "");
    }
    return post(i, path, body);
}
static void step(int i, int way) {
    const struct vi_row *r = &vi_rows[i];
    char b[48];
    int n = 0, c;
    if (!g_val[i][0]) { note("This VIREE VI does not have it: update it"); return; }
    while (part(r->names, n, b, sizeof b)) n++;
    c = choice(r, g_val[i]);
    c = c < 0 ? 0 : (c + way + n) % n;
    if (r->vals) part(r->vals, c, g_val[i], sizeof g_val[i]); else snprintf(g_val[i], sizeof g_val[i], "%d", c);
    g_dirty[i] = 1; g_touch = g_now; g_seq++;
    g_note_t = -9;
}

void app_init(void) { show(); }
void app_tick(double now) {
    g_now = now;
    if (!g_posting && now - g_touch > SETTLE_S)
        for (int i = 0; i < vi_nrows; i++) if (g_dirty[i]) {
            g_dirty[i] = 0; g_sent[i] = 1;
            if (send_row(i)) { g_dirty[i] = 1; g_sent[i] = 0; g_touch = now; }   // no room for a job: in a moment
            break;
        }
    int waits = g_posting;
    for (int i = 0; i < vi_nrows; i++) waits |= g_dirty[i];
    if (!waits && !g_reading && phone_shown() && now - g_read > READ_S) {
        g_read = now; g_read_seq = g_seq;
        g_reading = phone_job(read_all, NULL, on_read) > 0;
    }
    static double last;
    if (now - last > .9) { last = now; show(); }
}
void app_event(int ev) {
    g_now = phone_now();
    if (ev == PHONE_EV_SHOWN) { g_read = -9; return; }
    if (ev == PHONE_EV_TAB_L1 || ev == PHONE_EV_TAB_R1) {
        int to = g_focus + (ev == PHONE_EV_TAB_R1 ? VI_PAGE : -VI_PAGE);
        if (!g_s || !g_s->ok) return;
        g_focus = to < 0 ? 0 : to >= vi_nrows ? vi_nrows - 1 : to;
        phone_list_focus(0, g_focus); show(); return;
    }
    int left = PHONE_EV_IS_ROW_LEFT(ev), i = PHONE_EV_ROW_OF(ev);
    if (PHONE_EV_IS_ROW_FOCUS(ev)) { if (i < vi_nrows) g_focus = i; show(); return; }
    if ((!PHONE_EV_IS_ROW(ev) && !left) || i >= vi_nrows || !g_s || !g_s->ok) return;
    g_focus = i;
    if (vi_rows[i].kind != VI_DO) step(i, left ? -1 : 1);
    else if (left) return;
    else if (g_posting || post(-1, vi_rows[i].key, "")) note("Busy, press again");
    else note(vi_rows[i].param ? vi_rows[i].param : "Asked");
    show();
}
void app_stop(void) { free(g_s); g_s = NULL; }
