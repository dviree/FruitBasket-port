// VIREE_VI-apps.elf: puts the five VIREE VI apps in at once, each as its own installer would (sdk/runtime/install.c), and
// starts them through the ELF loader. FruitBasket has to run; it starts them by itself from then on.
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
#include "proto.h"
#include "fbnotify.h"
#include "all_gen.h"
#define APP(slug, N) {slug, {{"app.elf", N##_ELF, N##_ELF_SIZE}, {"app.json", N##_JSON, N##_JSON_SIZE}, {"icon.bc7", N##_ICON, N##_ICON_SIZE}}}
static const struct { const char *slug; struct { const char *name; const uint8_t *b; size_t n; } f[3]; } APPS[] = {
    APP("vi_car", CAR), APP("vi_race", RACE), APP("vi_patches", PATCHES), APP("vi_weather", WEATHER), APP("vi_radio", RADIO)};
#define N ((int)(sizeof APPS / sizeof *APPS))

static int put(const char *dir, const char *name, const uint8_t *b, size_t n) {   // whole, or not at all
    char tmp[200], to[200];
    snprintf(tmp, sizeof tmp, "%s/.%s.tmp", dir, name); snprintf(to, sizeof to, "%s/%s", dir, name);
    FILE *f = fopen(tmp, "wb");
    if (!f) return -1;
    int ok = fwrite(b, 1, n, f) == n;
    ok &= fflush(f) == 0; fsync(fileno(f)); ok &= fclose(f) == 0;
    if (!ok || rename(tmp, to)) { unlink(tmp); return -1; }
    return 0;
}
static int start(const uint8_t *b, size_t n) {
    struct sockaddr_in a;
    int s = socket(AF_INET, SOCK_STREAM, 0), r;
    if (s < 0) return -1;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET; a.sin_port = htons(9021); a.sin_addr.s_addr = htonl(0x7f000001);
    r = connect(s, (struct sockaddr *)&a, sizeof a) ? -1 : 0;
    for (size_t o = 0; !r && o < n;) { ssize_t w = write(s, b + o, n - o); if (w <= 0) r = -1; else o += (size_t)w; }
    close(s);
    return r;
}
int main(void) {
    int in = 0, runs = 0;
    char msg[160];
    mkdir(FB_ROOT, 0777); mkdir(FB_APPS, 0777);
    for (int i = 0; i < N; i++) {
        char dir[120];
        int bad = 0;
        snprintf(dir, sizeof dir, "%s/%s", FB_APPS, APPS[i].slug);
        mkdir(dir, 0777);
        for (int k = 0; k < 3 && !bad; k++) bad = put(dir, APPS[i].f[k].name, APPS[i].f[k].b, APPS[i].f[k].n);
        if (bad) continue;
        in++;
        if (!start(APPS[i].f[0].b, APPS[i].f[0].n)) runs++;
        usleep(700000);
    }
    if (in < N) snprintf(msg, sizeof msg, "VIREE VI apps: only %d of %d could be installed", in, N);
    else if (runs < N) snprintf(msg, sizeof msg, "VIREE VI apps are installed. They start with FruitBasket");
    else snprintf(msg, sizeof msg, "VIREE VI apps are in the phone: Car, Race, Patches, Weather, Radio");
    fb_notify_send(msg);
    return in < N;
}
