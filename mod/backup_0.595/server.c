/* coop-server.exe: the co-op relay for Mafia: The City of Lost Heaven (coop_probe.asi, 0.594).
   Runs on the host's PC. The host's game starts it (hidden) when it creates the lobby and talks to it on
   127.0.0.1:<port>; the client connects to <host IP>:<port> as before. Every packet from the host goes to the client
   and every packet from the client goes to the host, at once. Two players: one host, one client.
   Port: "-port N" on the command line, else lobby_port in coop.ini next to this file, else 27801.
   "-parent PID": stop when that process (the host's game) ends.
   Log: coop-server.log next to this file (rewritten at every start, at most 1 MB).
   Run by hand (double click) it shows the same lines in its window. */
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef void *HANDLE; typedef int BOOL;
#define WINAPI __stdcall
#define IMP __declspec(dllimport)
IMP HANDLE WINAPI CreateMutexA(void *, BOOL, const char *);
IMP u32 WINAPI GetLastError(void);
IMP HANDLE WINAPI OpenProcess(u32, BOOL, u32);
IMP u32 WINAPI WaitForSingleObject(HANDLE, u32);
IMP char *WINAPI GetCommandLineA(void);
IMP HANDLE WINAPI GetStdHandle(u32);
IMP BOOL WINAPI WriteFile(HANDLE, const void *, u32, u32 *, void *);
IMP HANDLE WINAPI CreateFileA(const char *, u32, u32, void *, u32, u32, HANDLE);
IMP u32 WINAPI GetModuleFileNameA(HANDLE, char *, u32);
IMP u32 WINAPI GetPrivateProfileIntA(const char *, const char *, int, const char *);
IMP BOOL WINAPI SetConsoleTitleA(const char *);
IMP BOOL WINAPI SetPriorityClass(HANDLE, u32);
IMP HANDLE WINAPI GetCurrentProcess(void);
IMP void WINAPI ExitProcess(u32);
IMP u32 WINAPI GetTickCount(void);
IMP void WINAPI GetLocalTime(void *);
IMP BOOL WINAPI CloseHandle(HANDLE);
typedef struct { u16 family, port; u32 addr; u8 zero[8]; } sockaddr_in;
IMP int WINAPI WSAStartup(u16, void *);
IMP u32 WINAPI socket(int, int, int);
IMP int WINAPI bind(u32, const void *, int);
IMP int WINAPI sendto(u32, const void *, int, int, const void *, int);
IMP int WINAPI recvfrom(u32, void *, int, int, void *, int *);
IMP int WINAPI setsockopt(u32, int, int, const void *, int);

#define SRV_MAGIC 0x31565253u /* "SRV1": kind 0 = the host's hello (every 500 ms), 1 = the server's answer */
typedef struct { u32 magic, kind, port, ver; } pkt_srv;

static HANDLE g_out, g_log; static u32 g_logn;
static void wr(const char *s, u32 n) {
    u32 w;
    if (g_out && g_out != (HANDLE)-1) WriteFile(g_out, s, n, &w, 0);
    if (g_log && g_log != (HANDLE)-1 && g_logn < (1u << 20)) { WriteFile(g_log, s, n, &w, 0); g_logn += n; }
}
static void put(const char *s) { u32 n = 0; while (s[n]) n++; wr(s, n); }
static void putn(u32 v) { char t[12]; int i = 11; t[i] = 0; do { t[--i] = (char)('0' + v % 10); v /= 10; } while (v); put(t + i); }
static void put2(u32 v) { char t[3]; t[0] = (char)('0' + v / 10 % 10); t[1] = (char)('0' + v % 10); t[2] = 0; put(t); }
static void stamp(void) { u16 st[8]; GetLocalTime(st); put("["); put2(st[4]); put(":"); put2(st[5]); put(":"); put2(st[6]); put("] "); }
static void putaddr(const sockaddr_in *a) {
    putn(a->addr & 255); put("."); putn((a->addr >> 8) & 255); put("."); putn((a->addr >> 16) & 255); put("."); putn(a->addr >> 24);
    put(":"); putn(((a->port & 255) << 8) | (a->port >> 8));
}
static int same(const sockaddr_in *a, const sockaddr_in *b) { return a->addr == b->addr && a->port == b->port; }
static u32 num_after(const char *s, const char *key) {
    for (; *s; s++) {
        const char *a = s, *k = key; while (*k && *a == *k) { a++; k++; }
        if (*k) continue;
        while (*a == ' ') a++;
        u32 v = 0; while (*a >= '0' && *a <= '9') v = v * 10 + (u32)(*a++ - '0');
        return v;
    }
    return 0;
}
static u8 g_buf[65536];

