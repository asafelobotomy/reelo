// A stand-in libva (libva.so.2 and libva-drm.so.2) for tst_decoders. FAKE_VA is the list of
// "profile:entrypoint" pairs the card has, or "fail" for a card without a driver.
#include <stdlib.h>
#include <string.h>

static const char *conf(void) { const char *c = getenv("FAKE_VA"); return c ? c : ""; }
void *vaGetDisplayDRM(int fd) { static int d; return fd >= 0 ? &d : 0; }
int vaInitialize(void *d, int *a, int *b) { (void)d; *a = 1; *b = 24; return strcmp(conf(), "fail") ? 0 : -1; }
int vaTerminate(void *d) { (void)d; return 0; }
int vaMaxNumProfiles(void *d) { (void)d; return 40; }
int vaMaxNumEntrypoints(void *d) { (void)d; return 10; }
int vaQueryConfigProfiles(void *d, int *out, int *n)
{
    (void)d;
    *n = 0;
    for (const char *p = conf(); p && *p; p = strchr(p, ' ') ? strchr(p, ' ') + 1 : 0)
        out[(*n)++] = atoi(p);
    return 0;
}
int vaQueryConfigEntrypoints(void *d, int profile, int *out, int *n)
{
    (void)d;
    *n = 0;
    for (const char *p = conf(); p && *p; p = strchr(p, ' ') ? strchr(p, ' ') + 1 : 0)
        if (atoi(p) == profile)
            out[(*n)++] = atoi(strchr(p, ':') + 1);
    return 0;
}
void *vaSetInfoCallback(void *d, void *f, void *u) { (void)d; (void)f; (void)u; return 0; }
void *vaSetErrorCallback(void *d, void *f, void *u) { (void)d; (void)f; (void)u; return 0; }