void __stdcall srv_main(void) {
    char dir[300], path[320];
    u32 n = GetModuleFileNameA(0, dir, 280);
    while (n && dir[n - 1] != '\\' && dir[n - 1] != '/') n--;
    dir[n] = 0;
    g_out = GetStdHandle((u32)-11);
    { u32 j = 0; for (; j < n; j++) path[j] = dir[j]; const char *f = "coop-server.log"; while (*f) path[j++] = *f++; path[j] = 0;
      g_log = CreateFileA(path, 0x40000000u /* GENERIC_WRITE */, 1 /* share read */, 0, 2 /* CREATE_ALWAYS */, 0x80, 0); }
    const char *cmd = GetCommandLineA();
    u32 port = num_after(cmd, "-port"), ppid = num_after(cmd, "-parent");
    if (!port || port > 65535) {
        u32 j = 0; for (; j < n; j++) path[j] = dir[j]; const char *f = "coop.ini"; while (*f) path[j++] = *f++; path[j] = 0;
        port = GetPrivateProfileIntA("coop", "lobby_port", 27801, path);
        if (!port || port > 65535) port = 27801;
    }
    stamp(); put("Mafia co-op server 0.594, port "); putn(port); put(ppid ? " (started by the host's game)\r\n" : " (started by hand)\r\n");
    {   char mx[40]; const char *a = "MafiaCoopServer_"; u32 j = 0; while (*a) mx[j++] = *a++;
        char t[8]; int i = 7; t[i] = 0; u32 v = port; do { t[--i] = (char)('0' + v % 10); v /= 10; } while (v); while (t[i]) mx[j++] = t[i++]; mx[j] = 0;
        CreateMutexA(0, 0, mx);
        if (GetLastError() == 183 /* ERROR_ALREADY_EXISTS */) { stamp(); put("a server on this port is running already: this one stops\r\n"); ExitProcess(0); }
    }
    {   char title[64]; const char *a = "Mafia co-op server - port "; u32 j = 0; while (*a) title[j++] = *a++;
        char t[8]; int i = 7; t[i] = 0; u32 v = port; do { t[--i] = (char)('0' + v % 10); v /= 10; } while (v); while (t[i]) title[j++] = t[i++]; title[j] = 0;
        SetConsoleTitleA(title); }
    SetPriorityClass(GetCurrentProcess(), 0x80 /* HIGH_PRIORITY_CLASS: packets go on at once */);
    u8 wsa[512];
    if (WSAStartup(0x0202, wsa) != 0) { stamp(); put("network start FAILED\r\n"); ExitProcess(1); }
    u32 s = socket(2, 2, 17);
    sockaddr_in me; me.family = 2; me.port = (u16)(((port & 255) << 8) | (port >> 8)); me.addr = 0; for (int k = 0; k < 8; k++) me.zero[k] = 0;
    if (s == 0xFFFFFFFFu || bind(s, &me, sizeof(me)) != 0) { stamp(); put("port "); putn(port); put(" is taken: the server cannot start\r\n"); ExitProcess(1); }
    { int sz = 1 << 20; setsockopt(s, 0xFFFF, 0x1002, &sz, 4); setsockopt(s, 0xFFFF, 0x1001, &sz, 4);
      int to = 100; setsockopt(s, 0xFFFF, 0x1006 /* SO_RCVTIMEO */, &to, 4); }
    HANDLE parent = ppid ? OpenProcess(0x00100000u /* SYNCHRONIZE */, 0, ppid) : 0;
    stamp(); put("listening on udp port "); putn(port); put(": the client joins with the host's IP and this port\r\n");

    sockaddr_in host, cl; int host_on = 0, cl_on = 0; u32 host_t = 0, cl_t = 0, last_hk = 0, last_st = GetTickCount(), refused_t = 0;
    u32 hc = 0, ch = 0, hcb = 0, chb = 0;
    for (;;) {
        sockaddr_in from; int fl = sizeof(from);
        int r = recvfrom(s, g_buf, sizeof(g_buf), 0, &from, &fl);
        u32 now = GetTickCount();
        if (r >= 4) {
            pkt_srv *p = (pkt_srv *)g_buf;
            if (r == (int)sizeof(pkt_srv) && p->magic == SRV_MAGIC) {
                if (p->kind == 0) {
                    if (!host_on || !same(&from, &host)) { stamp(); put("the host's game connected ("); putaddr(&from); put(")\r\n"); }
                    host = from; host_on = 1; host_t = now;
                    pkt_srv a; a.magic = SRV_MAGIC; a.kind = 1; a.port = port; a.ver = 594;
                    sendto(s, &a, sizeof(a), 0, &from, sizeof(from));
                }
            } else if (host_on && same(&from, &host)) {
                host_t = now;
                if (cl_on) { sendto(s, g_buf, r, 0, &cl, sizeof(cl)); hc++; hcb += (u32)r; }
            } else {
                if (cl_on && !same(&from, &cl)) {
                    if (now - cl_t < 10000) {   /* two players: a second client is not let in */
                        if (now - refused_t > 10000) { refused_t = now; stamp(); put("a second client was refused ("); putaddr(&from); put(")\r\n"); }
                        continue;
                    }
                    cl_on = 0;
                }
                if (!cl_on) { cl = from; cl_on = 1; stamp(); put("the client joined ("); putaddr(&from); put(")\r\n"); }
                cl_t = now;
                if (host_on) { sendto(s, g_buf, r, 0, &host, sizeof(host)); ch++; chb += (u32)r; }
            }
        }
        if (now - last_hk >= 500) {
            last_hk = now;
            if (parent && WaitForSingleObject(parent, 0) == 0) { stamp(); put("the host's game closed: the server stops\r\n"); ExitProcess(0); }
            if (cl_on && now - cl_t > 10000) { cl_on = 0; stamp(); put("the client left (nothing for 10 s)\r\n"); }
            if (host_on && now - host_t > 15000) { host_on = 0; stamp(); put("the host's game is gone (nothing for 15 s)\r\n"); }
            if (now - last_st >= 60000) {
                u32 sec = (now - last_st) / 1000; last_st = now;
                if (hc || ch) { stamp(); put("last "); putn(sec); put(" s: host -> client "); putn(hc); put(" packets ("); putn(hcb / 1024); put(" KB), client -> host ");
                    putn(ch); put(" packets ("); putn(chb / 1024); put(" KB)\r\n"); }
                hc = ch = hcb = chb = 0;
            }
        }
    }
}
