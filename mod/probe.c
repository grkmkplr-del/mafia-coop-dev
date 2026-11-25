/* coop_probe.asi: M2 probe for Mafia (2002) story co-op.
 *
 * Loaded by Ultimate ASI Loader from <game>\scripts\. Changes no game behaviour:
 * it checks the exact bytes at two script dispatch sites (build gate), detours them,
 * and logs every executed Mafia Script command to scripts\coop_probe.log.
 *
 * Target: Game.exe SHA-256 303eb95e...f298 (Steam app 40990). Addresses from our Ghidra
 * analysis (NOTES.md, "M1: script engine in Game.exe").
 * Licence: to be decided by the owner (Apache-2.0 suggested).
 * Built without the Windows SDK: clang --target=i686-pc-windows-msvc, lld-link, llvm-dlltool.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int BOOL;
typedef void *HANDLE;

#define WINAPI __stdcall
#define THISCALL __attribute__((thiscall))
#define IMP __declspec(dllimport)
IMP HANDLE WINAPI CreateFileA(const char *, u32, u32, void *, u32, u32, HANDLE);
IMP BOOL WINAPI CreateDirectoryA(const char *, void *);
IMP BOOL WINAPI CopyFileA(const char *, const char *, BOOL);
IMP BOOL WINAPI WriteFile(HANDLE, const void *, u32, u32 *, void *);
IMP BOOL WINAPI CloseHandle(HANDLE);
IMP BOOL WINAPI ReadFile(HANDLE, void *, u32, u32 *, void *);
IMP u32 WINAPI GetFileSize(HANDLE, u32 *);
IMP BOOL WINAPI FlushFileBuffers(HANDLE);
IMP u32 WINAPI GetTickCount(void);
IMP BOOL WINAPI VirtualProtect(void *, u32, u32, u32 *);
IMP BOOL WINAPI FlushInstructionCache(HANDLE, const void *, u32);
IMP HANDLE WINAPI GetCurrentProcess(void);
IMP int WINAPI TerminateProcess(HANDLE, u32);
IMP HANDLE WINAPI GetModuleHandleA(const char *);
IMP u32 WINAPI GetModuleFileNameA(HANDLE, char *, u32);
IMP BOOL WINAPI DisableThreadLibraryCalls(HANDLE);
IMP u32 WINAPI GetCurrentProcessId(void);
IMP u32 WINAPI GetPrivateProfileIntA(const char *, const char *, int, const char *);
IMP BOOL WINAPI IsBadReadPtr(const void *, u32);
IMP int WINAPI lstrcmpiA(const char *, const char *);
IMP HANDLE WINAPI CreateThread(void *, u32, u32(WINAPI *)(void *), void *, u32, u32 *);
IMP HANDLE WINAPI OpenThread(u32, int, u32);   /* 0.305: game-thread sampler */
IMP u32 WINAPI SuspendThread(HANDLE);
IMP u32 WINAPI ResumeThread(HANDLE);
IMP int WINAPI GetThreadContext(HANDLE, void *);
IMP u32 WINAPI GetCurrentThreadId(void);
IMP void WINAPI Sleep(u32);
IMP HANDLE WINAPI CreateMutexA(void *, BOOL, const char *);
IMP u32 WINAPI GetLastError(void);
IMP void *WINAPI AddVectoredExceptionHandler(u32, long(WINAPI *)(void *));
IMP u32 WINAPI GetPrivateProfileStringA(const char *, const char *, const char *, char *, u32, const char *);
IMP BOOL WINAPI WritePrivateProfileStringA(const char *, const char *, const char *, const char *);
/* user32 */
IMP HANDLE WINAPI FindWindowExA(HANDLE, HANDLE, const char *, const char *);
IMP u32 WINAPI GetWindowThreadProcessId(HANDLE, u32 *);
IMP BOOL WINAPI SetWindowPos(HANDLE, HANDLE, int, int, int, int, u32);
typedef struct { HANDLE hwnd; u32 msg, wp, lp, time; int x, y; } MSG_;
typedef struct { int l, t, r, b; } RECT_;
IMP BOOL WINAPI PeekMessageA(MSG_ *, HANDLE, u32, u32, u32);
IMP BOOL WINAPI TranslateMessage(const MSG_ *);
IMP u32 WINAPI DispatchMessageA(const MSG_ *);
IMP HANDLE WINAPI GetDC(HANDLE);
IMP int WINAPI ReleaseDC(HANDLE, HANDLE);
IMP BOOL WINAPI GetClientRect(HANDLE, RECT_ *);
IMP int WINAPI FillRect(HANDLE, const RECT_ *, HANDLE);
typedef struct { u32 style; void *proc; int cls, wnd; HANDLE inst, icon, cursor, brush; const char *menu, *name; } WNDCLASSA_;
typedef struct { HANDLE dc; BOOL erase; RECT_ rc; BOOL restore, incupdate; u8 reserved[32]; } PAINTSTRUCT_;
IMP u16 WINAPI RegisterClassA(const WNDCLASSA_ *);
IMP HANDLE WINAPI CreateWindowExA(u32, const char *, const char *, u32, int, int, int, int, HANDLE, HANDLE, HANDLE, void *);
IMP long WINAPI DefWindowProcA(HANDLE, u32, u32, long);
IMP BOOL WINAPI ShowWindow(HANDLE, int);
IMP BOOL WINAPI DestroyWindow(HANDLE);
IMP BOOL WINAPI SetWindowTextA(HANDLE, const char *);
IMP BOOL WINAPI EnableWindow(HANDLE, BOOL);
IMP long WINAPI SetWindowLongA(HANDLE, int, long);
IMP short WINAPI GetAsyncKeyState(int);
IMP short WINAPI GetKeyState(int);
IMP int WINAPI ToAscii(u32, u32, const u8 *, u16 *, u32);
IMP u32 WINAPI MapVirtualKeyA(u32, u32);
IMP void *WINAPI GetProcAddress(HANDLE, const char *);
IMP HANDLE WINAPI LoadLibraryA(const char *);
IMP HANDLE WINAPI GetForegroundWindow(void);
IMP long WINAPI CallWindowProcA(void *, HANDLE, u32, u32, long);
IMP BOOL WINAPI GetWindowRect(HANDLE, RECT_ *);
IMP HANDLE WINAPI BeginPaint(HANDLE, PAINTSTRUCT_ *);
IMP BOOL WINAPI EndPaint(HANDLE, const PAINTSTRUCT_ *);
/* gdi32 */
IMP BOOL WINAPI TextOutA(HANDLE, int, int, const char *, int);
IMP u32 WINAPI SetTextColor(HANDLE, u32);
IMP int WINAPI SetBkMode(HANDLE, int);
IMP HANDLE WINAPI GetStockObject(int);
/* ws2_32 */
typedef struct { unsigned short family, port; u32 addr; u8 zero[8]; } sockaddr_in;
IMP int WINAPI WSAStartup(unsigned short, void *);
IMP u32 WINAPI socket(int, int, int);
IMP int WINAPI bind(u32, const void *, int);
IMP int WINAPI sendto(u32, const void *, int, int, const void *, int);
IMP int WINAPI recvfrom(u32, void *, int, int, void *, int *);
IMP int WINAPI ioctlsocket(u32, long, u32 *);
IMP int WINAPI setsockopt(u32, int, int, const void *, int);
IMP int WINAPI closesocket(u32);

/* ---- hook sites (Game.exe, image base 0x400000) ---- */
#define BASE_SITE 0x0046D3FEu /* mov eax,[eax]; dec eax; cmp eax,0x18b */
#define BASE_BACK 0x0046D406u /* ja default */
#define ENEMY_SITE 0x0051FE13u /* mov edx,[ecx+eax*8]; add edx,-0x1000 */
#define ENEMY_BACK 0x0051FE1Cu /* cmp edx,0x3f */
static const u8 BASE_BYTES[8] = {0x8B, 0x00, 0x48, 0x3D, 0x8B, 0x01, 0x00, 0x00};
static const u8 ENEMY_BYTES[9] = {0x8B, 0x14, 0xC1, 0x81, 0xC2, 0x00, 0xF0, 0xFF, 0xFF};
/* extra context bytes that must match too (the call before the base site, the jump tables after) */
static const u8 BASE_CTX[5] = {0xE8, 0x12, 0xEA, 0x00, 0x00};                    /* 0x46D3F9 call 0x47be10 */
static const u8 BASE_JT[7] = {0xFF, 0x24, 0x85, 0xBC, 0x99, 0x47, 0x00};         /* 0x46D40C */
static const u8 ENEMY_JT[7] = {0xFF, 0x24, 0x95, 0x40, 0x32, 0x52, 0x00};        /* 0x51FE2C */

/* ---- tiny log ---- */
static HANDLE g_log = (HANDLE)-1;
static char g_buf[8192];
static u32 g_len;
static u32 g_lastflush, g_lastsummary, g_t0;
static u32 g_lines;
#define LINE_LIMIT 40000u

static void flush(void) {
    u32 w;
    if (g_log != (HANDLE)-1 && g_len) WriteFile(g_log, g_buf, g_len, &w, 0);
    g_len = 0;
}
static void put(const char *s) {
    while (*s) {
        if (g_len >= sizeof(g_buf) - 1) flush();
        g_buf[g_len++] = *s++;
    }
}
static void putn(u32 v) {
    char t[12]; int i = 11; t[i] = 0;
    do { t[--i] = (char)('0' + v % 10); v /= 10; } while (v);
    put(t + i);
}
static void putx(u32 v) {
    char t[11]; int i = 10; t[i] = 0;
    do { t[--i] = "0123456789abcdef"[v & 15]; v >>= 4; } while (v);
    t[--i] = 'x'; t[--i] = '0';
    put(t + i);
}
static void putsafe(const char *s, int max) {
    char c[2] = {0, 0};
    for (int i = 0; i < max && s[i]; i++) {
        c[0] = (s[i] >= 32 && s[i] < 127) ? s[i] : '?';
        put(c);
    }
}

int _fltused = 0; /* no CRT: tells the linker floats are used */
static int g_log_commands; /* set from coop.ini after the build gate */
#include "effects.h"
/* ---- roles and script gating (M4) ---- */
volatile unsigned char g_gate_now; /* read by the stubs right after the C callback */
static int g_role = -1;            /* 0 host, 1 client */
static int g_gate_cfg = 1, g_gate_delay = 3000, g_gating;
static volatile u32 g_leaving_t;   /* 0.196: the client picked Exit in its in-game menu */
static u32 g_reload_t, g_last_recwait; /* client: last time this copy ran RECWAITFOREND (a cutscene is playing) */
static u32 g_blocked_base, g_blocked_enemy, g_eff_lines, g_mission_t, g_gate_mission;
#define EFF_LIMIT 6000u
/* NPC sync: mission actor vector at mission+0x124 (begin) / +0x128 (end); actor type +0x10, frame +0x68 */
#define ACT_MAGIC 0x3141434Du /* "MCA1" */
#define ACT_BONES 32
#define DOG_MAGIC 0x3147444Du /* "MDG1": host -> client, a dog (type 21) like an NPC (0.270) */
#define DOGHIT_MAGIC 0x3148444Du /* "MDH1": client -> host, damage the client did to a dog (0.270) */
typedef struct { u32 h; float b[7]; } act_bone;
typedef struct { u32 magic, seq, namehash, nb; char sector[32]; char name[32]; float pos[3], rot[4]; float energy; u32 vis; act_bone bones[ACT_BONES]; } pkt_act;   /* vis: frame shown (0.136) */
static int g_npc_on = 1, g_npc_ms = 33, g_npc_radius = 60, g_npc_budget = 40, g_npc_freeze = 1, g_npc_far = 250, g_npc_far_ms = 300;
static u32 g_npc_far_last;
static u32 g_upd_skipped, g_upd_called;
#define HIT_MAGIC 0x3148434Du /* "MCH1" */
#define PHIT_MAGIC 0x3248434Du /* "MCH2": host -> client, the client's Tommy (proxy on the host) was hit */
static int g_proxy_on;
static u32 g_proxy, g_proxy_mission, g_proxy_failed, g_proxy_hits, g_phit_rx;
/* 0.181: proxies of earlier scenes. A Retry keeps actors added by 0x53FEA0 (the mission+0xEC list showed one more
   "coop_puppet" per Retry): they stood where the client last was, hittable on the host. Frozen, sent under the map. */
static u32 g_stale[32], g_nstale;
static int is_stale(u32 a) { for (u32 i = 0; i < g_nstale; i++) if (g_stale[i] == a) return 1; return 0; }
static u32 g_cs_hold_last;   /* 0.172: forward (gate) */
static u32 g_cs_replayed_t, g_scene_t;   /* 0.175 */
static int g_cs_replay_hold;   /* 0.222: a host cutscene replayed here: keep applying the host's effects until the gate closes again */
static int g_dark;
static u32 g_cs_peer_busy_t;   /* 0.177: forward */
static int cs_playing(void);
static void aic_forget(void);   /* 0.355 */
static volatile u32 g_host_hud, g_host_hud_t, g_host_ingame_since, g_host_dead;
static u32 g_puppet, g_puppet_mission, g_puppet_failed, g_puppet_rseq;   /* 0.171: moved up */
static u32 g_puppet_parent, g_old_pup, g_old_pup_parent, g_old_pup_t;   /* 0.199: the puppet dropped on a scene change, to hide once it is known to be alive */
static void proxy_tick(u32 mission);
static void cc_tick(u32 mission, u32 me, u32 now);   /* 0.182: the client's own car */
static void copdiag_tick(u32 mission, u32 me, u32 now);   /* 0.192 */
static void install_cc_hook(void);
static u32 g_cc_car, g_cc_old[16], g_cc_nold;
static int cc_is_old(u32 a) { for (u32 i = 0; i < g_cc_nold; i++) if (g_cc_old[i] == a) return 1; return 0; }
static void install_player_hooks(void);
static int g_proxy_type = 27;
static void target_probe(u32 mission);
static void phit_recv(void *buf, int len);
#define WIPE_MAGIC 0x3150574Du /* "MWP1": host -> client, go dark and freeze */
#define DEAD_MAGIC 0x3144434Du /* "MCD1": client -> host, the client's Tommy died */
typedef struct { u32 magic, seq, epoch; } pkt_dead;
static void death_tick(u32 mission, u32 player);
static int okp(u32 p, u32 n);
static u32 g_menu_caller;
static volatile u32 g_menu_open;   /* 0.284: forward */
static void arrest_tick(u32 mission, u32 player);
static void actor_watch(u32 mission);
static void ground_watch(u32 mission);
static void items_tick(u32 mission);
static void door_tick(u32 mission);
static void usable_dup_scan(u32 m);
static int checkpoint_wait(u32 now);
static int near_oslava(void);
static void rcm_send(u32 now);
static void rcm_recv(void *buf, int len);
static void rcm_apply(u32 now);
static void rcc_recv(void *buf, int len);
static void rhd_recv(void *buf, int len);
static void rcc_tick(u32 now);
static volatile u32 g_in_race, g_race_client_dead, g_race_failed, g_race_f3;   /* 0.322: forward */
static void race_save_send(u32 idx);
static void race_save_load(u32 now);
static void cmn_send(const u32 *instr);
static void cmn_recv(void *buf, int len);
static const char *script_owner_name(u8 *script);
static u32 g_csz_t, g_csz_seen;   /* 0.292: forward */
static int cs_prehold(void *script);   /* 0.330 */
static volatile u32 g_dlgtp_t;   /* 0.335: client: a replayed camera dialogue (DIALOG_BEGIN .. DIALOG_END) is on */
static void dlg_tp_tick(u32 now);
static void car_tick(u32 mission, u32 me);
static void car_recv(void *buf, int len);
#define TRF_MAGIC 0x3152544Du /* "MTR1": host -> client, the traffic slots */
static void trf_recv(void *buf, int len);
#define TRS_MAGIC 0x3153544Du /* "MTS1": host -> client, one traffic car's full save (vtbl+0x5C) */
static void trs_recv(void *buf, int len);
static void phd_recv(void *buf, int len);
static void pcar_recv(void *buf, int len);
static void rb_recv(void *buf, int len);
static void rbc_recv(void *buf, int len);
static void crime_recv(void *buf, int len);
#define LB_MAGIC 0x31424C4Du /* "MLB1": both ways, lobby hello / start (0.158) */
static void lb_recv(void *buf, int len, void *from);
#define SV_MAGIC 0x3156534Du  /* "MSV1": host -> client, the save the host loads (0.190): header / chunk */
#define SVA_MAGIC 0x3256534Du /* "MSV2": client -> host, transfer state */
#define CLS_MAGIC 0x31534C43u /* "CLS1" 0.356: the client's own Tommy (energy, weapons) kept with the host's saves */
static void cls_recv(void *buf, int len);
static void cls_on_save(const u32 *instr);
static void cls_tick(u32 now);
static u32 g_cls_have_t;
extern u32 g_pup_car, g_pup_car_t;   /* 0.370 */
static u32 vfn(u32 obj, u32 off);
static void bed_fix(u32 now);   /* 0.357 */
static void sv_recv(void *buf, int len);
static void sva_recv(void *buf, int len);
static void sv_client_tick(void);
static volatile u32 g_svr_pct, g_svr_state;   /* client: receive progress, 0 none / 1 receiving / 2 ready / 3 loading */
static void net_rx(u32 now);
static volatile u32 g_net_rx_t;
static u32 g_net_port = 27801, g_net_ip = 0x0100007Fu;   /* 0.161: chosen in the menu lobby */
#define CS_MAGIC 0x3155434Du /* "MCU1" (0.160: "MCS1" was STATUS_MAGIC, every cutscene packet went to status_recv): both ways, cutscene state {waiting at RECLOAD, playing, wants to skip} (0.155) */
static void cs_recv(void *buf, int len);
static int cs_hold(u32 op);
static u32 g_cs_id;   /* 0.244: my current cutscene file hash */
static int csz_hold(u8 *script);   /* 0.219 */
static u32 g_hlock_t, g_hlock_ok; static float g_hlock_spot[3];   /* 0.366 */
static int mission_is(const char *pre);
static void det_vol_tick(u32 now);   /* 0.231 */
static void det_proxy_fix(u8 *script, u32 *instr);   /* 0.229 */
static u8 *g_1a_script; static u32 g_1a_ip; static u32 g_epoch_t;   /* 0.234 */
static void area_fix(u8 *script, u32 *instr);   /* 0.235 */
static void prijezd_fix(u8 *script, u32 *instr);   /* 0.393 */
static u32 g_reload_done_t;
static volatile u32 g_avi_script_t;   /* 0.249: when a script ran PLAY_AVI_INTRO (op 0x165) */
static u32 g_cm_hold_t, g_cm_hold_ep, g_cm_seen_t, g_race_won_rx, g_scene_new_t, g_race_quick, g_race_post_t, g_as_idx, g_as_t; volatile u32 g_menu_auto; static u8 *g_race_go_script;   /* 0.252: CHANGE_MISSION seen: car streams off until the new scene (0.254: or a new epoch) */
static void cars_forget_all(void);
static u32 g_area_fr, g_area_t;   /* 0.235 */
static u32 g_detfix_t; static u8 *g_detfix_script; static u32 g_detfix_trace;   /* 0.230 */
#define TX_MAGIC 0x3158544Du /* "MTX1": host -> client, red crime text id for the client's HUD (0.150) */
static void tx_recv(void *buf, int len);
#define WS_MAGIC 0x3153574Du /* "MWS1": host -> client, the proxy's police entry (wanted state, for the client's HUD) (0.149) */
static void ws_recv(void *buf, int len);
#define AR_MAGIC 0x3152414Du /* "MAR1": host -> client, a host cop arrests / fines the client (0.148) */
static void ar_recv(void *buf, int len);
#define CX_MAGIC 0x3158434Du /* "MCX1": client -> host, one of its police reporter calls about its player (0.145) */
static void cx_recv(void *buf, int len);
#define CRIME_MAGIC 0x3152434Du /* "MCR1": client -> host, its police state (crime level) for the proxy */
#define CHT_MAGIC 0x31544843u /* "CHT1" 0.325: chat line */
#define RHD_MAGIC 0x31444852u /* "RHD1" 0.323: host -> client, the race panel texts of the HUD */
#define RCC_MAGIC 0x31434352u /* "RCC1" 0.319: host -> client, the client's own race car (model, place) */
#define RCM_MAGIC 0x314D4352u /* "RCM1" 0.313: host -> client, the race cars (racing_car*) places during the race */
#define BMB_MAGIC 0x31424D42u /* "BMB1" 0.415: host -> client, the host took Vincenzo's bomb (mise15-saliery "2bomb") */
static volatile u32 g_bmb_rx;
static void bmb_send(void);
#define MNR_MAGIC 0x31524E4Du /* "MNR1" 0.430: host -> client, SETMISSIONNUMBER value */
#define GRG_MAGIC 0x31475247u /* "GRG1" 0.411: host -> client, a garage slot removed in GARAGE_CARMANAGER */
static void grg_recv(void *buf, int len);
#define GUN_MAGIC 0x314E5547u /* "GUN1" 0.492: host -> client, the weapons the host took in the gunshop menu */
typedef struct { u32 magic, seq, n; u8 it[7][16]; } pkt_gun;
static u8 g_gun_before[0x70]; static u32 g_gun_sc, g_gun_ip, g_gun_menu_t, g_gun_send_t; static pkt_gun g_gun_pk;
static volatile u32 g_gun_rx; static pkt_gun g_gun_q;
static void gun_tick(u32 now);
static u8 g_inv_push_slots[0x70]; static u32 g_inv_push_t, g_inv_push_sc;   /* 0.493 */
#define BRG_MAGIC 0x31475242u /* "BRG1" 0.497: host -> client, the drawbridges' state */
static void brg_recv(void *buf, int len);
static void brg_tick(u32 now);
#define BOX_MAGIC 0x31584F42u /* "BOX1" 0.480: both ways, a fuckingbox crate taken / put on a dest / dropped by my Tommy */
static void box_recv(void *buf, int len);
static void gun_recv(void *buf, int len);
static void bxs_recv(void *buf, int len);
static void box_tick(u32 now);
static void grg_tick(void);
static void bmb_tick(void);
static void mnr_tick(void);
#define SHT_MAGIC 0x31544853u /* "SHT1" 0.460: client -> host, I fired a gun here */
static void sht_recv(void *buf, int len);
#define APD_MAGIC 0x31445041u /* "APD1" 0.450: host -> client, an airplane's two engine healths (mise16-letiste) */
static void apd_recv(void *buf, int len);
#define PSE_MAGIC 0x31455350u /* "PSE1" 0.437: host -> client, which pool cop sits in which police car, which seat */
static void pse_recv(void *buf, int len);
#define RBC_MAGIC 0x3143524Du /* "MRC1": host -> client, a roadblock car (road_bl_C_*) shown / placed */
#define RB_MAGIC 0x3142524Du /* "MRB1": host -> client, the police manager built a roadblock: same call here */
#define PCAR_MAGIC 0x3143504Du /* "MPC1": host -> client, a car a pedestrian (cop) targets, not a traffic slot car */
#define PHD_MAGIC 0x3144504Du /* "MPD1": client -> host, a street pedestrian the client hurt / killed: its AI block */
#define PED_MAGIC 0x3153504Du /* "MPS1": host -> client, one pedestrian manager's own save (vtbl+0x5C) */
static void ped_recv(void *buf, int len);
static u32 car_hash(u32 car);
#define CNV_MAGIC 0x314E434Du /* "MCN1": a traffic car (record id) was turned into a real car (game 0x4BA300): do the same */
static void cnv_recv(void *buf, int len);
static void install_cnv_hook(void);
static void install_pedmodel_hook(void);
static void dm_recv(void *buf, int len);
#define DM_MAGIC 0x314D444Du /* "MDM1": host -> client, the driver / passenger model files of one traffic record */
#define DRV2_MAGIC 0x3252444Du /* "MDR2": client pulled a traffic driver out: the host builds him from its record */
#define DRV_MAGIC 0x3152444Du /* "MDR1": host pulled a traffic driver out: build the same human from my copy of that record */
static void drv_recv(void *buf, int len);
static void install_drv_hooks(void);
static int is_trfdrv(u32 f);
static int is_trfdrc(u32 f);
static int name_trfdrc(const char *n);
static u32 trf_rec_car(u32 id);
static void cars_recv(void *buf, int len);
static void install_car_hook(void);
#define AID_MAGIC 0x3144414Du /* "MAD1": host -> client, raw car struct of a streamed AI car (diagnostic, 0.185) */
static void aid_recv(void *buf, int len);
static void cars_forget_all(void);
static void scene_caches_reset(void);   /* 0.197 */
static const char *frame_name(u32 f);
static void putf(float f);
#define SPL_MAGIC 0x314C5053u /* "SPL1" 0.338: host -> client, the seat plan of the scene (who drives after the load) */
#define CARRY_MAGIC 0x315A434Du /* "MCZ1": both ways, 0.197: how I would leave the scene: 0 on foot, 1 riding in the other's car, 2 at the wheel (+ model) */
static void carry_recv(void *buf, int len);
static void carry_tick(u32 me, u32 now);
static void carry_freeze(const char *why);
static void krajina_seat_tick(u32 me, u32 now);
static void carnear_tick(u32 now);
static void m16_bridge_hold(u32 now);
static void apd_send(u32 now);
static void sht_tick(u32 now);
static void aitune_tick(u32 now);
static void energy_carry_tick(u32 now);
static void encarry_arm_restart(void);
static int is_polcar_model(const char *b);
static u32 g_bridge_t, g_bridge_end; static float g_bridge_e;   /* 0.447 */
static u32 g_god_t; static float g_god_e;   /* 0.458: mise17-vezeni sewer drop: both players kept alive 15 s */
#define GOD_MS 15000u
static int g_cm_m16k, g_cm_m18m;
static int pristav18_on(void);
static float g_cm_e; static u32 g_cm_e_t, g_spe_t; static float g_spe_e0;   /* 0.471: my energy at the mission change; a HUMAN_SETPROPERTY seen */   /* 0.445: this CHANGE_MISSION is mise16-mesto -> mise16-krajina (the chase of Morello goes on) */
static int g_cls_menu_cl, g_cls_menu_cm;   /* 0.432: host: the menu-loaded save had a .cl / a mission change since */
static int g_cls_have_own;   /* 0.406: g_cls_have is my own snapshot from a save (not the host's .cl on a menu load) */
static u32 g_cls_have_t;
static void cc_park(u32 car);
static int g_cm_garage_exit;   /* 0.402: the CHANGE_MISSION being frozen comes from a "load do ..." script (bar garage exit) */
static char g_ej_model[40], g_ej_cname[32];   /* 0.402: the car the client was taken out of at the last checkpoint */
static u32 g_cc_src, g_cc_req_t, g_cc_done_src;   /* 0.373: used by carry_freeze */
static void spl_recv(void *buf, int len);
static u32 sv_read_file(const char *path, u8 *buf, u32 max);
static void spl_tick(u32 me, u32 now);
static volatile int g_spl_driver = -1;   /* 0.338: 0 host, 1 client, -1 no plan */
static void pc_tick(u32 mission, u32 me, u32 now);   /* 0.198 */
static void reseat_tick(u32 me, u32 now);           /* 0.201 */
static u32 g_reseat_t;
static u32 g_keep_mode, g_retry_cc_t; static char g_keep_model[40], g_keep_cname[32], g_last_wheel[32], g_retry_wheel[32];   /* 0.211: my last car at the wheel, and that at a Retry */   /* 0.202: the client's garage choice, for Retries in the next scene */
static void retry_cc_tick(u32 me, u32 now);
static void ej_arm(u32 sc, const char *why);   /* 0.439 */
static void ej_tick(u32 me, u32 now);
static void host_retry_key(u32 now, u32 m, u32 me);   /* 0.237 */
static void bar_tp_key(u32 now, u32 m, u32 me);   /* 0.245 */
static void cs_follow_tp(u32 now, u32 me);   /* 0.250 */
static void host_tp_key(u32 now, u32 m, u32 me);   /* 0.253 */
static void help_key(u32 now);   /* 0.324 */
static int chat_busy(void);   /* 0.325 */
static char g_lb_name[24];
static void chat_tick(u32 now);
static void chat_recv(void *buf, int len);
static void chat_draw(void);
static int peer_drives(u32 car, u32 now);
static void speed_scan(u32 now, u32 m, u32 me);   /* 0.238 */
static u32 g_miss_hash, g_miss_t, g_pc_car, g_pc_hash, g_pc_try_t; static float g_miss_pos[3], g_miss_rot[4];
static int zone_hold(void);
static int vezeni_exit(u8 *script);   /* 0.458 */
static void hrs_tick(u32 now);   /* 0.479 */
static void god_hold(u32 now);   /* 0.458 */
static u32 g_csz_both_t;   /* 0.422: when a checkpoint fade last found both players there */
static u32 g_scene_gen;                  /* 0.197: +1 on every scene change (a garage -> city load keeps the mission pointer) */
static void car_diff_log(const char *what, const u8 *a, const u8 *b, u32 len);
#define PCD_MAGIC 0x31445043u /* "CPD1" (0.342: was "MCD1" = DEAD_MAGIC: the car packets took the client's deaths, the host never saw one outside the race): either side, a parked mission car's full state after damage (0.265) */
#define AIC_MAGIC 0x3143414Du /* "MAC1": host -> client, a car driven by a game character (chase car...): its full state (0.184) */
static void aic_recv(void *buf, int len);
static void pcd_recv(void *buf, int len);
static void install_car_hit_hook(void);
static void install_dog_hooks(void);
static void pcd_tick(u32 mission, u32 me, u32 now);
static void aic_tick(u32 mission, u32 me, u32 now);
#define TRM_MAGIC 0x314D5254u /* "TRM1" 0.351: host -> client, a tram ("salina*", Railway actor type 8): its own save */
static void trm_tick(u32 now);
static void trm_recv(void *buf, int len);
static int aic_fed(u32 car);
#define CARS_MAGIC 0x3256434Du /* "MCV2": the driven car's full state, the game's own save of it (vtbl+0x5C) */
#define CAR_MAGIC 0x3156434Du /* "MCV1": the car my Tommy drives: name hash, world pos, rotation */
typedef struct { u32 magic, seq, epoch, hash; float pos[3], rot[4]; u32 t, flags; float loc[3]; u32 cflags; u32 use[8]; u32 incar, seat; } pkt_car;   /* incar: ms I have been in this car */ /* flags 1 = I ride, the peer drives; loc = my Tommy in the car's axes */
static void door_recv(void *buf, int len);
static void fire_recv(void *buf, int len);   /* 0.350 */
#define CMN_MAGIC 0x314E4D43u /* "CMN1" 0.308: host -> client, CHANGE_MISSION target (name, placement) */
#define FIRE_MAGIC 0x3145464Du /* "MFE1" 0.350: client -> host, the client's Tommy fired (the mission's player-fire event) */
#define DOOR_MAGIC 0x3244434Du /* "MCD2": a door changed (name hash, target state 0 = open, 1 = closed) */
typedef struct { u32 magic, seq, epoch, hash, target; } pkt_door;
static void items_recv(void *buf, int len);
#define ITEM_MAGIC 0x3147434Du /* "MCG1" host -> client: shared ground weapons; "MCG2" client drop request; "MCG3" client took id */
#define ITEM_DROP  0x3247434Du
#define ITEM_TAKEN 0x3347434Du
#define MAX_SHARED 24
typedef struct { u32 id; char model[40]; u32 wid, ammo1, ammo2; float pos[3], rot[4]; } item_ent;
typedef struct { u32 magic, seq, epoch, count; item_ent e[MAX_SHARED]; } pkt_items;
typedef struct { u32 magic, seq, epoch, id; item_ent e; } pkt_item1;
static void dead_recv(void *buf, int len);
static u8 g_dead_defer[12]; static volatile u32 g_dead_defer_on;   /* 0.342 */
static void client_go_dark(const char *why);
static void wipe_send(void);
static void dark_overlay(void);
static void dark_text_tick(void);
static void garage_car_tick(u32 now);   /* 0.378 */
static void mesto_paulie_tick(u32 now);
u32 g_cs_end_t_pub;   /* 0.396 */
static void m13_cc_tick(u32 me, u32 now);
static void friend_hud_tick(u32 now);
static void restaurace_car_tick(u32 me, u32 now);
static void zradce_tp_tick(u32 me, u32 now);
static void posledni_seat_tick(u32 me, u32 now);
static void chase_car_tick(u32 me, u32 now);
static void pristav_tp_tick(u32 me, u32 now);
static void pristav_truck_tick(u32 me, u32 now);
static int g_from_pristav;   /* 0.425: the last mission change left mise15-pristav */
static int pristav_on(void);
static int posledni_on(void);
static int chase_part(void);
static u32 g_costume_t;   /* 0.407 */
static u32 g_costume_sc, g_guard_lock_t, g_guard_lock_sc, g_guard_relock, g_guard_me;   /* 0.408 */
static void lock_controls(u32 player, u32 on);
static void guard_lock_tick(u32 me, u32 now);
static int tp_me(u32 me, const float *tgt, const char *tag);
static void costume_tick(u32 now);
static void inv_scene_tick(u32 now);
static void incar_nocar_sweep(u32 now);
static void pol_stat_tick(u32 now);
extern volatile u32 g_incar_fixed;
static void inv_log_me(const char *why);
static void mnr_send(int n);
static volatile int g_mnr_rx = -1;
static u32 g_ipop_own_t, g_inv_after_t, g_ipop_own_sc;   /* 0.428; 0.459: + the scene it was in */
static u32 g_asave_own_t;   /* 0.434 */
static u32 g_ipop_defer_t, g_ipop_defer_sc, g_ipop_defer_ip, g_ipop_defer_scene;   /* 0.433 */
static int reg_has(u32 sc);
static void rbc_smooth(u32 now);
static u32 g_skok_t, g_skok_end_t;   /* 0.404 */
static void carry_onfoot_tick(u32 me, u32 now);
static int garage_on(void);
static int g_carry_garage;   /* 0.378: the last mission change left mise12-garage */
static u32 g_carry_mark_t, g_cck_idx, g_cck_scene;   /* 0.382: client car kept with the save (.cc) */
static u32 g_svr_prof;
static void sv_name(char *out, u32 prof, u32 idx, const char *ext);
static int sv_write_file(const char *path, const u8 *buf, u32 n);
static void client_lift_dark(void);
static void host_wipe_tick(void);
static void wipe_recv(void *buf, int len);
static u32 g_hit_tx, g_hit_rx, g_hit_applied, g_hit_unmatched;
static u32 g_hud_set;
static u32 g_mission_any, g_mission_t_any, g_was_in_mission;
static u32 g_npc_tx, g_npc_rx, g_npc_applied, g_npc_unmatched, g_npc_last, g_npc_census_mission, g_npc_relinks;
/* effect replay */
#define EFX_MAGIC 0x3145434Du /* "MCE1" */
typedef struct { u32 magic, seq, op, ip, count; u32 namehash; char name[32]; u32 epoch; } pkt_eff;
#define STATUS_MAGIC 0x3153434Du /* "MCS1" */
typedef struct { u32 magic, epoch, has_player, retry; } pkt_status;   /* retry: this epoch began with a Retry */
static u32 g_epoch_retry;
static u32 g_epoch;                 /* host: mission starts so far */
static u32 g_host_epoch, g_host_epoch_t, g_my_start_t, g_eff_stale, g_stale_logged; /* client view */
static u32 g_end_epoch, g_restart_pending, g_seen_ep; /* client: host epoch that ended in failure; restart once the host is in a newer one */
static u32 g_last_status;
static int g_replay_on = 1, g_replaying;
static u32 g_eseq_tx, g_eseq_rx, g_eff_sent, g_eff_applied, g_eff_missing, g_eff_lost, g_eff_early;
#define EQ 256
static pkt_eff g_equeue[EQ];
static u32 g_eq_head, g_eq_tail;
/* client registry of script objects: pointer -> (owner name hash, instruction count) */
#define REG 4096
static u32 g_reg_ptr[REG], g_reg_hash[REG], g_reg_count[REG], g_reg_n;
static float x87_sqrt(float x) { __asm__("fsqrt" : "+t"(x)); return x; }
static int x87_int(float x) { int r; __asm__("fistpl %0" : "=m"(r) : "t"(x) : "st"); return r; }
/* truncate toward zero like the game's __ftol (fistp rounds to nearest: the HUD showed 88 where the host showed 87) */
static int x87_trunc(float x) { int r = x87_int(x); if (x >= 0.0f ? (float)r > x : (float)r < x) r += x >= 0.0f ? -1 : 1; return r; }

/* ---- net state (filled from the base hook) ---- */
static u32 g_seq, g_lastsend, g_rx, g_rx_last_t;
static volatile int g_win_result; /* set by the window thread, logged by the game thread: 0 pending, >0 moved (x+1), -1 not found */
static int g_net_started, g_win_logged;
static int g_slot = -1;
static int g_lobby_on;
static u32 WINAPI lobby_thread(void *arg);
static void client_role_patches(void);
static float g_rpos[3], g_rrot[4];
static char g_rsector[32], g_puppet_sector[32], g_my_sector[32];
static float g_sector_off[3];
/* interpolation: previous (a) and latest (b) snapshot with local receive times */
static float g_ia[7], g_ib[7];
static u32 g_ta, g_tb, g_isnaps;
static int g_send_ms = 16;
/* skeleton mirroring: children of a frame are a list at +0x124 (first child), +0x12C (next sibling) */
#define MAX_BONES 96
#define BONE_MAGIC 0x3242434Du /* "MCB2" */
typedef struct { u32 h; float b[7]; } bone_entry;
typedef struct { u32 magic, seq, count; bone_entry e[MAX_BONES]; } pkt_bones;
static bone_entry g_bones[MAX_BONES];
static u32 g_bcount, g_bseq, g_brx, g_bapplied_seq, g_lastbsend;
static int g_bones_on = 1, g_bone_ms = 33;
static float g_bone_motion; /* sum of |change| of sent bone rotations, for the log */
static float g_prev_sent[MAX_BONES][4];
static u32 g_pbones[MAX_BONES], g_pbhash[MAX_BONES], g_pbcount, g_bmatched;
static u32 g_rseq;

/* ---- counters ---- */
static u32 g_count_base[0x190];
static u32 g_count_enemy[0x40];
static u32 g_total;

static void summary(const char *why) {
    put("summary "); put(why); put(" t="); putn(GetTickCount() - g_t0);
    put(" total="); putn(g_total); put("\r\n  base:");
    for (u32 i = 0; i < 0x190; i++)
        if (g_count_base[i]) { put(" "); putx(i); put("="); putn(g_count_base[i]); }
    put(" npc_tx="); putn(g_npc_tx); put(" npc_rx="); putn(g_npc_rx); put(" npc_applied="); putn(g_npc_applied);
    put(" npc_unmatched="); putn(g_npc_unmatched); put(" hit_tx="); putn(g_hit_tx); put(" hit_rx="); putn(g_hit_rx); put(" hit_applied="); putn(g_hit_applied); put(" proxy_hits="); putn(g_proxy_hits); put(" phit_rx="); putn(g_phit_rx); put(" hud_set="); putn(g_hud_set);
    put(" hit_unmatched="); putn(g_hit_unmatched); put(" upd_called="); putn(g_upd_called); put(" upd_skipped="); putn(g_upd_skipped); put(" npc_relinks="); putn(g_npc_relinks);
    put(" eff_sent="); putn(g_eff_sent); put(" eff_applied="); putn(g_eff_applied); put(" eff_missing="); putn(g_eff_missing);
    put(" eff_stale="); putn(g_eff_stale); put(" eff_lost="); putn(g_eff_lost); put(" eff_early="); putn(g_eff_early); put(" scripts_seen="); putn(g_reg_n);
    put(" blocked_base="); putn(g_blocked_base); put(" blocked_enemy="); putn(g_blocked_enemy); put(" effects_logged="); putn(g_eff_lines);
    put("\r\n  enemy:");
    for (u32 i = 0; i < 0x40; i++)
        if (g_count_enemy[i]) { put(" "); putx(0x1000 + i); put("="); putn(g_count_enemy[i]); }
    put("\r\n");
    flush();
    FlushFileBuffers(g_log);
}

static void log_position(void);
static void log_remote(void);
static float *player_pos(void);
static void net_tick(u32 now, float *pos, float *rot, const char *sector);
static void net_init(void);
static u32 rd(u32 a);
static inline u32 rdf(u32 a) { return (a >= 0x10000u && a < 0x7FFF0000u && !(a & 3)) ? *(volatile u32 *)a : 0; }
static void puppet_tick(u32 mission, u32 player);
static void log_puppet(void);
static void bones_recv(void *buf, int len);
static void bones_send(u32 now, u32 src);
static void att_send(u32 now, u32 src);
static void att_recv(void *buf, int len);
#define ATT_MAGIC 0x3157434Du /* "MCW1": models attached under my Tommy (weapons) */
#define MAX_ATT 4
typedef struct { u32 phash; char model[40]; float pos[3], rot[4]; u32 flags; } att_ent;
typedef struct { u32 magic, seq, count; att_ent e[MAX_ATT]; } pkt_att;
static void bones_apply(void);
static void collect_bones(u32 f, u32 *out, u32 *n, int depth);
static u32 bone_hash(u32 c);
static void log_skeleton(const char *what, u32 root);
static void eff_send(u8 *script, u32 op);
static void eff_recv(void *buf, int len);
static void eff_apply_queue(void);
static u32 npc_list_game(u32 mission, u32 *out, u32 max);   /* 0.295: forward */
static const char *frame_name(u32 f);
static void dialog_start(void); static void dialog_end(const char *why);   /* 0.207 */
static u32 g_dlg_t;
static void reg_script(u8 *script);
static void npc_recv(void *buf, int len);
static u32 g_hit_orig, g_hit_seq;
static void hit_recv(void *buf, int len);
static void npc_apply_all(u32 now);
static void dog_send(u32 now, u32 mission, u32 player);
static void dog_apply(u32 now);
static void dog_recv(void *buf, int len);
static void doghit_recv(void *buf, int len);
static void car_jump_diag(u32 mission, u32 now);
static int npc_in_peer_car(const float *p);   /* 0.261 */
static void status_tick(u32 now, u32 player);
static void status_recv(void *buf, int len);
static void npc_send(u32 now, u32 mission, u32 player);
static void npc_census(u32 mission, u32 player);
static void npc_probe_paulie(void);
static u32 str_hash(const char *nm);
static int g_pos_ms_fwd;
static u32 g_lastpos_fwd;
static void cs_tick(u32 now);
static int galery_on(void);   /* 0.502 */
static void galery_ammo_tick(u32 now);
static void hud_box_tick(u32 now);   /* 0.214 */
static int role_commit(int role, const char *why);
static volatile u32 g_tick_t, g_game_tid;
static float *player_pos(void);
static void tick(void) {
    u32 now = GetTickCount();
    if (g_role < 0 && !g_lobby_on && player_pos()) role_commit(g_slot, "a mission started without a lobby choice");   /* 0.158 */
    if (!g_net_started && g_role >= 0) { g_net_started = 1; net_init(); }
    g_tick_t = now; g_game_tid = GetCurrentThreadId();
    cs_tick(now);   /* 0.155 */
    if (0) hud_box_tick(now);   /* 0.215: no box, the number goes under the name */
    if (g_role == 1 && g_replay_on && !g_replaying) eff_apply_queue();
    if (g_role == 0 && g_as_t && now - g_as_t > 800) { u32 ix = g_as_idx; g_as_t = 0; race_save_send(ix); }   /* 0.310 */
    if (g_role == 1) race_save_load(now);   /* 0.310 */
    if (g_role == 0) rcm_send(now);   /* 0.313 */
    if (g_role == 1) rcm_apply(now);
    rcc_tick(now);   /* 0.319 */
    if (!g_win_logged && g_win_result) {
        g_win_logged = 1;
        if (g_win_result > 0) { put("window: slot "); putn((u32)g_slot); put(" moved to x="); putn((u32)(g_win_result - 1)); put("\r\n"); }
        else put("window: LS3D window not found\r\n");
    }
    {
        float *pp = player_pos(), *rr = 0;
        const char *sec = 0;
        if (pp) {
            u32 g = rd(0x0063788Cu), m = g ? rd(g + 0x24) : 0, pl = m ? rd(m + 0xE4) : 0, fr = pl ? rd(pl + 0x68) : 0;
            if (fr) {
                rr = ((float *(THISCALL *)(u32))0x0047A810u)(fr);
                u32 par = rd(fr + 0x120);
                {   /* in a car, Tommy hangs under the car frame: report the car's sector and the car's heading instead,
                       so the peer keeps the puppet under a sector with a world position (0.56 slid off at an angle) */
                    u32 car = rdf(pl + 0x98), cf = car && rdf(car + 0x10) == 4 ? rdf(car + 0x68) : 0;
                    if (cf) { par = rdf(cf + 0x120); rr = (float *)(cf + 0x9C); }
                }
                sec = par ? (const char *)rd(par + 0x100) : 0;
                if (sec && IsBadReadPtr(sec, 1)) sec = 0;
                if (sec && lstrcmpiA(sec, g_my_sector) != 0) {
                    int k = 0;
                    for (; k < 31 && sec[k]; k++) g_my_sector[k] = sec[k];
                    g_my_sector[k] = 0;
                    put("sector: my Tommy is now under \""); put(g_my_sector); put("\"\r\n");
                }
            }
        }
        net_tick(now, pp, rr, sec);
        if (pp) {
            u32 g = rd(0x0063788Cu), m = g ? rd(g + 0x24) : 0, pl = m ? rd(m + 0xE4) : 0;
            bones_send(now, pl ? rd(pl + 0x68) : 0);
            att_send(now, pl ? rd(pl + 0x68) : 0);
        }
    }
    {
        u32 g = rd(0x0063788Cu), m = g ? rd(g + 0x24) : 0, p = m ? rd(m + 0xE4) : 0;
        if (g_reload_t) {
            /* the load often keeps the same player pointer, so "player gone" is not seen: hold the gate open and the start time
               unset until the request is consumed (mission+0x48 back from 3) and at least 1.5 s passed, or 20 s at most */
            u32 req = m ? rd(m + 0x48) : 3;
            if ((req != 3 && now - g_reload_t > 1500) || now - g_reload_t > 20000) {
                put("restart: load done after "); putn(now - g_reload_t); put(" ms (mission+0x48="); putn(req); put(")\r\n");
                client_lift_dark();
                g_reload_t = 0; g_reload_done_t = now | 1;   /* 0.393 */
            } else p = 0;
        }
        {   /* 0.171: the intro and the first mission share one mission object: the scene was reloaded under the same
               pointer, and the puppet frame and the proxy actor of the old scene were freed but still used (host crash
               ~300 ms into the first mission, twice). A new or vanished player = a new scene: forget both (no touching) */
            static u32 last_p, last_pf;
            u32 pf = p ? rd(p + 0x68) : 0;
            if ((last_p && (p != last_p || pf != last_pf)) && (g_puppet || g_proxy)) {
                put("scene: the player changed (reload), puppet and proxy dropped\r\n");
                g_scene_new_t = GetTickCount() | 1;   /* 0.300 */
                g_race_quick = 0;   /* 0.304 */
                g_race_go_script = 0;   /* 0.301: (0.300 cleared it inside the CHANGE_MISSION handler: the gate then held that very op) */
                if (g_puppet) { g_old_pup = g_puppet; g_old_pup_parent = g_puppet_parent; g_old_pup_t = GetTickCount(); }   /* 0.199 */
                g_nstale = 0;
                g_puppet = 0; g_puppet_failed = 0; g_pbcount = 0; g_puppet_sector[0] = 0;
                g_proxy = 0; g_proxy_failed = 0;
            }
            if (p && p != last_p) g_scene_t = now;
            if (last_p && p != last_p) {   /* 0.186: a new scene or the menu: the cars I follow may be freed */
                cars_forget_all();
            }
            if (g_cm_hold_t && last_p && (p != last_p || pf != last_pf)) { g_cm_hold_t = 0; put("CAR: new scene after CHANGE_MISSION, car streams on again\r\n"); }   /* 0.252 (0.254: the scene change above already dropped the cars) */
            /* 0.197: the garage -> city load (CHANGE_MISSION) keeps the mission pointer: every list keyed on it (the NPC cache,
               drivers, traffic, doors, items) kept the old scene's freed actors (client crash in npc_apply_all, +0x1242F) */
            if (last_p && (p != last_p || pf != last_pf)) { scene_caches_reset(); g_dlg_t = 0; }
            last_p = p; last_pf = pf;
        }
        {   /* 0.174 diagnostic: the HUD's flag word (hud 0x6BF980 +0x40A4; 0x8000 = fade). Client: a frozen speedometer while
               riding, and every HUD gone after a Retry. Log each change with the player's car / seat */
            static u32 last = 0xFFFFFFFFu, nlog;
            u32 *hfp = (u32 *)(0x006BF980u + 0x40A4);
            /* 0.175: a passenger shows no car HUD (0x80002 is set on getting in at the wheel; the game does not clear it
               when we move the player to a back seat: frozen speedometer) */
            if (p && rd(p + 0x98) && rd(p + 0xAC) != 0 && (*hfp & 0x80002u)) { *hfp &= ~0x80002u; put("HUD: passenger, car HUD off\r\n"); }
            /* 0.175: client: the "HUD on" bits follow the host's (0.174 log: after a Retry the client kept 0x800 "hidden"
               from a replayed cutscene and never got 0x4 / 0x20000000 / 0x40000000: no HUD at all). Not while dark,
               not during my own cutscene. */
            /* 0.178: the host died (game over without a script ENDOFMISSION): go dark and restart with it, as for a failed
               mission (0.177: the client played on while the host sat at its game-over screen) */
            if (g_role == 1 && p && g_host_dead && !g_dark && !g_restart_pending) {
                g_restart_pending = 1; put("EFX: the host died -> client restarts when the host is back in the mission\r\n");
                client_go_dark("host died");
            }
            if (g_role == 1 && p && !g_dark && g_host_hud_t && now - g_host_hud_t < 2000 && !cs_playing()) {
                const u32 M = 0x60004804u;
                u32 want = (*hfp & ~M) | (g_host_hud & M);
                if (want != *hfp) *hfp = want;
            }
            u32 hf = *hfp;
            if (hf != last && nlog < 300) {
                nlog++;
                put("HUDFLAGS "); putx(last); put(" -> "); putx(hf); put(" changed "); putx(last ^ hf);
                put(" incar "); putx(p ? rd(p + 0x98) : 0); put(" seat "); putn(p ? rd(p + 0xAC) : 0); put(" state "); putn(p ? rd(p + 0x40C) : 0);
                put(" t="); putn(now - g_t0); put("\r\n");
                last = hf;
            }
        }
        puppet_tick(m, p);
        if (m && p) proxy_tick(m);
        if (m && p && g_role == 0) det_vol_tick(now);   /* 0.231 */
        if (m && p) carry_tick(p, now);
        if (m && p) cc_tick(m, p, now);
        if (m && p) pc_tick(m, p, now);
        if (m && p) reseat_tick(p, now);
        if (m && p) retry_cc_tick(p, now);
        if (m && p) ej_tick(p, now);   /* 0.439 */
        if (m && p) m13_cc_tick(p, now);   /* 0.394 */
        friend_hud_tick(now);   /* 0.397 */
        if (m && p) carry_onfoot_tick(p, now);   /* 0.399 */
        if (m && p) restaurace_car_tick(p, now);   /* 0.398 */
        if (m && p && g_role == 1) zradce_tp_tick(p, now);   /* 0.403 */
        if (m && p && g_role == 1) posledni_seat_tick(p, now);   /* 0.417 */
        if (m && p && g_role == 1) krajina_seat_tick(p, now);   /* 0.445 */
        if (m && p && g_role == 1) chase_car_tick(p, now);   /* 0.418 */
        if (m && p && g_role == 1) pristav_tp_tick(p, now);   /* 0.423 */
        if (m && p) pristav_truck_tick(p, now);   /* 0.424 */
        costume_tick(now);   /* 0.407 */
        inv_scene_tick(now);   /* 0.427 */
        incar_nocar_sweep(now);   /* 0.434 */
        pol_stat_tick(now);   /* 0.436 */
        carnear_tick(now);   /* 0.446 */
        m16_bridge_hold(now);   /* 0.447 */
        god_hold(now);   /* 0.458 */
        apd_send(now);   /* 0.450 */
        sht_tick(now);   /* 0.460 */
        aitune_tick(now);   /* 0.462 */
        energy_carry_tick(now);   /* 0.471 */
        if (g_role == 1) { grg_tick(); hrs_tick(GetTickCount()); }   /* 0.411, 0.479 */
        box_tick(GetTickCount());   /* 0.480 */
        gun_tick(GetTickCount());   /* 0.492 */
        brg_tick(GetTickCount());   /* 0.497 */
        galery_ammo_tick(GetTickCount());   /* 0.503 */
        bmb_tick();   /* 0.415 */
        mnr_tick();   /* 0.430 */
        if (m && p && g_role == 1) guard_lock_tick(p, now);   /* 0.408 */
        rbc_smooth(now);   /* 0.407 */
        if (m && p && g_role == 0) host_retry_key(now, m, p);   /* 0.237 */
        if (m && p && g_role >= 0) bar_tp_key(now, m, p);   /* 0.245 */
        if (m && p) cs_follow_tp(now, p);   /* 0.250 */
        if (m && p && g_role >= 0) host_tp_key(now, m, p);   /* 0.253 (0.254: host too, to the client) */
        if (m && p && g_role >= 0) help_key(now);   /* 0.324 */
        chat_tick(now);   /* 0.325 */
        dark_text_tick();   /* 0.339: wait texts on the HUD */
        garage_car_tick(now);   /* 0.378 */
        mesto_paulie_tick(now);   /* 0.387 */
        if (g_dead_defer_on) { static u8 b[12]; for (int k = 0; k < 12; k++) b[k] = g_dead_defer[k]; g_dead_defer_on = 0; put("DEATH: a client death read while my game stood still\r\n"); dead_recv(b, 12); }   /* 0.342 */
        dlg_tp_tick(now);   /* 0.335 */
        if (g_dlg_t && (int)(now - g_dlg_t) > 180000) dialog_end("3 minutes");   /* 0.207 (0.335: signed: "now" is read before the dialogue starts in the same tick, the unsigned difference wrapped and ended it at once: client free, it walked away) */
        if (m && p) copdiag_tick(m, p, now);
        if (m && p) aic_tick(m, p, now);
        if (m && p) trm_tick(now);   /* 0.351 */
        cls_tick(now);   /* 0.356 */
        bed_fix(now);    /* 0.357 */
        if (m && p) pcd_tick(m, p, now);
        if (m && p) death_tick(m, p);
        if (m && p) arrest_tick(m, p);
        if (m && p) actor_watch(m);
        if (m && p) ground_watch(m);
        if (m && p) items_tick(m);
        if (m && p) door_tick(m);
        if (m && p) car_tick(m, p);
        host_wipe_tick();
        if (m && p && g_mission_t_any && now - g_mission_t_any > 3000 && now - g_npc_census_mission > 10000) { g_npc_census_mission = now; npc_census(m, p); npc_probe_paulie(); }
        if (m != g_mission_any) { g_mission_any = m; g_mission_t_any = now; }
        if (m && p) g_was_in_mission = 1;   /* 0.283 */
        if (m && p) npc_send(now, m, p);   /* 0.122: the client too, only its own pulled-out drivers (trfdrc_) */
        npc_apply_all(now);
        if (m && p && g_role == 0) dog_send(now, m, p);
        if (g_role == 1) dog_apply(now);
        if (m && p) car_jump_diag(m, now);
        status_tick(now, p);
        if (g_role == 1 && p && !g_my_start_t) g_my_start_t = now;
        if (g_role == 1 && !p) g_my_start_t = 0;
        if (g_role == 1 && g_menu_open && g_menu_caller == 0x005BEE7Fu) g_my_start_t = 0;   /* 0.284: the main menu keeps the old player pointer */
        if (g_role == 1 && g_gate_cfg) {
            if (!p) {
                if (g_gating) { put("gate: player gone, scripts released\r\n"); g_gating = 0; } g_cs_replay_hold = 0;
                g_mission_t = 0;
            } else {
                if (m != g_gate_mission) { g_gate_mission = m; g_mission_t = now; g_gating = 0; g_cs_replay_hold = 0; }
                if (!g_mission_t) g_mission_t = now; /* player back after a load: start the gate delay again */
                if (g_last_recwait && now - g_last_recwait < 3000) g_mission_t = now; /* still in a cutscene: wait for it to end */
                /* 0.170: also while the recorder plays: the intro waits without RECWAITFOREND, the gate froze the client's
                   scripts in the middle of it and the game hung (25 million blocked commands in 30 s, no skip possible) */
                /* 0.175: not for a cutscene replayed from the host (the client's own scripts are elsewhere: released they ran
                   their own cutscene code on top of it and the recorder crashed at 0x59A2AC, end of mission 1) */
                /* 0.177: any cutscene releases the gate again (0.176 log: frozen scripts during the host's replayed cutscene
                   after a Retry = 12 million blocked commands in 30 s, the client hung). The 0.175 crash (own cutscene code
                   on top of the replayed one) is handled in on_base: my own 0x2C / 0x2D wait while a replayed one plays. */
                int own_cs = ((u8(THISCALL *)(u32))0x0059E2D0u)(0x00647900u);
                if (!((u8(THISCALL *)(u32))0x0059E2D0u)(0x00647900u) && g_cs_replayed_t && now - g_cs_replayed_t > 3000) g_cs_replayed_t = 0;
                if (own_cs || (g_cs_hold_last && now - g_cs_hold_last < 3000)) { g_mission_t = now; if (g_gating) { g_gating = 0; put("gate: cutscene, scripts released\r\n"); } }
                /* 0.176: and only once the host itself plays for 3 s (0.175: at the taxi start the client froze 3 s after its
                   player appeared, before its own opening cutscene, still behind the black fade: black screen for ever) */
                int host_plays = g_host_ingame_since && now - g_host_ingame_since > 3000 && now - g_host_hud_t < 2000
                                 && !(g_cs_peer_busy_t && now - g_cs_peer_busy_t < 3000);   /* 0.177: and no cutscene there */
                if (!g_gating && g_mission_t && now - g_mission_t >= (u32)g_gate_delay && host_plays) {
                    g_gating = 1; g_cs_replay_hold = 0;
                    put("gate: client scripts frozen ("); putn((u32)g_gate_delay); put(" ms after the player appeared)\r\n");
                }
            }
        }
    }
    if (g_pos_ms_fwd > 0 && now - g_lastpos_fwd >= (u32)g_pos_ms_fwd) { log_position(); log_remote(); log_puppet(); g_lastpos_fwd = now; }
    if (now - g_lastflush > 1000) { flush(); g_lastflush = now; }
    if (now - g_lastsummary > 30000) { summary("periodic"); g_lastsummary = now; }
}

/* 0.202 diagnostic: the garage-exit script ("load do ...", script object = actor + 0x70) did not reach CHANGE_MISSION
   when both players sat in one car. Dump its commands once (instruction pairs {op, args} from ip 0) and log each ip
   change, to see which test it waits on. */
static u32 g_ld_noflt;   /* 0.204: no x87 work from the enemy hook */
static void loaddo_diag(u8 *script, u32 *instr, u32 op) {
    static u32 known[32], isld[32], nk, dumped[8], nd, lastip = 0xFFFFFFFFu, lines;
    u32 sp = (u32)script, k, hit = 0xFFFFFFFFu;
    for (k = 0; k < nk; k++) if (known[k] == sp) { hit = k; break; }
    if (hit == 0xFFFFFFFFu) {
        /* 0.203: not every script object sits in an actor: check the frame before reading its name (0.202 crashed both
           sides after the load at +0x1D77 on a frame pointer 0x41100000) */
        u32 a = sp - 0x70, f = okp(a, 0x70) ? rdf(a + 0x68) : 0;
        const char *nm = okp(f, 0x160) && okp(rdf(f + 0x100), 8) ? frame_name(f) : 0;
        u32 is = nm && !IsBadReadPtr(nm, 8) && nm[0] == 'l' && nm[1] == 'o' && nm[2] == 'a' && nm[3] == 'd' && nm[4] == ' ' && nm[5] == 'd' && nm[6] == 'o';
        hit = nk < 32 ? nk++ : (sp >> 4) & 31; known[hit] = sp; isld[hit] = is;
    }
    if (!isld[hit]) return;
    u32 ip = *(u32 *)(script + 0x1C);
    int dn = 0; for (k = 0; k < nd; k++) if (dumped[k] == sp) dn = 1;
    if (!dn && nd < 8) {
        dumped[nd++] = sp;
        u32 *base = instr - ip * 2;
        put("LOADDO dump of script "); putx(sp); put(" (ip now "); putn(ip); put(")\r\n");
        for (u32 i = 0; i < 80; i++) {
            if (!okp((u32)(base + i * 2), 8)) break;
            u32 o = base[i * 2], ar = base[i * 2 + 1];
            if ((o >= 0x190 && o < 0x1000) || o >= 0x1100) { put("LOADDO end at #"); putn(i); put("\r\n"); break; }   /* 0.203: op 0 is LABEL */
            put("LOADDO #"); putn(i); put(" op="); putx(o); put(" args=");
            if (ar && okp(ar, 32)) {
                const u8 *b = (const u8 *)ar;
                for (int j = 0; j < 32; j++) { const char *hx = "0123456789abcdef"; char t[3] = {hx[b[j] >> 4], hx[b[j] & 15], 0}; put(t); }
                put(" \""); putsafe((const char *)b, 32); put("\"");
            } else put("-");
            put("\r\n");
        }
        flush();
    }
    if (ip != lastip && lines < 400 && (ip < 7 || ip > 9 || lastip > 9)) {   /* 0.204: not the 7..9 wait loop (it filled the log in 3 s) */
        lines++; put("LOADDO run ip="); putn(ip); put(" op="); putx(op); put(" t="); putn(GetTickCount() - g_t0);
        float *fl = (float *)rdf(sp + 0x48); u32 fn = rdf(sp + 0x4C);
        if (!g_ld_noflt && fl && fn && fn < 64 && okp((u32)fl, fn * 4)) { put(" flt:"); for (u32 q = 0; q < fn && q < 4; q++) { put(" "); putf(fl[q]); } }
        put("\r\n");
    }
    lastip = ip;
    {   static u32 lt; u32 now = GetTickCount();
        if (now - lt > 3000 && lines < 400) { lt = now; lines++; put("LOADDO state ip="); putn(ip);
            float *fl = (float *)rdf(sp + 0x48); u32 fn = rdf(sp + 0x4C);
            if (!g_ld_noflt && fl && fn && fn < 64 && okp((u32)fl, fn * 4)) { put(" flt:"); for (u32 q = 0; q < fn && q < 4; q++) { put(" "); putf(fl[q]); } }
            put("\r\n"); } }
}
static void loaddo_ediag(u8 *script, u32 *instrs, u32 ip) {   /* 0.203: its 0x10xx commands (they skip the base hook) */
    static u32 lastip = 0xFFFFFFFFu, lines;
    u32 op = instrs[ip * 2];
    g_ld_noflt = 1; loaddo_diag(script, instrs + ip * 2, op); g_ld_noflt = 0;
    (void)lastip; (void)lines;
}
/* called from the base stub: script object, pointer to {opcode, args} */
/* 0.223 diagnostic: when does a detector's script run (host: the trigger; client: does its own detector still fire while
   the gate holds its scripts?). A detector script waits for its hit without running commands, so a run after 3 s of
   silence is an event. Cached by script pointer so the name is looked up once. */
static void det_diag(u8 *script, u32 op) {
    static u8 *sp[64]; static u8 isdet[64]; static u32 last[64]; static int n;
    if (g_role < 0 || op == 0x2E) return;
    int k; for (k = 0; k < n; k++) if (sp[k] == script) break;
    if (k == n) {
        if (n >= 64) return;
        const char *on = (const char *)rd((u32)script + 0x44); (void)on;
        u32 owner = rd((u32)script + 0x44), fr = owner ? rd(owner + 0x68) : 0;
        const char *nm = fr ? (const char *)rd(fr + 0x100) : 0;
        sp[n] = script; isdet[n] = nm && !IsBadReadPtr(nm, 4) && nm[0] == 'd' && nm[1] == 'e' && nm[2] == 't'; last[n] = 0; n++;
        /* 0.228 diagnostic: dump a detector script once (host): which commands decide that "the player is here" */
        static u32 dumped_lines;
        if (isdet[n - 1] && g_role == 0 && dumped_lines < 4000) {
            u32 b = rd((u32)script + 0x10), e = rd((u32)script + 0x14), cnt = (b && e > b) ? (e - b) / 8 : 0;
            put("DETDUMP \""); putsafe(nm, 31); put("\" "); putn(cnt); put(" commands\r\n");
            for (u32 i = 0; i < cnt && i < 400 && dumped_lines < 4000; i++, dumped_lines++) {
                u32 o = rd(b + i * 8), ar = rd(b + i * 8 + 4);
                put("DD "); putn(i); put(" "); putx(o);
                if (ar && !IsBadReadPtr((void *)ar, 24)) { put(" "); const u8 *q = (const u8 *)ar; for (int j = 0; j < 24; j++) { const char *hx = "0123456789abcdef"; char t[3] = {hx[q[j] >> 4], hx[q[j] & 15], 0}; put(t); } put(" \""); putsafe((const char *)ar, 24); put("\""); }
                put("\r\n");
            }
            flush();
        }
    }
    if (!isdet[k]) return;
    u32 now = GetTickCount();
    if (g_detfix_trace && script == g_detfix_script) {   /* 0.230 diagnostic: where does the script go after the client counted */
        g_detfix_trace--; put("DETTRACE ip="); putn(*(u32 *)(script + 0x1C)); put(" op="); putx(op); put(" t="); putn(now - g_t0); put("\r\n");
    }
    if (last[k] && now - last[k] > 3000 && g_role == 0) {   /* 0.230 diagnostic: who woke a sleeping detector script (return addresses) */
        static u32 nst;
        if (nst < 40) {
            nst++; u32 *sp0 = (u32 *)__builtin_frame_address(0); int got = 0;
            put("DETWAKE stack:");
            for (int q = 0; q < 160 && got < 14; q++) {
                if (IsBadReadPtr(sp0 + q, 4)) break;
                u32 r = sp0[q];
                if (r < 0x401005u || r > 0x61F000u || IsBadReadPtr((void *)(r - 5), 5)) continue;
                const u8 *c = (const u8 *)r;
                if (c[-5] == 0xE8 || (c[-6] == 0xFF && (c[-5] & 0x38) == 0x10) || (c[-2] == 0xFF && (c[-1] & 0x38) == 0x10) || (c[-3] == 0xFF && (c[-2] & 0x38) == 0x10)) { put(" "); putx(r); got++; }
            }
            put("\r\n");
        }
    }
    if (!last[k] || now - last[k] > 3000) {
        u32 owner = rd((u32)script + 0x44), fr = owner ? rd(owner + 0x68) : 0;
        const char *nm = fr ? (const char *)rd(fr + 0x100) : "";
        put("DETDIAG: "); put(g_role == 0 ? "host" : "client"); put(" \""); putsafe(nm, 31); put("\" runs ip="); putn(*(u32 *)(script + 0x1C)); put(" op="); putx(op);
        put(" +0x64="); putn(*(u8 *)(script + 0x64)); put(" gating="); putn((u32)g_gating);
        float *pp = player_pos(); if (pp) { put(" me="); putf(pp[0]); put(" "); putf(pp[1]); put(" "); putf(pp[2]); }
        put("\r\n");
    }
    last[k] = now;
}
/* 0.276: scripts that only touch the player who uses them may run on the client while its other scripts are frozen:
   the wall first-aid boxes ("lekarna", "9lekarna2", "lekarnicka", "detector_lekarna": detector_waitforuse, then heal
   "Tommy" = here my own Tommy). Before, only the host could use them. Owner name containing "lekarn". */
static int script_runs_local(u8 *script) {
    static u8 *ls[16]; static u8 lr[16]; static int li;
    for (int i = 0; i < 16; i++) if (ls[i] == script) return lr[i];
    u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0;
    const char *n = of ? frame_name(of) : 0;
    int r = 0;
    if (n && !IsBadReadPtr(n, 8)) for (int k = 0; n[k] && k < 40; k++) {
        char a = n[k] | 0x20, b = n[k+1] | 0x20, c = n[k+2] | 0x20, d = n[k+3] | 0x20, e = n[k+4] | 0x20, f = n[k+5] | 0x20;
        if (a == 'l' && b == 'e' && c == 'k' && d == 'a' && e == 'r' && f == 'n') { r = 1; break; }
        if (!n[k+1] || !n[k+2] || !n[k+3] || !n[k+4] || !n[k+5]) break;
    }
    ls[li] = script; lr[li] = (u8)r; li = (li + 1) & 15;
    if (r) { put("LOCALSCRIPT: \""); putsafe(n, 31); put("\" runs here too (first-aid box)\r\n"); }
    return r;
}
void __cdecl on_base(u8 *script, u32 *instr) {
    u32 op = instr[0];
    g_total++;
    det_diag(script, op);   /* 0.223 */
    if (op == 9 && g_role == 0 && !g_replaying) det_proxy_fix(script, instr);   /* 0.229 */
    if (op == 9 && g_role == 0 && !g_replaying) area_fix(script, instr);   /* 0.235 */
    if (op == 9 && !g_replaying) prijezd_fix(script, instr);   /* 0.393 */
    if (op == 0x1A) { g_1a_script = script; g_1a_ip = *(u32 *)(script + 0x1C); }   /* 0.234 */
    {   /* 0.444 (user, test): mise16-krajina, Morello's route. Its driver "civil" (event 1, sent by "rozhodnuti cesty
           morella" when it comes within 30 m) rolls "rnd 0, 11" (0..10); "if flt[0] < 7" -> airport (load mise16-letiste),
           else on to the bridge (load animace 16.3). M16_ROUTE 1: the roll is made 10 (bridge always), 2: 0 (airport
           always), 0: the game's own roll. Set right before the IF that follows the RND. */
#define M16_ROUTE 0
        /* 0.471 (user): mise08-kostel -> mise08-mesto: "detector_posily" reads Tommy's energy, stores it with
           SETMISSIONNUMBER, and mise08-mesto's "autosave" sets it back (human_setproperty 0, flt, Energy): the host's
           number (MNR1) gave the client the host's energy (20.8 -> 372). Client: a HUMAN_SETPROPERTY (102) within 60 s of
           a mission change: its effect on my energy is replaced by my own energy from the change (energy_carry_tick). */
        /* 0.472: 0.471 test: the host had full health (number 100), the new scene's Tommy starts at 400 too: "no change",
           so nothing was done and the client stayed at 400 (it had 150). Now: the op's actor (arg 0, the script's actor
           table +0x58 / +0x5C) is my Tommy -> after it my energy is my own from the change, changed or not. */
        if (g_role == 1 && op == 102 && g_cm_e_t && GetTickCount() - g_cm_e_t < 60000 && instr[1] && !IsBadReadPtr((void *)instr[1], 4)) {
            u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0, me0 = m0 ? rdf(m0 + 0xE4) : 0;
            int ai = *(int *)instr[1]; u32 na = rd((u32)script + 0x5C), at = rd((u32)script + 0x58);
            u32 who = (ai >= 0 && (u32)ai < na && at) ? rd(at + (u32)ai * 4) : 0;
            if (me0 && who == me0) { g_spe_e0 = *(float *)(me0 + 0x644); g_spe_t = GetTickCount() | 1; }
        }
        /* 0.447 (user): the bridge cutscene ("load animace 16.3": RECLOAD 44 / RECLOADFULL 45): the client, seated in the
           host's car, died ~9 s into it (energy 0, nothing in the log; the host in the same car lived). From its start the
           client is kept alive: hits on my Tommy refused (player_hit) and its energy held (m16_bridge_hold). */
        /* 0.458 (user): mise17-vezeni, the prison: the gate is shut, "vlezeni do kanalu" takes the host down the sewer
           (person_playanim "tomlezedokanalu.i3d", ip 31). The client has no animation and just drops into the sewer,
           losing a lot of health. From the script's first ops (ip 26..40: inventory push, the drop, the anim) both
           players are kept alive for 15 s (hits refused in player_hit, energy held in god_hold). Host: its own run;
           client: the host's replay. */
        if ((g_role == 0 ? !g_replaying : g_replaying) && (!g_god_t || GetTickCount() - g_god_t > GOD_MS + 5000u)) {
            u32 gip = *(u32 *)(script + 0x1C);
            if (gip >= 26 && gip <= 40 && lstrcmpiA(script_owner_name(script), "vlezeni do kanalu") == 0) {
                u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0, me0 = m0 ? rdf(m0 + 0xE4) : 0;
                if (me0) { g_god_e = *(float *)(me0 + 0x644); g_god_t = GetTickCount() | 1;
                    put("GOD: the sewer drop (vlezeni do kanalu ip "); putn(gip); put(" op "); putx(op); put("): my Tommy is kept alive for 15 s (energy "); putf(g_god_e); put(")\r\n"); }
            }
        }
        if (g_role == 1 && (op == 44 || op == 45) && lstrcmpiA(script_owner_name(script), "load animace 16.3") == 0 && !g_bridge_t) {
            u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0, me0 = m0 ? rdf(m0 + 0xE4) : 0;
            if (me0) { g_bridge_e = *(float *)(me0 + 0x644); g_bridge_t = GetTickCount() | 1; g_bridge_end = 0; put("BRIDGE: the bridge cutscene: my Tommy is kept alive through it (energy "); putf(g_bridge_e); put(")\r\n"); }
        }
        static u8 *rnd_sc;
        if (M16_ROUTE && op == 10 && !g_replaying && lstrcmpiA(script_owner_name(script), "civil") == 0) rnd_sc = script;
        else if (rnd_sc && script == rnd_sc && op != 10) {
            rnd_sc = 0;
            u32 fl = rd((u32)script + 0x48);
            if (fl && rd((u32)script + 0x4C) >= 1 && !IsBadReadPtr((void *)fl, 4)) {
                float was = *(float *)fl; *(float *)fl = M16_ROUTE == 1 ? 10.0f : 0.0f;
                put("M16ROUTE: Morello's roll "); putf(was); put(M16_ROUTE == 1 ? " -> 10: the bridge\r\n" : " -> 0: the airport\r\n");
            }
        }
    }
    if (0 && (op == 138 || op == 377) && instr[1] && !IsBadReadPtr((void *)instr[1], 8)) {   /* 0.238 diagnostic: POLICEMANAGER_SETSPEED / POLICE_SPEED_FACTOR */
        static u32 n; if (n++ < 40) { const u32 *a = (const u32 *)instr[1]; put("SPEEDOP "); putn(op); put(" args "); putx(a[0]); put(" "); putx(a[1]); put(" ("); putf(*(const float *)&a[0]); put(" "); putf(*(const float *)&a[1]); put(")\r\n"); }
    }
    /* 0.370: mise10-mesto "steal detector" (the Thor side job: steal "cordse"): COMPAREOWNERWITHEX (0x65) asks "is
       Tommy in cordse"; the client stealing and driving it never counted, the host had to get in. When the client sits in
       that car here (its car stream: g_pup_car), the op is run once with my Tommy counted as in it. */
    if (op == 0x65 && g_role == 0 && !g_replaying && instr[1] && !IsBadReadPtr((void *)instr[1], 8)) {
        u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; const char *on = of ? frame_name(of) : 0;
        /* 0.477 (user): the same for Lucas' side jobs: mise16-mesto "detekce playera v mercedesu" (Celeste Marque 500,
           "merced500K2") and mise19-mesto "detekce nastoupeni do auta" (Lassiter V16 Appolyon, "deuseJco"; that detector
           name is also used in mise15/17 for other cars: only with this car) -> "Return to Salieri" */
        int stl = on && (lstrcmpiA(on, "steal detector") == 0 || lstrcmpiA(on, "detekce playera v mercedesu") == 0 || lstrcmpiA(on, "detekce nastoupeni do auta") == 0);
        if (stl) {
            u32 *ar = (u32 *)instr[1], acts = rd((u32)script + 0x58), na = rd((u32)script + 0x5C);
            u32 h = ar[0] < na ? rd(acts + ar[0] * 4) : 0, car = ar[1] < na ? rd(acts + ar[1] * 4) : 0;
            if (lstrcmpiA(on, "detekce nastoupeni do auta") == 0 && !(car && okp(car, 0x70) && lstrcmpiA(frame_name(rdf(car + 0x68)), "deuseJco") == 0)) car = 0;
            u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
            if (me && h == me && car && rdf(me + 0x98) != car && g_pup_car == car && GetTickCount() - g_pup_car_t < 1500) {
                u32 o98 = rdf(me + 0x98), o40c = rdf(me + 0x40C), oac = rdf(me + 0xAC);
                *(u32 *)(me + 0x98) = car; *(u32 *)(me + 0x40C) = 9; *(u32 *)(me + 0xAC) = 0;
                g_replaying = 1;
                ((void(THISCALL *)(u32, u32))vfn((u32)script, 0x1C))((u32)script, 0);
                g_replaying = 0;
                *(u32 *)(me + 0x98) = o98; *(u32 *)(me + 0x40C) = o40c; *(u32 *)(me + 0xAC) = oac;
                put("STEAL: the client drives \""); putsafe(frame_name(rdf(car + 0x68)), 24); put("\": counted as stolen for the mission\r\n");
                tick(); g_gate_now = 1; return;
            }
        }
    }
    if (op == 0x165) g_avi_script_t = GetTickCount() | 1;   /* 0.249: PLAY_AVI_INTRO: the video is skipped in co-op */
    /* 0.251: the host still played the video (0.250 log: "AVI: video started" right after its op 0x165): in co-op the
       command itself is now stepped over (ip + 1, then the executor's WAIT exit: the next tick runs the next command). */
    if (op == 0xCA && g_role == 1) {   /* 0.478 (user): GARAGE_SHOW from my own scripts: no garage screen on the client */
        *(u32 *)(script + 0x1C) += 1;
        put("GARAGE: client: GARAGE_SHOW stepped over (the garage screen is the host's)\r\n");
        g_gate_now = 1; return;
    }
    if (op == 0x165 && g_role >= 0 && !g_replaying) {
        *(u32 *)(script + 0x1C) += 1;
        put("AVI: co-op: PLAY_AVI_INTRO stepped over (no intro video)\r\n");
        g_gate_now = 1; return;
    }
    loaddo_diag(script, instr, op);   /* 0.202 */
    if (g_leaving_t && GetTickCount() - g_leaving_t < 60000) { g_gating = 0; return; }   /* 0.196: leaving the mission: no holds at all */
    /* 0.332: and its commandblock flag off: mise07-sara's alley, my own "detector_prepadeni" copy reached RECLOADFULL inside
       "commandblock 1" while the host's cutscene played here: the executor re-ran the held op within the same frame for
       ever (the game stopped answering until the host's cutscene ended). Off, it waits a frame at a time. */
    if ((op == 44 || op == 45) && !g_replaying && g_role == 1 && g_cs_replayed_t && cs_playing()) { *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return; }   /* 0.177 */
    /* 0.224: the gate is open only for the host's replayed cutscene: my own scripts run meanwhile, and my own copy of the
       trigger script (I stand in its detector too) faded my screen to black ~2 s after the cutscene (0.223 log: HUD flag
       0x8000 back on here, not on the host). My own fades wait; +0x64 off so an event loop cannot spin on it. */
    /* 0.243: client, during my restart after a host Retry: "gate: player gone, scripts released" lets my old scene's
       scripts run while the load is going on; the taxi mission's own script then saw its actors vanish and ran
       ENDOFMISSION(failed) (0x4716ED -> 0x5B83F0 game over, the Retry menu at 0x47179F, a fade to black): my car came
       back upside down and the screen stayed black until the next Retry. My own ENDOFMISSION waits while I restart. */
    /* 0.245: also at any other time while the host is in touch: at the bar (end of mission 1) my own script decided
       "You deserted Paulie and Sam" and failed my mission (Retry back to its start) while the host went on: then both
       waited at different cutscenes. The host's own end (passed / failed) reaches me as an effect and is handled there. */
    /* 0.246: only a FAILED end waits while the host is merely in touch: the new-game intro ends with my own
       ENDOFMISSION(passed) (it loads the first mission), and holding that left the client on a black screen. */
    if (op == 0x25 && g_role == 1 && !g_replaying && (g_reload_t || g_restart_pending || g_dark ||
        (g_rx && GetTickCount() - g_tb < 10000 && instr[1] && !IsBadReadPtr((void *)instr[1], 4) && *(u32 *)instr[1] == 0))) {
        static u32 lg; if (GetTickCount() - lg > 3000) { lg = GetTickCount(); put("EFX: my own ENDOFMISSION held (restarting with the host)\r\n"); }
        *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return;
    }
    /* 0.298: RACING_MISSION6_START (0xA8) never on the client: 0.297 log, the client ran its own race too (its xvlajka2
       ran before the gate froze it), sat in that race's loop when the host's CHANGE_MISSION came and stayed stuck after
       quitting it. The client stays in the world; the host's result moves both on. */
    if (op == 0xA8 && g_role == 1 && !g_replaying) {
        /* 0.299: the host won (its xvlajka2 CHANGE_MISSION came, not replayed): my own script gets result 1 in its flt
           (0xA8 writes the race result to script+0x48 [index arg0]) and goes on by itself: label 2, change_mission
           "mise06-oslava". 0.298: the replayed CHANGE_MISSION did not load anything here (the held script), F10 then put
           me at the host's spot in the old scene: fell into the void. */
        /* 0.303: (0.302's skipped 0xA7 left the client without its player / camera: undone.) The host won: my 0xA8 runs
           for real, the race starts here and race_frame ends it at once (as Skip race), the end menu is answered without
           being shown, race_result makes it 1: the race module is torn down the game's own way (0.301: a never-run race
           module hung the next load), then my script's label 2 changes the mission. */
        if (g_race_won_rx || g_race_quick) {
            if (!g_race_quick) { g_race_quick = 1; g_race_won_rx = 0; g_race_go_script = script; g_menu_auto = 0xFFFFFFFFu; put("RACE: the host won: my own race runs and ends at once\r\n"); }   /* 0.304: its difficulty menu (0x55621C) answered unseen */
            goto race_go;   /* the op itself runs (past the gate: g_race_go_script) */
        }
        static u32 lg; if (GetTickCount() - lg > 10000) { lg = GetTickCount(); put("RACE: my own race start held (the host races)\r\n"); }
        *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return;
    }
    race_go:
    if (op == 0xEA && g_role == 1 && !g_replaying && g_cs_replay_hold) {
        static u32 lg; if (GetTickCount() - lg > 3000) { lg = GetTickCount(); put("EFX: my own fade held (the host's cutscene is being replayed here)\r\n"); }
        *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return;
    }
    /* 0.278: PLAYER_LOCKCONTROLS (95) on the host: logged with its script; "rescue sam" (mise04-krajina) takes my controls
       before its fade, also when it was the client who reached Sam (I stood still 9 m away, nothing went on). There, while
       I am more than 6 m from that script's own spot, the lock is stepped over: I walk in, its fade waits for both. */
    /* 0.294: DIALOG_BEGIN (0x4E) also waits while a checkpoint fade waits for both: "HlidacBob" began its dialogue
       before its lock (0.292 held only the lock): replayed on the client it froze the client's camera and controls */
    if (op == 0x4E && g_role == 0 && !g_replaying && g_csz_t && GetTickCount() - g_csz_seen < 1500) {
        static u32 lg; if (GetTickCount() - lg > 5000) { lg = GetTickCount(); put("DIALOG: held, the checkpoint waits for both players\r\n"); }
        *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return;
    }
    /* 0.416 (user): mise15-saliery, Vincenzo's bomb is the host's: the client's own "2bomb" pickup is held at its
       PLAYER_LOCKCONTROLS (before the pickup anim; it looped with the bomb in the client's hand) */
    if (op == 95 && g_role == 1 && !g_replaying && lstrcmpiA(script_owner_name(script), "2bomb") == 0) {
        static u32 lg; if (GetTickCount() - lg > 5000) { lg = GetTickCount(); put("BOMB: my own pickup held (the bomb is the host's)\r\n"); }
        *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return;
    }
    if (op == 95 && g_role == 0 && !g_replaying && instr[1] && !IsBadReadPtr((void *)instr[1], 4)) {
        u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; const char *on = of ? frame_name(of) : "?";
        u32 val = *(u32 *)instr[1];
        float *me = player_pos(); float d2 = 1e9f;
        if (me && okp(of, 0x50)) { float *w = (float *)(of + 0x40), dx = w[0] - me[0], dz = w[2] - me[2]; d2 = dx * dx + dz * dz; }
        static u32 nl; if (nl++ < 40) { put("LOCKCTL: \""); putsafe(on, 31); put("\" locks my controls = "); putn(val); put(", I am "); putn((u32)x87_sqrt(d2 < 1e8f ? d2 : 0)); put(" m from its spot\r\n"); }
        /* 0.366: remember a lock and its spot (mise10-letiste, Frank: the client set it off at the spot, my controls were
           taken 13 m away, the fade then waited for the client within 10 m of me for ever) */
        if (g_role == 0 && !g_replaying) {
            if (val == 1) { g_hlock_t = GetTickCount() | 1; g_hlock_ok = 0; if (okp(of, 0x50)) { float *w = (float *)(of + 0x40); g_hlock_spot[0] = w[0]; g_hlock_spot[1] = w[1]; g_hlock_spot[2] = w[2]; g_hlock_ok = 1; } }
            else g_hlock_t = 0;
        }
        /* 0.292: a lock while a checkpoint fade waits for both (race car delivery: "detector_formula" faded and waited,
           "HlidacBob" took the controls and ran its camera dialogue with the client 3.5 km away): held until both are in */
        /* 0.415 (user): mise15-saliery, Vincenzo's bomb: the host took it ("2bomb" lets the controls go at the end); on the
           client the bomb stayed on the table (its "fmv 2bomb" frame from the cutscene): the client hides it */
        if (val == 0 && of && lstrcmpiA(on, "2bomb") == 0) { bmb_send(); put("BOMB: I took Vincenzo's bomb: the client's goes off the table\r\n"); }
        if (val == 1 && g_csz_t && GetTickCount() - g_csz_seen < 1500) {
            static u32 lg; if (GetTickCount() - lg > 5000) { lg = GetTickCount(); put("LOCKCTL: \""); putsafe(on, 31); put("\" waits: the checkpoint waits for both players\r\n"); }
            *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return;
        }
        if (val == 1 && of && lstrcmpiA(on, "rescue sam") == 0 && d2 > 36.0f) {
            put("LOCKCTL: \"rescue sam\" set off without me: my controls stay free\r\n");
            *(u32 *)(script + 0x1C) += 1; tick(); g_gate_now = 1; return;
        }
    }
    /* 0.306: nor the first fade after it (mise06-oslava, at -1775 / 27.6) */
    if (op == 0xEA && g_role == 0 && !g_replaying && instr[1] && !IsBadReadPtr((void *)instr[1], 4) && *(u32 *)instr[1] == 1 && !near_oslava() && csz_hold(script)) { *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return; }   /* 0.339: never held inside a commandblock (garage exit fade: host frozen 27 s) */   /* 0.219: fade to black waits for both */
    if ((op == 44 || op == 45) && instr[1] && !IsBadReadPtr((void *)instr[1], 16)) {   /* 0.244: which cutscene (also a replayed one) ("record01a.rep") */
        const char *fn = (const char *)instr[1]; u32 h = 2166136261u;
        for (int k = 0; k < 40 && fn[k]; k++) h = (h ^ (u8)(fn[k] | 0x20)) * 16777619u;
        g_cs_id = h ? h : 1;
        /* 0.331: mise07-sara's alley: the host's cutscene (record07a2) was replayed here; its replay released my scripts,
           and my own copy of "detector_prepadeni" went on from its detector and started the same cutscene again (skip
           twice). A cutscene of mine that the host's replay already played here within 2 min is skipped (its op only:
           RECWAITFOREND passes with nothing loaded, the rest of the script restores what it hid). */
        static u32 rep_id, rep_t;
        if (g_role == 1 && g_replaying) { rep_id = g_cs_id; rep_t = GetTickCount(); }
        /* 0.396: only a replay in THIS scene: after a restart (the host died, mise13-mesto) the host's replay of record13a
           during my dark wait counted, my own copy after the reload was skipped while the host waited for me: host black,
           me already at the bar */
        else if (g_role == 1 && rep_id == g_cs_id && GetTickCount() - rep_t < 120000
                 && (!g_scene_t || (int)(rep_t - g_scene_t) >= 0) && (!g_reload_done_t || (int)(rep_t - g_reload_done_t) >= 0)) {
            put("CUTSCENE: \""); putsafe(fn, 31); put("\" was played here from the host already: my own copy skipped\r\n");
            *(u32 *)(script + 0x1C) += 1; tick(); g_gate_now = 1; return;
        }
    }
    if (g_role == 0 && !g_replaying && cs_prehold(script)) { tick(); g_gate_now = 1; return; }   /* 0.330 */
    if ((op == 44 || op == 45) && !g_replaying && cs_hold(op)) { *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return; }   /* 0.155: RECLOAD / RECLOADFULL waits for the other player */
    /* 0.197: CHANGE_MISSION (52, e.g. the garage exit -> the city) runs on the host only once both players are together */
    /* 0.306: the race's own scene exit (xvlajka2 -> mise06-oslava) does not wait for both: host authority in the race */
    if (op == 52 && g_role == 0 && !g_replaying && lstrcmpiA(script_owner_name(script), "xvlajka2") != 0 && lstrcmpiA(script_owner_name(script), "animace_oslava") != 0 && lstrcmpiA(script_owner_name(script), "load mise16-krajina") != 0 /* 0.445: the client is seated in my car instead */ && !vezeni_exit(script) && zone_hold()) { *(u8 *)(script + 0x64) = 0; tick(); g_gate_now = 1; return; }
    if (0 && (op == 0x81 || op == 0x82) && g_role == 0 && !g_replaying && g_race_post_t && GetTickCount() - g_race_post_t < 600000 && instr[1] && !IsBadReadPtr((void *)instr[1], 4)) {
        /* 0.310: the first autosave after the race (mise06-mesto "autosave": 5110): once written (0x6072F0, file index
           arg - 5000) it is sent to the client, which is stuck on "Please wait" and loads it the Retry way */
        g_as_idx = *(u32 *)instr[1] - 5000; g_as_t = GetTickCount() | 1; g_race_post_t = 0;
        put("RACE: autosave "); putn(*(u32 *)instr[1]); put(" after the race: it goes to the client\r\n");
    }
    if (op == 52 && g_role == 0 && !g_replaying) cmn_send(instr);   /* 0.308 */
    if (g_role == 0 && !g_replaying && *(u32 *)(script + 0x1C) == 13 && lstrcmpiA(script_owner_name(script), "prevlek") == 0) { g_costume_t = GetTickCount() | 1; put("COSTUME: my HUMAN_CHANGEMODEL (prevlek): the puppet is made again\r\n"); }   /* 0.407 */
    if (op == 52 && (g_role == 0 ? !g_replaying : (g_replaying || script == g_race_go_script))) {   /* 0.299: or my own race script after the host won */
        g_cm_m16k = lstrcmpiA(script_owner_name(script), "load mise16-krajina") == 0;   /* 0.445 */
        g_cm_m18m = lstrcmpiA(script_owner_name(script), "load mise18-mesto") == 0 && pristav18_on();   /* 0.489 */
        /* 0.494 (user): these two scene changes come straight out of a camera dialogue / camera lock (no DIALOG_END /
           CAMERA_UNLOCK before them) and the mission pointer stays: the DLGTP hold stayed on in the next scenes and
           kept moving the client to the host (mise19-mesto "Paulie2" -> mise20-pauli; mise07b "detector_konec") */
        if (g_role == 1 && g_dlgtp_t) { const char *on9 = script_owner_name(script);
            if (on9 && !IsBadReadPtr(on9, 8) && (lstrcmpiA(on9, "Paulie2") == 0 || lstrcmpiA(on9, "detector_konec") == 0)) { g_dlgtp_t = 0; put("DLGTP: the scene changes out of the dialogue: stopped\r\n"); } }
        {   const char *on = script_owner_name(script); g_cm_garage_exit = on && !IsBadReadPtr(on, 8) && on[0] == 'l' && on[1] == 'o' && on[2] == 'a' && on[3] == 'd' && on[4] == ' ' && on[5] == 'd' && on[6] == 'o' && on[7] == ' '; }   /* 0.402 */
        carry_freeze(g_role == 0 ? "CHANGE_MISSION here" : "the host's CHANGE_MISSION");
        /* 0.252: client crash after the mise02a-taxi load: 0x429679 in 0x429580 (car doors) on the old mission's "taxi"
           (0xD28BF60), freed by the load: g_rc still held it (the host drove it), the mission pointer and the epoch stay
           across CHANGE_MISSION, and the "peer left -> doors re-registered" step ran on it. Now every car reference is
           dropped here and the car streams stay off until the new scene is seen (or 60 s). */
        cars_forget_all(); g_cm_hold_t = GetTickCount() | 1; g_cm_seen_t = g_cm_hold_t; g_cm_hold_ep = g_role == 0 ? g_epoch : g_host_epoch;
        put("CAR: CHANGE_MISSION: car streams paused until the new scene\r\n");
    }
    if (g_role == 1) reg_script(script);
    /* RECWAITFOREND (0x2E) is a wait on this copy's own cutscene recording: let it run, or a cutscene that started here never ends */
    if (g_role == 1 && op == 0x2E && !g_replaying) {
        g_last_recwait = GetTickCount();
        if (g_gating) { g_gating = 0; g_mission_t = 0; put("gate: a cutscene is playing here, scripts released until it ends\r\n"); }
    }
    /* 0.172: the cutscene ops (RECLOAD 44, RECLOADFULL 45, RECWAITFOREND 46) always run on the client: 0.171 froze the
       client at the taxi mission's RECLOADFULL: cs_hold said "start", the gate said "wait", for ever (2.6 million log
       lines, the client hung) */
    /* 0.311: never an ownerless script ("init" scripts: GameInitStart / GameDoneStart): the mission teardown runs
       GameDoneStart synchronously (0x5A3E55 -> 0x5405A0 -> 0x46CBC0: ip 0, +0x64 = 1, then 0x46CCB0 executes ops while
       +0x64 != 0). The gate held its op without advancing: an endless loop inside the teardown = the client's
       "Please wait" after the race (mise06-autodrom has a GameDoneStart; 0.310 WAITDIAG stack 0x5BEA80 -> 0x5BD96B ->
       0x5BD942 -> 0x5A3E5A -> 0x5405D4 -> 0x46CBFB -> 0x46CCE3) */
    /* 0.366: while the host's replayed cutscene has my scripts released, my own CAMERA_LOCK is stepped over. mise10-letiste:
       my "unik1" (the mission's opening camera, frozen before its camera_lock) ran on during the host's cutscene, locked the
       camera on the airport entrance, and froze again in its 6 s wait: after the cutscene my camera stayed there. */
    if (g_role == 1 && !g_replaying && (op == 0x77 || op == 0x78)) {   /* 0.367 diagnostic: my own camera locks */
        static u32 nl; if (nl++ < 40) { u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; put("CAMOP: my own \""); putsafe(of ? frame_name(of) : "?", 24); put(op == 0x77 ? "\" CAMERA_LOCK" : "\" CAMERA_UNLOCK"); put(" gating="); putn((u32)g_gating); put(" hold="); putn((u32)g_cs_replay_hold); put(" cs="); putn((u32)cs_playing()); put("\r\n"); }
    }
    /* 0.495 (user): F3 in mise20-mesto, client: during a restart / Retry reload the client's scripts run free for ~3 s
       (before the gate) from the client's own save, where "Lucas" stands before his dialogue (my save keeps my frozen
       copy's place): it began the dialogue here (DIALOG_BEGIN, CAMSWITCH, LOCKCONTROLS 1), the gate froze it in the
       middle, the host was past it (no DIALOG_END to replay): camera and controls stuck. While a restart reload is on
       and for 8 s after it, my own scripts' DIALOG_BEGIN (78), DIALOG_CAMSWITCH (80), CAMERA_LOCK (119) and
       PLAYER_LOCKCONTROLS 1 (95) are stepped over; the host's replayed ones still run. */
    if (g_role == 1 && !g_replaying && !g_gating && (g_reload_t || (g_reload_done_t && GetTickCount() - g_reload_done_t < 8000))
        && (op == 78 || op == 80 || op == 119 || (op == 95 && instr[1] && !IsBadReadPtr((void *)instr[1], 4) && *(u32 *)instr[1] != 0))) {
        static u32 nl; if (nl++ < 40) { u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; put("RELOADDLG: my own \""); putsafe(of ? frame_name(of) : "?", 24); put(op == 78 ? "\" DIALOG_BEGIN" : op == 80 ? "\" DIALOG_CAMSWITCH" : op == 119 ? "\" CAMERA_LOCK" : "\" PLAYER_LOCKCONTROLS 1"); put(" stepped over (restart reload)\r\n"); }
        *(u32 *)(script + 0x1C) += 1; tick(); g_gate_now = 1; return;
    }
    if (g_role == 1 && !g_replaying && g_cs_replay_hold && !g_gating && op == 0x77) {
        static u32 nl; if (nl++ < 20) { u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; put("CAMLOCK: my own \""); putsafe(of ? frame_name(of) : "?", 24); put("\" camera lock stepped over (the host's cutscene runs)\r\n"); }
        *(u32 *)(script + 0x1C) += 1; tick(); g_gate_now = 1; return;
    }
    if (g_role == 1 && g_gating && !g_replaying && op != 0x2E && op != 0x2C && op != 0x2D && script != g_race_go_script && rd((u32)script + 0x44) && !script_runs_local(script)) { tick(); g_gate_now = 1; g_blocked_base++; return; }
    /* 0.428 (user): the client's own INVENTORY_POP (0x98), noted so the host's replayed one does not pop a second time */
    /* 0.492 (user): the client's own autosave is taken where the host is (the client left AFK in the gunshop saved
       there: a Retry started it by the shopkeeper, who shot it). Far from the host (> 15 m), on foot: to the host first. */
    if (g_role == 1 && !g_replaying && (op == 0x81 || op == 0x82)) {
        u32 g7 = rdf(0x0063788Cu), m7 = g7 ? rdf(g7 + 0x24) : 0, me7 = m7 ? rdf(m7 + 0xE4) : 0, f7 = me7 ? rdf(me7 + 0x68) : 0;
        int ok7 = !g_reload_t && !g_restart_pending && !g_dark && g_scene_t && GetTickCount() - g_scene_t > 5000 && (g_rpos[0] != 0.0f || g_rpos[2] != 0.0f);   /* 0.493: not while loading (0.492 sent me to 0,0,0) */
        if (ok7 && me7 && okp(f7, 0x50) && g_rx && GetTickCount() - g_tb < 2000) {
            float *w = (float *)(f7 + 0x40), dx = w[0] - g_rpos[0], dy = w[1] - g_rpos[1], dz = w[2] - g_rpos[2];
            if (dx * dx + dy * dy + dz * dz > 15.0f * 15.0f) {
                if (rdf(me7 + 0x98)) put("ASAVE: my autosave far from the host, but I sit in a car: left\r\n");
                else { float tgt[3] = { g_rpos[0] + 1.0f, g_rpos[1] + 0.3f, g_rpos[2] }; tp_me(me7, tgt, "ASAVE: my autosave is taken at the host"); }
            }
        }
    }
    if (g_role == 1 && !g_replaying && (op == 0x81 || op == 0x82)) { g_asave_own_t = GetTickCount() | 1; inv_log_me("client, at my own autosave"); }   /* 0.434 */
    /* 0.492 (user): GUNSHOP_MENU (98) is the host's alone; what the host took there goes to the client 10 s after the
       script's INVENTORY_POP that follows the menu (the shop dialogue pushes and clears the inventory first), or 10 s after
       the menu if no pop comes within 60 s. */
    if (g_role == 0 && !g_replaying) {
        u32 g8 = rdf(0x0063788Cu), m8 = g8 ? rdf(g8 + 0x24) : 0, me8 = m8 ? rdf(m8 + 0xE4) : 0;
        if (op == 98 && okp(me8, 0x520)) {
            for (int k = 0; k < 0x70; k++) g_gun_before[k] = *(u8 *)(me8 + 0x4A0 + k);
            g_gun_sc = (u32)script; g_gun_ip = *(u32 *)(script + 0x1C); g_gun_menu_t = GetTickCount() | 1; g_gun_send_t = 0;
            inv_log_me("host, before the gunshop menu");
        } else if (g_gun_menu_t && (u32)script == g_gun_sc && *(u32 *)(script + 0x1C) != g_gun_ip && okp(me8, 0x520) && !g_gun_pk.magic) {
            pkt_gun *pk = &g_gun_pk; pk->n = 0;
            for (int j = 0; j < 7; j++) {
                u8 *a = (u8 *)(me8 + 0x4A0 + j * 16); u16 id = *(u16 *)a; if (!id) continue;
                u32 am = *(u32 *)(a + 4), am2 = *(u32 *)(a + 8), bam = 0, bam2 = 0; int had = 0;
                for (int q = 0; q < 7; q++) { u8 *b = g_gun_before + q * 16; if (*(u16 *)b == id) { had = 1; bam = *(u32 *)(b + 4); bam2 = *(u32 *)(b + 8); } }
                if (had && am <= bam && am2 <= bam2) continue;
                u8 *o = pk->it[pk->n++]; for (int k = 0; k < 16; k++) o[k] = 0;
                *(u16 *)o = id; *(u32 *)(o + 4) = had ? (am > bam ? am - bam : 0) : am; *(u32 *)(o + 8) = had ? (am2 > bam2 ? am2 - bam2 : 0) : am2;
            }
            pk->magic = GUN_MAGIC;
            inv_log_me("host, after the gunshop menu");
            put("GUNSHOP: I took "); putn(pk->n); put(" weapon(s) / ammo there: to the client 10 s after the shop's INVENTORY_POP\r\n");
            g_gun_menu_t = GetTickCount() | 1; g_gun_ip = 0xFFFFFFFFu;
            if (!pk->n) { pk->magic = 0; g_gun_menu_t = 0; }
        } else if (op == 152 && g_gun_pk.magic && (u32)script == g_gun_sc && !g_gun_send_t) g_gun_send_t = (GetTickCount() + 10000) | 1;
    }
    if (g_role == 1 && !g_replaying && op == 0x98) { g_inv_push_t = 0; g_ipop_own_t = GetTickCount() | 1; g_ipop_own_sc = g_scene_t; inv_log_me("client, before my own INVENTORY_POP"); if (g_ipop_defer_t) { g_ipop_defer_t = 0; put("INVSYNC: my own INVENTORY_POP came: the host's held one is dropped\r\n"); } }
    if (g_replaying) return; /* the replayed instruction runs normally; no logging, no re-send */
    /* 0.428 (user): INVENTORY_PUSH (0x97) / INVENTORY_POP (0x98) / INVENTORY_CLEAR (0x182) carry the player's weapons over a
       mission change (mise08-kostel "detector_posily": inventory_push 10, then change_mission; mise08-mesto "autosave":
       inventory_pop 0). They ran on the host only: the client came into the city with nothing. Now sent as effects. */
    if (g_role == 0 && g_replay_on && (op == 0x97 || op == 0x98 || op == 0x182) && (op >= 0x190 || !(EFFECT_OPS[op >> 3] >> (op & 7) & 1))) {
        eff_send(script, op); put(op == 0x97 ? "INVSYNC: INVENTORY_PUSH sent to the client\r\n" : op == 0x98 ? "INVSYNC: INVENTORY_POP sent to the client\r\n" : "INVSYNC: INVENTORY_CLEAR sent to the client\r\n");
    }
    /* 0.430 (user): SETMISSIONNUMBER (85 = 0x55, handler 0x46FAA4: arg {flt index, or <0 then a float}, value + 0.5
       truncated, then 0x47AE70(game, n)): mise08-kostel's exit sets 1 before change_mission and mise08-mesto's scripts
       pick their part by it. Host only: the client's own autosave kept the old number, its Retry restarted the
       mission ("go to the hotel"). The host sends the value it sets ("MNR1"); the client sets the same number. */
    if (g_role == 0 && !g_replaying && op == 0x55 && instr[1] && !IsBadReadPtr((void *)instr[1], 8)) {
        int idx = *(int *)instr[1]; float v = -1.0f;
        if (idx < 0) v = *(float *)(instr[1] + 4);
        else if (idx < (int)rd((u32)script + 0x4C)) { u32 fl = rd((u32)script + 0x48); if (fl && !IsBadReadPtr((void *)(fl + idx * 4), 4)) v = *(float *)(fl + idx * 4); }
        if (v >= 0.0f) { mnr_send(x87_trunc(v + 0.5f)); put("MISSNUM: SETMISSIONNUMBER "); putn((u32)x87_trunc(v + 0.5f)); put(" sent to the client\r\n"); }
    }
    /* saves stay host-only: AUTOSAVEGAME (0x81), AUTOSAVEGAMEFULL (0x82) */
    if (g_role == 0 && g_replay_on && op < 0x190 && (EFFECT_OPS[op >> 3] >> (op & 7) & 1) && op != 0x81 && op != 0x82 && op != 0x2E /* RECWAITFOREND (46): a wait, not a change */) eff_send(script, op);
    /* 0.334: the saves too now: mise07b-chuligani's save in front of the hideout (Paulie "autosavegamefull 5145") ran on
       the host only (the client's Paulie script is frozen), so a Retry put the client back at the mission's first save
       (the bar's garage). Replayed, the client writes the same save slot with its own state at that moment. */
    if (g_role == 0 && g_replay_on && (op == 0x81 || op == 0x82)) { eff_send(script, op); put("SAVE: autosave op "); putx(op); put(" sent to the client as well\r\n"); cls_on_save(instr); }
    else if (g_role == 0 && g_replay_on && (op == 0x84 || op == 0xE0 || op == 0x15F)) eff_send(script, op);   /* 0.207: HUMAN_TALK, HUMAN_STOPTALK, SUBTITLE */
    else if (g_role == 0 && g_replay_on && op == 0x6F) { eff_send(script, op); put("STEAL: host learned a car (GARAGE_ENABLESTEAL), sent to the client\r\n"); }   /* 0.267 */
    else if (g_role == 0 && g_replay_on && (op == 0x52 || op == 0x5F) && instr[1] && !IsBadReadPtr((void *)instr[1], 8)) {
        /* 0.328: only the releasing forms: HUMAN_LOOKTOACTOR a, -1 (look / camera lock off) and PLAYER_LOCKCONTROLS 0.
           mise07-sara: the client's own Sara script locked its camera on Sara (looktoactor 0,1,1) in the 3 s before the
           gate froze it, and never got to its release; the host's release now comes over. The locking forms stay local. */
        int *ag = (int *)instr[1];
        /* 0.456: the game's handler (0x46F876) releases when the target index is < 0 OR >= the script's actor count
           (+0x5C): mise17-mesto Lucas "human_looktoactor 1" (Tommy's camera off Lucas after the dialogue) has such an index
           and was never sent: the client's camera stayed on Lucas while it could walk again. */
        if ((op == 0x52 && (ag[1] < 0 || ag[1] >= (int)rd((u32)script + 0x5C))) || (op == 0x5F && ag[0] == 0)) eff_send(script, op);
    }
    if (g_role == 0 && op < 0x190 && (EFFECT_OPS[op >> 3] >> (op & 7) & 1) && g_eff_lines < EFF_LIMIT) {
        g_eff_lines++;
        put("EFF t="); putn(GetTickCount() - g_t0); put(" s="); putx((u32)script);
        put(" ip="); putn(*(u32 *)(script + 0x1C)); put(" op="); putx(op); put(" args=");
        u8 *a = (u8 *)instr[1];
        if (a && !IsBadReadPtr(a, 48)) {
            for (int i = 0; i < 48; i++) { const char *hx = "0123456789abcdef"; char t[3] = {hx[a[i] >> 4], hx[a[i] & 15], 0}; put(t); }
            put(" \""); putsafe((const char *)a, 48); put("\"");
        } else put("-");
        put("\r\n");
        if (g_eff_lines == EFF_LIMIT) put("effect line limit reached\r\n");
    }
    if (op < 0x190) g_count_base[op]++;
    if (g_log_commands && g_lines < LINE_LIMIT) {
        g_lines++;
        put("B t="); putn(GetTickCount() - g_t0);
        put(" s="); putx((u32)script);
        put(" ip="); putn(*(u32 *)(script + 0x1C));
        put(" op="); putx(op);
        /* FINDFRAME (0xD) and FINDACTOR (0x12): args = {u32 index; char name[]} */
        if ((op == 0xD || op == 0x12) && instr[1]) {
            u8 *a = (u8 *)instr[1];
            put(" idx="); putn(*(u32 *)a);
            put(" name=\""); putsafe((const char *)(a + 4), 63); put("\"");
        }
        put("\r\n");
        if (g_lines == LINE_LIMIT) put("line limit reached; counting only\r\n");
    }
    tick();
}

/* called from the enemy stub: script object, instruction array, ip */
void __cdecl on_enemy(u8 *script, u32 *instrs, u32 ip) {
    u32 op = instrs[ip * 2];
    if (op < 0x1000 || op >= 0x1040) return; /* falls through to the base executor, counted there */
    loaddo_ediag(script, instrs, ip);   /* 0.203 */
    /* 0.207: an NPC's own speech with its subtitle (ENTITY_TALK 0x1006, ENTITY_TEXT 0x1010): the client's NPC scripts are
       frozen, so the dialogue lines never showed there. Replayed in the client's copy of the same script. */
    if (g_role == 0 && g_replay_on && !g_replaying && (op == 0x1006 || op == 0x1010) && *(u32 *)(script + 0x1C) == ip) eff_send(script, op);
    g_total++;
    if (g_role == 1 && g_gating && !g_replaying && !script_runs_local(script)) { g_gate_now = 1; g_blocked_enemy++; return; }
    g_count_enemy[op - 0x1000]++;
    if (g_log_commands && g_lines < LINE_LIMIT) {
        g_lines++;
        put("E t="); putn(GetTickCount() - g_t0);
        put(" s="); putx((u32)script);
        put(" ip="); putn(ip);
        put(" op="); putx(op);
        put("\r\n");
    }
    /* no tick() here: this site is mid-function, keep x87 work to the base site */
}

/* ---- stubs (AT&T syntax). Registers and flags are preserved around the C call. ---- */
__attribute__((naked)) void stub_base(void) {
    __asm__ volatile(
        "pushfl\n\t"
        "pushal\n\t"
        "pushl %eax\n\t"
        "pushl %ebp\n\t"
        "call _on_base\n\t"
        "addl $8, %esp\n\t"
        "popal\n\t"
        "popfl\n\t"
        "cmpb $0, _g_gate_now\n\t"
        "jne 1f\n\t"
        "movl (%eax), %eax\n\t"   /* original: mov eax,[eax] */
        "decl %eax\n\t"           /* original: dec eax       */
        "cmpl $0x18b, %eax\n\t"   /* original: cmp eax,0x18b */
        "pushl $0x0046D406\n\t"   /* back to ja default (push/ret keep the flags) */
        "ret\n\t"
        "1:\n\t"
        "movb $0, _g_gate_now\n\t"
        "pushl $0x0047999F\n\t"   /* gated: leave the executor without advancing ip (the WAIT path) */
        "ret\n\t");
}

__attribute__((naked)) void stub_enemy(void) {
    __asm__ volatile(
        "pushfl\n\t"
        "pushal\n\t"
        "pushl %eax\n\t"
        "pushl %ecx\n\t"
        "pushl %ebp\n\t"
        "call _on_enemy\n\t"
        "addl $12, %esp\n\t"
        "popal\n\t"
        "popfl\n\t"
        "cmpb $0, _g_gate_now\n\t"
        "jne 1f\n\t"
        "movl (%ecx,%eax,8), %edx\n\t"  /* original: mov edx,[ecx+eax*8] */
        "addl $0xfffff000, %edx\n\t"    /* original: add edx,-0x1000    */
        "pushl $0x0051FE1C\n\t"         /* back to cmp edx,0x3f */
        "ret\n\t"
        "1:\n\t"
        "movb $0, _g_gate_now\n\t"
        "pushl $0x0052001E\n\t"         /* gated: derived executor epilogue */
        "ret\n\t");
}

static int same(u32 addr, const u8 *b, u32 n) {
    const u8 *p = (const u8 *)addr;
    for (u32 i = 0; i < n; i++)
        if (p[i] != b[i]) return 0;
    return 1;
}

static void dump(u32 addr, u32 n) {
    const u8 *p = (const u8 *)addr;
    for (u32 i = 0; i < n; i++) { put(" "); putx(p[i]); }
}

static int detour(u32 site, u32 len, void *target) {
    u32 old;
    if (!VirtualProtect((void *)site, len, 0x40 /* PAGE_EXECUTE_READWRITE */, &old)) return 0;
    u8 *p = (u8 *)site;
    p[0] = 0xE9;
    *(u32 *)(p + 1) = (u32)target - (site + 5);
    for (u32 i = 5; i < len; i++) p[i] = 0x90;
    VirtualProtect((void *)site, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), (void *)site, len);
    return 1;
}


/* ---- config (scripts\coop.ini, section [coop]) ---- */
static char g_ini[300];
static int cfg(const char *key, int def) { return (int)GetPrivateProfileIntA("coop", key, def, g_ini); }
static int g_log_commands, g_windowed, g_width, g_height, g_pos_ms;

/* ---- player position: [0x63788C] game -> +0x24 mission -> +0xE4 player -> +0x68 frame -> +0x40 vec3 ---- */
static u32 rd(u32 a) { return IsBadReadPtr((void *)a, 4) ? 0 : *(u32 *)a; }
static void putf(float f) { /* fixed point, 2 decimals, no CRT */
    int v = (int)(f * 100.0f);
    if (v < 0) { put("-"); v = -v; }
    putn((u32)v / 100); put(".");
    u32 c = (u32)v % 100; if (c < 10) put("0"); putn(c);
}
static void log_position(void) {
    u32 g = rd(0x0063788Cu), m = g ? rd(g + 0x24) : 0, p = m ? rd(m + 0xE4) : 0, f = p ? rd(p + 0x68) : 0;
    put("P t="); putn(GetTickCount() - g_t0);
    if (!f || IsBadReadPtr((void *)(f + 0x40), 12)) { put(" player=none\r\n"); return; }
    float *v = (float *)(f + 0x40);
    put(" player="); putx(p); put(" pos="); putf(v[0]); put(" "); putf(v[1]); put(" "); putf(v[2]); put("\r\n");
}
static float *player_pos(void) {
    u32 g = rd(0x0063788Cu), m = g ? rd(g + 0x24) : 0, p = m ? rd(m + 0xE4) : 0, f = p ? rd(p + 0x68) : 0;
    if (!f || IsBadReadPtr((void *)(f + 0x40), 12)) return 0;
    return (float *)(f + 0x40);
}
static void log_remote(void) {
    put("R t="); putn(GetTickCount() - g_t0); put(" rx="); putn(g_rx);
    if (!g_rx) { put(" remote=none\r\n"); return; }
    put(" seq="); putn(g_rseq); put(" peer_t="); putn(g_rx_last_t);
    put(" remote="); putf(g_rpos[0]); put(" "); putf(g_rpos[1]); put(" "); putf(g_rpos[2]); put("\r\n");
}

/* ---- IAT hooks in Game.exe ---- */
typedef HANDLE(WINAPI *CreateMutexA_t)(void *, BOOL, const char *);
static CreateMutexA_t o_CreateMutexA;

static HANDLE WINAPI h_CreateMutexA(void *sa, BOOL own, const char *name) {
    char buf[96];
    if (name && lstrcmpiA(name, "Mafia Launcher Super Mutex Shit") == 0) {
        u32 n = 0; const char *pfx = "Mafia Launcher Super Mutex Shit_";
        while (pfx[n]) { buf[n] = pfx[n]; n++; }
        u32 pid = GetCurrentProcessId(); char t[12]; int i = 11; t[i] = 0;
        do { t[--i] = (char)('0' + pid % 10); pid /= 10; } while (pid);
        while (t[i]) buf[n++] = t[i++];
        buf[n] = 0;
        put("mutex renamed to \""); put(buf); put("\"\r\n"); flush();
        return o_CreateMutexA(sa, own, buf);
    }
    return o_CreateMutexA(sa, own, name);
}

/* ---- settings: patched in memory right before the graphics init call at 0x5BECF5 ---- */
#define SETTINGS 0x00647EE4u /* 63-byte copy of LS3D_setup */
void __cdecl settings_patch(void) {
    u8 *d = (u8 *)SETTINGS;
    put("LS3D_setup in memory:");
    for (u32 i = 0; i < 0x3F; i++) { put(" "); putx(d[i]); }
    put("\r\n");
    if (g_windowed) {
        d[0x15] = 0; /* fullscreen flag off -> LS3D creates a windowed device */
        d[0x1F] = 0; /* "suspend when inactive" off: LS3D init flag 0x20, tested in LS3DF at 0x1006DB6B */
        if (g_width > 0 && g_height > 0) { *(u32 *)(d + 2) = (u32)g_width; *(u32 *)(d + 6) = (u32)g_height; }
        put("settings patched in memory: windowed "); putn((u32)g_width); put("x"); putn((u32)g_height);
        put(", no suspend when inactive\r\n");
    }
    flush();
}
__attribute__((naked)) void stub_pre_graphics(void) {
    __asm__ volatile(
        "pushfl\n\t"
        "pushal\n\t"
        "call _settings_patch\n\t"
        "popal\n\t"
        "popfl\n\t"
        "pushl $0x005BF5A0\n\t" /* tail-jump to the original callee; the caller's return address stays on the stack */
        "ret\n\t");
}

/* ---- the two RegSetValueExA call sites that write LS3D_setup: always blocked ---- */
static long WINAPI h_RegSetValueExA(HANDLE k, const char *name, u32 r, u32 type, const u8 *data, u32 size) {
    (void)k; (void)r; (void)type; (void)data; (void)size;
    put("LS3D_setup write blocked (name=\""); if (name) putsafe(name, 40); put("\")\r\n"); flush();
    if ((u32)__builtin_return_address(0) == 0x005BF493u) { extern volatile u32 g_quitting; g_quitting = GetTickCount() | 1; }   /* 0.375: the game is closing (this is its last settings write) */
    return 0; /* ERROR_SUCCESS */
}

static int call_site(u32 site, u32 len, void *target) {
    u32 old;
    if (!VirtualProtect((void *)site, len, 0x40, &old)) return 0;
    u8 *p = (u8 *)site;
    p[0] = 0xE8;
    *(u32 *)(p + 1) = (u32)target - (site + 5);
    for (u32 i = 5; i < len; i++) p[i] = 0x90;
    VirtualProtect((void *)site, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), (void *)site, len);
    return 1;
}
static const u8 GFX_CALL[5] = {0xE8, 0xA6, 0x08, 0x00, 0x00};           /* 0x5BECF5 call 0x5BF5A0 */
static const u8 REGSET_CALL[6] = {0xFF, 0x15, 0x04, 0x30, 0x62, 0x00};  /* call [RegSetValueExA] */
static const u8 PUSH_LS3D[5] = {0x68, 0x70, 0x79, 0x63, 0x00};          /* push "LS3D_setup" */

/* patch the IAT slot of dll!fn in the main module; returns the old pointer or 0 */
static void *iat_hook(const char *dll, const char *fn, void *repl) {
    u8 *base = (u8 *)GetModuleHandleA(0);
    u8 *nt = base + *(u32 *)(base + 0x3C);
    u32 irva = *(u32 *)(nt + 0x80);
    if (!irva) return 0;
    for (u32 *d = (u32 *)(base + irva); d[3]; d += 5) {
        if (lstrcmpiA((const char *)(base + d[3]), dll) != 0) continue;
        u32 *names = (u32 *)(base + (d[0] ? d[0] : d[4]));
        u32 *slots = (u32 *)(base + d[4]);
        for (u32 i = 0; names[i]; i++) {
            if (names[i] & 0x80000000u) continue;
            if (lstrcmpiA((const char *)(base + names[i] + 2), fn) != 0) continue;
            u32 old, prev = slots[i];
            VirtualProtect(&slots[i], 4, 0x04 /* PAGE_READWRITE */, &old);
            slots[i] = (u32)repl;
            VirtualProtect(&slots[i], 4, old, &old);
            return (void *)prev;
        }
    }
    return 0;
}

/* ---- slot (0 or 1) from a named mutex; window placement; UDP loopback ---- */
static u32 g_sock = 0xFFFFFFFFu;
static sockaddr_in g_peer;
#define NET_MAGIC 0x334F434Du /* "MCO3" */
typedef struct { u32 magic, seq, t; float x, y, z; float q[4]; char sector[32]; } pkt_pos;

static unsigned short hton16(unsigned short v) { return (unsigned short)((v >> 8) | (v << 8)); }

static void net_init(void) {
    u8 wsa[512];
    if (WSAStartup(0x0202, wsa) != 0) { put("net: WSAStartup FAILED\r\n"); return; }
    g_sock = socket(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* UDP */);
    if (g_sock == 0xFFFFFFFFu) { put("net: socket FAILED\r\n"); return; }
    int base = cfg("port", 27801);
    sockaddr_in me = {2, hton16((unsigned short)(base + g_role)), 0x0100007Fu /* 127.0.0.1 */, {0}};   /* 0.158: port by role (host base, client base+1) */
    if (g_lobby_on) {   /* 0.161: menu lobby: the host listens on its port on every interface, the client on any free port */
        me.addr = 0; me.port = g_role == 0 ? hton16((unsigned short)g_net_port) : 0;
    }
    if (bind(g_sock, &me, sizeof(me)) != 0) { put("net: bind FAILED\r\n"); g_sock = 0xFFFFFFFFu; return; }
    u32 nb = 1; ioctlsocket(g_sock, (long)0x8004667Eu /* FIONBIO */, &nb);
    { int sz = 1 << 20; setsockopt(g_sock, 0xFFFF /* SOL_SOCKET */, 0x1002 /* SO_RCVBUF */, &sz, sizeof(sz));
      setsockopt(g_sock, 0xFFFF, 0x1001 /* SO_SNDBUF */, &sz, sizeof(sz)); }
    g_peer.family = 2; g_peer.port = hton16((unsigned short)(base + (1 - g_role))); g_peer.addr = 0x0100007Fu;
    if (g_lobby_on) {
        if (g_role == 0) { g_peer.port = 0; g_peer.addr = 0; put("net: host on udp port "); putn(g_net_port); put(", the client's address comes with its first packet\r\n"); }
        else { g_peer.port = hton16((unsigned short)g_net_port); g_peer.addr = g_net_ip;
               put("net: client -> "); putn(g_net_ip & 255); put("."); putn((g_net_ip >> 8) & 255); put("."); putn((g_net_ip >> 16) & 255); put("."); putn(g_net_ip >> 24); put(":"); putn(g_net_port); put("\r\n"); }
        return;
    }
    put("net: udp 127.0.0.1:"); putn((u32)(base + g_role)); put(" -> peer :"); putn((u32)(base + 1 - g_role)); put("\r\n");
}

static void net_tick(u32 now, float *pos, float *rot, const char *sector) {
    if (g_sock == 0xFFFFFFFFu) return;
    if (pos && now - g_lastsend >= (u32)g_send_ms) { /* default ~60 Hz */
        pkt_pos p = {NET_MAGIC, ++g_seq, now - g_t0, pos[0], pos[1], pos[2], {1, 0, 0, 0}};
        if (rot) { p.q[0] = rot[0]; p.q[1] = rot[1]; p.q[2] = rot[2]; p.q[3] = rot[3]; }
        for (int k = 0; k < 32; k++) p.sector[k] = 0;
        for (int k = 0; sector && k < 31 && sector[k]; k++) p.sector[k] = sector[k];
        sendto(g_sock, &p, sizeof(p), 0, &g_peer, sizeof(g_peer));
        g_lastsend = now;
    }
    net_rx(now);
}
/* 0.161: the receive half, also called every frame from the frame hook (0.160: the client ran no script commands during
   its cutscene, so nothing was read or sent and the host skipped alone) */
static void net_rx(u32 now) {
    if (g_sock == 0xFFFFFFFFu) return;
    g_net_rx_t = GetTickCount();
    static u8 rbuf[sizeof(pkt_bones) + 16 > 9100 ? sizeof(pkt_bones) + 16 : 9100];
    for (int i = 0; i < 512; i++) {
        sockaddr_in from; int fl = sizeof(from);
        int n = recvfrom(g_sock, rbuf, sizeof(rbuf), 0, &from, &fl);
        if (n < 12) break;
        u32 magic = *(u32 *)rbuf;
        /* 0.179: world packets (NPC actors, peds, conversations, damage, deaths, police) from the other side's previous
           world: not while I am dark / restarting, and not in the first seconds of my new scene (client 8 s, host 12 s:
           the client restarts a few s after the host). 0.178: idle "clones" at the game-over spots after each Retry. */
        if (magic == DEAD_MAGIC && g_role == 0 && g_in_race && n == 12) {
            /* 0.322: the client died in the race (its car): the world-packet filter below dropped it silently (the host
               never logged "DEATH"), so the race went on. In the race it ends it at once (race_frame -> failed). */
            u32 ep = ((u32 *)rbuf)[2];
            if (ep == g_epoch && !g_race_client_dead) { g_race_client_dead = 1; put("RACE: the client's Tommy died (during the race)\r\n"); }
            else if (ep != g_epoch) { static u32 nl; if (nl++ < 5) { put("RACE: a client death from epoch "); putn(ep); put(" (mine "); putn(g_epoch); put("): ignored\r\n"); } }
            continue;
        }
        if ((magic == ACT_MAGIC || magic == PED_MAGIC || magic == CNV_MAGIC || magic == DM_MAGIC || magic == DEAD_MAGIC || magic == RBC_MAGIC || magic == PHD_MAGIC)
            && (g_dark || g_restart_pending || (g_scene_t && GetTickCount() - g_scene_t < (g_role == 0 ? 12000u : 8000u)))) {
            if (magic == DEAD_MAGIC) { static u32 nl; if (nl++ < 10) { put("DEATH: a client death dropped (dark "); putn(g_dark); put(", restart "); putn(g_restart_pending); put(", scene age "); putn(g_scene_t ? GetTickCount() - g_scene_t : 0); put(" ms)\r\n"); } }
            continue;
        }
        if (magic == BONE_MAGIC) { bones_recv(rbuf, n); continue; }
        if (magic == EFX_MAGIC) { eff_recv(rbuf, n); continue; }
        if (magic == CMN_MAGIC) { cmn_recv(rbuf, n); continue; }
        if (magic == RCM_MAGIC) { rcm_recv(rbuf, n); continue; }
        if (magic == RCC_MAGIC) { rcc_recv(rbuf, n); continue; }
        if (magic == RHD_MAGIC) { rhd_recv(rbuf, n); continue; }
        if (magic == CHT_MAGIC) { chat_recv(rbuf, n); continue; }
        if (magic == STATUS_MAGIC) { status_recv(rbuf, n); continue; }
        if (magic == HIT_MAGIC) { hit_recv(rbuf, n); continue; }
        if (magic == PHIT_MAGIC) { phit_recv(rbuf, n); continue; }
        if (magic == ATT_MAGIC) { att_recv(rbuf, n); continue; }
        if (magic == ITEM_MAGIC || magic == ITEM_DROP || magic == ITEM_TAKEN) { items_recv(rbuf, n); continue; }
        if (magic == DOOR_MAGIC) { door_recv(rbuf, n); continue; }
        if (magic == FIRE_MAGIC) { fire_recv(rbuf, n); continue; }
        if (magic == CAR_MAGIC) { car_recv(rbuf, n); continue; }
        if (magic == CARS_MAGIC) { cars_recv(rbuf, n); continue; }
        if (magic == SV_MAGIC) { sv_recv(rbuf, n); continue; }
        if (magic == SVA_MAGIC) { sva_recv(rbuf, n); continue; }
        if (magic == CLS_MAGIC) { cls_recv(rbuf, n); continue; }
        if (magic == AIC_MAGIC) { aic_recv(rbuf, n); continue; }
        if (magic == TRM_MAGIC) { trm_recv(rbuf, n); continue; }
        if (magic == PCD_MAGIC) { pcd_recv(rbuf, n); continue; }
        if (magic == DOG_MAGIC) { dog_recv(rbuf, n); continue; }
        if (magic == DOGHIT_MAGIC) { doghit_recv(rbuf, n); continue; }
        if (magic == AID_MAGIC) { aid_recv(rbuf, n); continue; }
        if (magic == TRF_MAGIC) { trf_recv(rbuf, n); continue; }
        if (magic == TRS_MAGIC) { trs_recv(rbuf, n); continue; }
        if (magic == CNV_MAGIC) { cnv_recv(rbuf, n); continue; }
        if (magic == PED_MAGIC) { ped_recv(rbuf, n); continue; }
        if (magic == PHD_MAGIC) { phd_recv(rbuf, n); continue; }
        if (magic == PCAR_MAGIC) { pcar_recv(rbuf, n); continue; }
        if (magic == RB_MAGIC) { rb_recv(rbuf, n); continue; }
        if (magic == RBC_MAGIC) { rbc_recv(rbuf, n); continue; }
        if (magic == PSE_MAGIC) { pse_recv(rbuf, n); continue; }
        if (magic == APD_MAGIC) { apd_recv(rbuf, n); continue; }
        if (magic == SHT_MAGIC) { sht_recv(rbuf, n); continue; }
        if (magic == GRG_MAGIC) { grg_recv(rbuf, n); continue; }
        if (magic == BOX_MAGIC) { box_recv(rbuf, n); continue; }
        if (magic == BRG_MAGIC) { brg_recv(rbuf, n); continue; }
        if (magic == GUN_MAGIC) { gun_recv(rbuf, n); continue; }
        if (magic == 0x31535842u) { bxs_recv(rbuf, n); continue; }   /* BXS1 0.483 */
        if (magic == MNR_MAGIC) { if (g_role == 1 && n == 12) g_mnr_rx = ((int *)rbuf)[2]; continue; }
        if (magic == BMB_MAGIC) { if (g_role == 1 && n == 8) g_bmb_rx = GetTickCount() | 1; continue; }
        if (magic == CRIME_MAGIC) { crime_recv(rbuf, n); continue; }
        if (magic == CX_MAGIC) { cx_recv(rbuf, n); continue; }
        if (magic == AR_MAGIC) { ar_recv(rbuf, n); continue; }
        if (magic == WS_MAGIC) { ws_recv(rbuf, n); continue; }
        if (magic == 0x31445548u && n == 16) {
            u32 hh = ((u32 *)rbuf)[1], hp = ((u32 *)rbuf)[2];
            g_host_dead = hp && ((u32 *)rbuf)[3];
            if (hp) { g_host_hud = hh; g_host_hud_t = GetTickCount(); }
            /* 0.176: "the host plays": its player exists, HUD on foot/in game (0x4), not hidden for a cutscene (0x800) */
            if (hp && (hh & 0x4u) && !(hh & 0x8800u)) {   /* 0.177: and no fade (0x8000): 0x4 alone shows for a moment after a load */ if (!g_host_ingame_since) g_host_ingame_since = GetTickCount(); }
            else g_host_ingame_since = 0;
            continue;
        }
        if (magic == TX_MAGIC) { tx_recv(rbuf, n); continue; }
        if (magic == CS_MAGIC) { cs_recv(rbuf, n); continue; }
        if (magic == CARRY_MAGIC) { carry_recv(rbuf, n); continue; }
        if (magic == SPL_MAGIC) { spl_recv(rbuf, n); continue; }
        if (magic == LB_MAGIC) { lb_recv(rbuf, n, &from); continue; }
        if (magic == DRV_MAGIC || magic == DRV2_MAGIC) { drv_recv(rbuf, n); continue; }
        if (magic == DM_MAGIC) { dm_recv(rbuf, n); continue; }
        if (magic == DEAD_MAGIC) { dead_recv(rbuf, n); continue; }
        if (magic == WIPE_MAGIC) { wipe_recv(rbuf, n); continue; }
        if (magic == ACT_MAGIC) { if (g_npc_on) npc_recv(rbuf, n); continue; }
        if (n != (int)sizeof(pkt_pos) || magic != NET_MAGIC) continue;
        pkt_pos *pp = (pkt_pos *)rbuf;
        if (pp->seq <= g_rseq) continue; /* drop old or duplicate */
        g_rseq = pp->seq; g_rx++; g_rx_last_t = pp->t;
        g_rpos[0] = pp->x; g_rpos[1] = pp->y; g_rpos[2] = pp->z;
        for (int k = 0; k < 4; k++) g_rrot[k] = pp->q[k];
        for (int k = 0; k < 32; k++) g_rsector[k] = pp->sector[k];
        g_rsector[31] = 0;
        for (int k = 0; k < 7; k++) g_ia[k] = g_ib[k];
        g_ib[0] = pp->x; g_ib[1] = pp->y; g_ib[2] = pp->z;
        for (int k = 0; k < 4; k++) g_ib[3 + k] = pp->q[k];
        g_ta = g_tb; g_tb = now; g_isnaps++;
    }
}

static HANDLE g_game_hwnd;
volatile u32 g_block_menu;
static u32 WINAPI window_thread(void *arg) {
    (void)arg;
    u32 pid = GetCurrentProcessId();
    for (int tries = 0; tries < 600; tries++) { /* up to 60 s */
        HANDLE w = 0;
        while ((w = FindWindowExA(0, w, "LS3D", 0)) != 0) {
            u32 wp = 0; GetWindowThreadProcessId(w, &wp);
            if (wp != pid) continue;
            int x = cfg("window_x0", 20) + g_slot * cfg("window_dx", 830);
            int y = cfg("window_y", 40);
            g_game_hwnd = w;
            SetWindowPos(w, 0, x, y, 0, 0, 0x0001 /* NOSIZE */ | 0x0004 /* NOZORDER */ | 0x0010 /* NOACTIVATE */);
            g_win_result = x + 1;
            return 0;
        }
        Sleep(100);
    }
    g_win_result = -1;
    return 0;
}

static void slot_init(void) {
    CreateMutexA(0, 0, "MafiaCoopSlot0");
    if (GetLastError() == 0xB7) { CreateMutexA(0, 0, "MafiaCoopSlot1"); g_slot = 1; } else g_slot = 0;
    put("slot "); putn((u32)g_slot); put("\r\n");
}

/* ---- puppet: a second copy of Tommy's model, moved to the peer's position ----
 * Same engine calls as the ACTOR_DUPLICATE (0xDB) handler at 0x474A91..0x474B58, model part only (no actor).
 * Frame fields: +0x80 local pos, +0x9C rotation, +0x100 name, +0x110 type (9 = model), +0x120 parent,
 * +0x154 model file name. */
typedef u32(WINAPI *create_frame_t)(u32 drv, u32 type);
typedef long(WINAPI *frame_set_name_t)(u32 f, const char *name);
typedef long(WINAPI *frame_link_t)(u32 f, u32 parent, u32 flags);
typedef long(WINAPI *frame_update_t)(u32 f);
typedef int(THISCALL *load_model_t)(u32 cache, u32 frame, const char *name, u32, u32, u32, u32);
typedef void(THISCALL *frame_set_pos_t)(u32 f, const float *pos);
typedef void(THISCALL *frame_set_rot_t)(u32 f, const float *rot);
typedef float *(THISCALL *frame_get_rot_t)(u32 f);
#define I3D_DRIVER 0x00647ED8u   /* [ ] = 3D driver object; vtable +0x50 = CreateFrame(type) */
#define MODEL_CACHE 0x00647DD0u  /* this for the model loader */
#define FN_LOAD_MODEL 0x004087E0u
#define FN_SET_POS 0x00460980u
#define FN_SET_ROT 0x0043BCE0u
#define FN_GET_ROT 0x0047A810u

static int g_puppet_on, g_rotate = 1;
static u32 vfn(u32 obj, u32 off) { return *(u32 *)(*(u32 *)obj + off); }

/* 0.180: before a Retry / restart reload, while the world is still there: put the other player's puppet frame (and with
   it the proxy actor that uses it) 2 km under the map and forget both. The reload keeps them (0.179: a frozen "Tommy"
   at the last game-over spot after each Retry, hittable on the host = proxy, passable on the client = puppet). */
/* 0.199/0.200: the garage -> city load keeps the "Primary sector" frame: the old puppet stayed in the city, frozen in the
   host's last (driving) pose, in the air. The new puppet is made under another sector and only later relinked there, so
   the check runs whenever the new puppet is linked: when its parent is the one the old puppet was last under (that parent
   is alive then, the game just found it) and the old frame is still one of its children (+0x124 first child, +0x12C next
   sibling), the old one goes 2 km down. Given up 2 minutes after the scene change. */
static void old_pup_check(u32 parent) {
    if (!g_old_pup) return;
    if (g_old_pup_t && GetTickCount() - g_old_pup_t > 120000) { put("puppet: the previous scene's puppet was not met again, forgotten\r\n"); g_old_pup = 0; return; }
    if (!parent || parent != g_old_pup_parent || g_old_pup == g_puppet) return;
    u32 c = rd(parent + 0x124), n = 0, hit = 0;
    /* 0.412 (user): mise15-saliery -> mise15-mesto: "Primary sector" has more than 20000 children: the walk stopped at
       20000 and called the old puppet gone; it stayed in the air in the host's driving pose. Now up to 400000, and a
       walk that reaches the cap decides nothing (checked again at the next relink). */
    for (; c && n < 400000; c = rd(c + 0x12C), n++) { if (!okp(c, 0x130)) break; if (c == g_old_pup) { hit = 1; break; } }
    if (!hit && n >= 400000) { put("puppet: the previous scene's puppet: sibling walk too long, checked again later\r\n"); return; }
    if (hit) {
        float far_[3] = { 0.0f, -2000.0f, 0.0f };
        ((frame_set_pos_t)FN_SET_POS)(g_old_pup, far_);
        ((frame_update_t)vfn(g_old_pup, 0x18))(g_old_pup);
        put("puppet: the previous scene's puppet was still there, put under the map\r\n");
    } else { put("puppet: the previous scene's puppet is gone ("); putn(n); put(" siblings checked)\r\n"); }
    g_old_pup = 0;
}
static void coop_hide_old(const char *why) {
    if (g_puppet && okp(g_puppet, 0x160)) {
        float far_[3] = { 0.0f, -2000.0f, 0.0f };
        ((frame_set_pos_t)FN_SET_POS)(g_puppet, far_);
        ((frame_update_t)vfn(g_puppet, 0x18))(g_puppet);
        put("scene: old puppet / proxy put under the map ("); put(why); put(")\r\n");
    }
    g_puppet = 0; g_puppet_failed = 0; g_pbcount = 0; g_puppet_sector[0] = 0;
    g_proxy = 0; g_proxy_failed = 0;
}
static void puppet_tick(u32 mission, u32 player) {
    if (!g_puppet_on || !g_rx || !player) return;
    if (g_puppet && mission != g_puppet_mission) { /* new mission: the old scene and its frames are gone */
        put("puppet: mission changed, dropping old puppet\r\n");
        g_old_pup = g_puppet; g_old_pup_parent = g_puppet_parent; g_old_pup_t = GetTickCount();   /* 0.199 */
        g_puppet = 0; g_puppet_failed = 0; g_pbcount = 0; g_puppet_sector[0] = 0;
    }
    if (!g_puppet && !g_puppet_failed) {
        u32 src = rd(player + 0x68);
        u32 drv = rd(I3D_DRIVER);
        if (!src || !drv || rd(src + 0x110) != 9) {
            put("puppet: source frame not a model (type="); putn(src ? rd(src + 0x110) : 0); put(")\r\n");
            g_puppet_failed = 1; return;
        }
        const char *model = (const char *)rd(src + 0x154);
        if (!model || IsBadReadPtr(model, 1)) { put("puppet: no model name\r\n"); g_puppet_failed = 1; return; }
        const char *base = model;
        for (const char *c = model; *c; c++) if (*c == '\\' || *c == '/') base = c + 1;
        u32 f = ((create_frame_t)vfn(drv, 0x50))(drv, 9);
        if (!f) { put("puppet: CreateFrame failed\r\n"); g_puppet_failed = 1; return; }
        int rc = ((load_model_t)FN_LOAD_MODEL)(MODEL_CACHE, f, base, 0, 0, 0, 0);
        if (rc != 0) { put("puppet: model load failed rc="); putx((u32)rc); put("\r\n"); g_puppet_failed = 1; return; }
        ((frame_set_name_t)vfn(f, 0x28))(f, "coop_puppet");
        u32 parent = rd(src + 0x120);
        ((frame_link_t)vfn(f, 0x2C))(f, parent, 0);
        ((frame_set_rot_t)FN_SET_ROT)(f, ((frame_get_rot_t)FN_GET_ROT)(src));
        ((frame_set_pos_t)FN_SET_POS)(f, g_rpos);
        ((frame_update_t)vfn(f, 0x18))(f);
        g_puppet = f; g_puppet_mission = mission; g_puppet_rseq = g_rseq; g_puppet_parent = parent;
        old_pup_check(parent);   /* 0.199 / 0.200 */
        {
            const char *pn = parent ? (const char *)rd(parent + 0x100) : 0;
            int k = 0;
            if (pn && !IsBadReadPtr(pn, 1)) for (; k < 31 && pn[k]; k++) g_puppet_sector[k] = pn[k];
            g_puppet_sector[k] = 0;
            g_sector_off[0] = g_sector_off[1] = g_sector_off[2] = 0;
        }
        put("puppet: created frame="); putx(f); put(" model=\""); putsafe(base, 60); put("\" parent="); putx(parent); put("\r\n");
        g_pbcount = 0; collect_bones(f, g_pbones, &g_pbcount, 0);
        log_skeleton("source", src);
        log_skeleton("puppet", f);
        for (u32 i = 0; i < g_pbcount; i++) g_pbhash[i] = bone_hash(g_pbones[i]);
        put("skeleton: puppet has "); putn(g_pbcount); put(" named bones, matched by name\r\n");
        return;
    }
    if (g_puppet && g_isnaps >= 2) {
        static u32 last_apply;
        u32 now = GetTickCount();
        if (now - last_apply < 4 && g_rseq == g_puppet_rseq) return;
        last_apply = now;
        /* render one snapshot interval behind: move from a to b over (tb - ta) after b arrived */
        float alpha = 1.0f;
        if (g_tb > g_ta) {
            alpha = (float)(now - g_tb) / (float)(g_tb - g_ta);
            if (alpha > 1.0f) alpha = 1.0f;
            if (alpha < 0.0f) alpha = 0.0f;
        }
        float v[7];
        for (int k = 0; k < 7; k++) v[k] = g_ia[k] + (g_ib[k] - g_ia[k]) * alpha;
        /* quaternion: take the short way, then normalise (nlerp) */
        float dot = g_ia[3] * g_ib[3] + g_ia[4] * g_ib[4] + g_ia[5] * g_ib[5] + g_ia[6] * g_ib[6];
        if (dot < 0.0f) for (int k = 0; k < 4; k++) v[3 + k] = g_ia[3 + k] - (g_ib[3 + k] + g_ia[3 + k]) * alpha;
        float n = v[3] * v[3] + v[4] * v[4] + v[5] * v[5] + v[6] * v[6];
        if (n > 0.000001f) {
            float r = 1.0f / x87_sqrt(n);
            for (int k = 3; k < 7; k++) v[k] *= r;
            if (g_rotate) ((frame_set_rot_t)FN_SET_ROT)(g_puppet, v + 3);
        }
        if (g_rsector[0] && lstrcmpiA(g_rsector, g_puppet_sector) != 0) {
            u32 g = rd(0x0063788Cu), scene = g ? rd(g + 0x10) : 0;
            u32 sec = scene ? ((u32(WINAPI *)(u32, const char *, u32))vfn(scene, 0x58))(scene, g_rsector, 0x4FFFF) : 0;
            int k = 0;
            for (; k < 31 && g_rsector[k]; k++) g_puppet_sector[k] = g_rsector[k];
            g_puppet_sector[k] = 0;
            put("puppet: peer is under \""); put(g_puppet_sector); put("\"");
            if (sec) {
                ((frame_link_t)vfn(g_puppet, 0x2C))(g_puppet, sec, 0);
                g_puppet_parent = sec; old_pup_check(sec);   /* 0.200 */
                float *sw = ((float *(THISCALL *)(u32))0x0047A730u)(sec);
                g_sector_off[0] = sw[0]; g_sector_off[1] = sw[1]; g_sector_off[2] = sw[2];
                put(", relinked to "); putx(sec); put(" sector_world="); putf(sw[0]); put(" "); putf(sw[1]); put(" "); putf(sw[2]);
            } else put(", NOT FOUND (puppet stays)");
            put("\r\n");
        }
        v[0] -= g_sector_off[0]; v[1] -= g_sector_off[1]; v[2] -= g_sector_off[2];
        ((frame_set_pos_t)FN_SET_POS)(g_puppet, v);
        if (g_proxy) { float *ap = (float *)(g_proxy + 0x24); ap[0] = v[0]; ap[1] = v[1]; ap[2] = v[2]; } /* AI reads the actor position */
        bones_apply();
        ((frame_update_t)vfn(g_puppet, 0x18))(g_puppet);
        g_puppet_rseq = g_rseq;
    }
}
static void log_puppet(void) {
    if (!g_puppet || IsBadReadPtr((void *)(g_puppet + 0x40), 12)) return;
    float *w = (float *)(g_puppet + 0x40), *l = (float *)(g_puppet + 0x80);
    put("Q t="); putn(GetTickCount() - g_t0);
    put(" puppet_world="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]);
    put(" puppet_local="); putf(l[0]); put(" "); putf(l[1]); put(" "); putf(l[2]); put("\r\n");
    put("B2 t="); putn(GetTickCount() - g_t0); put(" bones_rx="); putn(g_brx); put(" count="); putn(g_bcount);
    put(" puppet_bones="); putn(g_pbcount); put(" matched="); putn(g_bmatched); put(" sent_motion="); putf(g_bone_motion); put("\r\n");
    g_bone_motion = 0;
}

/* depth-first list of the named skeleton frames ("<model>.<bone>"); unnamed attachments are skipped
 * (Tommy carries 8-10 extra unnamed frames that the puppet does not have) */
static int bone_named(u32 c) {
    const char *nm = (const char *)rd(c + 0x100);
    if (!nm || IsBadReadPtr(nm, 1)) return 0;
    for (int i = 0; i < 64 && nm[i]; i++) if (nm[i] == '.') return nm[i + 1] != 0;
    return 0;
}
/* FNV-1a of the lower-case bone name after the first '.', so "TommyHAT.l_arm" == "coop_puppet.l_arm" */
static u32 bone_hash(u32 c) {
    const char *nm = (const char *)rd(c + 0x100);
    if (!nm || IsBadReadPtr(nm, 1)) return 0;
    while (*nm && *nm != '.') nm++;
    u32 h = 2166136261u;
    for (int i = 0; i < 64 && nm[i]; i++) { char ch = nm[i]; if (ch >= 'A' && ch <= 'Z') ch += 32; h = (h ^ (u8)ch) * 16777619u; }
    return h;
}
static void collect_bones(u32 f, u32 *out, u32 *n, int depth) {
    if (depth > 16) return;
    for (u32 c = rd(f + 0x124), guard = 0; c && guard < 256; c = rd(c + 0x12C), guard++) {
        if (*n >= MAX_BONES) return;
        if (IsBadReadPtr((void *)c, 0x130)) return;
        if (bone_named(c)) out[(*n)++] = c;
        collect_bones(c, out, n, depth + 1);
    }
}
/* ---- attachments: model frames (type 9) inside my Tommy's tree other than the body itself, e.g. the weapon in hand.
   Sent every 200 ms with the parent bone's name hash, the model file, local position and rotation. The peer keeps one
   mirror frame per entry under the puppet's bone of the same name. */
static u32 g_att_logsig;
static void att_collect(u32 f, u32 rootmodel, att_ent *out, u32 *n, int depth) {
    if (depth > 16) return;
    for (u32 c = rd(f + 0x124), guard = 0; c && guard < 256; c = rd(c + 0x12C), guard++) {
        if (IsBadReadPtr((void *)c, 0x158)) return;
        if (rd(c + 0x110) == 9 && *n < MAX_ATT) {
            const char *mdl = (const char *)rd(c + 0x154);
            if (mdl && !IsBadReadPtr(mdl, 1) && (u32)mdl != rootmodel && (!rootmodel || lstrcmpiA(mdl, (const char *)rootmodel) != 0)) {
                const char *b = mdl; for (const char *q = mdl; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
                if (g_role == 1) {   /* 0.480: a fuckingbox crate in the hand is the real crate on the other side (BOX1), no mirror (0.487: the client's only; the client has no human for the host, so the host's crate is mirrored) */
                    const char *w = "bedna"; int k = 0; for (; w[k] && b[k] && ((b[k] | 0x20) == w[k]); k++) ;
                    if (!w[k]) continue;
                }
                att_ent *e = &out[(*n)++];
                u32 par = rd(c + 0x120);
                e->phash = par ? bone_hash(par) : 0;
                int k = 0; for (; k < 39 && b[k]; k++) e->model[k] = b[k]; e->model[k] = 0;
                for (k = 0; k < 3; k++) e->pos[k] = ((float *)(c + 0x80))[k];
                for (k = 0; k < 4; k++) e->rot[k] = ((float *)(c + 0x9C))[k];
                e->flags = rd(c + 0xAC);
                continue; /* do not walk inside a weapon */
            }
        }
        att_collect(c, rootmodel, out, n, depth + 1);
    }
}
static void att_send(u32 now, u32 src) {
    static u32 last;
    static pkt_att pk;
    if (g_sock == 0xFFFFFFFFu || !src || now - last < 200) return;
    last = now;
    pk.magic = ATT_MAGIC; pk.seq++; pk.count = 0;
    att_collect(src, rd(src + 0x154), pk.e, &pk.count, 0);
    sendto(g_sock, &pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    u32 sig = pk.count * 7919u;
    for (u32 i = 0; i < pk.count; i++) for (int k = 0; pk.e[i].model[k]; k++) sig = sig * 31 + (u8)pk.e[i].model[k] + pk.e[i].phash;
    if (sig != g_att_logsig) {
        g_att_logsig = sig;
        put("ATT tx: "); putn(pk.count); put(" attached model(s)");
        for (u32 i = 0; i < pk.count; i++) { put(" \""); putsafe(pk.e[i].model, 39); put("\" parent="); putx(pk.e[i].phash); put(" fl="); putx(pk.e[i].flags); }
        put("\r\n");
    }
}
static struct { u32 frame, phash, puppet; char model[40]; } g_mir[8];
static u32 g_att_rxseq;
static void att_recv(void *buf, int len) {
    pkt_att *pk = (pkt_att *)buf;
    if (len != (int)sizeof(pkt_att) || pk->seq <= g_att_rxseq || pk->count > MAX_ATT) return;
    g_att_rxseq = pk->seq;
    if (!g_puppet || !g_pbcount) return;
    u32 used[8] = {0};
    for (u32 i = 0; i < pk->count; i++) {
        att_ent *e = &pk->e[i]; e->model[39] = 0;
        int slot = -1;
        for (int j = 0; j < 8; j++) if (g_mir[j].frame && g_mir[j].puppet == g_puppet && !used[j] && g_mir[j].phash == e->phash && lstrcmpiA(g_mir[j].model, e->model) == 0) { slot = j; break; }
        if (slot < 0) {
            u32 parent = 0;
            for (u32 j = 0; j < g_pbcount; j++) if (g_pbhash[j] == e->phash) { parent = g_pbones[j]; break; }
            if (!parent && e->phash == bone_hash(g_puppet)) parent = g_puppet;
            if (!parent) continue;
            for (int j = 0; j < 8; j++) if (!g_mir[j].frame || g_mir[j].puppet != g_puppet) { slot = j; break; }
            if (slot < 0) { for (int j = 0; j < 8; j++) if (!used[j]) { slot = j; break; } }
            if (slot < 0) continue;
            u32 drv = rd(I3D_DRIVER), f = drv ? ((create_frame_t)vfn(drv, 0x50))(drv, 9) : 0;
            if (!f) continue;
            int rc = ((load_model_t)FN_LOAD_MODEL)(MODEL_CACHE, f, e->model, 0, 0, 0, 0);
            put("ATT: mirror \""); putsafe(e->model, 39); put("\" under bone "); putx(e->phash); put(rc ? " LOAD FAILED\r\n" : " created\r\n");
            if (rc) continue;
            ((frame_set_name_t)vfn(f, 0x28))(f, "coop_att");
            ((frame_link_t)vfn(f, 0x2C))(f, parent, 0);
            g_mir[slot].frame = f; g_mir[slot].phash = e->phash; g_mir[slot].puppet = g_puppet;
            int k = 0; for (; k < 39 && e->model[k]; k++) g_mir[slot].model[k] = e->model[k]; g_mir[slot].model[k] = 0;
        }
        used[slot] = 1;
        u32 f = g_mir[slot].frame;
        ((frame_set_pos_t)FN_SET_POS)(f, e->pos);
        ((frame_set_rot_t)FN_SET_ROT)(f, e->rot);
        ((frame_update_t)vfn(f, 0x18))(f);
    }
    for (int j = 0; j < 8; j++) if (g_mir[j].frame && g_mir[j].puppet == g_puppet && !used[j]) {
        float away[3] = {0.0f, -500.0f, 0.0f}; /* no longer held: park it out of sight */
        ((frame_set_pos_t)FN_SET_POS)(g_mir[j].frame, away);
        ((frame_update_t)vfn(g_mir[j].frame, 0x18))(g_mir[j].frame);
    }
}
static float fabsf_(float x) { return x < 0 ? -x : x; }
static pkt_bones g_bpkt;
static void bones_send(u32 now, u32 src) {
    if (!g_bones_on || g_sock == 0xFFFFFFFFu || !src || now - g_lastbsend < (u32)g_bone_ms) return;
    g_lastbsend = now;
    u32 list[MAX_BONES], n = 0;
    collect_bones(src, list, &n, 0);
    g_bpkt.magic = BONE_MAGIC; g_bpkt.seq++; g_bpkt.count = n;
    for (u32 i = 0; i < n; i++) {
        float *q = (float *)(list[i] + 0x9C), *p = (float *)(list[i] + 0x80);
        g_bpkt.e[i].h = bone_hash(list[i]);
        for (int k = 0; k < 4; k++) { g_bpkt.e[i].b[k] = q[k]; g_bone_motion += fabsf_(q[k] - g_prev_sent[i][k]); g_prev_sent[i][k] = q[k]; }
        g_bpkt.e[i].b[4] = p[0]; g_bpkt.e[i].b[5] = p[1]; g_bpkt.e[i].b[6] = p[2];
    }
    sendto(g_sock, &g_bpkt, (int)(12 + n * sizeof(bone_entry)), 0, &g_peer, sizeof(g_peer));
}
static void bones_recv(void *buf, int len) {
    pkt_bones *p = (pkt_bones *)buf;
    if (len < 12 || p->magic != BONE_MAGIC || p->count > MAX_BONES || len != (int)(12 + p->count * sizeof(bone_entry))) return;
    if (p->seq <= g_bseq) return;
    g_bseq = p->seq; g_bcount = p->count; g_brx++;
    for (u32 i = 0; i < p->count; i++) g_bones[i] = p->e[i];
}
/* apply by bone name: extra frames on either side (weapons, attachments) are simply ignored */
static void bones_apply(void) {
    if (!g_bones_on || !g_puppet || g_bseq == g_bapplied_seq || !g_pbcount) return;
    g_bapplied_seq = g_bseq;
    u32 matched = 0;
    for (u32 i = 0; i < g_bcount; i++) {
        for (u32 j = 0; j < g_pbcount; j++) {
            if (g_pbhash[j] != g_bones[i].h) continue;
            ((frame_set_rot_t)FN_SET_ROT)(g_pbones[j], g_bones[i].b);
            ((frame_set_pos_t)FN_SET_POS)(g_pbones[j], g_bones[i].b + 4);
            matched++;
            break;
        }
    }
    g_bmatched = matched;
    if (g_proxy && rdf(g_proxy + 0x690) && rdf(g_proxy + 0x690) < 64) {
        /* 0.85: the proxy's hit spheres (+0x688 list, 0x576040 copies the bone positions into sphere+0x10) are solid for
           cars: with the client seated in the host's car they sit inside it — "an invisible wall drops in front" the moment
           the client's get-in animation ends (0.83 moved the puppet away but the spheres were already placed). While the
           client sits in a car, its spheres go 1 km down. */
        extern u32 g_pup_car, g_pup_car_t;
        if (g_pup_car && GetTickCount() - g_pup_car_t < 1500) {   /* 0.98: 600 ms: a short packet gap put the spheres back in the car for a frame (crash on a kerb) */
            u32 sb = rdf(g_proxy + 0x688), sn = rdf(g_proxy + 0x690);
            for (u32 k = 0; sb && k < sn; k++) { u32 sp = rdf(sb + k * 4); if (sp && !IsBadReadPtr((void *)(sp + 0x10), 12)) ((float *)(sp + 0x10))[1] = -1000.0f; }
        } else ((void(__attribute__((fastcall)) *)(u32))0x00576040u)(g_proxy);
    }
}
static void log_skeleton(const char *what, u32 root) {
    u32 list[MAX_BONES], n = 0;
    collect_bones(root, list, &n, 0);
    put("skeleton "); put(what); put(": "); putn(n); put(" frames:");
    for (u32 i = 0; i < n && i < 40; i++) {
        const char *nm = (const char *)rd(list[i] + 0x100);
        put(" "); if (nm && !IsBadReadPtr(nm, 1)) putsafe(nm, 24); else put("?");
        put("/"); putn(rd(list[i] + 0x110));
    }
    put("\r\n");
}

static u32 str_hash(const char *nm) {
    u32 h = 2166136261u;
    for (int i = 0; nm && i < 64 && nm[i]; i++) { char ch = nm[i]; if (ch >= 'A' && ch <= 'Z') ch += 32; h = (h ^ (u8)ch) * 16777619u; }
    return h;
}
static const char *script_owner_name(u8 *script) {
    u32 owner = rd((u32)script + 0x44), fr = owner ? rd(owner + 0x68) : 0;
    const char *nm = fr ? (const char *)rd(fr + 0x100) : 0;
    if (!nm || IsBadReadPtr(nm, 1)) return "";
    return nm;
}
static u32 script_count(u8 *script) {
    u32 b = rd((u32)script + 0x10), e = rd((u32)script + 0x14);
    return (b && e > b) ? (e - b) / 8 : 0;
}
static void reg_script(u8 *script) {
    u32 k = ((u32)script >> 4) & (REG - 1);
    for (u32 i = 0; i < 16; i++, k = (k + 1) & (REG - 1)) {
        if (g_reg_ptr[k] == (u32)script) return;
        if (!g_reg_ptr[k]) {
            g_reg_ptr[k] = (u32)script;
            g_reg_hash[k] = str_hash(script_owner_name(script));
            g_reg_count[k] = script_count(script);
            g_reg_n++;
            return;
        }
    }
}
static u8 *reg_find(u32 namehash, u32 count, u32 ip, u32 op, int *ambiguous) {
    u8 *found = 0; *ambiguous = 0;
    for (u32 k = 0; k < REG; k++) {
        if (!g_reg_ptr[k] || g_reg_hash[k] != namehash || g_reg_count[k] != count) continue;
        u32 b = rd(g_reg_ptr[k] + 0x10);
        if (!b || rd(b + ip * 8) != op) continue; /* same instruction must be there */
        if (found) { (*ambiguous)++; continue; }
        found = (u8 *)g_reg_ptr[k];
    }
    return found;
}
static void eff_send(u8 *script, u32 op) {
    if (g_sock == 0xFFFFFFFFu) return;
    pkt_eff e;
    const char *nm = script_owner_name(script);
    e.magic = EFX_MAGIC; e.seq = ++g_eseq_tx; e.op = op; e.ip = *(u32 *)(script + 0x1C); e.count = script_count(script);
    e.namehash = str_hash(nm);
    e.epoch = g_epoch;
    for (int k = 0; k < 32; k++) e.name[k] = 0;
    for (int k = 0; k < 31 && nm[k]; k++) e.name[k] = nm[k];
    for (int r = 0; r < 3; r++) sendto(g_sock, &e, sizeof(e), 0, &g_peer, sizeof(g_peer)); /* loopback: 3 copies, receiver dedups */
    g_eff_sent++;
}
typedef struct { u32 magic, seq; char name[32], place[32]; u32 extra; } pkt_cmn;
static pkt_cmn g_cmn; static u32 g_cmn_t;
static void cmn_send(const u32 *instr) {
    if (g_sock == 0xFFFFFFFFu || !instr[1] || IsBadReadPtr((void *)instr[1], 0x84)) return;
    static u32 seq; pkt_cmn c; c.magic = CMN_MAGIC; c.seq = ++seq;
    const char *a = (const char *)instr[1];
    for (int k = 0; k < 32; k++) { c.name[k] = 0; c.place[k] = 0; }
    for (int k = 0; k < 31 && a[k]; k++) c.name[k] = a[k];
    for (int k = 0; k < 31 && a[0x40 + k]; k++) c.place[k] = a[0x40 + k];
    c.extra = *(u32 *)(a + 0x80);
    for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&c, sizeof(c), 0, &g_peer, sizeof(g_peer));
}
static void cmn_recv(void *buf, int len) {
    pkt_cmn *c = (pkt_cmn *)buf; static u32 last;
    if (len != (int)sizeof(pkt_cmn) || c->seq == last) return;
    last = c->seq; g_cmn = *c; g_cmn.name[31] = 0; g_cmn.place[31] = 0; g_cmn_t = GetTickCount() | 1;
    put("CMN: the host changes the mission to \""); putsafe(g_cmn.name, 31); put("\" / \""); putsafe(g_cmn.place, 31); put("\"\r\n");
    /* 0.512 (user): mise02a-taxi -> mise03-morello: the host's mission-change save asked for my Tommy before carry_freeze
       ran (no CARRY that time): my kept snapshot from the taxi missions (energy 150, their full health) went into the new
       mission's .cl instead of my real Tommy (350): 42 % health on every load of it. Dropped here, as the host says it. */
    if (g_role == 1 && g_cls_have_t) { g_cls_have_t = 0; g_cls_have_own = 0; put("CLSAVE: the host changes the mission: the kept Tommy is dropped (my real one goes into its saves)\r\n"); }
}
static void eff_recv(void *buf, int len) {
    pkt_eff *e = (pkt_eff *)buf;
    if (len != (int)sizeof(pkt_eff) || e->magic != EFX_MAGIC || e->seq <= g_eseq_rx) return;
    if (e->seq != g_eseq_rx + 1 && g_eseq_rx) { g_eff_lost += e->seq - g_eseq_rx - 1; }
    g_eseq_rx = e->seq;
    if (((g_eq_head + 1) & (EQ - 1)) == g_eq_tail) return; /* queue full: drop */
    g_equeue[g_eq_head] = *e; g_eq_head = (g_eq_head + 1) & (EQ - 1);
}
/* run on the client's game thread from the base hook */
static void eff_apply_queue(void) {
    while (g_eq_tail != g_eq_head) {
        pkt_eff *e = &g_equeue[g_eq_tail];
        g_eq_tail = (g_eq_tail + 1) & (EQ - 1);
        /* 0.222: not while the gate is open only because the host's replayed cutscene plays (0.177 opens it for any
           cutscene): my own scripts are elsewhere and never do the host's after-cutscene part. 0.221 log: seq 96..160
           (RECUNLOAD, the fade back in, placements) dropped as "early": black screen / camera stuck on the last shot. */
        /* 0.267: GARAGE_ENABLESTEAL (0x6F, Ralph teaching a car's lock) always: the client's own Ralph script never got
           there in the same mission (the client could steal that model only from the next mission on) */
        if (!g_gating && !g_cs_replay_hold && e->op != 0x6F) { g_eff_early++; continue; } /* our own scripts still run: they do this themselves */
        if (e->epoch != g_host_epoch || g_host_epoch_t > g_my_start_t + 20000) {   /* 0.218: + 20 s: on a mission change the client often loads first (0.217: mission 2's effects were all dropped) */
            /* the host (re)started this mission after we did: its opening effects would replay a cutscene here */
            g_eff_stale++;
            if (g_stale_logged != e->epoch) {
                g_stale_logged = e->epoch;
                put("EFX: host mission start #"); putn(e->epoch);
                put(" happened after this client's mission start: its effects are ignored. Load the mission on the client again to sync.\r\n");
            }
            continue;
        }
        if (e->op == 0x25) {
            /* ENDOFMISSION (0x46D3B0 case 0x25) is never replayed: it fades to black, then waits in a modal menu, and the
               host's script repeats it every tick. First argument 0 = failed (menu: 0x4FB -> mission+0x48 = 1,
               0x4FC -> 2, 0x4FD/Esc -> 3 = Retry), otherwise passed (mission+0x48 = 1 and mission+0x3665 = 1 = go on). */
            if (g_end_epoch == e->epoch) continue;
            g_end_epoch = e->epoch;
            int amb2 = 0; u8 *sc2 = reg_find(e->namehash, e->count, e->ip, e->op, &amb2);
            u32 vb = sc2 ? rdf((u32)sc2 + 0x10) : 0, args = vb ? rdf(vb + e->ip * 8 + 4) : 0;
            int passed = args ? (int)rdf(args) : 0;
            u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
            put("EFX: host ENDOFMISSION of mission start #"); putn(e->epoch); put(passed ? " (passed)" : " (failed)");
            if (passed && m) { *(u32 *)(m + 0x48) = 1; *(u8 *)(m + 0x3665) = 1; put(" -> client goes on too\r\n"); }
            else { g_restart_pending = 1; put(" -> client restarts when the host is back in the mission\r\n"); client_go_dark("host mission failed"); }
            continue;
        }
        if (e->op == 0xA8 || e->op == 0xA7) { continue; }   /* 0.300: RACING_MISSION6_START / INIT never replayed: 0.299 log, the
                                                              replayed host 0xA8 started the race here (past my hold) */
        if (0 && e->op == 0x34 && lstrcmpiA(e->name, "xvlajka2") == 0) {   /* 0.299: the host won the race (see op 0xA8 on the client); 0.305: off, replayed like any CHANGE_MISSION (0.304: the client's own one hung its load) */
            g_race_won_rx = 1; put("EFX: the host's race CHANGE_MISSION: my own xvlajka2 goes on with result 1\r\n");
            continue;
        }
        int amb = 0;
        u8 *sc = reg_find(e->namehash, e->count, e->ip, e->op, &amb);
        put("EFX seq="); putn(e->seq); put(" op="); putx(e->op); put(" ip="); putn(e->ip); put(" n="); putn(e->count);
        put(" owner=\""); putsafe(e->name, 31); put("\"");
        if (!sc) {   /* 0.295: a script that never ran here is not registered (bar back door: the host's door woke
                        "detector_konecmise", its CHANGE_MISSION came here as "script not found", the host loaded the bar
                        alone). Find it through its owner: the actor of that name that points to a script owned by it. */
            u32 acts_n = 0; static u32 acts[2048]; acts_n = npc_list_game(0, acts, 2048);
            for (u32 i = 0; i < acts_n && !sc; i++) {
                u32 a = acts[i], f = rdf(a + 0x68);
                if (!okp(f, 0x104) || str_hash(frame_name(f)) != e->namehash || IsBadReadPtr((void *)a, 0x400)) continue;
                /* 0.343: up to 0x1000 into the owner (mise07b "animace_v_Service_station": not found in 0x400), and a log
                   of what is there when it still fails */
                u32 lim = IsBadReadPtr((void *)a, 0x1000) ? 0x400 : 0x1000;
                /* 0.345: the script is embedded in its owner, not pointed to: type 5 (detectors / scripts) at +0x70,
                   humans at +0xA9C (host EFF addresses). After a loaded save the client's frozen scripts that never ran
                   a command here were all "script not found" (mise07b: the service station cutscene, objectives, compass). */
                { static const u32 emb[2] = { 0x70, 0xA9C };
                  for (int k = 0; k < 2 && !sc; k++) {
                      u32 q = a + emb[k];
                      if (IsBadReadPtr((void *)q, 0x70) || rdf(q + 0x44) != a || script_count((u8 *)q) != e->count) continue;
                      reg_script((u8 *)q);
                      sc = reg_find(e->namehash, e->count, e->ip, e->op, &amb);
                      if (sc) { put(" (found in its owner, +"); putx(emb[k]); put(")"); }
                  } }
                for (u32 o = 0; o < lim && !sc; o += 4) {
                    u32 q = *(u32 *)(a + o);
                    if (!okp(q, 0x70) || rdf(q + 0x44) != a) continue;
                    if (script_count((u8 *)q) != e->count) { static u32 nl; if (nl++ < 10) { put(" [owner +"); putx(o); put(" script "); putx(q); put(" has "); putn(script_count((u8 *)q)); put(" ops]"); } continue; }
                    reg_script((u8 *)q);
                    sc = reg_find(e->namehash, e->count, e->ip, e->op, &amb);
                    if (sc) { put(" (found through its owner, +"); putx(o); put(")"); }
                }
            }
        }
        if (!sc && e->op == 0x34) { put(" [cmn t="); putn(g_cmn_t ? GetTickCount() - g_cmn_t : 0xFFFFFFFFu); put(" m="); putx(rdf(rdf(0x0063788Cu) + 0x24)); put("]"); }   /* 0.309 diag */
        if (!sc && e->op == 0x34 && g_cmn_t && (int)(GetTickCount() - g_cmn_t) < 15000) {   /* 0.484: signed (g_cmn_t | 1 can be 1 ms ahead: the unsigned compare failed, mise18-pristav: client stuck in the dark) */
            /* 0.308: the host's CHANGE_MISSION from a script this scene does not have (the client is still in the race
               scene, the host left mise06-oslava): done directly the way 0x46E953 ends: name -> 0x647BA0, placement ->
               0x647B7C, extra -> 0x647F30, mission+0x3665 = 1, 0x647B9C = 1 (the main loop then calls 0x5BD910) */
            u32 gg = rdf(0x0063788Cu), mm = gg ? rdf(gg + 0x24) : 0;
            if (mm) {
                /* 0.485 (user): mise18-pristav: the client rode in the host's truck; the direct change carries no car (the
                   handler's 0x647F28 / 0x647F2C), the reload freed the truck and my Tommy with it (no player after the
                   load, T-pose). Out of the car first, the game's own way. */
                { u32 me5 = rdf(mm + 0xE4), c5 = me5 ? rdf(me5 + 0x98) : 0, cf5 = c5 ? rdf(c5 + 0x68) : 0;
                  if (c5 && okp(cf5, 0x130)) { ((void(THISCALL *)(u32, u32))0x0057E500u)(me5, cf5); put(" (out of my car first: the direct change carries no car)"); } }
                g_cm_garage_exit = 0; carry_freeze("the host's CHANGE_MISSION (direct)"); cars_forget_all(); g_cm_hold_t = GetTickCount() | 1; g_cm_seen_t = g_cm_hold_t;
                char *dn = (char *)0x00647BA0u, *dp = (char *)0x00647B7Cu;
                for (int k = 0; k < 32; k++) dn[k] = g_cmn.name[k];
                for (int k = 0; k < 32; k++) dp[k] = g_cmn.place[k];
                *(volatile u32 *)0x00647F28u = 0; *(volatile u32 *)0x00647F2Cu = 0; *(volatile u32 *)0x00647F30u = g_cmn.extra;
                *(u8 *)(mm + 0x3665) = 1; *(volatile u8 *)0x00647B9Cu = 1;
                put(" -> its script is not here: mission change done directly to \""); putsafe(g_cmn.name, 31); put("\"\r\n");
                g_cmn_t = 0; continue;
            }
        }
        if (!sc) { put(" -> script not found\r\n"); g_eff_missing++; continue; }
        /* 0.349: a first-aid box script runs here for my own Tommy (script_runs_local): the host's use of it is the
           host's alone. Replayed, its ACTOR_SETPLACEMENT put my Tommy at the box too (mise08-hotel). The box's lid
           follows by the door sync. */
        if (script_runs_local(sc)) { put(" -> skipped (first-aid box: the host's own)\r\n"); continue; }
        /* 0.349: mise08-hotel "klic" (the host picks up the key): its placement of Tommy at the key is not mine */
        if (e->op == 0x6E && lstrcmpiA(e->name, "klic") == 0) { put(" -> skipped (the host's key pick-up)\r\n"); continue; }
        if (amb) { put(" ambiguous="); putn((u32)amb); }
        if (e->op == 0x84) {   /* 0.381: HUMAN_TALK repeats while the speaker is busy (the host's op is retried every frame, each
                                  try comes here): mise12-mesto "detector_hlasky_auto" sent ~80 a second, each one queued
                                  Paulie's line again; the queue grew until the game crashed (0x47C092, a 256 MB copy).
                                  The same script + ip again within 10 s: skipped. */
            static u32 lsc, lip, lt, nskip; u32 now = GetTickCount();
            if ((u32)sc == lsc && e->ip == lip && now - lt < 10000) { if ((nskip++ & 255) == 0) put(" -> HUMAN_TALK repeat skipped\r\n"); else put("\r\n"); continue; }
            lsc = (u32)sc; lip = e->ip; lt = now;
        }
        if (e->op == 0x96) {   /* 0.293: CAR_BREAKMOTOR (actor index, on/off): race car delivery, the host's "detector_formula"
                                  broke the delivered car's motor; here that is the car I was still driving 2.5 km away:
                                  stuck. Not on a car I sit in (the host's own copy of it is the one that stops). */
            u32 vb = rdf((u32)sc + 0x10), a = vb ? rdf(vb + e->ip * 8 + 4) : 0;
            u32 idx = a ? rdf(a) : 0xFFFFFFFFu, on = a ? rdf(a + 4) : 0, cnt = rdf((u32)sc + 0x5C), arr = rdf((u32)sc + 0x58);
            u32 tgt = (idx < cnt && arr) ? rdf(arr + idx * 4) : 0;
            u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
            if (on && tgt && me && rdf(me + 0x98) == tgt) { put(" -> CAR_BREAKMOTOR on the car I sit in: skipped\r\n"); continue; }
        }
        if (e->op == 0x1E) {   /* 0.328: SETCOMPASS n points at the script's frame n (+0x50, count +0x54). A detector of the host's
                                  that never ran here (mise06-mesto "detector_subquest": the bar) has no frames: the host's
                                  compass came out as none. Its DIM_FRM (11) / FINDFRAME (13) run here first. */
            u32 vb = rdf((u32)sc + 0x10), a = vb ? rdf(vb + e->ip * 8 + 4) : 0;
            int idx = a ? (int)rdf(a) : -1;
            if (idx >= 0 && (u32)idx >= rdf((u32)sc + 0x54)) {
                u32 n = (u32)script_count(sc), ran = 0;
                u32 s_ip0 = *(u32 *)(sc + 0x1C), s_prev0 = *(u32 *)(sc + 0x20), s_timer0 = *(u32 *)(sc + 0x24);
                for (u32 i = 0; i < n && i < 4096; i++) {
                    u32 o = rdf(vb + i * 8); if (o != 11 && o != 13) continue;
                    *(u32 *)(sc + 0x1C) = i; g_replaying = 1;
                    ((void(THISCALL *)(u32, u32))vfn((u32)sc, 0x1C))((u32)sc, 0);
                    g_replaying = 0; ran++;
                }
                *(u32 *)(sc + 0x1C) = s_ip0; *(u32 *)(sc + 0x20) = s_prev0; *(u32 *)(sc + 0x24) = s_timer0;
                put(" (compass: its frames looked up here, "); putn(ran); put(" ops, "); putn(rdf((u32)sc + 0x54)); put(" frames)");
            }
        }
        /* the executor's advance (0x46CB40) writes +0x1C ip, +0x20 previous ip and +0x24 wait timer: restore all three */
        u32 s_ip = *(u32 *)(sc + 0x1C), s_prev = *(u32 *)(sc + 0x20), s_timer = *(u32 *)(sc + 0x24);
        /* 0.405 (user): mise13-zradce's window jump ("skok", person_playanim "ZradceZOkna.i3d" at ip 13): not on the
           client (0.404 ran the placement + anim: the client stayed inside the window). The client goes to where the
           host ends up instead (zradce_tp_tick, after the host's act_setstate at ip 18). */
        /* 0.407 (user): mise14-mesto "prevlek" (sailor disguise): its HUMAN_CHANGEMODEL (ip 13) never comes here. At the
           host's fade (ZATMYSE 1, ip 11): to the host, on foot. At ip 14: my own copy runs ip 13 (my Tommy -> sailor),
           and the puppet is made again from my new model. */
        if (g_role == 1 && lstrcmpiA(e->name, "prevlek") == 0 && (e->ip == 11 || e->ip == 14)) {
            u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0, me0 = m0 ? rdf(m0 + 0xE4) : 0;
            if (me0 && e->ip == 11) {
                u32 c0 = rdf(me0 + 0x98), cf0 = c0 ? rdf(c0 + 0x68) : 0;
                if (c0 && okp(cf0, 0x130)) ((void(THISCALL *)(u32, u32))0x0057E500u)(me0, cf0);
                if (!rdf(me0 + 0x98) && g_rx && GetTickCount() - g_tb < 2000) { float tgt[3] = { g_rpos[0] + 0.8f, g_rpos[1] + 0.3f, g_rpos[2] }; tp_me(me0, tgt, " COSTUME: to the host for the disguise"); }
            }
            if (me0 && e->ip == 14) {
                *(u32 *)(sc + 0x1C) = 13; g_replaying = 1; ((void(THISCALL *)(u32, u32))vfn((u32)sc, 0x1C))((u32)sc, 0); g_replaying = 0;
                put(" (COSTUME: my HUMAN_CHANGEMODEL run)");
                g_costume_t = GetTickCount() | 1; g_costume_sc = g_scene_t;
            }
        }
        /* 0.408 (user): mise14-mesto, the guard ("Guard2") searches the disguised host: my camera was locked by its
           replayed camera_lock but I could walk. From its first effect (after my disguise in this scene) my controls are
           locked until the load (new scene), a Retry, or 90 s. */
        if (g_role == 1 && lstrcmpiA(e->name, "Guard2") == 0 && g_costume_sc && g_costume_sc == g_scene_t) {
            u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0, me0 = m0 ? rdf(m0 + 0xE4) : 0;
            if (me0 && (!g_guard_lock_t || e->op == 0x5F)) {
                if (!g_guard_lock_t) { g_guard_lock_t = GetTickCount() | 1; g_guard_lock_sc = g_scene_t; put(" (GUARD: the search began: my controls locked until the load)"); }
                g_guard_relock = 1;
            }
        }
        /* 0.411 (user): GARAGE_CARMANAGER (0x5E, Ralph's "take cars out of the garage" menu): modal, the client froze in
           it. Not on the client; what the host removes comes as GRG1 (garage slot) and is removed here the same way. */
        if (g_role == 1 && e->op == 0x5E) { put(" -> skipped (the garage menu is the host's)\r\n"); continue; }
        /* 0.478 (user): GARAGE_SHOW (0xCA = 202, 0x60DC90 sets garage 0x6D4628 +0x1CC: the garage screen at the mission
           end, the "garage full, pick a car" menu) is the host's too */
        if (g_role == 1 && e->op == 0xCA) { put(" -> skipped (the garage screen is the host's)\r\n"); continue; }
        /* 0.431: SETMISSIONNUMBER is in the effect list too: replayed here it read MY script's flt variable (never
           computed: 0) and overwrote the host's value that MNR1 had just set (mise08: 97 -> 0, Retry -> mission start) */
        if (g_role == 1 && e->op == 0x55) { put(" -> skipped (the mission number comes as a value, MNR1)\r\n"); continue; }
        /* 0.459: only a POP of this scene counts: mise17-vezeni sewer -> mise17-mesto, the held POP run at the sewer exit
           (old scene) made the next scene's POP "skipped": the client came out of the prison with nothing */
        if (g_role == 1 && e->op == 0x98 && g_ipop_own_t && g_ipop_own_sc == g_scene_t && GetTickCount() - g_ipop_own_t < 20000) { put(" -> skipped (my own INVENTORY_POP ran already)\r\n"); continue; }
        /* 0.434 (user): F3 after the church, weapons gone again: my own "autosave" script saved (stack full) and popped,
           then the host's replayed AUTOSAVEGAME saved once more, with the stack already empty: my Retry found nothing to
           pop. A replayed autosave within 20 s of my own is skipped. */
        if (g_role == 1 && (e->op == 0x81 || e->op == 0x82) && g_asave_own_t && GetTickCount() - g_asave_own_t < 20000) { put(" -> skipped (my own autosave ran already)\r\n"); continue; }
        /* 0.433 (user): mise08-mesto "autosave" = autosavegame 5170, then inventory_pop. The host's POP came here before my
           own script reached its autosave: my stack was emptied first, my save held an empty stack, and after an F3 my
           own pop gave nothing (weapons gone). The host's POP now waits 4 s; if my own POP runs meanwhile it is dropped,
           otherwise it runs then (my scripts frozen). */
        if (g_role == 1 && e->op == 0x98 && !g_ipop_defer_t) {
            g_ipop_defer_t = GetTickCount() | 1; g_ipop_defer_sc = (u32)sc; g_ipop_defer_ip = e->ip; g_ipop_defer_scene = g_scene_t;
            put(" -> held 4 s (my own autosave / INVENTORY_POP may come first)\r\n"); continue;
        }
        /* 0.493 (user): my weapons at the host's INVENTORY_PUSH, until a POP runs: a host save in between (Lucas: the
           dialogue pushes + clears, the POP is held 4 s, the host autosaves at once) took my cleared Tommy into the save */
        if (g_role == 1 && e->op == 0x97) { u32 g9 = rdf(0x0063788Cu), m9 = g9 ? rdf(g9 + 0x24) : 0, me9 = m9 ? rdf(m9 + 0xE4) : 0; if (okp(me9, 0x520)) { for (int k = 0; k < 0x70; k++) g_inv_push_slots[k] = *(u8 *)(me9 + 0x4A0 + k); g_inv_push_t = GetTickCount() | 1; g_inv_push_sc = g_scene_t; } }
        if (g_role == 1 && e->op == 0x98) g_inv_push_t = 0;
        if (g_role == 1 && (e->op == 0x97 || e->op == 0x98 || e->op == 0x182)) { inv_log_me(e->op == 0x97 ? "client, before the host's INVENTORY_PUSH" : e->op == 0x98 ? "client, before the host's INVENTORY_POP" : "client, before the host's INVENTORY_CLEAR"); g_inv_after_t = GetTickCount() | 1; }
        if (g_role == 1 && e->op == 0x6E && e->ip == 13 && lstrcmpiA(e->name, "skok") == 0) { put(" -> skipped (the window jump anim is the host's)\r\n"); continue; }
        if (g_role == 1 && e->op == 0x5F && e->ip == 18 && lstrcmpiA(e->name, "skok") == 0) g_skok_end_t = GetTickCount() | 1;   /* 0.404: the jump ended on the host */
        *(u32 *)(sc + 0x1C) = e->ip;
        if (e->op == 0x2C || e->op == 0x2D) { g_cs_replayed_t = GetTickCount(); if (!g_cs_replay_hold) put("EFX: host cutscene replayed: its effects keep coming in until my scripts are frozen again\r\n"); g_cs_replay_hold = 1; }   /* 0.175: a cutscene of the host's script */
        /* 0.307: CHANGE_MISSION (0x46E953) first waits while a player exists and [0x646D10]+0x24 == 0 (0x53C900; that
           object is also the police manager's, 0x49A300): it then does nothing and repeats next tick. A replay runs it
           once: on the client after the race that word was 0, the op did nothing, no load ("Please wait", black). The
           replay passes that wait (word set for the call, restored after). */
        u32 cm_w = 0, cm_set = 0;
        if (e->op == 0x34 && !IsBadReadPtr((void *)0x00646D34u, 4)) { cm_w = *(volatile u32 *)0x00646D34u; if (!cm_w) { *(volatile u32 *)0x00646D34u = 1; cm_set = 1; put(" (CHANGE_MISSION wait word was 0: passed)"); } }
        g_replaying = 1;
        ((void(THISCALL *)(u32, u32))vfn((u32)sc, 0x1C))((u32)sc, 0);
        g_replaying = 0;
        if (cm_set) *(volatile u32 *)0x00646D34u = cm_w;
        *(u32 *)(sc + 0x1C) = s_ip; *(u32 *)(sc + 0x20) = s_prev; *(u32 *)(sc + 0x24) = s_timer;
        g_eff_applied++;
        put(" -> applied on "); putx((u32)sc); put("\r\n");
        /* 0.355: LOADDIFFERENCES / CLEARDIFFERENCES / RECLOADFULL / RECUNLOAD change or free scene cars: the chase-car
           stream lets go of its cars (client crash in a car's simulation right after the replayed "dif09e.chg" at the
           end of mise09-krajina) and waits 3 s */
        if (e->op == 0x44 || e->op == 0x45 || e->op == 0x2D || e->op == 0x2F) { aic_forget(); }
        if ((e->op == 0x81 || e->op == 0x82) && g_cls_have_t && !g_cls_have_own) { g_cls_have_t = 0; put("CLSAVE: my own autosave now holds my Tommy\r\n"); }   /* 0.356 */
        if (e->op == 0x4E) { g_dlgtp_t = GetTickCount() | 1; put("DLGTP: a camera dialogue began: I stay by the host\r\n"); }   /* 0.335 */
        else if (e->op == 0x4F && g_dlgtp_t) { g_dlgtp_t = 0; put("DLGTP: the dialogue ended\r\n"); }
        /* 0.345: CAMERA_LOCK .. CAMERA_UNLOCK too (mise07b "detector_TommySTOP": the talk past the red door locks the
           camera and the host's controls, no DIALOG_BEGIN; the client walked away) */
        else if (e->op == 0x77 && lstrcmpiA(e->name, "FrankHIGH") == 0) { put("DLGTP: Frank's run (mise10-letiste): no teleport\r\n"); }   /* 0.365 */
        else if (e->op == 0x77) { if (!g_dlgtp_t) put("DLGTP: the host's camera is locked: I stay by the host\r\n"); g_dlgtp_t = GetTickCount() | 1; }
        else if (e->op == 0x78 && g_dlgtp_t) { g_dlgtp_t = 0; put("DLGTP: the host's camera is free again\r\n"); }
        if (e->op == 0x4E) dialog_start();   /* 0.207: DIALOG_BEGIN */
        if (e->op == 0x4F) dialog_end("DIALOG_END");
        if (e->op == 0x4F && lstrcmpiA(e->name, "Lucas") == 0) {   /* 0.456 (user): the Lucas dialogue: my camera off him too */
            u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
            if (me) { ((void(THISCALL *)(u32))0x0057A560u)(me); put("DIALOG: Lucas: my look / camera released\r\n"); }
        }
    }
}

/* 0.117: pulled-out traffic drivers are not in the game's actor list at g+0x38 (0.116: never sent by the host, never
   in the client's NPC cache, so he stood frozen where he was made). Both sides keep them here and npc_list adds them. */
#define DRVN 128
static u32 g_drv_act[DRVN], g_drv_vt[DRVN], g_drv_mis;
static char g_drv_nm[DRVN][24];
static const char *frame_name(u32 f);
static int is_trfdrv(u32 f);
static void drv_track(u32 h) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (m != g_drv_mis) { for (int i = 0; i < DRVN; i++) g_drv_act[i] = 0; g_drv_mis = m; }
    int k = 0; for (; k < DRVN && g_drv_act[k] && g_drv_act[k] != h; k++) ;
    if (k == DRVN) { for (int i = 0; i < DRVN - 1; i++) { g_drv_act[i] = g_drv_act[i + 1]; g_drv_vt[i] = g_drv_vt[i + 1]; for (int q = 0; q < 24; q++) g_drv_nm[i][q] = g_drv_nm[i + 1][q]; } k = DRVN - 1; }
    int again = g_drv_act[k] == h && g_drv_nm[k][0];
    g_drv_act[k] = h; g_drv_vt[k] = rdf(h);
    { const char *n0 = frame_name(rdf(h + 0x68)); if (n0[0] == 'r' && n0[1] == 'b' && n0[2] == 'c' && n0[3] == 'o' && n0[4] == 'p' && n0[5] == '_') again = 0; }   /* 0.151: renamed by a new roadblock call */
    if (!again) { const char *n = frame_name(rdf(h + 0x68)); int q = 0; for (; q < 23 && n[q]; q++) g_drv_nm[k][q] = n[q]; g_drv_nm[k][q] = 0; }
}
/* 0.143: the name a tracked cop had when I made it (rbcop_<seq>_<i>). On deploy the game renames BOTH cops of the car
   "road_bl_E" (0.142 host log), so the host streams them under the name they were made with, which the client has. */
static const char *drv_orig_name(u32 h, const char *cur) {
    for (int i = 0; i < DRVN; i++) if (g_drv_act[i] == h) {
        const char *n = g_drv_nm[i];
        if (n[0] == 'r' && n[1] == 'b' && n[2] == 'c' && n[3] == 'o' && n[4] == 'p' && n[5] == '_') return n;
        break;
    }
    return cur;
}
static u32 npc_list_game(u32 mission, u32 *out, u32 max);
static const char *frame_name(u32 f);
/* 0.142: when the police deploy, the game renames one of the two pool cops (0.141 host log: an rbcop with pol11 became
   "road_bl_E", the one that walks to you and arrests you). It fell out of my list (name no longer rbcop_) and was never
   sent; the client's cop of that slot is never renamed. Keep it tracked; the client gives one of its free cops that name. */
static int name_rbl(const char *n) { return n[0] == 'r' && n[1] == 'o' && n[2] == 'a' && n[3] == 'd' && n[4] == '_' && n[5] == 'b' && n[6] == 'l' && n[7] == '_'; }
static u32 npc_list(u32 mission, u32 *out, u32 max) {
    u32 n = npc_list_game(mission, out, max);
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (m != g_drv_mis) { for (int i = 0; i < DRVN; i++) g_drv_act[i] = 0; g_drv_mis = m; return n; }
    for (int i = 0; i < DRVN && n < max; i++) {
        u32 h = g_drv_act[i]; if (!h) continue;
        if (IsBadReadPtr((void *)h, 0x700) || rdf(h) != g_drv_vt[i] || (!is_trfdrv(rdf(h + 0x68)) && !name_rbl(frame_name(rdf(h + 0x68))))) { g_drv_act[i] = 0; continue; }
        u32 j = 0; for (; j < n && out[j] != h; j++) ;
        if (j == n) out[n++] = h;
    }
    return n;
}
static u32 npc_list_game(u32 mission, u32 *out, u32 max) {
    /* FINDACTOR (0x46D9C3) walks the game's actor list: [0x63788C]+0x34 (begin +0x38, end +0x3C).
     * The mission vector at +0x124/+0x128 held only Free Ride's pedestrians. */
    (void)mission;
    u32 g = rdf(0x0063788Cu);
    u32 b = g ? rdf(g + 0x38) : 0, e = g ? rdf(g + 0x3C) : 0, n = 0;
    if (!b || e < b || (e - b) / 4 > 4096) return 0;
    for (u32 a = b; a < e && n < max; a += 4) { u32 act = rdf(a); if (act) out[n++] = act; }
    return n;
}
static const char *frame_name(u32 f) {
    const char *nm = f ? (const char *)rdf(f + 0x100) : 0;
    return ((u32)nm >= 0x10000u && (u32)nm < 0x7FFF0000u) ? nm : "";
}
/* diagnostic for "client bullets stop hitting, feet first": every 10 s dump Paulie's frame tree (type, world pos) and actor+0x24 */
static void dump_tree(u32 f, int depth, u32 *budget) {
    for (u32 c = f; c && *budget; c = rdf(c + 0x12C)) {
        (*budget)--;
        float *w = (float *)(c + 0x40);
        put("  "); for (int d = 0; d < depth && d < 8; d++) put(" ");
        put("\""); putsafe(frame_name(c), 23); put("\" t="); putn(rdf(c + 0x110)); put(" fl="); putx(rdf(c + 0xAC));
        put(" w="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put("\r\n");
        u32 ch = rdf(c + 0x124);
        if (ch && depth < 12) dump_tree(ch, depth + 1, budget);
    }
}
static void npc_probe_paulie(void) {
    u32 acts[512], n = npc_list(0, acts, 512);
    for (u32 i = 0; i < n; i++) {
        if (rdf(acts[i] + 0x10) != 27) continue;
        u32 f = rdf(acts[i] + 0x68);
        const char *nm = frame_name(f);
        if (!(nm[0] == 'P' && nm[1] == 'a' && nm[2] == 'u' && nm[3] == 'l' && nm[4] == 'i' && nm[5] == 'e' && nm[6] == 0)) continue;
        float *ap = (float *)(acts[i] + 0x24);
        put("PROBE Paulie t="); putn(GetTickCount() - g_t0); put(" actor+0x24="); putf(ap[0]); put(" "); putf(ap[1]); put(" "); putf(ap[2]);
        put(" +4="); putx(rdf(acts[i] + 4)); put(" +0x5D="); putn(*(u8 *)(acts[i] + 0x5D)); put(" +0x40C="); putn(rdf(acts[i] + 0x40C)); put("\r\n");
        u32 budget = 90; dump_tree(f, 0, &budget);
        return;
    }
}
static void npc_census(u32 mission, u32 player) {
    static u32 listed[256], nlisted;
    u32 acts[512], n = npc_list(mission, acts, 512), humans = 0;
    put("npc census: "); putn(n); put(" actors\r\n");
    for (u32 i = 0; i < n; i++) {
        u32 f = rd(acts[i] + 0x68), bl[MAX_BONES], nb = 0;
        if (f && rd(f + 0x110) == 9) collect_bones(f, bl, &nb, 0);
        if (nb >= 10 && acts[i] != player) humans++;
        u32 h = str_hash(frame_name(f)) ^ rd(acts[i] + 0x10), k = 0;
        for (; k < nlisted && listed[k] != h; k++) ;
        if (k == nlisted && nlisted < 256) {
            listed[nlisted++] = h;
            put("  actor "); putx(acts[i]); put(" type="); putn(rd(acts[i] + 0x10)); put(" frame_type="); putn(f ? rd(f + 0x110) : 0);
            put(" bones="); putn(nb); put(" name=\""); putsafe(frame_name(f), 40); put("\"");
            if (acts[i] == player) put(" (player)");
            put("\r\n");
        }
    }
    put("npc census: "); putn(humans); put(" non-player humans\r\n");
}
static pkt_act g_apkt;
/* client cache: host actor name hash -> local actor, frame and its bones (with their name hashes) */
#define NPC_CACHE 160
typedef struct { u32 namehash, actor, frame, nb; u32 bone[ACT_BONES], bh[ACT_BONES]; u32 last_rx;
                 u32 ta, tb, snaps; float a[7], b[7]; float ba[ACT_BONES][7], bb[ACT_BONES][7]; u32 bmap[ACT_BONES]; u32 dead, wtry, wlog, outt; } npc_slot;
static npc_slot g_nc[NPC_CACHE];
static u32 g_nc_n, g_nc_built, g_nc_mission;
static void npc_cache_build(u32 now, u32 mission, u32 player) {
    u32 acts[512], n = npc_list(mission, acts, 512);
    g_nc_n = 0;
    for (u32 i = 0; i < n && g_nc_n < NPC_CACHE; i++) {
        if (acts[i] == player || (rdf(acts[i] + 0x10) != 27 && !is_trfdrv(rdf(acts[i] + 0x68)))) continue;
        u32 f = rdf(acts[i] + 0x68);
        if (!f || rdf(f + 0x110) != 9) continue;
        npc_slot *c = &g_nc[g_nc_n];
        u32 bl[MAX_BONES], nb = 0;
        collect_bones(f, bl, &nb, 0);
        if (nb < 10) continue;
        c->namehash = str_hash(frame_name(f)); c->actor = acts[i]; c->frame = f; c->last_rx = 0; c->snaps = 0; c->dead = 0; c->outt = 0;
        c->nb = nb > ACT_BONES ? ACT_BONES : nb;
        for (u32 j = 0; j < c->nb; j++) { c->bone[j] = bl[j]; c->bh[j] = bone_hash(bl[j]); }
        g_nc_n++;
    }
    g_nc_built = now; g_nc_mission = mission;
    put("npc cache: "); putn(g_nc_n); put(" local type-27 humans\r\n");
}
static npc_slot *npc_cache_find_actor(u32 actor) {
    for (u32 i = 0; i < g_nc_n; i++) if (g_nc[i].actor == actor) return &g_nc[i];
    return 0;
}
/* 0.475 (user): mise17-vezeni, the prison: the tower ("detekce vystrelu na vezi") overlooks the island where Tommy shoots
   "Politik" (~165 m). The island's crowd (17 humans) was streamed only as far NPCs (3 Hz) and after the 40-a-turn budget
   went to the prison's other humans: on the client it lagged or was never sent. Now in this scene they go first, every
   turn, and Politik keeps the game's energy (no AITUNE raise). */
static int vezi_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; int was = on; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 26) && lstrcmpiA(nm, "detekce vystrelu na vezi") == 0) on = 1; } }
        if (on != was) { put("VEZI: prison tower scene "); put(on ? "on: the island's humans stream first\r\n" : "off\r\n"); }
    }
    return on;
}
static int vezi_island(const char *nm) {
    static const char *const isl[] = { "Politik", "Bguard", "Bguard2", "pol", "civil", "Guard", "Guard2", "Czena", "Czena2", "Czena3",
        "civil2", "civil3", "civil4", "civil6", "civil7", "civil8", "civil9" };
    if (!nm || IsBadReadPtr(nm, 8)) return 0;
    for (u32 i = 0; i < sizeof(isl) / sizeof(isl[0]); i++) if (lstrcmpiA(nm, isl[i]) == 0) return 1;
    return 0;
}
static void npc_send(u32 now, u32 mission, u32 player) {
    if (!g_npc_on || g_sock == 0xFFFFFFFFu || now - g_npc_last < (u32)g_npc_ms) return;
    g_npc_last = now;
    u32 acts[512], n = npc_list(mission, acts, 512), sent = 0;
    float *me = player_pos();
    float r2 = (float)g_npc_radius * (float)g_npc_radius, f2 = (float)g_npc_far * (float)g_npc_far;
    int far_turn = now - g_npc_far_last >= (u32)g_npc_far_ms; /* far NPCs (e.g. idle ones leaning on a car) at ~3 Hz */
    if (far_turn) g_npc_far_last = now;
    int vz = vezi_on();
    for (u32 pass = vz ? 0 : 1; pass < 2; pass++)
    for (u32 i = 0; i < n && (pass == 0 || sent < (u32)g_npc_budget); i++) {
        if (acts[i] == player || (g_proxy && acts[i] == g_proxy)) continue;
        if (rdf(acts[i] + 0x10) != 27 && !is_trfdrv(rdf(acts[i] + 0x68))) continue; /* type 27 humans only (Paulie, Sam, gangsters, cops), and pulled-out traffic drivers */
        u32 f = rdf(acts[i] + 0x68);
        if (!f || rdf(f + 0x110) != 9) continue;
        int isl = vz && vezi_island(frame_name(f));   /* 0.475: pass 0 = the island, every turn, outside the budget */
        if (vz && (pass == 0) != (isl != 0)) continue;
        if ((g_role == 1) != (is_trfdrc(f) != 0)) continue;   /* each side streams only what it owns */
        {   /* 0.320: cutscene actors ("FMV*", "fmv_*") are played by each side's own cutscene; streaming them made the client
               write into ones its cutscene skip had already freed (crash after a Retry in the race) */
            const char *fn = frame_name(f);
            if (fn && (fn[0] | 0x20) == 'f' && (fn[1] | 0x20) == 'm' && (fn[2] | 0x20) == 'v') continue;
        }
        {   /* near either player only */
            float *w = (float *)(f + 0x40), dx, dz, d1 = 1e30f, d2 = 1e30f;
            if (me) { dx = w[0] - me[0]; dz = w[2] - me[2]; d1 = dx * dx + dz * dz; }
            if (g_rx) { dx = w[0] - g_rpos[0]; dz = w[2] - g_rpos[2]; d2 = dx * dx + dz * dz; }
            float d = d1 < d2 ? d1 : d2;
            if (d > f2 && !isl) continue;
            if (d > r2 && !far_turn && !isl) continue;
        }
        if (!isl) sent++;
        u32 bl[MAX_BONES], nb = 0;
        collect_bones(f, bl, &nb, 0);
        if (nb < 10) continue; /* not a human skeleton */
        if (nb > ACT_BONES) nb = ACT_BONES;
        g_apkt.magic = ACT_MAGIC; g_apkt.seq = ++g_npc_tx; g_apkt.namehash = str_hash(drv_orig_name(acts[i], frame_name(f))); g_apkt.nb = nb;
        for (int k = 0; k < 32; k++) g_apkt.sector[k] = 0;
        { const char *sn = frame_name(rd(f + 0x120)); for (int k = 0; k < 31 && sn[k]; k++) g_apkt.sector[k] = sn[k]; }
        for (int k = 0; k < 32; k++) g_apkt.name[k] = 0;
        { const char *an = drv_orig_name(acts[i], frame_name(f)); for (int k = 0; k < 31 && an[k]; k++) g_apkt.name[k] = an[k]; }
        float *lp = (float *)(f + 0x80), *lq = (float *)(f + 0x9C);
        for (int k = 0; k < 3; k++) g_apkt.pos[k] = lp[k];
        for (int k = 0; k < 4; k++) g_apkt.rot[k] = lq[k];
        g_apkt.energy = *(float *)(acts[i] + 0x644);
        if (g_apkt.energy <= 0.0f) {   /* 0.195 diagnostic: dead NPCs keep streaming? */
            static u32 dh[32], dn; u32 h = g_apkt.namehash, k = 0; for (; k < dn && dh[k] != h; k++) ;
            if (k == dn && dn < 32) { dh[dn++] = h; put("NPC tx: \""); putsafe(g_apkt.name, 24); put("\" is dead, still streaming it\r\n"); }
        }
        g_apkt.vis = (rdf(f + 0xAC) & 1) | (rdf(acts[i] + 0x98) ? 2u : 0u) | ((u32)*(u16 *)(acts[i] + 0x4A0) << 16);   /* 0.225: bit 1 = in a car here; 0.226: bits 16..31 = weapon in hand (inventory +0x480, hand slot +0x20) */
        for (u32 j = 0; j < nb; j++) {
            float *q = (float *)(bl[j] + 0x9C), *bp = (float *)(bl[j] + 0x80);
            g_apkt.bones[j].h = bone_hash(bl[j]);
            for (int k = 0; k < 4; k++) g_apkt.bones[j].b[k] = q[k];
            for (int k = 0; k < 3; k++) g_apkt.bones[j].b[4 + k] = bp[k];
        }
        sendto(g_sock, &g_apkt, (int)(__builtin_offsetof(pkt_act, bones) + nb * sizeof(act_bone)), 0, &g_peer, sizeof(g_peer));
    }
}
/* Friends' health bars (bottom left). The hit function 0x5762A0 refreshes them itself: if actor+0x6D8 (HUD slot,
   -1 = none) >= 0 it calls HUD(0x6BF980)::SetFriendHealth 0x5F8970(slot, (int)(energy / maxenergy(+0x604) * [0x6234A8])),
   at least 1 while alive (+0x5D). That setter only stores into 0x6BF980 + 0x425C + slot*4 (slot < 4). On the client the
   host's energy arrives without a hit, so do the same store here. */
static void npc_hud_health(u32 actor)
{
    int slot = *(int *)(actor + 0x6D8);
    if (slot < 0 || slot > 3) return;
    float mx = *(float *)(actor + 0x604);
    if (!(mx > 0.0f)) return;
    int v = x87_trunc(*(float *)(actor + 0x644) / mx * *(float *)0x6234A8);
    if (*(char *)(actor + 0x5D) && v < 1) v = 1;
    if (v < 0) v = 0;
    int *dst = (int *)(0x6BF980 + 0x425C + slot * 4);
    if (*dst != v) { *dst = v; g_hud_set++; }
}

static void npc_recv(void *buf, int len) {
    pkt_act *a = (pkt_act *)buf;
    if (len < (int)__builtin_offsetof(pkt_act, bones) || a->magic != ACT_MAGIC || a->nb > ACT_BONES ||
        len != (int)(__builtin_offsetof(pkt_act, bones) + a->nb * sizeof(act_bone))) return;
    a->name[31] = 0;
    if ((g_role == 0) != (name_trfdrc(a->name) != 0)) return;   /* host: only the client's pulled-out drivers */
    g_npc_rx++;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, pl = m ? rdf(m + 0xE4) : 0;
    if (!m || !pl) return;
    u32 now = GetTickCount();
    if (m != g_nc_mission || now - g_nc_built > 5000) npc_cache_build(now, m, pl);
    npc_slot *c = 0;
    for (u32 i = 0; i < g_nc_n; i++) if (g_nc[i].namehash == a->namehash) { c = &g_nc[i]; break; }
    if (!c && g_role == 1 && ((a->name[0] == 'r' && a->name[1] == 'b' && a->name[2] == 'c' && a->name[3] == 'o' && a->name[4] == 'p' && a->name[5] == '_') || name_rbl(a->name))) {
        /* 0.140: the host refilled its police pool (0.139 log: a 2nd 0x49B860 made 7 new cops "rbcop_002_*"; mine made
           none, my pool was still full): a host cop I have no cop of that name for takes one of mine that the host is not
           streaming (hidden, no packet for 3 s), renamed to the host's name */
        u32 pick = 0;
        for (int i = 0; i < DRVN && !pick; i++) {
            u32 h = g_drv_act[i]; if (!h || IsBadReadPtr((void *)h, 0x700) || rdf(h) != g_drv_vt[i]) continue;
            u32 f2 = rdf(h + 0x68); const char *n2 = frame_name(f2);
            if (!(n2[0] == 'r' && n2[1] == 'b' && n2[2] == 'c' && n2[3] == 'o' && n2[4] == 'p' && n2[5] == '_')) continue;
            npc_slot *c2 = npc_cache_find_actor(h);
            if (c2 && c2->last_rx && now - c2->last_rx < 3000) continue;
            pick = h;
        }
        if (pick) {
            u32 f2 = rdf(pick + 0x68); char old[24]; { const char *n2 = frame_name(f2); int k = 0; for (; k < 23 && n2[k]; k++) old[k] = n2[k]; old[k] = 0; }
            ((void(WINAPI *)(u32, const char *))vfn(f2, 0x28))(f2, a->name);
            put("RB: host cop \""); putsafe(a->name, 31); put("\" -> my "); put(old); put("\r\n");
            npc_cache_build(now, m, pl);
            for (u32 i = 0; i < g_nc_n; i++) if (g_nc[i].namehash == a->namehash) { c = &g_nc[i]; break; }
        }
    }
    if (!c) {
        g_npc_unmatched++;
        static u32 seen[40], nseen;
        u32 i = 0;
        for (; i < nseen && seen[i] != a->namehash; i++) ;
        if (i == nseen && nseen < 40) {
            seen[nseen++] = a->namehash; a->name[31] = 0;
            put("npc: host actor \""); putsafe(a->name, 31); put("\" has no match here\r\n");
        }
        return;
    }
    if (!c->last_rx) { a->name[31] = 0; put("npc: matched host actor \""); putsafe(a->name, 31); put("\"\r\n"); }
    c->last_rx = now;
    u32 f = c->frame;
    if ((rdf(f + 0xAC) & 1) != (a->vis & 1)) ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, a->vis & 1);   /* 0.136: police pool cops: shown when the host shows them */
    /* 0.225: out of the car on the host, still seated here (parking lot: Enemy_gr3_ridic / Enemy_gr3_3 came by car; their
       scripts left it on the host, mine are frozen): a seated human's hit spheres are not moved (0x576040 takes its car
       path), so bullets went through them. Take him out of his seat here too. */
    /* 0.242: client crash after a host Retry (0x57AF9F, human update reading [car +0x60C] with car 0): right after the
       host's Retry its NPCs are all out of their cars, the packets arrived before my own restart began, and the seated
       copies of my old scene got +0x98 = 0 while still in their in-car state. Only when the host has had him out for
       3 s and no restart / dark / fresh scene is going on here. */
    if (a->vis & 2) c->outt = 0; else if (!c->outt) c->outt = now ? now : 1;
    if (!(a->vis & 2) && c->outt && now - c->outt >= 3000 && !g_restart_pending && !g_reload_t && !g_dark && !(g_scene_t && now - g_scene_t < 10000)) {
        u32 car = rdf(c->actor + 0x98);
        /* 0.490 (user): not while getting in (state 4) or any other state but seated (9) / standing / walking (1, 2):
           0x57E500 on a guard getting into "buikFor" (killed there, mise18-mesto) left car 0 with state 4, and 0x573154
           read [car+0x21CC] after an F9 teleport (client crash) */
        { u32 st0 = rdf(c->actor + 0x40C); if (st0 != 9 && st0 != 1 && st0 != 2) car = 0; }
        if (car) {
            u32 cf2 = okp(car, 0x2200) ? rdf(car + 0x68) : 0;
            if (okp(cf2, 0x130)) ((void(THISCALL *)(u32, u32))0x0057E500u)(c->actor, cf2);   /* 0.364: let out properly (was: seat cleared, car pointer zeroed, state left in-car) */
            if (rdf(c->actor + 0x98) && okp(car, 0x2200) && rdf(car) == 0x00623618u) ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, rdf(c->actor + 0xAC), 0);
            /* 0.387: only standing / walking (1, 2): a human getting into a car (state 4) with its car zeroed crashed the client
               in 0x573024 (seat 0, car 0: [car+0xD14]) - mise12-mesto, Paulie after a Retry */
            { u32 st = rdf(c->actor + 0x40C); if (rdf(c->actor + 0x98) && (st == 1 || st == 2)) *(u32 *)(c->actor + 0x98) = 0; }
            static u32 nlc; if (nlc++ < 40) { put("NPC \""); putsafe(frame_name(f), 24); put("\" is out of the car on the host -> seat freed here\r\n"); }
        }
    }
    /* 0.226: the weapon in the host's hand. Some NPCs get theirs from commands my frozen scripts never run (parking lot:
       Enemy_gr3_ridic, Enemy_gr4_1..4 armed on the host, empty-handed here: nothing to see, nothing to drop). Give it the
       way HUMAN_ADDWEAPON (0x46EEFE..) does: item {u16 id, ammo, ammo} into the inventory (0x6092B0 on human+0x480),
       refresh (0x57EC20), take it in hand (0x528370 with 0x47B0B0's hand id). */
    {   u32 wid = a->vis >> 16;
        if (wid && wid < 0x100 && !c->dead && a->energy > 0.0f && *(float *)(c->actor + 0x644) > 0.0f && rdf(c->actor + 0x10) == 27
            && *(u16 *)(c->actor + 0x4A0) != (u16)wid && now - c->wtry > 2000) {
            c->wtry = now;
            u32 item[5] = {0, 0, 0, 0, 0};
            *(u16 *)&item[1] = (u16)wid; item[2] = 50; item[3] = 50;
            u32 inv = c->actor + 0x480;
            ((void(THISCALL *)(u32, u32, u32))0x006092B0u)(inv, (u32)&item[1], 0);
            ((void(THISCALL *)(u32))0x0057EC20u)(c->actor);
            u32 hid = ((u32(THISCALL *)(u32, u32))0x0047B0B0u)(inv, 0) & 0xFFFF;
            /* 0.349: 0x47B0B0 is the hand slot itself (inv+0x20 = human+0x4A0): an NPC whose own script had already given
               it the weapon holstered (mise08-hotel upstairs: Enemy, Guard2/3, Bguard*: "hand now 0" again and again) got
               0 here and stayed empty-handed. Take the host's weapon id into the hand. */
            if (hid != wid) hid = wid;
            ((void(THISCALL *)(u32, u32))0x00528370u)(c->actor, hid);
            if (c->wlog++ < 3) { put("NPC \""); putsafe(frame_name(f), 24); put("\" holds weapon "); putn(wid); put(" on the host -> given here, hand now "); putn(*(u16 *)(c->actor + 0x4A0)); put("\r\n"); }
        }
        /* 0.350: in hand by id but no weapon model under the body (mise08-hotel: some armed men upstairs still showed
           empty hands): take it into the hand again, at most 3 times */
        else if (wid && wid < 0x100 && !c->dead && a->energy > 0.0f && *(float *)(c->actor + 0x644) > 0.0f && *(u16 *)(c->actor + 0x4A0) == (u16)wid && now - c->wtry > 3000 && (c->wlog & 0xF0) < 0x30) {
            c->wtry = now;
            att_ent tmp[MAX_ATT]; u32 na = 0;
            att_collect(f, rd(f + 0x154), tmp, &na, 0);
            if (!na) {
                c->wlog += 0x10;
                *(u16 *)(c->actor + 0x4A0) = 0;
                ((void(THISCALL *)(u32, u32))0x00528370u)(c->actor, wid);
                att_collect(f, rd(f + 0x154), tmp, &na, 0);
                put("NPC \""); putsafe(frame_name(f), 24); put("\" had weapon "); putn(wid); put(" in hand but no model: taken again, models now "); putn(na); put("\r\n");
            }
        }
    }
    a->sector[31] = 0;
    if (a->sector[0] && lstrcmpiA(frame_name(rdf(f + 0x120)), a->sector) != 0) {
        u32 scene = g ? rdf(g + 0x10) : 0;
        u32 sec = scene ? ((u32(WINAPI *)(u32, const char *, u32))vfn(scene, 0x58))(scene, a->sector, 0x4FFFF) : 0;
        if (sec) { ((frame_link_t)vfn(f, 0x2C))(f, sec, 0); g_npc_relinks++; }
    }
    /* keep the previous and the latest snapshot; npc_apply_all() interpolates between them */
    for (int k = 0; k < 7; k++) c->a[k] = c->b[k];
    for (u32 j2 = 0; j2 < c->nb; j2++) for (int k = 0; k < 7; k++) c->ba[j2][k] = c->bb[j2][k];
    c->b[0] = a->pos[0]; c->b[1] = a->pos[1]; c->b[2] = a->pos[2];
    for (int k = 0; k < 4; k++) c->b[3 + k] = a->rot[k];
    for (u32 j2 = 0; j2 < c->nb; j2++) {
        c->bmap[j2] = 0xFFFFFFFFu;
        for (u32 i2 = 0; i2 < a->nb; i2++)
            if (c->bh[j2] == a->bones[i2].h) { c->bmap[j2] = i2; for (int k = 0; k < 7; k++) c->bb[j2][k] = a->bones[i2].b[k]; break; }
    }
    c->ta = c->tb; c->tb = now; c->snaps++;
    if (a->energy <= 0.0f && !c->dead && *(float *)(c->actor + 0x644) <= 0.0f) c->dead = 1;
    if (a->energy <= 0.0f && !c->dead) {
        /* The host's copy died. Kill ours the game's own way (lethal hit through the original Hit), so it plays the death,
           drops what it holds and stops blocking. Before this, ours stayed "alive" in a death pose: weapon in hand, solid. */
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
        float *pp = (float *)(c->actor + 0x24);
        float at[3] = {pp[0], pp[1] + 1.4f, pp[2]}, from[3] = {pp[0], pp[1] + 1.4f, pp[2] + 1.0f}, dir[3] = {0.0f, 0.0f, -1.0f}, dmg = 100000.0f;
        c->dead = 1;
        {   /* 0.361: dead in a car (mise10-letiste "acivil" at the wheel of "TruckA"): the hit did not take there (energy
               stayed 25, tried again and again) and the in-car update later read its car through a null pointer (client
               crash 0x57AF9F). Out of the car first, and the chase-car stream lets go of that car. */
            u32 car = rdf(c->actor + 0x98), cf = car ? rdf(car + 0x68) : 0;
            if (car && okp(cf, 0x130)) {
                aic_forget();
                ((void(THISCALL *)(u32, u32))0x0057E500u)(c->actor, cf);
                put("NPC \""); putsafe(frame_name(c->frame), 24); put("\" died in a car on the host: out of it here first"); put(rdf(c->actor + 0x98) ? " (FAILED)\r\n" : "\r\n");
            }
        }
        if (*(float *)(c->actor + 0x644) > 0.0f)
            ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))g_hit_orig)(c->actor, 0, (u32)at, (u32)from, 0, *(u32 *)&dmg, c->actor, 6, (u32)dir);   /* 0.220: the NPC itself as the attacker. With my player it counted as my kill: friends killed in the host's cutscene (parking lot, Players_men) failed my mission */
        /* 0.365: mise10-letiste: the self-hit did not take (Enemy11K 45, Enemy12K 12, Detektiv6 17.5 stayed alive here,
           tried again at every NPC cache rebuild, kept their weapons in hand and shot at me "dead"). An enemy (behaviour
           0x10) is then hit by me, anyone else by the host's stand-in; still alive after that: energy 0 by hand. */
        if (*(float *)(c->actor + 0x644) > 0.0f) {
            u32 beh = rdf(c->actor + 0x5FC), att = (beh & 0x10) && me ? me : 0;
            if (att) ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))g_hit_orig)(c->actor, 0, (u32)at, (u32)from, 0, *(u32 *)&dmg, att, 6, (u32)dir);
            if (*(float *)(c->actor + 0x644) > 0.0f) *(float *)(c->actor + 0x644) = 0.0f;
            put("NPC \""); putsafe(frame_name(c->frame), 24); put("\": the self-hit did not kill it, "); put(att ? "hit by me (an enemy)" : "not an enemy"); put(", energy now "); putf(*(float *)(c->actor + 0x644)); put("\r\n");
        }
        put("NPC \""); putsafe(frame_name(c->frame), 24); put("\" died on the host -> killed here too, energy "); putf(*(float *)(c->actor + 0x644)); put("\r\n");
    }
    if (!c->dead) *(float *)(c->actor + 0x644) = a->energy; /* host is the authority for NPC health */
    npc_hud_health(c->actor);
    if (c->snaps == 1) { /* first one: no previous yet */
        for (int k = 0; k < 7; k++) c->a[k] = c->b[k];
        for (u32 j2 = 0; j2 < c->nb; j2++) for (int k = 0; k < 7; k++) c->ba[j2][k] = c->bb[j2][k];
    }
    g_npc_applied++;
}

/* type-27 human vtable 0x625090, slot 14 (+0x38) = Update(dt) (thiscall, ret 4): 0x51B2F0 runs the AI then the
 * base human update 0x572B80. On the client, actors driven by the host (a packet in the last second) skip it. */
#define HUMAN27_VT_UPDATE 0x006250C8u
static u32 g_upd_orig;
static void THISCALL human27_update(u32 self, u32 dt) {
    g_upd_called++;
    if (g_proxy && self == g_proxy) { g_upd_skipped++; return; } /* host: the client's Tommy is moved by the stream */
    if (g_nstale && is_stale(self)) { g_upd_skipped++; return; }
    if (g_npc_freeze) {   /* 0.122: the host too, for the client's pulled-out drivers it is streamed */
        npc_slot *c = npc_cache_find_actor(self);
        if (c && c->last_rx && GetTickCount() - c->last_rx < 1000) { g_upd_skipped++; return; }   /* 0.195: also dead ones while the host still streams them */
    }
    ((void(THISCALL *)(u32, u32))g_upd_orig)(self, dt);
}
static void install_update_hook(void) {
    u32 cur = *(u32 *)HUMAN27_VT_UPDATE, old;
    if (cur != 0x0051B2F0u) { put("update hook: slot holds "); putx(cur); put(", expected 0x51b2f0: not installed\r\n"); return; }
    g_upd_orig = cur;
    if (!VirtualProtect((void *)HUMAN27_VT_UPDATE, 4, 0x04, &old)) { put("update hook: VirtualProtect failed\r\n"); return; }
    *(u32 *)HUMAN27_VT_UPDATE = (u32)human27_update;
    VirtualProtect((void *)HUMAN27_VT_UPDATE, 4, old, &old);
    put("update hook: type-27 Update (vtable 0x625090 +0x38) hooked\r\n");
}

static u32 g_retry_pending; static float g_retry_pos[3];
/* 0.128: host: Retry picked in one of the game's own game-over menus (arrest 0x49A459, death 0x5A52FF / 0x5A53F8).
   The arrest one's mission+0x48 = 3 was consumed before status_tick saw it (0.127: Retry 0x4FD, no new epoch, the
   client waited for ever). */
static void menu_retry_check(u32 r) {
    if (g_role != 0 || !(r == 0x4FD || r == 0x13)) return;
    if (g_menu_caller != 0x0049A459u && g_menu_caller != 0x005A52FFu && g_menu_caller != 0x005A53F8u) return;
    if (g_retry_pending) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, f = me ? rdf(me + 0x68) : 0;
    g_retry_pending = GetTickCount(); if (!g_retry_pending) g_retry_pending = 1;
    for (int k = 0; k < 3; k++) g_retry_pos[k] = f ? ((float *)(f + 0x40))[k] : 0;
    put("epoch: host picked Retry in the game-over menu from "); putx(g_menu_caller); put("\r\n");
    if (g_keep_mode == 2 && g_keep_model[0]) g_retry_cc_t = GetTickCount() | 1;   /* 0.204: also my own game-over menu */
    ej_arm(g_scene_t, "Retry");
    for (int k = 0; k < 32; k++) g_retry_wheel[k] = g_last_wheel[k];   /* 0.211 */
}
/* 0.237: F4 = Retry for the host, any time in a mission (no failure needed): the same as picking Retry in the game-over
   menu (mission+0x3665 = 0, mission+0x48 = 3 -> the mission loop loads the last autosave; the client follows the new
   epoch like after any host Retry). Only while the game window is in front, edge-triggered, 4 s apart. */
/* 0.238 diagnostic: where is the 60 km/h speed limit (police "speeding", the F5 limiter)? Every 15 s, list the offsets of
   floats that look like it (60, 16.67 m/s, 40 mph = 17.88 m/s, 64.4) in the mission object, its police manager (+0x2DA0)
   and the car I sit in. */
static void speed_scan(u32 now, u32 m, u32 me) {
    /* 0.239: the 0.238 scan found the car's 60 km/h at car actor +0x1560 (the only 60 in the car, the mission and the
       police manager): the F5 limiter and, probably, the police speeding limit. Every 0.5 s the car I sit in, still at 60,
       gets 90 km/h, on both machines (each has its own police and limiter). Other values are left alone. */
    static u32 last, mis, nlog;
    if (now - last < 500) return;
    last = now;
    if (m != mis) { mis = m; }
    /* only the car I sit in: traffic may drive by the same value */
    u32 ch = 0, c = me ? rdf(me + 0x98) : 0;
    if (okp(c, 0x1564) && rdf(c + 0x10) == 4) {
        float *lim = (float *)(c + 0x1560);
        if (*lim > 59.99f && *lim < 60.01f) { *lim = 90.0f; ch++; }
    }
    if (ch && nlog < 20) { nlog++; put("SPEEDLIMIT: "); putn(ch); put(" my car 60 -> 90 km/h (+0x1560)\r\n"); }
}
static void hud_text(const char *t);
/* 0.481: host crash 0x5C3B48 (collision grid cell of a dead object) at CAR_SETSPECCOLL "TruckB", 1 (mise18-mesto
   "prepinac_kolize_nakladak") after an F3 Retry taken while the truck's special collision was on: the reload left its
   special collision objects (car +0x1FE4, 0x48 each) in grid cells that no longer exist. Before every Retry / restart
   this mod starts, special collision is turned off on every car (0x4CDB10(car, 0), what CAR_SETSPECCOLL 0 does). */
static void speccoll_off_all(u32 m) {
    if (!m) return;
    static u32 acts[2048]; u32 n = npc_list_game(m, acts, 2048);
    for (u32 i = 0; i < n; i++) {
        u32 c = acts[i];
        if (!okp(c, 0x2200) || rdf(c) != 0x00623618u || !*(u8 *)(c + 0x1FAA) || !*(u8 *)(c + 0x1FAB)) continue;
        /* 0.484: only mise18-mesto's "TruckB" (the known case): the same call on mise18-pristav's "TruckA2" / "TruckB2"
           crashed the host at 0x5C38C6 (their special collision objects were not in the grid) */
        if (lstrcmpiA(frame_name(rdf(c + 0x68)), "TruckB") != 0) continue;
        ((u32(THISCALL *)(u32, u32))0x004CDB10u)(c, 0);
        put("SPECCOLL: \""); putsafe(frame_name(rdf(c + 0x68)), 24); put("\" special collision off before the reload\r\n");
    }
}
static void host_retry_key(u32 now, u32 m, u32 me) {
    static int was; static u32 last;
    int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd && !chat_busy();
    int down = fg && (GetAsyncKeyState(0x72 /* VK_F3 (0.238: F4 was next to F5, the speed limiter) */) & 0x8000) ? 1 : 0;
    int edge = down && !was; was = down;
    if (!edge || g_role != 0 || !m || !me) return;
    if (now - last < 4000 || g_retry_pending || g_reload_t || rdf(m + 0x48) != 0) return;
    last = now;
    /* 0.262: host crash at Retry while sitting in the client's coop car (a car this mod made; the reload frees it under
       the player). Not from inside it: get out first. */
    { u32 c = rdf(me + 0x98);
      if (c && (c == g_cc_car || cc_is_old(c) || rdf(c + 0x68) && frame_name(rdf(c + 0x68)) && frame_name(rdf(c + 0x68))[0] == 'c' && frame_name(rdf(c + 0x68))[1] == 'o' && frame_name(rdf(c + 0x68))[2] == 'o' && frame_name(rdf(c + 0x68))[3] == 'p')) {
          hud_text("Retry: get out of the client's car first"); put("RETRYKEY: refused, I sit in the client's car\r\n"); return; } }
    u32 f = rdf(me + 0x68);
    g_retry_pending = now ? now : 1;
    for (int k = 0; k < 3; k++) g_retry_pos[k] = f ? ((float *)(f + 0x40))[k] : 0;
    if (g_keep_mode == 2 && g_keep_model[0]) g_retry_cc_t = now | 1;
    ej_arm(g_scene_t, "Retry");
    for (int k = 0; k < 32; k++) g_retry_wheel[k] = g_last_wheel[k];
    speccoll_off_all(m); *(u8 *)(m + 0x3665) = 0; *(u32 *)(m + 0x48) = 3;
    cars_forget_all();   /* 0.386: at once (the reload frees the cars this very tick; the "Retry seen" step comes a tick later) */
    put("RETRYKEY: host pressed F3 -> Retry (mission+0x48 = 3)\r\n"); flush();
}
/* 0.245: F9 = go to Salieri's bar (Little Italy), on foot or with the car I drive, on both machines. The spot is the
   street 16 m east of the bar's door (the end-of-mission-1 checkpoint was at -1740.75, -6.15, -4.32, reached driving
   west along z = -4.5). The car keeps its heading; its simulation is moved with the frame (car_sim_follow). */
static void car_sim_follow(u32 car);
typedef struct { u32 magic; u8 waiting, playing, skipwant, pad; u32 pad2, pad3, csid; } pkt_cs;   /* 0.244: csid = hash of the cutscene file (RECLOAD/RECLOADFULL arg) */   /* 0.157: 16 bytes: net_tick drops packets under 12 bytes (0.156: both sides waited for ever) */
static pkt_cs g_cs_peer; static u32 g_cs_peer_busy_t, g_cs_peer_skip_t, g_cs_peer_skip_id; static u32 g_cs_peer_t, g_cs_wait_t, g_cs_skipwant, g_cs_autoskip, g_cs_hold_last;
/* 0.247: the new-game intro video (script op 0x165 PLAY_AVI_INTRO -> 0x55D460 "intro" -> LS3DF video player, vtable
   LS3DF+0x9D670: +0x50 = the blocking play loop 0x10074D70, +0x2C = state (1 = stopped) 0x10074700, +0x18 = stop
   0x10074270). Each machine plays it on its own; on one PC only the window in front can skip it, so the other player
   waited at the next cutscene until this one's video ended. Now: while my video plays and the other player is already
   waiting at a cutscene, my video is stopped (the loop asks +0x2C every frame: the stop is done there, on the game
   thread, as the skip key would). */
static u32 g_avi_orig50, g_avi_orig2c, g_avi_stop;
static volatile u32 g_avi_player, g_avi_t, g_avi_skipped;
static u32 WINAPI avi_state_wrap(u32 self) {
    if (self && self == g_avi_player && !g_avi_skipped && g_role >= 0 && GetTickCount() - g_avi_t > 1500 &&
        g_cs_peer.waiting && GetTickCount() - g_cs_peer_t < 3000) {
        g_avi_skipped = 1;
        put("AVI: the other player is already waiting at the next cutscene -> my intro video is skipped\r\n");
        ((u32(WINAPI *)(u32))g_avi_stop)(self);
    }
    return ((u32(WINAPI *)(u32))g_avi_orig2c)(self);
}
static u32 WINAPI avi_play_wrap(u32 self) {
    /* 0.249: in co-op the new-game intro video (intro.bik, from the script's PLAY_AVI_INTRO) is not played at all, on
       both machines: straight on to the first cutscene. The start-up logos are left alone. */
    if (g_role >= 0 && g_avi_script_t && GetTickCount() - g_avi_script_t < 3000) {
        g_avi_script_t = 0;
        put("AVI: co-op: the intro video is not played\r\n"); flush();
        return 0;
    }
    g_avi_skipped = 0; g_avi_t = GetTickCount(); g_avi_player = self;
    put("AVI: video started (role "); putn((u32)g_role); put(", script mark "); putn(g_avi_script_t ? GetTickCount() - g_avi_script_t : 0xFFFFFFFFu); put(" ms ago)\r\n"); flush();
    u32 r = ((u32(WINAPI *)(u32))g_avi_orig50)(self);
    g_avi_player = 0;
    put("AVI: video ended\r\n");
    return r;
}
static void install_avi_hook(void) {
    u32 b = (u32)GetModuleHandleA("LS3DF.dll");
    if (!b) { put("AVI: LS3DF.dll not found, no video hook\r\n"); return; }
    u32 *vt = (u32 *)(b + 0x9D670);
    if (IsBadReadPtr(vt, 0x60) || vt[0x50 / 4] != b + 0x74D70 || vt[0x2C / 4] != b + 0x74700 || vt[0x18 / 4] != b + 0x74270) {
        put("AVI: video player vtable not as expected, no video hook\r\n"); return;
    }
    g_avi_orig50 = vt[0x50 / 4]; g_avi_orig2c = vt[0x2C / 4]; g_avi_stop = vt[0x18 / 4];
    u32 old;
    if (!VirtualProtect(&vt[0x2C / 4], 0x28, 0x04 /* PAGE_READWRITE */, &old)) { put("AVI: VirtualProtect failed\r\n"); return; }
    vt[0x2C / 4] = (u32)avi_state_wrap; vt[0x50 / 4] = (u32)avi_play_wrap;
    VirtualProtect(&vt[0x2C / 4], 0x28, old, &old);
    put("AVI: video hook installed\r\n");
}
/* 0.250: move my player (or the car I drive) to tgt, the way ACTOR_SETPOS does (see bar_tp_key). 0 = not possible. */
/* 0.272: the mission's script objects (+0xF0..+0xF4) include "load <mission>..." / "load z <mission>...": which mission */
static int mission_is(const char *pre) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) return 0;
    u32 b = rdf(m + 0xF0), e = rdf(m + 0xF4);
    if (!b || e < b || (e - b) / 4 > 4096) return 0;
    for (u32 q = b; q < e; q += 4) {
        u32 x = rdf(q); if (!okp(x, 0x70)) continue;
        u32 fr = rdf(x + 0x68); if (!okp(fr, 0x104)) continue;
        const char *t = frame_name(fr); if (!t || IsBadReadPtr(t, 16)) continue;
        if (t[0] != 'l' || t[1] != 'o' || t[2] != 'a' || t[3] != 'd' || t[4] != ' ') continue;
        t += 5; if (t[0] == 'z' && t[1] == ' ') t += 2;
        int k = 0; while (pre[k] && t[k] == pre[k]) k++;
        if (!pre[k]) return 1;
    }
    return 0;
}
static int tp_me(u32 me, const float *tgt, const char *tag) {
    u32 car = rdf(me + 0x98), obj = 0;
    if (car && okp(car, 0x2200) && rdf(car + 0x10) == 4) {
        if (rdf(me + 0xAC) != 0) { put(tag); put(": only the driver can take the car\r\n"); return 0; }
        obj = car;
    } else obj = me;
    u32 f = rdf(obj + 0x68);
    if (!okp(f, 0x130)) return 0;
    u32 par = rdf(f + 0x120);
    float pw[3] = { 0, 0, 0 };
    if (okp(par, 0x50)) { pw[0] = *(float *)(par + 0x40); pw[1] = *(float *)(par + 0x44); pw[2] = *(float *)(par + 0x48); }
    float loc[3] = { tgt[0] - pw[0], tgt[1] - pw[1], tgt[2] - pw[2] };
    /* 0.247: the way the game's own ACTOR_SETPOS (op 0x6D, 0x470EEF) moves an actor. 0.245 only moved the frame and
       shifted the car's sim (car_sim_follow): the driven car's physics put it back (it only rolled back a bit). Here:
       actor+0x24 = position, frame position + update, scene re-filing (0x47ADF0 on game+0x10), and for a car (type 4)
       0x4C31E0(sim, 0) and 0x422EE0(car), which copies the frame's matrix into the sim (0x4C3420). */
    { float *ap = (float *)(obj + 0x24); ap[0] = tgt[0]; ap[1] = tgt[1]; ap[2] = tgt[2]; }
    ((frame_set_pos_t)FN_SET_POS)(f, loc);
    ((frame_update_t)vfn(f, 0x18))(f);
    { u32 g = rdf(0x0063788Cu), sc = g ? rdf(g + 0x10) : 0;
      if (sc && rdf(sc)) ((void(THISCALL *)(u32, u32))0x0047ADF0u)(sc, f); }
    if (obj == car) {
        ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
        ((void(THISCALL *)(u32))0x00422EE0u)(car);
    }
    put(tag); put(obj == car ? ": moved with my car to " : ": moved on foot to "); putf(tgt[0]); put(" "); putf(tgt[1]); put(" "); putf(tgt[2]); put("\r\n");
    return 1;
}
static void bar_tp_key(u32 now, u32 m, u32 me) {
    static int was; static u32 last;
    int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd && !chat_busy();
    int down = fg && (GetAsyncKeyState(0x78 /* VK_F9 */) & 0x8000) ? 1 : 0;
    int edge = down && !was; was = down;
    if (!edge || !m || !me || now - last < 2000 || g_reload_t || g_dark || cs_playing()) return;
    last = now;
    static const float tgt[3] = { -1724.2f, -5.9f, -4.6f };
    tp_me(me, tgt, "BARTP: F9 -> Salieri's bar");
}
/* 0.253: F10 (client only): to the host. Placed one car's gap behind it (9 m from its centre: half a car, a car, half
   a car), behind = against the way the host last moved (its pos stream, a step every 2 m); with no movement seen yet,
   9 m along x. With my car if I drive it (tp_me, as F9). */
static float g_hdir[2]; static int g_hdir_ok;
static void host_dir_track(void) {
    static float lp[2]; static int have;
    if (!g_rx) return;
    float dx = g_rpos[0] - lp[0], dz = g_rpos[2] - lp[1], d2 = dx * dx + dz * dz;
    if (!have || d2 > 400.0f * 400.0f) { lp[0] = g_rpos[0]; lp[1] = g_rpos[2]; have = 1; return; }   /* first sample / a jump */
    if (d2 < 4.0f) return;
    float d = x87_sqrt(d2);
    g_hdir[0] = dx / d; g_hdir[1] = dz / d; g_hdir_ok = 1;
    lp[0] = g_rpos[0]; lp[1] = g_rpos[2];
}
static void host_tp_key(u32 now, u32 m, u32 me) {
    static int was; static u32 last;
    host_dir_track();
    int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd && !chat_busy();
    int down = fg && (GetAsyncKeyState(0x79 /* VK_F10 */) & 0x8000) ? 1 : 0;
    int edge = down && !was; was = down;
    if (!edge || g_role < 0 || !m || !me || now - last < 2000 || g_reload_t || g_dark || cs_playing()) return;
    last = now;
    if (!g_rx || now - g_tb > 2000) { put("HOSTTP: F10: no fresh position of the other player\r\n"); return; }
    /* 0.289: while a checkpoint / scene-exit waits for both players ("Both players must be..."), on foot only: a car
       teleported into a cutscene start upset its cameras. In the car: refused with a hint. On foot: 1.5 m from the other
       player (9 m could be outside the 6 m checkpoint circle). Elsewhere unchanged (with the car, 9 m behind). */
    int cpw = checkpoint_wait(now);
    /* 0.421 (user): mise15-mesto (Sergio chase to the port): F10 also in a car at the checkpoint (two games, one driver
       each): the car goes 8 m behind the host */
    if (cpw && rdf(me + 0x98) && chase_part()) {
        float bx = g_hdir_ok ? -g_hdir[0] : 1.0f, bz = g_hdir_ok ? -g_hdir[1] : 0.0f;
        float tgt[3] = { g_rpos[0] + bx * 8.0f, g_rpos[1] + 1.0f, g_rpos[2] + bz * 8.0f };
        tp_me(me, tgt, "HOSTTP: F10 in my car -> behind the other player at the checkpoint (mise15-mesto)"); return;
    }
    if (cpw && rdf(me + 0x98)) { hud_text("Get out of the car to teleport to the checkpoint"); put("HOSTTP: F10 refused: checkpoint wait, I am in a car\r\n"); return; }
    float gap = cpw ? 1.5f : 4.5f;   /* 0.292: 9 -> 4.5 m */
    float bx = g_hdir_ok ? -g_hdir[0] : 1.0f, bz = g_hdir_ok ? -g_hdir[1] : 0.0f;
    float tgt[3] = { g_rpos[0] + bx * gap, g_rpos[1] + 1.0f, g_rpos[2] + bz * gap };   /* 0.292: 1 m up (0.3 m: sometimes sunk into the road) */
    tp_me(me, tgt, cpw ? "HOSTTP: F10 -> to the other player at the checkpoint (on foot)" : g_hdir_ok ? "HOSTTP: F10 -> behind the other player" : "HOSTTP: F10 -> next to the other player (its heading not known yet)");
}
/* 0.258 (0.257's F11 removed): the host could not get into the client's car by any door. Host log, its copy of the
   client's coop_car: "peer left ... points re-registered mask 0x0 -> 0x0 -> 0x0": not one door registered, while the
   same steps give "0x0 -> 0x0 -> 0xf" on the mission's car. 0x429580(car, 0) registers door entry k (car+0x21CC, 0xA0
   each) only when its +0xC is set and bit k of car+0x21C4 (allowed doors; the game's car reset 0x422EE0 sets it to -1)
   is set. The coop_car copy is built by us, never reset by the game, and fed the driver's saved state. Before every
   door (re)registration on a car the other player drives or drove: every entry +0xC = 1 and +0x21C4 = -1. */
static void car_doors_allow(u32 car) {
    if (!okp(car, 0x2200)) return;
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
    if (n > 8 || !b || IsBadReadPtr((void *)b, n * 0xA0)) return;
    u32 a0 = rdf(car + 0x21C4), en = 0;
    for (u32 k = 0; k < n; k++) { if (*(u8 *)(b + k * 0xA0 + 0xC)) en |= 1u << k; *(u8 *)(b + k * 0xA0 + 0xC) = 1; }
    *(u32 *)(car + 0x21C4) = 0xFFFFFFFFu;
    static u32 logged; if (logged < 20 && (a0 != 0xFFFFFFFFu || en != (1u << n) - 1)) { logged++; put("DOORS: \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\" had allowed "); putx(a0); put(" usable "); putx(en); put(" of "); putn(n); put(" doors: all allowed now\r\n"); }
}
/* 0.250: end of mission 1: the host's cutscene record01b drives the mission's taxi (with the host's Tommy in it) from the
   bar to -1622, 35.7. Replayed here it drove my copy of that taxi, empty: I sat in my own car (coop_car) at the bar,
   125 m away; the next cutscene's picture was wrong here and the scene exit (CHANGE_MISSION) waited for both players
   for ever. While I follow the host's cutscenes (g_cs_replay_hold): if the host is more than 60 m away and has stood
   still for 1.5 s, I am moved next to it (2.5 m aside), with my car if I drive it. At most every 10 s. */
static void cs_follow_tp(u32 now, u32 me) {
    static float hp[3]; static u32 still_t, last_tp;
    if (g_role != 1 || !me || !g_cs_replay_hold || g_reload_t || g_dark || g_restart_pending) { still_t = 0; return; }
    if (!g_rx || now - g_tb > 1000) { still_t = 0; return; }
    float mv = (g_rpos[0] - hp[0]) * (g_rpos[0] - hp[0]) + (g_rpos[2] - hp[2]) * (g_rpos[2] - hp[2]);
    if (mv > 1.0f) { hp[0] = g_rpos[0]; hp[1] = g_rpos[1]; hp[2] = g_rpos[2]; still_t = now; return; }
    if (!still_t || now - still_t < 1500 || now - last_tp < 10000) return;
    float *mp = player_pos(); if (!mp) return;
    float dx = mp[0] - hp[0], dz = mp[2] - hp[2];
    if (dx * dx + dz * dz < 60.0f * 60.0f) return;
    last_tp = now;
    float tgt[3] = { hp[0] + 2.5f, hp[1] + 0.3f, hp[2] };
    put("CSFOLLOW: the host is "); putn((u32)x87_sqrt(dx * dx + dz * dz)); put(" m away after its cutscene\r\n");
    {   /* 0.346: a passenger is taken out first (mise07b end: the cutscene sent the car I rode in, alone in seat 3, to
           y -143835; "only the driver can take the car", the mission change waited for ever for both within 10 m) */
        u32 car = rdf(me + 0x98), cf = car ? rdf(car + 0x68) : 0;
        if (car && rdf(me + 0xAC) != 0 && okp(cf, 0x130)) {
            ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
            put(rdf(me + 0x98) ? "CSFOLLOW: getting out FAILED\r\n" : "CSFOLLOW: out of the car I rode in\r\n");
        }
    }
    tp_me(me, tgt, "CSFOLLOW");
}
static void status_tick(u32 now, u32 player) {
    if (g_role != 0 || g_sock == 0xFFFFFFFFu) return;
    static u32 had_player;
    if (player && !had_player) { g_epoch++; g_epoch_t = GetTickCount(); g_epoch_retry = g_retry_pending ? 1 : 0; g_retry_pending = 0; put("epoch: host mission start #"); putn(g_epoch); put("\r\n"); g_last_status = 0; }
    /* 0.101: a Retry can rebuild the mission without the player object ever going away (same pointer before and after):
       then the epoch did not move and the client waited for the host for ever. After the host picked Retry: a new epoch
       once the player was carried more than 20 m (to the start / autosave point), or after 8 s at the latest. */
    {   /* 0.102: the game's own mission-failed menu (an NPC died, not our team-down wipe) also answers Retry by
           mission+0x48 = 3: catch that too (0.101 only knew our own menu) */
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
        if (m && rdf(m + 0x48) == 3 && !g_retry_pending) {
            u32 f = player ? rdf(player + 0x68) : 0; g_retry_pending = now ? now : 1;
            for (int k = 0; k < 3; k++) g_retry_pos[k] = f ? ((float *)(f + 0x40))[k] : 0;
            put("epoch: host Retry seen (mission+0x48 = 3)\r\n");
            if (g_keep_mode == 2 && g_keep_model[0]) g_retry_cc_t = GetTickCount() | 1;   /* 0.202 */
            ej_arm(g_scene_t, "Retry"); encarry_arm_restart();
            for (int k = 0; k < 32; k++) g_retry_wheel[k] = g_last_wheel[k];   /* 0.211 */
            coop_hide_old("Retry");
            cars_forget_all();   /* 0.191: the reload frees cars (the coop car) while the player pointer stays */
            g_scene_t = now ? now : 1;   /* 0.181: the player pointer often stays: count the Retry as a new scene */
        }
    }
    if (player && g_retry_pending) {
        u32 f = rdf(player + 0x68); float *w = f ? (float *)(f + 0x40) : 0;
        float dx = w ? w[0] - g_retry_pos[0] : 0, dz = w ? w[2] - g_retry_pos[2] : 0;
        if (dx * dx + dz * dz > 400.0f || now - g_retry_pending > 8000) {
            g_retry_pending = 0; g_epoch++; g_epoch_retry = 1; put("epoch: host mission start #"); putn(g_epoch); put(" (retry)\r\n"); g_last_status = 0;
            g_scene_t = now ? now : 1;
        }
    }
    had_player = player != 0;
    if (now - g_last_status < 500) return;
    g_last_status = now;
    pkt_status st = {STATUS_MAGIC, g_epoch, player != 0, g_epoch_retry};
    sendto(g_sock, &st, sizeof(st), 0, &g_peer, sizeof(g_peer));
    {   u32 hu[4] = { 0x31445548u /* "HUD1" */, rdf(0x006BF980u + 0x40A4), player != 0,
                      player && *(float *)(player + 0x644) <= 0.0f };   /* 0.175: my HUD flags; 0.178: [3] = my player is dead */
        sendto(g_sock, hu, sizeof(hu), 0, &g_peer, sizeof(g_peer)); }
}
static void status_recv(void *buf, int len) {
    pkt_status *st = (pkt_status *)buf;
    if (len != (int)sizeof(pkt_status) || st->magic != STATUS_MAGIC) return;
    if (st->epoch != g_host_epoch) {
        g_host_epoch = st->epoch; g_host_epoch_t = GetTickCount();
        put("epoch: host is in mission start #"); putn(g_host_epoch);
        put(g_host_epoch_t > g_my_start_t && g_my_start_t ? " (started after this client)\r\n" : "\r\n");
        if (!g_restart_pending && g_seen_ep && g_host_epoch > g_seen_ep && st->retry) {
            /* 0.102: the host restarted without our failure path (its own menu after an NPC died): the client was not
               dark, did not wait, and stayed where it was. Follow it the same way. */
            g_restart_pending = 1; g_end_epoch = g_seen_ep;
            put("epoch: host restarted the mission on its own -> restarting here too\r\n");
        }
        g_seen_ep = g_host_epoch;
        if (g_restart_pending && g_host_epoch > g_end_epoch) {
            u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
            g_restart_pending = 0;
            /* The mission loop 0x5BE750 reads mission+0x48 each frame: 1 = leave the mission (passed: the caller loads the
               next one; failed: back out of the game), 3 = clear game+0x70/+0x74 and 0x606150 (this 0x6D4628) = load the
               last autosave "savegame\\mafia%03d.%03d", which is what Retry does. */
            if (m) { speccoll_off_all(m); *(u8 *)(m + 0x3665) = 0; *(u32 *)(m + 0x48) = 3; g_reload_t = GetTickCount(); if (!g_reload_t) g_reload_t = 1; ej_arm(g_scene_t, "restart"); encarry_arm_restart(); put("restart: host is back, loading the last autosave like Retry (mission+0x48 = 3)\r\n"); if (g_keep_mode == 2 && g_keep_model[0]) g_retry_cc_t = GetTickCount() | 1; coop_hide_old("restart"); cars_forget_all(); }
        }
    }
}

/* bone layout (as in the packets): quat [0..3], pos [4..6] */
static void lerp_bone(const float *a, const float *b, float t, float *out) {
    float dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3], sgn = dot < 0.0f ? -1.0f : 1.0f, n = 0;
    for (int k = 0; k < 4; k++) { out[k] = a[k] + (b[k] * sgn - a[k]) * t; n += out[k] * out[k]; }
    if (n > 0.000001f) { float r = 1.0f / x87_sqrt(n); for (int k = 0; k < 4; k++) out[k] *= r; }
    for (int k = 4; k < 7; k++) out[k] = a[k] + (b[k] - a[k]) * t;
}
/* root layout: pos [0..2], quat [3..6] */
static void lerp7(const float *a, const float *b, float t, float *out) {
    for (int k = 0; k < 3; k++) out[k] = a[k] + (b[k] - a[k]) * t;
    float dot = a[3] * b[3] + a[4] * b[4] + a[5] * b[5] + a[6] * b[6], sgn = dot < 0.0f ? -1.0f : 1.0f, n = 0;
    for (int k = 3; k < 7; k++) { out[k] = a[k] + (b[k] * sgn - a[k]) * t; n += out[k] * out[k]; }
    if (n > 0.000001f) { float r = 1.0f / x87_sqrt(n); for (int k = 3; k < 7; k++) out[k] *= r; }
}
/* client, base hook: move every host-driven NPC between its last two snapshots (at most every 16 ms) */
static void npc_apply_all(u32 now) {
    static u32 last;
    if (!g_npc_on || now - last < 16) return;
    last = now;
    {   /* 0.320: an actor the game freed since the cache was built (a cutscene's actors at its end/skip) must not be written:
           every cached actor about to be moved has to be in the game's actor list still, else the cache is rebuilt now.
           Also rebuilt when a cutscene starts or ends. */
        static int was_cs = -1;
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, pl = m ? rdf(m + 0xE4) : 0;
        if (!m || !pl) return;
        int cs = cs_playing() ? 1 : 0, rebuild = 0;
        if (cs != was_cs) { if (was_cs >= 0) rebuild = 2; was_cs = cs; }
        if (!rebuild) {
            static u32 acts[1024]; u32 n = npc_list(m, acts, 1024);
            for (u32 i = 0; i < g_nc_n && !rebuild; i++) {
                npc_slot *c = &g_nc[i];
                if (!c->snaps || now - c->last_rx > 1000) continue;
                u32 j = 0; for (; j < n && acts[j] != c->actor; j++) ;
                if (j == n || rdf(c->actor + 0x68) != c->frame) rebuild = 1;
            }
        }
        if (rebuild) {
            static u32 nl; if (nl++ < 30) put(rebuild == 2 ? "NPC: cutscene changed, cache rebuilt\r\n" : "NPC: a cached actor is gone, cache rebuilt\r\n");
            npc_cache_build(now, m, pl);
            return;
        }
    }
    static u32 g_stale_lt; int stale_tick = now - g_stale_lt >= 1000; if (stale_tick) g_stale_lt = now;   /* 0.374 */
    for (u32 i = 0; i < g_nc_n; i++) {
        npc_slot *c = &g_nc[i];
        /* 0.374: a friend (behaviour 0x2) the host no longer streams (it went out of the host's range: mise11-mesto "Kasar2"
           walked home and stayed there) is kept at its last place here, once a second. Its own AI here kept following
           me, got into our car and came to the bar with us, though on the host it stood at home. */
        if (c->snaps && !c->dead && now - c->last_rx > 5000 && (rdf(c->actor + 0x5FC) & 0x2) && okp(c->frame, 0x50)) {
            if (stale_tick) {
                float *w = (float *)(c->frame + 0x40), dx = w[0] - c->b[0], dz = w[2] - c->b[2];
                if (dx * dx + dz * dz > 225.0f) {
                    u32 car = rdf(c->actor + 0x98), cf = car && okp(car, 0x2200) ? rdf(car + 0x68) : 0;
                    if (car && okp(cf, 0x130)) ((void(THISCALL *)(u32, u32))0x0057E500u)(c->actor, cf);
                    if (!rdf(c->actor + 0x98)) {
                        ((frame_set_pos_t)FN_SET_POS)(c->frame, c->b);
                        { float *ap = (float *)(c->actor + 0x24); ap[0] = c->b[0]; ap[1] = c->b[1]; ap[2] = c->b[2]; }
                        ((frame_update_t)vfn(c->frame, 0x18))(c->frame);
                        if (!(c->wlog & 0x100)) { c->wlog |= 0x100; put("NPC \""); putsafe(frame_name(c->frame), 24); put("\": the host no longer streams it, kept at its last place there\r\n"); }
                    }
                }
            }
            continue;
        }
        if (!c->snaps || now - c->last_rx > 1000) continue;   /* 0.195: dead ones too: their fall comes from the host's stream (client cops died standing) */
        float t = 1.0f;
        if (c->snaps > 1 && c->tb > c->ta) { t = (float)(now - c->tb) / (float)(c->tb - c->ta); if (t > 1.0f) t = 1.0f; if (t < 0.0f) t = 0.0f; }
        float v[7];
        lerp7(c->a, c->b, t, v);
        ((frame_set_rot_t)FN_SET_ROT)(c->frame, v + 3);
        ((frame_set_pos_t)FN_SET_POS)(c->frame, v);
        /* the actor's own position (+0x24..+0x2C): Update (0x572B80) copies it into frame+0x80 every tick; with Update
           suppressed it stayed where the NPC was, and the game's hit tests for actors appear to start from it */
        { float *ap = (float *)(c->actor + 0x24); ap[0] = v[0]; ap[1] = v[1]; ap[2] = v[2]; }
        for (u32 j = 0; j < c->nb; j++) {
            if (c->bmap[j] == 0xFFFFFFFFu) continue;
            lerp_bone(c->ba[j], c->bb[j], t, v);
            ((frame_set_rot_t)FN_SET_ROT)(c->bone[j], v);
            ((frame_set_pos_t)FN_SET_POS)(c->bone[j], v + 4);
        }
        ((frame_update_t)vfn(c->frame, 0x18))(c->frame);
        /* Hit spheres: 0x576040 (fastcall, actor) copies each bone's world position (+0x68C bone frames) into the actor's hit
           spheres (+0x688, count +0x690) and re-registers them in the collision grid (0x5C3AC0). Human Update calls it; with
           Update suppressed the spheres stayed where the NPC last stood, so bullets missed once it moved. */
        {   /* 0.87: an NPC sitting in the car I am in (host's companions boarding it): its spheres would sit inside the car
               and hold it (as the proxy's did on the host). Within 2 m of my car's centre they go 1 km down instead. */
            u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, me = mm ? rdf(mm + 0xE4) : 0, car = me ? rdf(me + 0x98) : 0;
            u32 cf = okp(car, 0x70) && rdf(car + 0x10) == 4 ? rdf(car + 0x68) : 0;
            float *cw = cf ? (float *)(cf + 0x40) : 0, *nw = (float *)(c->frame + 0x40);
            float dx = cw ? nw[0] - cw[0] : 99.0f, dz = cw ? nw[2] - cw[2] : 99.0f;
            /* 0.98: 2 m was too tight: at speed the NPC (interpolated, behind the car) came out of it, its spheres turned
               solid inside the car (crash when mounting a kerb). Now: seated in a car (+0x98) or within 4 m. */
            u32 ncar = rdf(c->actor + 0x98);
            /* 0.249: client crash here (0x177A0, reading 0x41A00010): +0x98 held 20.0f, not a car: the actor was no longer
               this NPC (freed / reused at the start of mission 1, right when I moved into my own car). */
            if (!okp(ncar, 0x14)) ncar = 0;
            if (rdf(c->actor + 0x68) != c->frame) { g_npc_applied++; continue; }
            /* 0.227: a dead one: its spheres went on being moved onto the corpse every frame (and 0.223 switched them on),
               so the body stayed solid here: the client could not walk over it. Off and 1 km down, like in a car. */
            int dead_here = c->dead || *(float *)(c->actor + 0x644) <= 0.0f;
            if (dead_here) {
                *(u8 *)(c->actor + 0x694) = 0;
                u32 sb = rdf(c->actor + 0x688), sn = rdf(c->actor + 0x690);
                for (u32 k = 0; sb && k < sn && k < 64; k++) { u32 sp = rdf(sb + k * 4); if (sp && !IsBadReadPtr((void *)(sp + 0x10), 12)) ((float *)(sp + 0x10))[1] = -1000.0f; }
            } else
            /* 0.261: also when the host has it sitting in a car I see driven by the peer (Molotov Party: Paulie in the host's
               "auto"; here he stands inside that car, solid, and my "get in" at its doors went nowhere) */
            if ((cw && ((ncar && rdf(ncar + 0x10) == 4) || dx * dx + dz * dz < 16.0f)) || npc_in_peer_car(nw)) {
                u32 sb = rdf(c->actor + 0x688), sn = rdf(c->actor + 0x690);
                for (u32 k = 0; sb && k < sn && k < 64; k++) { u32 sp = rdf(sb + k * 4); if (sp && !IsBadReadPtr((void *)(sp + 0x10), 12)) ((float *)(sp + 0x10))[1] = -1000.0f; }
            } else {
                /* 0.194: the client's roadblock / police-car cops (pool humans "rbcop_*") had no hit spheres (COPDIAG: sph=0
                   here, 2 on the host): the game makes them (0x575CA0, thiscall human: 2 spheres at +0x688, bones +0x68C)
                   when a cop is deployed, which only the host's police does. Bullets went through. Make them once. */
                if (!rdf(c->actor + 0x690) && !rdf(c->actor + 0x688) && rdf(c->actor + 0x10) == 27) {
                    ((void(THISCALL *)(u32))0x00575CA0u)(c->actor);
                    static u32 nmk; if (nmk++ < 40) { put("NPC: hit spheres made for \""); putsafe(frame_name(c->frame), 24); put("\" ("); putn(rdf(c->actor + 0x690)); put(")\r\n"); }
                }
                /* 0.223: +0x694 = hit spheres live (0x576040 only moves them when it is set). Enemies the host's script
                   brought in after a cutscene (parking lot Enemy1..7, kept at -163 until then) had it off here: their
                   spheres stayed in the holding room, bullets went through them. On while the host has it alive. */
                const char *fnm = frame_name(c->frame);
                int fmv = fnm && fnm[0] == 'f' && fnm[1] == 'm' && fnm[2] == 'v' && fnm[3] == '_';
                if (!*(u8 *)(c->actor + 0x694) && !c->dead && *(float *)(c->actor + 0x644) > 0.0f && !fmv && (rdf(c->frame + 0xAC) & 1)) {   /* 0.226: not the hidden cutscene doubles (fmv_*): invisible bullet sponges */
                    *(u8 *)(c->actor + 0x694) = 1;
                    static u32 nlv; if (nlv++ < 40) { put("NPC: hit spheres switched on for \""); putsafe(frame_name(c->frame), 24); put("\"\r\n"); }
                }
                {   /* 0.232: client crash in 0x576040 (sphere count 0x17E4C): the actor had been freed under me (scene change) */
                    u32 sb2 = rdf(c->actor + 0x688), sn2 = rdf(c->actor + 0x690), bb2 = rdf(c->actor + 0x68C);
                    if (rdf(c->actor + 0x68) == c->frame && sn2 < 64 && (!sn2 || (okp(sb2, sn2 * 4) && okp(bb2, sn2 * 4))))
                        ((void(__attribute__((fastcall)) *)(u32))0x00576040u)(c->actor);
                }
            }
        }
        g_npc_applied++;
    }
}

typedef struct { u32 magic, seq, namehash; char name[32]; u32 a2, a5, a6, a8, has; float v3[3], v4[3], v9[3]; } pkt_hit;
#define HUMAN27_VT_HIT 0x0062510Cu
static int vec_ok(u32 p) { return p >= 0x10000u && p < 0x7FFF0000u && !IsBadReadPtr((void *)p, 12); }
static u32 THISCALL human27_hit(u32 self, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    if (g_role == 0 && g_nstale && is_stale(self)) return 1;   /* 0.181: an old proxy: nothing happens */
    if (g_role == 0 && g_proxy && self == g_proxy) {
        /* 0.271: no friendly fire: my own shots at the client's Tommy do nothing (the client died and sat on a black
           "waiting for the host" screen while my game went on) */
        { u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, me = mm ? rdf(mm + 0xE4) : 0;
          if (me && a7 == me) { static u32 nf; if (nf++ < 5) put("PROXY hit by my own Tommy: ignored (no friendly fire)\r\n"); return 1; } }
        /* host: something hit the client's Tommy. Do not hurt the proxy; the client applies it to its real player. */
        pkt_hit h; h.magic = PHIT_MAGIC; h.seq = ++g_hit_seq; h.namehash = 0;
        for (int k = 0; k < 32; k++) h.name[k] = 0;
        { const char *nm = a7 ? frame_name(rdf(a7 + 0x68)) : "?"; for (int k = 0; k < 31 && nm[k]; k++) h.name[k] = nm[k]; }
        h.a2 = a2; h.a5 = a5; h.a6 = a6; h.a8 = a8; h.has = 0;
        for (int k = 0; k < 3; k++) h.v3[k] = h.v4[k] = h.v9[k] = 0;
        if (vec_ok(a3)) { h.has |= 1; for (int k = 0; k < 3; k++) h.v3[k] = ((float *)a3)[k]; }
        if (vec_ok(a4)) { h.has |= 2; for (int k = 0; k < 3; k++) h.v4[k] = ((float *)a4)[k]; }
        if (vec_ok(a9)) { h.has |= 4; for (int k = 0; k < 3; k++) h.v9[k] = ((float *)a9)[k]; }
        if (g_sock != 0xFFFFFFFFu) for (int i = 0; i < 3; i++) sendto(g_sock, &h, sizeof(h), 0, &g_peer, sizeof(g_peer));
        g_proxy_hits++;
        put("PROXY hit #"); putn(h.seq); put(" by \""); putsafe(h.name, 31); put("\" type="); putn(a2); put(" part="); putn(a8);
        put(" dmg_raw="); putx(a6); put("\r\n");
        return 1;
    }
    /* Client, NPC driven by the host: do not run the hit here. The local hit changed this copy's state (+0x40C 1 -> 6) and limb
       energies (+0x648..+0x654), and with Update suppressed they never recovered: after about a minute bullets stopped
       registering, legs first. The host runs the hit and its result comes back in the stream. */
    npc_slot *hc = npc_cache_find_actor(self);   /* 0.123: the host too: the client's pulled-out drivers (streamed from there) */
    u32 hostdriven = hc && !hc->dead && hc->last_rx && GetTickCount() - hc->last_rx < 1000;
    u32 r = hostdriven ? 1 : ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))g_hit_orig)(self, a2, a3, a4, a5, a6, a7, a8, a9);
    if (g_sock == 0xFFFFFFFFu) return r;
    if (g_role == 0 && !is_trfdrc(rdf(self + 0x68))) return r;   /* host: only the client's own ones go back */
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!me || a7 != me) return r;                    /* only hits made by this side's player */
    npc_slot *c = npc_cache_find_actor(self);
    if (!c || !c->last_rx) {                           /* only NPCs the host drives */
        static u32 nskip;
        if (nskip++ < 40) { put("HIT local-only npc=\""); putsafe(frame_name(rdf(self + 0x68)), 31);
            put(c ? "\" (cached, nothing from host yet)\r\n" : "\" (not in npc cache)\r\n"); }
        return r;
    }
    pkt_hit h;
    h.magic = HIT_MAGIC; h.seq = ++g_hit_seq; h.namehash = c->namehash;
    for (int k = 0; k < 32; k++) h.name[k] = 0;
    { const char *nm = frame_name(c->frame); for (int k = 0; k < 31 && nm[k]; k++) h.name[k] = nm[k]; }
    h.a2 = a2; h.a5 = a5; h.a6 = a6; h.a8 = a8; h.has = 0;
    for (int k = 0; k < 3; k++) h.v3[k] = h.v4[k] = h.v9[k] = 0;
    if (vec_ok(a3)) { h.has |= 1; for (int k = 0; k < 3; k++) h.v3[k] = ((float *)a3)[k]; }
    if (vec_ok(a4)) { h.has |= 2; for (int k = 0; k < 3; k++) h.v4[k] = ((float *)a4)[k]; }
    if (vec_ok(a9)) { h.has |= 4; for (int k = 0; k < 3; k++) h.v9[k] = ((float *)a9)[k]; }
    for (int i = 0; i < 3; i++) sendto(g_sock, &h, sizeof(h), 0, &g_peer, sizeof(g_peer));
    g_hit_tx++;
    put("HIT tx #"); putn(h.seq); put(" npc=\""); putsafe(h.name, 31); put("\" type="); putn(a2);
    put(" part="); putn(a8); put(" dmg_raw="); putx(a6); put(" flags="); putx(a5); put(" vecs="); putn(h.has); put("\r\n");
    return r;
}
static void hit_recv(void *buf, int len) {
    pkt_hit *h = (pkt_hit *)buf;
    static u32 last_seq;
    if (len != (int)sizeof(pkt_hit) || h->magic != HIT_MAGIC || h->seq <= last_seq) return;
    last_seq = h->seq; g_hit_rx++;
    h->name[31] = 0;
    if ((g_role == 1) != (name_trfdrc(h->name) != 0)) return;   /* 0.123: the client takes hits on its own pulled-out drivers */
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    u32 acts[512], n = npc_list(m, acts, 512), npc = 0;
    for (u32 i = 0; i < n && !npc; i++) {
        if (rdf(acts[i] + 0x10) != 27) continue;
        if (str_hash(frame_name(rdf(acts[i] + 0x68))) == h->namehash) npc = acts[i];
    }
    h->name[31] = 0;
    put("HIT rx #"); putn(h->seq); put(" npc=\""); putsafe(h->name, 31); put("\"");
    if (!npc || !me) { g_hit_unmatched++; put(" -> no such NPC here\r\n"); return; }
    float before = *(float *)(npc + 0x644);
    u32 r = ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))vfn(npc, 0x7C))(
        npc, h->a2, (h->has & 1) ? (u32)h->v3 : 0, (h->has & 2) ? (u32)h->v4 : 0, h->a5, h->a6, (g_role == 0 && g_proxy) ? g_proxy : me, h->a8, (h->has & 4) ? (u32)h->v9 : 0);
    g_hit_applied++;
    put(" -> applied, energy "); putf(before); put(" -> "); putf(*(float *)(npc + 0x644)); put(" r="); putn(r & 0xFF); put("\r\n");
}
/* type-2 (player class) vtable 0x625878: Update +0x38 = 0x594050, Hit +0x7C = 0x594210. Hooked on the host only for a
   proxy_type=2 proxy; every other call goes straight to the original (the host's own Tommy). */
static u32 g_pupd_orig, g_phit_orig;
static u32 THISCALL human27_hit(u32 self, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9);
static void THISCALL player_update(u32 self, u32 dt) {
    if (g_proxy && self == g_proxy) { g_upd_skipped++; return; }
    if (g_nstale && is_stale(self)) { g_upd_skipped++; return; }
    ((void(THISCALL *)(u32, u32))g_pupd_orig)(self, dt);
}
static u32 THISCALL player_hit(u32 self, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    if (g_proxy && self == g_proxy) return human27_hit(self, a2, a3, a4, a5, a6, a7, a8, a9); /* forwarding branch */
    if (g_god_t && GetTickCount() - g_god_t < GOD_MS) {   /* 0.458: the sewer drop */
        static u32 nl; if (nl++ < 20) { put("GOD: a hit on my Tommy refused, type "); putn(a2); put(" dmg_raw "); putx(a6); put("\r\n"); }
        return 1;
    }
    if (g_role == 1 && g_bridge_t) {   /* 0.447 */
        static u32 nl; if (nl++ < 20) { put("BRIDGE: a hit on my Tommy refused, by \""); putsafe(a7 && okp(a7, 0x70) ? frame_name(rdf(a7 + 0x68)) : "?", 24); put("\" type "); putn(a2); put(" dmg_raw "); putx(a6); put("\r\n"); }
        return 1;
    }
    return ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))g_phit_orig)(self, a2, a3, a4, a5, a6, a7, a8, a9);
}
static void install_player_hooks(void) {
    u32 *up = (u32 *)(0x00625878u + 0x38), *hp = (u32 *)(0x00625878u + 0x7C), old;
    if (*up != 0x00594050u || *hp != 0x00594210u) { put("player hooks: unexpected vtable, not installed\r\n"); return; }
    g_pupd_orig = *up; g_phit_orig = *hp;
    if (!VirtualProtect((void *)up, 0x48, 0x04, &old)) { put("player hooks: VirtualProtect failed\r\n"); return; }
    *up = (u32)player_update; *hp = (u32)player_hit;
    VirtualProtect((void *)up, 0x48, old, &old);
    put("player hooks: type-2 Update/Hit hooked (proxy only)\r\n");
}
/* ---- proxy: on the host, a real type-27 actor built on the puppet frame, so enemies have the client's Tommy to shoot at ----
   Creation as in Free Ride's player setup 0x60E9D0: actor = 0x53F7D0(type) (this = game, ret 4), actor->vtbl+0x48 Init(frame)
   (returns bool), then game 0x53FEA0(actor, 0) adds it to the game's actor list. */
/* diagnostic: which field of an enemy holds its current target? For each enemy (behaviour 0x10) every 2 s, list the offsets whose
   value equals a "candidate" actor (host player, proxy, behaviour-2 companions). Logged only when the set changes. */
/* Host: an enemy already fighting (combat target +0x10AC != 0) that also perceives the proxy (list +0xB14 + 0x14*i) switches to
   the proxy when it is clearly closer than its current target. Writes the target trio +0x10AC/+0x1280/+0x1284.
   Idle enemies are left alone so stealth sections keep working. */
static u32 g_retargets;
static float dist2(u32 a, u32 b) { float *p = (float *)(a + 0x24), *q = (float *)(b + 0x24); float x = p[0] - q[0], y = p[1] - q[1], z = p[2] - q[2]; return x * x + y * y + z * z; }
/* An idle enemy (no combat target) that perceives the proxy within 20 m gets a zero-damage "hit" from the proxy, the
   same thing that made enemies notice the client when it shot them. At most once per enemy per 8 s. coop.ini provoke=0 turns it off. */
static int g_provoke_on = 1;
static u32 g_provokes;
static void provoke_tick(u32 mission) {
    static u32 last, who[64], when[64];
    u32 now = GetTickCount();
    if (!g_provoke_on || !g_proxy || now - last < 500) return;
    last = now;
    u32 acts[512], n = npc_list(mission, acts, 512);
    for (u32 i = 0; i < n; i++) {
        u32 e = acts[i];
        if (rdf(e + 0x10) != 27 || rdf(e + 0x5FC) != 0x10 || !*(u8 *)(e + 0x5D) || rdf(e + 0x10AC)) continue;
        int sees = 0;
        for (u32 k = 0; k < 8; k++) if (rdf(e + 0xB14 + k * 0x14) == g_proxy) { sees = 1; break; }
        if (!sees || dist2(e, g_proxy) > 400.0f) continue;
        u32 slot = 64;
        for (u32 j = 0; j < 64; j++) if (who[j] == e) { slot = j; break; }
        if (slot == 64) for (u32 j = 0; j < 64; j++) if (!who[j] || now - when[j] > 60000) { slot = j; who[j] = e; when[j] = 0; break; }
        if (slot == 64 || (when[slot] && now - when[slot] < 8000)) continue;
        when[slot] = now;
        float *pp = (float *)(g_proxy + 0x24), *ep = (float *)(e + 0x24);
        float from[3] = {pp[0], pp[1] + 1.2f, pp[2]}, at[3] = {ep[0], ep[1] + 1.2f, ep[2]}, dir[3] = {ep[0] - pp[0], 0.0f, ep[2] - pp[2]};
        ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))vfn(e, 0x7C))(e, 0, (u32)at, (u32)from, 0, 0, g_proxy, 2, (u32)dir);
        if (g_provokes++ < 60) { put("PROVOKE \""); putsafe(frame_name(rdf(e + 0x68)), 20); put("\" now target="); putx(rdf(e + 0x10AC)); put(rdf(e + 0x10AC) == g_proxy ? " (client)\r\n" : "\r\n"); }
    }
}
static void retarget_tick(u32 mission) {
    static u32 last;
    u32 now = GetTickCount();
    if (!g_proxy || now - last < 250) return;
    last = now;
    u32 acts[512], n = npc_list(mission, acts, 512);
    for (u32 i = 0; i < n; i++) {
        u32 e = acts[i];
        if (rdf(e + 0x10) != 27 || rdf(e + 0x5FC) != 0x10 || !*(u8 *)(e + 0x5D)) continue;
        u32 cur = rdf(e + 0x10AC);
        if (!cur || cur == g_proxy || IsBadReadPtr((void *)cur, 0x30)) continue;
        int sees = 0;
        for (u32 k = 0; k < 8; k++) if (rdf(e + 0xB14 + k * 0x14) == g_proxy) { sees = 1; break; }
        if (!sees) continue;
        if (dist2(e, g_proxy) < dist2(e, cur) * 0.64f) {
            *(u32 *)(e + 0x10AC) = g_proxy; *(u32 *)(e + 0x1280) = g_proxy; *(u32 *)(e + 0x1284) = g_proxy;
            if (g_retargets++ < 60) { put("RETARGET \""); putsafe(frame_name(rdf(e + 0x68)), 20); put("\" -> client (was \""); putsafe(frame_name(rdf(cur + 0x68)), 20); put("\")\r\n"); }
        }
    }
}
static void target_probe(u32 mission) {
    static u32 last, sig[64];
    u32 now = GetTickCount();
    if (now - last < 2000) return;
    last = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    u32 acts[512], n = npc_list(mission, acts, 512), cand[16], nc = 0, ne = 0;
    if (me) cand[nc++] = me;
    if (g_proxy) cand[nc++] = g_proxy;
    for (u32 i = 0; i < n && nc < 16; i++) if (rdf(acts[i] + 0x10) == 27 && rdf(acts[i] + 0x5FC) == 2 && acts[i] != g_proxy) cand[nc++] = acts[i];
    for (u32 i = 0; i < n && ne < 64; i++) {
        u32 e = acts[i];
        if (rdf(e + 0x10) != 27 || rdf(e + 0x5FC) != 0x10) continue;
        if (IsBadReadPtr((void *)e, 0x128C)) continue;
        u32 h = 2166136261u; char line[600]; int L = 0;
        for (u32 o = 0; o < 0x128C; o += 4) {
            u32 v = *(u32 *)(e + o);
            for (u32 k = 0; k < nc; k++) if (v == cand[k]) {
                h = (h ^ (o * 16 + k)) * 16777619u;
                if (L < 560) {
                    const char *nm = cand[k] == me ? "HOST" : cand[k] == g_proxy ? "PROXY" : frame_name(rdf(cand[k] + 0x68));
                    line[L++] = ' '; line[L++] = '+';
                    for (int sh = 12; sh >= 0; sh -= 4) line[L++] = "0123456789abcdef"[(o >> sh) & 15];
                    line[L++] = '=';
                    for (int q = 0; q < 10 && nm[q]; q++) line[L++] = nm[q];
                }
            }
        }
        line[L] = 0;
        if (sig[ne] != h) {
            sig[ne] = h;
            put("TGT t="); putn(now - g_t0); put(" enemy=\""); putsafe(frame_name(rdf(e + 0x68)), 20); put("\" state="); putn(rdf(e + 0x40C));
            put(L ? line : " (none)"); put("\r\n");
            for (u32 k = 0; k < 8; k++) {   /* the perception entries (0x14 bytes each): look for a per-entry hostility flag */
                u32 ea = e + 0xB14 + k * 0x14, who = rdf(ea);
                if (!who) continue;
                const char *nm = who == me ? "HOST" : who == g_proxy ? "PROXY" : frame_name(rdf(who + 0x68));
                put("   seen["); putn(k); put("] "); putsafe(nm, 16); put(":");
                for (u32 q = 4; q < 0x14; q += 4) { put(" "); putx(rdf(ea + q)); }
                put("\r\n");
            }
        }
        ne++;
    }
}
static void stale_park(u32 a) {
    static const float far_[3] = { 0.0f, -2000.0f, 0.0f };
    float *ap = (float *)(a + 0x24); ap[0] = far_[0]; ap[1] = far_[1]; ap[2] = far_[2];
    u32 f = rdf(a + 0x68);
    if (okp(f, 0x160)) { float v[3] = { far_[0], far_[1], far_[2] }; ((frame_set_pos_t)FN_SET_POS)(f, v); ((frame_update_t)vfn(f, 0x18))(f); }
    /* 0.321: its hit spheres stayed where it stood (it is frozen: nothing moves them). A race Retry restores the proxies
       from the race autosave, where the client stood at the host's race car: their spheres sat in it and held it ("a small
       obstacle in front"). Off and 1 km down, like a dead NPC's. */
    *(u8 *)(a + 0x694) = 0;
    {   u32 sb = rdf(a + 0x688), sn = rdf(a + 0x690);
        if (sn < 64 && (!sn || okp(sb, sn * 4)))
            for (u32 k = 0; k < sn; k++) { u32 sp = rdf(sb + k * 4); if (sp && !IsBadReadPtr((void *)(sp + 0x10), 12)) ((float *)(sp + 0x10))[1] = -1000.0f; }
    }
}
/* 0.181: every second, any type-27 actor on a "coop_puppet" frame that is not the current proxy is an old one: freeze it
   (Update / Hit hooks skip it), take it out of the mission's player-like vector (+0xEC, where the proxy was appended), keep
   it 2 km under the map. Not freed: the game still owns it. */
static void stale_sweep(u32 mission) {
    static u32 last;
    u32 now = GetTickCount();
    if (now - last < 1000) return;
    last = now;
    u32 acts[512], n = npc_list(mission, acts, 512);
    {   /* forget entries no longer in the actor list (freed with a real scene change; the address may come back as a new actor) */
        u32 w = 0;
        for (u32 k = 0; k < g_nstale; k++) { u32 j = 0; for (; j < n && acts[j] != g_stale[k]; j++) ; if (j < n) g_stale[w++] = g_stale[k]; }
        g_nstale = w;
    }
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i];
        if (a == g_proxy || !okp(a, 0x700) || rdf(a + 0x10) != 27) continue;
        u32 fr = rdf(a + 0x68); if (!okp(fr, 0x104)) continue;
        const char *nm = frame_name(fr); if (!nm || IsBadReadPtr(nm, 12)) continue;
        if (lstrcmpiA(nm, "coop_puppet") != 0) continue;
        if (!is_stale(a)) {
            if (g_nstale >= 32) continue;
            g_stale[g_nstale++] = a;
            *(u32 *)(a + 0x5FC) = 0;   /* no longer "player-like" for detectors */
            put("proxy: old proxy "); putx(a); put(" from an earlier scene frozen and parked under the map ("); putn(g_nstale); put(" so far)\r\n");
        }
        stale_park(a);
    }
    {   /* out of mission+0xEC */
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
        if (m && g_nstale) {
            u32 b = rdf(m + 0xF0), e = rdf(m + 0xF4);
            if (b && e > b && (e - b) / 4 < 1024) {
                u32 w = b, removed = 0;
                for (u32 q = b; q < e; q += 4) { u32 x = rdf(q); if (is_stale(x)) { removed++; continue; } *(u32 *)w = x; w += 4; }
                if (removed) { *(u32 *)(m + 0xF4) = w; put("proxy: "); putn(removed); put(" old proxy entries taken out of mission+0xEC\r\n"); }
            }
        }
    }
}
static void proxy_tick(u32 mission) {
    if (g_role != 0 || !g_proxy_on) return;
    if (g_proxy && mission != g_proxy_mission) { put("proxy: mission changed, dropping\r\n"); g_proxy = 0; g_proxy_failed = 0; }
    {   /* a Retry reloads the actors but often keeps the mission pointer: check the proxy is still in the actor list */
        static u32 last_check;
        u32 now = GetTickCount();
        if (g_proxy && now - last_check > 1000) {
            last_check = now;
            /* 0.420 (user): host crash after a menu load of the Sergio chase: more than 512 actors (the garage cars), the
               proxy (appended last) was not in the first 512 -> "gone", a second Init on the puppet frame failed, the
               untracked first proxy crashed the game (0x455880). Up to 2048 now. */
            static u32 acts[2048]; u32 n = npc_list(mission, acts, 2048), found = 0;
            for (u32 i = 0; i < n; i++) if (acts[i] == g_proxy) { found = 1; break; }
            if (!found || rdf(g_proxy + 0x68) != g_puppet) { put("proxy: gone from the actor list (reload?), rebuilding\r\n"); g_proxy = 0; g_proxy_failed = 0; }
        }
    }
    stale_sweep(mission);
    target_probe(mission);
    retarget_tick(mission);
    provoke_tick(mission);
    if (g_proxy || g_proxy_failed || !g_puppet || g_puppet_mission != mission || !g_pbcount) return;
    u32 g = rdf(0x0063788Cu);
    if (!g) return;
    u32 a = ((u32(THISCALL *)(u32, u32))0x0053F7D0u)(g, (u32)g_proxy_type);
    if (!a) { put("proxy: actor factory returned 0\r\n"); g_proxy_failed = 1; return; }
    u8 ok = ((u8(THISCALL *)(u32, u32))vfn(a, 0x48))(a, g_puppet);
    if (!ok) { put("proxy: Init(puppet frame) failed\r\n"); g_proxy_failed = 1; return; }
    /* What the scene loader gets from the actor's property chunk (0xAE24, version 6, read by 0x56F4E0 case 5):
       +0x5FC behaviour (2 = friend of Tommy: Paulie, Sam, the villa's safecracker Kasar; 0x10 enemy, 0x80 civilian, 8 passive),
       +0x680 voice/character id, +0x600..+0x63F sixteen floats (+0x604 = max energy, +0x608..+0x614 limbs).
       Values from Sam in mise12-garage. Then vtbl+0x64 (0x5074D0: 0x574BD0 base setup + type-27 AI setup by behaviour). */
    {
        static const float tpl[16] = {0.7f, 600.0f, 40.0f, 40.0f, 40.0f, 40.0f, 0.8f, 1.0f, 0.6f, 1.0f, 0.93f, 0.8f, 0.8f, 0.8f, 80.0f, 0.8f};
        if (g_proxy_type == 27) { *(u32 *)(a + 0x5FC) = 2; *(u32 *)(a + 0x680) = 9; }
        for (int k = 0; k < 16; k++) ((float *)(a + 0x600))[k] = tpl[k];
        ((void(THISCALL *)(u32))vfn(a, 0x64))(a);
    }
    ((void(THISCALL *)(u32, u32, u32))0x0053FEA0u)(g, a, 0);
    *(u8 *)(a + 0x65) = 1;
    {   /* Make the proxy count as a player for detectors and enemies.
           DETECTOR_INRANGE (detector script vtable 0x623A48 +0x1C = 0x433D10, op 0x1D) walks the vector at mission+0xEC
           (begin +0xF0, end +0xF4), takes type 27/2 actors whose behaviour +0x5FC ANDs with the detector's mask, and counts
           those in range. Tommy has behaviour 1 (the type-2 proxy read 1), companions 2, enemies 0x10. So: behaviour 1,
           and make sure the proxy is in that vector. */
        u32 m = rdf(g + 0x24);
        *(u32 *)(a + 0x5FC) = 1;
        if (m) {
            u32 b = rdf(m + 0xF0), e = rdf(m + 0xF4), cap = rdf(m + 0xF8), in = 0;
            put("proxy: mission+0xEC list:");
            for (u32 q = b; q && q < e && q < b + 64 * 4; q += 4) {
                u32 x = rdf(q); if (x == a) in = 1;
                if (!okp(x, 0x600)) { put(" <bad>"); continue; }   /* 0.169: the host crashed here at a mission start */
                { u32 fr = rdf(x + 0x68); const char *nm = okp(fr, 0x104) ? frame_name(fr) : "";
                  if (*nm && IsBadReadPtr(nm, 16)) nm = "?";
                  put(" \""); putsafe(nm, 16); } put("\"/"); putn(rdf(x + 0x10)); put("/"); putx(rdf(x + 0x5FC));
            }
            if (!in && b && e && cap > e) { *(u32 *)e = a; *(u32 *)(m + 0xF4) = e + 4; put(" -> proxy appended"); }
            else if (!in) put(" -> NOT appended (no room)");
            put("\r\n");
        }
    }
    {   /* The enemies do aim at the proxy (TGT: +0x10AC/+0x1280/+0x1284 = PROXY), yet no bullet ever hit it. Frame flags (+0xAC)
           differ: the real models' torso bones carry 0x10000000 (and 0x40), e.g. Paulie.back1 0x3000007D, Tommy.back1 0x3000807D,
           while the puppet's copies have 0x2000003D. Copy those two bits from the host's own Tommy, bone by bone. */
        u32 m = rdf(g + 0x24), me = m ? rdf(m + 0xE4) : 0, src = me ? rdf(me + 0x68) : 0, list[MAX_BONES], n = 0, fixed = 0;
        if (src) collect_bones(src, list, &n, 0);
        for (u32 j = 0; j < g_pbcount; j++)
            for (u32 i = 0; i < n; i++)
                if (bone_hash(list[i]) == g_pbhash[j]) {
                    u32 want = rdf(list[i] + 0xAC) & 0x10000040u, have = rdf(g_pbones[j] + 0xAC);
                    if ((have & want) != want) { *(u32 *)(g_pbones[j] + 0xAC) = have | want; fixed++; }
                    break;
                }
        u32 rf = rdf(src + 0xAC) & 0x10000040u, pf = rdf(g_puppet + 0xAC);
        if (src && (pf & rf) != rf) { *(u32 *)(g_puppet + 0xAC) = pf | rf; fixed++; }
        put("proxy: copied hit flags onto "); putn(fixed); put(" puppet frames\r\n");
    }
    g_proxy = a; g_proxy_mission = mission;
    put("proxy: created type-"); putn((u32)g_proxy_type); put(" actor "); putx(a); put(" on the puppet frame, spheres="); putn(rdf(a + 0x690));
    put(" energy="); putf(*(float *)(a + 0x644)); put(" behaviour="); putn(rdf(a + 0x5FC)); put(" f4c="); putn(rdf(a + 0xF4C)); put("\r\n");
}
/* Team wipe: when the client's Tommy dies, the host's Tommy dies too, so the host gets the normal mission-failed screen and
   its Retry restarts both (the client follows as before). Client: edge-triggered on energy <= 0 once per player life. */
static u32 g_dead_seq, g_dead_sent_for;
static void death_tick(u32 mission, u32 player) {
    (void)mission;
    if (g_role != 1 || g_sock == 0xFFFFFFFFu) return;
    float en = *(float *)(player + 0x644);
    if (en > 0.0f) { if (g_dead_sent_for == player) g_dead_sent_for = 0; return; }
    if (g_god_t && GetTickCount() - g_god_t < GOD_MS && g_god_e > 0.0f && g_dead_sent_for != player) {   /* 0.458: the sewer drop */
        *(float *)(player + 0x644) = g_god_e;
        static u32 nl; if (nl++ < 10) { put("GOD: my Tommy hit 0 energy in the sewer drop: energy put back, no death sent\r\n"); }
        return;
    }
    if (g_bridge_t && g_bridge_e > 0.0f && g_dead_sent_for != player) {   /* 0.447: the bridge cutscene: back to life, not reported */
        *(float *)(player + 0x644) = g_bridge_e;
        static u32 nl; if (nl++ < 10) { put("BRIDGE: my Tommy hit 0 energy in the cutscene (state "); putn(rdf(player + 0x40C)); put("): energy put back, no death sent\r\n"); }
        return;
    }
    if (g_dead_sent_for == player) {
        /* 0.342: still dead and dark, the host has not answered: the death again every 3 s */
        static u32 rs; u32 now = GetTickCount();
        if (g_dark && g_restart_pending && now - rs > 3000) { rs = now; pkt_dead d = {DEAD_MAGIC, g_dead_seq, g_host_epoch}; sendto(g_sock, &d, sizeof(d), 0, &g_peer, sizeof(g_peer)); }
        return;
    }
    g_dead_sent_for = player;
    pkt_dead d = {DEAD_MAGIC, ++g_dead_seq, g_host_epoch};
    for (int i = 0; i < 5; i++) sendto(g_sock, &d, sizeof(d), 0, &g_peer, sizeof(g_peer));
    put("DEATH: my Tommy died (energy "); putf(en); put("), telling the host\r\n");
    client_go_dark("my Tommy died");
    if (!g_restart_pending) { g_restart_pending = 1; g_end_epoch = g_host_epoch; }
}
/* 0.124: arrest. The mission update (0x5A5276) shows its own game-over menu (text 5980003) while mission+0x2AD8 is set
   (the police got the player), next to the death one (text 13980002, player+0x5E). Neither goes through a script, so the
   other side never knew. Edge on that byte: client -> the same as its death (MCD1, dark until the host's Retry);
   host -> MWP1 to the client (dark, restarts with the host's Retry). */
static void arrest_tick(u32 mission, u32 player) {
    static u32 lm, sent;
    return;   /* 0.126: +0x2AD8 is not the arrest (see arrested()) */
    if (g_sock == 0xFFFFFFFFu || !mission || !player) return;
    if (mission != lm) { lm = mission; sent = 0; }
    u8 a = *(u8 *)(mission + 0x2AD8);
    if (!a) { sent = 0; return; }
    if (sent) return;
    sent = 1;
    if (g_role == 1) {
        pkt_dead d = {DEAD_MAGIC, ++g_dead_seq, g_host_epoch};
        for (int i = 0; i < 5; i++) sendto(g_sock, &d, sizeof(d), 0, &g_peer, sizeof(g_peer));
        put("ARREST: I was arrested (mission+0x2AD8 = "); putn(a); put("), telling the host\r\n");
        client_go_dark("arrested");
        if (!g_restart_pending) { g_restart_pending = 1; g_end_epoch = g_host_epoch; }
    } else {
        wipe_send();
        put("ARREST: host was arrested (mission+0x2AD8 = "); putn(a); put("), client goes dark until the Retry\r\n");
    }
}
/* 0.126: arrest = the police manager's own game-over menu, called from 0x49A454 (0.125 log: text 980000, on the host
   when arrested). Seen in the menu hook before the menu opens. Client: as its death (MCD1, dark: the hook then holds
   this menu until the host's Retry); host: MWP1, the client goes dark and restarts with the host's Retry. */
static void arrested(u32 caller) {
    static u32 lt; u32 now = GetTickCount();
    if (now - lt < 5000 || g_sock == 0xFFFFFFFFu) return;
    lt = now;
    if (g_role == 1) {
        pkt_dead d = {DEAD_MAGIC, ++g_dead_seq, g_host_epoch};
        for (int i = 0; i < 5; i++) sendto(g_sock, &d, sizeof(d), 0, &g_peer, sizeof(g_peer));
        put("ARREST: I was arrested (menu from "); putx(caller); put("), telling the host\r\n");
        client_go_dark("arrested");
        if (!g_restart_pending) { g_restart_pending = 1; g_end_epoch = g_host_epoch; }
    } else {
        wipe_send();
        put("ARREST: host was arrested (menu from "); putx(caller); put("), client goes dark until the Retry\r\n");
    }
}
/* Game-over helpers (what ENDOFMISSION 0x46D3B0 case 0x25 does, reproduced by hand):
   HUD/fader object 0x6BF980: 0x5FA3E0 "fade idle" (0 while fading), 0x5FA400 "fade active", 0x5FA370(on, ms, colour) start/stop.
   Menu: mission->0x5B83F0(), obj = new(0x34) (0x6106FC, cdecl), 0x47A3E0(obj, text id), r = 0x5EBA40(obj, 1) with DL = 0
   (modal; 0x4FB -> 1, 0x4FC -> 2, 0x4FD/0x13 -> 3 = Retry), then mission+0x48 = r and 0x5FA370(0, 0, 0).
   Lock controls (PLAYER_LOCKCONTROLS, op 0x5F): 0x595F00(player, on) and 0x57D310(player). */
static u8 fade_idle(void) { return ((u8(__attribute__((fastcall)) *)(u32))0x005FA3E0u)(0x006BF980u); }
static u8 fade_active(void) { return ((u8(__attribute__((fastcall)) *)(u32))0x005FA400u)(0x006BF980u); }
static void fade_set(u32 on, u32 ms) { ((void(THISCALL *)(u32, u32, u32, u32))0x005FA370u)(0x006BF980u, on, ms, 0); }
static void lock_controls(u32 player, u32 on) {
    if (!player) return;
    ((void(THISCALL *)(u32, u32))0x00595F00u)(player, on);
    if (on) ((void(THISCALL *)(u32))0x0057D310u)(player);
}
/* 0.207: an in-game conversation of the host (DIALOG_BEGIN .. DIALOG_END, not a recorded cutscene): the client was left
   free and far away. It comes to the host (1.2 m to his side, as ACTOR_SETPOS does: frame position + update, then the
   0x5D92D0(game)->vtbl+0xBC(frame, point 0.5 m up)) and its controls stay locked until DIALOG_END (3 minutes at most). */
static void dialog_start(void) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, f = me ? rdf(me + 0x68) : 0;
    if (g_role != 1 || !me || !f) return;
    g_dlg_t = GetTickCount() | 1;
    if (!rdf(me + 0x98) && g_puppet && okp(g_puppet, 0x160)) {
        float *hw = (float *)(g_puppet + 0x40), *x = (float *)(g_puppet + 0x10), p[3];
        float l = x[0] * x[0] + x[2] * x[2], inv = 1.0f;
        if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
        p[0] = hw[0] + x[0] * inv * 1.2f; p[1] = hw[1]; p[2] = hw[2] + x[2] * inv * 1.2f;
        float *mw = (float *)(f + 0x40), dx = mw[0] - p[0], dz = mw[2] - p[2];
        if (dx * dx + dz * dz > 2.25f) {
            ((frame_set_pos_t)FN_SET_POS)(f, p);
            ((frame_update_t)vfn(f, 0x18))(f);
            /* 0.208: as ACTOR_SETPOS (0x4712B0..0x471308): obj = 0x5D92D0(game) (thiscall), then obj->vtbl+0xBC(obj, frame,
               point 0.5 m up), stdcall with the object pushed. 0.207 called the actor's +0xBC (wrong object, wrong
               arguments): the stack was off and the client crashed right after. */
            float up[3] = { p[0], p[1] + 0.5f, p[2] };
            u32 obj = ((u32(THISCALL *)(u32))0x005D92D0u)(g);
            if (okp(obj, 8) && okp(rdf(obj), 0xC0)) ((void(WINAPI *)(u32, u32, const float *))vfn(obj, 0xBC))(obj, f, up);
            float *ap = (float *)(me + 0x24); ap[0] = p[0]; ap[1] = p[1]; ap[2] = p[2];
            put("DIALOG: the host's conversation began, moved next to him\r\n");
        } else put("DIALOG: the host's conversation began, I am already next to him\r\n");
    } else put("DIALOG: the host's conversation began (I am in a car / no puppet: not moved)\r\n");
    lock_controls(me, 1);
}
static void dialog_end(const char *why) {
    if (!g_dlg_t) return;
    g_dlg_t = 0;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (me && !g_dark) lock_controls(me, 0);
    put("DIALOG: over ("); put(why); put("), controls back\r\n");
}
static u32 menu_call(u32 obj) {
    u32 r;
    __asm__ volatile("pushl $1\n\txorb %%dl, %%dl\n\tcall *%%eax" : "=a"(r) : "c"(obj), "a"(0x005EBA40u) : "edx", "memory");
    return r;
}
static int g_wipe;        /* host: 1 = client died, run our own game over */
static int g_dark;        /* client: dark and frozen until the restart (0.175: declared early too) */
static u32 g_rb_lift_t;
static u32 g_dark_t;
static void wipe_send(void) {
    struct { u32 magic, seq, epoch; } w = {WIPE_MAGIC, ++g_dead_seq, g_epoch};
    for (int i = 0; i < 5; i++) sendto(g_sock, &w, sizeof(w), 0, &g_peer, sizeof(g_peer));
}
static void client_go_dark(const char *why) {
    if (g_role != 1 || g_dark) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    g_dark = 1; g_block_menu = 1; g_dark_t = GetTickCount();
    if (fade_idle() && !fade_active()) fade_set(1, 1000);
    lock_controls(me, 1);
    put("WIPE: client dark and frozen ("); put(why); put(")\r\n");
}
static void dark_overlay(void) {   /* "Waiting for host..." on the black screen, from 2 s after going dark */
    static u32 last;
    u32 now = GetTickCount();
    if (!g_dark || !g_game_hwnd || now - g_dark_t < 2000 || now - last < 40) return;
    last = now;
    HANDLE dc = GetDC(g_game_hwnd);
    if (!dc) return;
    RECT_ r; GetClientRect(g_game_hwnd, &r);
    SetBkMode(dc, 1); SetTextColor(dc, 0x00DDDDDD);
    static const char m1[] = "Waiting for host...";
    TextOutA(dc, (r.r - r.l) / 2 - 60, (r.b - r.t) / 2 - 8, m1, sizeof(m1) - 1);
    ReleaseDC(g_game_hwnd, dc);
}
/* "Waiting for host..." as a small window of our own on top of the game window (it does not depend on what the game draws).
   Its own thread owns it: it appears while the client is dark and goes away after the restart. */
static volatile const char *g_ovl_text = "Waiting for host...";
static volatile int g_ovl_cs;   /* 0.156: also shown while a cutscene start waits for the other player */
static volatile const char *g_ovl_sk;   /* 0.161: skip vote text */
static long WINAPI ovl_proc(HANDLE h, u32 msg, u32 wp, long lp) {
    if (msg == 0x000F /* WM_PAINT */) {
        PAINTSTRUCT_ ps; HANDLE dc = BeginPaint(h, &ps);
        RECT_ r; GetClientRect(h, &r);
        FillRect(dc, &r, GetStockObject(4 /* BLACK_BRUSH */));
        SetBkMode(dc, 1); SetTextColor(dc, 0x00E0E0E0);
        const char *m1 = (const char *)(g_ovl_sk ? g_ovl_sk : g_ovl_text); int n1 = 0; while (m1[n1]) n1++;
        TextOutA(dc, (r.r - r.l) / 2 - n1 * 7 / 2, (r.b - r.t) / 2 - 8, m1, n1);
        EndPaint(h, &ps);
        return 0;
    }
    if (msg == 0x0084 /* WM_NCHITTEST */) return -1; /* HTTRANSPARENT: clicks go through */
    return DefWindowProcA(h, msg, wp, lp);
}
static u32 WINAPI ovl_thread(void *arg) {
    (void)arg;
    WNDCLASSA_ wc = {0, (void *)ovl_proc, 0, 0, 0, 0, 0, 0, 0, "coop_wait"};
    RegisterClassA(&wc);
    HANDLE w = 0; const char *shown = 0;
    for (;;) {
        int want = 0;   /* 0.339: no window any more (user): the texts go to the game's own HUD lines (ovl_hud_tick) */
        const char *cur = (const char *)(g_ovl_sk ? g_ovl_sk : g_ovl_text);
        if (w && cur != shown) { DestroyWindow(w); w = 0; }   /* 0.161: new text -> new window (it paints once) */
        if (want && !w && g_game_hwnd) {
            RECT_ r; GetWindowRect(g_game_hwnd, &r); shown = cur;
            int ww = 360, hh = 44, x = (r.l + r.r) / 2 - ww / 2, y = g_ovl_sk ? r.b - hh - 70 : (r.t + r.b) / 2 - hh / 2;
            w = CreateWindowExA(0x00000008 /* TOPMOST */ | 0x00000080 /* TOOLWINDOW */ | 0x08000000 /* NOACTIVATE */ | 0x00000020 /* TRANSPARENT */,
                                "coop_wait", "", 0x80000000 /* WS_POPUP */, x, y, ww, hh, 0, 0, 0, 0);
            if (w) ShowWindow(w, 4 /* SW_SHOWNOACTIVATE */);
        } else if (!want && w) { DestroyWindow(w); w = 0; }
        MSG_ msg;
        while (PeekMessageA(&msg, 0, 0, 0, 1)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        Sleep(20);
    }
    return 0;
}
/* HUD console line (the one CONSOLE_ADDTEXT uses): 0x5F9D50(hud 0x6BF980, text, colour), thiscall, RET 8 */
static void hud_text(const char *t) { ((void(THISCALL *)(u32, const char *, u32))0x005F9D50u)(0x006BF980u, t, 0x00FFFFFFu); }
/* 0.339 (user): every wait / vote text the little window showed is now a line of the game's own HUD (the one the F10
   refusal uses), again every 3 s while it holds, at once when it changes. Game thread (tick). */
static void ovl_hud_tick(void) {
    static u32 last; static const char *shown;
    u32 now = GetTickCount();
    int want = (g_dark && !g_reload_t) || g_ovl_cs || g_ovl_sk;
    const char *cur = (const char *)(g_ovl_sk ? g_ovl_sk : g_ovl_text);
    if (!want || !cur) { shown = 0; return; }
    if (cur == shown && (int)(now - last) < 3000) return;
    if (cur != shown) { static u32 nl; if (nl++ < 200) { put("HUDTEXT: \""); putsafe(cur, 60); put("\"\r\n"); } }   /* 0.379 */
    shown = cur; last = now;
    hud_text(cur);
}
/* 0.375/0.376 (user): mise12-garage: the game's objective only says "find Bill and make the deal" (Bill - "Gates" - is
   killed right after the cutscene record12b, by detector_zbrane; the original never updates it). Once Bill is dead
   (after that cutscene, and again after a Retry / load past it), after 3 s of play outside a cutscene: a hint in the
   game's own HUD lines (as "Both players must..."), twice 3 s apart (about 6 s). Both sides, each by itself. */
static int garage_on(void);
static int cs_playing(void);
static int garage_bill_dead(void) {
    static u32 lm, ls, bill, lchk;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, now = GetTickCount();
    if (!m) return 0;
    /* 0.377: also a new scene (restart / Retry): the old "Gates" pointer was kept (dead -> the hint at once on the host while
       loading, garbage on the client -> never) */
    static u32 le; u32 ep = g_role == 1 ? g_host_epoch : g_epoch;
    if (m != lm || g_scene_t != ls || ep != le || (!bill && now - lchk > 5000)) {
        lm = m; ls = g_scene_t; le = ep; lchk = now; bill = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n; i++) {
            u32 a = acts[i], fr = rdf(a + 0x68);
            if (!okp(a, 0x660) || rdf(a + 0x10) != 27 || !okp(fr, 0x104)) continue;
            const char *nm = frame_name(fr);
            if (nm && !IsBadReadPtr(nm, 6) && lstrcmpiA(nm, "Gates") == 0) { bill = a; break; }
        }
    }
    return bill && okp(bill, 0x660) && *(float *)(bill + 0x644) <= 0.0f;
}
static void garage_hint_tick(void) {
    static u32 key_m, key_me, ok_since, show_t; static int done, sent;
    u32 now = GetTickCount();
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!m || !me) { key_m = 0; key_me = 0; return; }
    static u32 key_sc, key_ep; u32 ep = g_role == 1 ? g_host_epoch : g_epoch;
    if (m != key_m || me != key_me || g_scene_t != key_sc || ep != key_ep) { key_m = m; key_me = me; key_sc = g_scene_t; key_ep = ep; ok_since = 0; show_t = 0; done = 0; sent = 0; }   /* 0.377: + scene (Retry) */
    if (done) return;
    int play = !cs_playing() && !g_dark && !g_reload_t;
    if (!show_t) {
        if (!play) { ok_since = 0; return; }
        if (!ok_since) { ok_since = now | 1; return; }
        if (now - ok_since < 3000) return;
        if (!garage_on()) { done = 1; return; }
        if (!garage_bill_dead()) { ok_since = now | 1; return; }   /* not yet: check again 3 s later */
        show_t = now | 1;
        put("GHINT: mise12-garage: Bill is dead, the objective hint is shown\r\n");
    }
    if (sent >= 2) { done = 1; return; }
    if (sent == 1 && now - show_t < 3000) return;
    if (!play) return;
    hud_text("New objective: kill all the enemies in the garage,");
    hud_text("then get in the truck with Paulie and drive out of the garage.");
    sent++;
}
static void slow_frame_tick(void) {   /* 0.385: frame-rate diagnostic (user: 5 fps after a restart) */
    static u32 t0, n, worst, last, nlog; u32 now = GetTickCount();
    if (last) { u32 dt = now - last; if (dt > worst) worst = dt; } last = now; n++;
    if (!t0) { t0 = now; return; }
    if (now - t0 < 2000) return;
    u32 span = now - t0, avg = n ? span / n : 0;
    if (avg > 33 && !g_dark && !g_reload_t && !cs_playing() && nlog < 400) { nlog++; put("SLOW: "); putn(n); put(" frames in "); putn(span); put(" ms (avg "); putn(avg); put(" ms, worst "); putn(worst); put(" ms), actors in the mission "); { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; static u32 acts[2048]; putn(m ? npc_list(m, acts, 2048) : 0); } put("\r\n"); }
    t0 = now; n = 0; worst = 0;
}
static void dark_text_tick(void) { ovl_hud_tick(); garage_hint_tick(); }
static void client_lift_dark(void) {
    if (!g_dark) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    g_dark = 0; g_block_menu = 0;
    fade_set(0, 0);
    lock_controls(me, 0);
    put("WIPE: client back after the restart\r\n");
    g_rb_lift_t = GetTickCount();   /* 0.154: replay the host's last roadblock call 2 s later (rb_replay_tick) */
}
static void wipe_recv(void *buf, int len) {
    (void)buf; (void)len;
    if (g_role != 1) return;
    client_go_dark("host says the team is down");
    if (!g_restart_pending) { g_restart_pending = 1; g_end_epoch = g_host_epoch; put("WIPE: will restart when the host is back\r\n"); }
}
/* host: our own copy of the mission-failed sequence, run from the game thread */
static void host_wipe_tick(void) {
    if (g_role != 0 || !g_wipe) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!m) { g_wipe = 0; return; }
    if (g_wipe == 1) { lock_controls(me, 1); g_wipe = 2; }
    if (!fade_idle()) return;                          /* still fading */
    if (!fade_active()) { fade_set(1, 1000); return; } /* start the fade to black */
    put("WIPE: host shows the mission-failed menu\r\n"); flush();
    ((void(THISCALL *)(u32))0x005B83F0u)(m);
    u32 obj = ((u32(__cdecl *)(u32))0x006106FCu)(0x34), r = 0;
    if (obj) { ((u32(THISCALL *)(u32, u32))0x0047A3E0u)(obj, 22980001u); r = menu_call(obj); }
    u32 act = r == 0x4FB ? 1 : r == 0x4FC ? 2 : (r == 0x4FD || r == 0x13) ? 3 : 0;
    if (act) *(u32 *)(m + 0x48) = act;
    if (act == 3) { u32 f = me ? rdf(me + 0x68) : 0; g_retry_pending = GetTickCount(); if (!g_retry_pending) g_retry_pending = 1;
        for (int k = 0; k < 3; k++) g_retry_pos[k] = f ? ((float *)(f + 0x40))[k] : 0; }
    fade_set(0, 0);
    put("WIPE: menu result "); putx(r); put(" -> mission+0x48 = "); putn(act); put("\r\n");
    g_wipe = 0;
}
/* Client, while dark (team down): the game's own game-over menu (0x5EBA40, modal) would pop up about 6 s after death and let
   the client pick Retry on its own. Instead, wait here until the host is back in the mission (our restart logic runs from
   tick()), keeping the window responsive and writing "Waiting for host..." on the black screen; then answer Retry (0x4FD). */
u32 __attribute__((cdecl)) menu_wait(u32 obj);
static void tick(void);
/* 0.53: the client shows the game's own game-over menu, but it cannot act on it: whatever button is pressed, the menu is
   shown again. A watcher thread reads the socket while the menu is open (the game thread is inside the modal loop) and,
   once the host's status shows it is back in the mission, writes 0x4FD (Retry) into the menu's result 0x6BD8A8, which ends
   the loop. Original menu = trampoline (83 EC 18 55 56, then jump to 0x5EBA45). */
static u8 g_menu_tramp[16];
void *g_menu_tramp_p = g_menu_tramp;

static void menu_retry_check(u32 r);
static void lobby_menu_result(u32 r);
static volatile u32 g_menu_open;
static u32 g_menu_obj;
/* 0.296: the race (mise06-autodrom "xvlajka2": RACING_MISSION6_START). The mission loop (0x5A6CB1) runs the whole race
   in 0x549E20 (its own loop 0x5493D0 with its own pause menu, called at 0x54974A) and stores its return in the script's
   flt[0]: 1 = won -> "mise06-oslava", 0 / 2 = ENDOFMISSION failed, 3 = again. 0x549E20: racer [0x646DBC]+0x9C == 1 -> 1,
   == 0 -> 2, else 0. Skip race in the pause menu (result logged) returns from the loop unfinished: failed. Host only:
   a race left through the pause menu's skip counts as won. */
static u32 g_race_menu_res, g_race_menu_t;
static volatile u32 g_in_race, g_race_client_dead, g_race_failed, g_race_f3;
static volatile u32 g_lb_peer_t;   /* forward */
/* 0.297: every race frame (0x5497E4: call 0x6027B0, ecx = 0x6BF980, 1 arg): the client died (its DEAD packet, read by the
   network thread while the race loop runs) or went silent: the race ends the way the pause menu's 0x23 does
   (0x551750(racer+0x3C, 1), 0x557140(racer)) and its result counts as failed */
void __attribute__((cdecl)) race_frame(void) {
    if (g_in_race && g_role == 1 && g_race_quick == 1) {
        u32 rq = rdf(0x00646DBCu); if (!rq) return;
        g_race_quick = 2; g_menu_auto = 0x2F;   /* the race's end menu (0x556DF3): answered as the host's was */
        put("RACE: my race ended at once (the host won)\r\n");
        ((void(THISCALL *)(u32, u32))0x00551750u)(rq + 0x3C, 1);
        ((void(THISCALL *)(u32))0x00557140u)(rq);
        flush(); return;
    }
    if (!g_in_race || g_role != 0 || g_race_failed) return;
    {   /* 0.316: F3 (Retry) in the race too: the race loop never reads mission+0x48. The race ends like Skip race (end menu
           answered unseen), race_result returns 3 (the script's label 5: it ends quietly) and sets mission+0x48 = 3,
           the main loop then does the Retry the usual way (the client follows the host's restart) */
        static int was; static u32 lastk;
        int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd && !chat_busy();
        int down = fg && (GetAsyncKeyState(0x72) & 0x8000) ? 1 : 0, edge = down && !was; was = down;
        u32 nowk = GetTickCount(), rq = rdf(0x00646DBCu);
        if (edge && !g_race_f3 && rq && nowk - lastk > 4000) {
            lastk = nowk; g_race_f3 = 1; g_menu_auto = 0x2F;
            put("RACE: host pressed F3 in the race -> race ended, Retry after it\r\n");
            ((void(THISCALL *)(u32, u32))0x00551750u)(rq + 0x3C, 1);
            ((void(THISCALL *)(u32))0x00557140u)(rq);
            flush(); return;
        }
    }
    u32 now = GetTickCount(), rc = rdf(0x00646DBCu);
    int gone = g_lb_peer_t && now - g_lb_peer_t > 8000;
    if (!g_race_client_dead && !gone) return;
    if (!rc) return;
    g_race_failed = 1; g_menu_auto = 0x2F;   /* 0.322: the race's end menu answered unseen (as F3); the mission-failed menu follows */
    put(g_race_client_dead ? "RACE: the client died: race ended, failed\r\n" : "RACE: nothing from the client for 8 s: race ended, failed\r\n");
    ((void(THISCALL *)(u32, u32))0x00551750u)(rc + 0x3C, 1);
    ((void(THISCALL *)(u32))0x00557140u)(rc);
    flush();
}
__attribute__((naked)) static void race_frame_stub(void) {
    __asm__ volatile(
        "pushal\n\t"
        "call _race_frame\n\t"
        "popal\n\t"
        "movl $0x006027B0, %eax\n\t"
        "jmp *%eax\n\t");
}
static void coop_hide_old(const char *why);
void __attribute__((cdecl)) race_begin(void) {
    /* 0.298: host crash at the CHANGE_MISSION after the race (0xD0BA89 writing puppet parent +0xAC, eax = the puppet frame,
       ebx = its parent from before the race): the race's scene work freed the frame the puppet hung under. The puppet is
       unlinked (no parent) and forgotten before the race; it is built again afterwards. */
    if (g_puppet && okp(g_puppet, 0x160)) { ((frame_link_t)vfn(g_puppet, 0x2C))(g_puppet, 0, 0); put("RACE: puppet unlinked from its parent\r\n"); coop_hide_old("race"); }
    g_in_race = 1; g_race_menu_res = 0; g_race_client_dead = 0; g_race_failed = 0; put("RACE: start (0x549E20)\r\n"); flush(); }
u32 __attribute__((cdecl)) race_result(u32 r) {
    g_in_race = 0;
    u32 rc = rdf(0x00646DBCu), st = rc ? rdf(rc + 0x9C) : 0xFFFFFFFFu;
    put("RACE: over, result "); putn(r); put(" (racer +0x9C = "); putn(st); put(", last pause menu result "); putx(g_race_menu_res); put(")");
    if (g_role == 0 && g_race_f3) {
        g_race_f3 = 0; g_menu_auto = 0; r = 3;
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, f = me ? rdf(me + 0x68) : 0, now = GetTickCount();
        if (m) {
            g_retry_pending = now ? now : 1;
            for (int k = 0; k < 3; k++) g_retry_pos[k] = f ? ((float *)(f + 0x40))[k] : 0;
            speccoll_off_all(m); *(u8 *)(m + 0x3665) = 0; *(u32 *)(m + 0x48) = 3;
        }
        put(" -> F3: Retry (mission+0x48 = 3), result 3\r\n"); g_race_menu_res = 0; flush();
        return r;
    }
    if (g_role == 1 && g_race_quick) { put(" -> the host won: 1\r\n"); r = 1; g_race_quick = 3; g_menu_auto = 0; }   /* 0.304: 3 = my 0xA8 still passes (it must see state 10 to go on) */
    else if (g_role == 0 && g_race_failed) {
        /* 0.322: as F3 the race ends quietly (3), then our team-down sequence: fade, the mission-failed menu with Retry
           (host_wipe_tick); the client is already dark and follows the host's Retry */
        g_race_failed = 0; g_menu_auto = 0; r = 3;
        if (!g_wipe) { g_wipe = 1; wipe_send(); }
        put(" -> the client died / left: mission-failed menu (Retry)\r\n"); g_race_menu_res = 0; flush();
        return r;
    }
    else if (g_role == 0 && r != 1 && g_race_menu_res == 0x23 && GetTickCount() - g_race_menu_t < 60000) { put(" -> Skip race: counted as won\r\n"); r = 1; }   /* 0.297: 0.296 log: Skip race = 0x23 */
    if (g_role == 0 && r == 1) g_race_post_t = GetTickCount() | 1;   /* 0.310: the next autosave goes to the client */
    else put("\r\n");
    g_race_menu_res = 0; flush();
    return r;
}
__attribute__((naked)) static void race_stub(void) {
    __asm__ volatile(
        "call _race_begin\n\t"
        "movl $0x00549E20, %eax\n\t"
        "call *%eax\n\t"
        "pushl %eax\n\t"
        "call _race_result\n\t"
        "addl $4, %esp\n\t"
        "ret\n\t");
}
static void install_race_hook(void) {
    u8 *p = (u8 *)0x005A6CB1u;
    if (p[0] != 0xE8 || 0x005A6CB1u + 5 + *(int *)(p + 1) != 0x00549E20u) { put("RACE: call site unexpected, not hooked\r\n"); return; }
    call_site(0x005A6CB1u, 5, (void *)race_stub);
    put("RACE: result hook installed\r\n");
    u8 *q = (u8 *)0x005497E4u;
    if (q[0] == 0xE8 && 0x005497E4u + 5 + *(int *)(q + 1) == 0x006027B0u) { call_site(0x005497E4u, 5, (void *)race_frame_stub); put("RACE: frame hook installed\r\n"); }
    else put("RACE: frame call site unexpected\r\n");
}
void __attribute__((cdecl)) menu_res(u32 r) { static u32 n; g_menu_open = 0;
    if (g_menu_caller == 0x0054974Fu) { g_race_menu_res = r; g_race_menu_t = GetTickCount(); put("RACE: pause menu result "); putx(r); put("\r\n"); }
    else if (g_in_race) { put("RACE: menu "); putx(g_menu_caller); put(" result "); putx(r); put("\r\n"); } if (n++ < 200) { put("MENU: result "); putx(r); put("\r\n"); } lobby_menu_result(r); menu_retry_check(r); }
static volatile u32 g_menu_watch, g_menu_done;
static u32 WINAPI menu_watcher(void *arg) {
    (void)arg;
    u8 buf[1600];
    while (g_menu_watch) {
        sockaddr_in from; int fl = sizeof(from);
        int n = recvfrom(g_sock, buf, sizeof(buf), 0, &from, &fl);
        if (n == (int)sizeof(pkt_status) && ((pkt_status *)buf)->magic == STATUS_MAGIC) {
            pkt_status *st = (pkt_status *)buf;
            if (st->has_player && st->epoch > g_end_epoch) { g_menu_done = 1; *(volatile u32 *)0x006BD8A8u = 0x4FD; }
        }
        if (n <= 0) Sleep(20);
    }
    return 0;
}
static u32 menu_orig(u32 obj) {
    u32 r;
    __asm__ volatile("pushl $1\n\txorb %%dl, %%dl\n\tcall *%%eax" : "=a"(r) : "c"(obj), "a"((u32)g_menu_tramp) : "edx", "memory");
    return r;
}
u32 __attribute__((cdecl)) menu_wait(u32 obj) {
    put("WIPE: game-over menu on the client: not shown, waiting for the host\r\n"); flush();
    g_menu_done = 0; g_menu_watch = 1;
    CreateThread(0, 0, menu_watcher, 0, 0, 0);
    u32 r = 0;
    /* 0.202: the menu is not shown at all (the client sat in front of a Retry menu it could not use): the screen is dark
       with "Waiting for host..."; keep the window alive here until the watcher sees the host back (30 min at most) */
    (void)menu_orig;
    for (int guard = 0; guard < 60000 && g_dark && !g_menu_done; guard++) {
        MSG_ msg; int k = 0;
        while (k++ < 50 && PeekMessageA(&msg, 0, 0, 0, 1)) { if (msg.msg == 0x0012) break; TranslateMessage(&msg); DispatchMessageA(&msg); }
        Sleep(30);
    }
    g_menu_watch = 0;
    Sleep(60);
    put("WIPE: host is back -> Retry\r\n");
    (void)r;
    return 0x4FD;
}
/* 0.125 diagnostic: every modal menu (0x5EBA40) with its caller, both sides (which one is the arrest game over?) */
static void arrested(u32 caller);
void __attribute__((cdecl)) menu_log(u32 ret, u32 obj) {
    g_menu_caller = ret; g_menu_open = 1; g_menu_obj = obj;
    if (ret == 0x0049A459u) arrested(ret);   /* 0.126: the police's game-over menu (0x49A3D3.., text 980000) */
    /* 0.312: the race's "damage and difficulty" dialog (0x5561DC, vt 0x6252A0, class "damageanddifficulty"): not shown,
       answered like Cancel (-1): the game's own settings stay - difficulty racer+0x38 (the dialog's 5 choices, the
       game sets 1 at 0x549D00; OK would copy its choice there) and damage racer+0x2C7 (default 1) */
    if (ret == 0x0055621Cu) {
        u32 rc = rdf(0x00646DBCu);
        g_menu_auto = 0xFFFFFFFFu;
        put("RACE: difficulty dialog skipped (difficulty "); putn(rc ? rdf(rc + 0x38) : 0xFFFFFFFFu); put(", damage "); putn(rc ? *(u8 *)(rc + 0x2C7) : 0xFFu); put(")\r\n");
    }
    if (g_in_race) { put("RACE: menu caller "); putx(ret); put(" obj "); putx(obj); put(" vt "); putx(okp(obj, 4) ? rdf(obj) : 0); put("\r\n"); }   /* 0.296 */
    static u32 n; if (n++ > 200) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    put("MENU: caller "); putx(ret); put(" obj "); putx(obj); put(" vt "); putx(okp(obj, 4) ? rdf(obj) : 0);
    put(" text "); putx(okp(obj, 0x34) ? rdf(obj + 0x30) : 0);
    put(" m+0x2AD8="); putn(m ? *(u8 *)(m + 0x2AD8) : 0); put(" m+0x48="); putn(m ? rdf(m + 0x48) : 0);
    put(" me+0x5E="); putn(me ? *(u8 *)(me + 0x5E) : 0); put(" energy="); putf(me ? *(float *)(me + 0x644) : 0); put("\r\n");
}
__attribute__((naked)) static void menu_stub(void) {
    __asm__ volatile(
        "pushl %eax\n\t"
        "pushl %ecx\n\t"
        "pushl %edx\n\t"
        "pushl %ecx\n\t"
        "pushl 16(%esp)\n\t"
        "call _menu_log\n\t"
        "addl $8, %esp\n\t"
        "popl %edx\n\t"
        "popl %ecx\n\t"
        "popl %eax\n\t"
        "cmpl $0, _g_menu_auto\n\t"
        "je 2f\n\t"
        "movl _g_menu_auto, %eax\n\t"
        "movl $0, _g_menu_auto\n\t"
        "ret $4\n\t"
        "2:\n\t"
        "cmpl $0, _g_block_menu\n\t"
        "je 1f\n\t"
        "pushl %ecx\n\t"
        "call _menu_wait\n\t"
        "addl $4, %esp\n\t"
        "ret $4\n\t"
        "1:\n\t"
        "pushl 4(%esp)\n\t"
        "call *_g_menu_tramp_p\n\t"
        "pushl %eax\n\t"
        "pushl %eax\n\t"
        "call _menu_res\n\t"
        "addl $4, %esp\n\t"
        "popl %eax\n\t"
        "ret $4\n\t");
}
/* 0.125 diagnostic: every actor added to the mission (0x5A77C0, thiscall(mission, actor) ret 4) with its caller:
   which code makes the cops (and the stream of them on the client) */
void __attribute__((cdecl)) aa_log(u32 ret, u32 a) {
    static u32 n, t0, nsec; u32 now = GetTickCount();
    if (now - t0 > 1000) { t0 = now; nsec = 0; }
    if (n > 600 || nsec++ > 15) return;
    n++;
    u32 f = okp(a, 0x70) ? rdf(a + 0x68) : 0;
    put("ADDACT: caller "); putx(ret); put(" actor "); putx(a); put(" type "); putn(okp(a, 0x14) ? rdf(a + 0x10) : 0);
    put(" \""); putsafe(frame_name(f), 24); put("\"");
    if (okp(f, 0x50)) { float *w = (float *)(f + 0x40); put(" at "); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); }
    put(" t="); putn(now - g_t0); put("\r\n");
}
__attribute__((naked)) static void aa_stub(void) {
    __asm__ volatile(
        "pushl %eax\n\t"
        "pushl %ecx\n\t"
        "pushl %edx\n\t"
        "pushl 16(%esp)\n\t"
        "pushl 16(%esp)\n\t"
        "call _aa_log\n\t"
        "addl $8, %esp\n\t"
        "popl %edx\n\t"
        "popl %ecx\n\t"
        "popl %eax\n\t"
        "pushl %ecx\n\t"
        "pushl %ebx\n\t"
        "pushl %ebp\n\t"
        "pushl %esi\n\t"
        "pushl %edi\n\t"
        "pushl $0x005A77C5\n\t"
        "ret\n\t");
}
/* 0.130 diagnostic: the game's own actor list add 0x53FEA0 (thiscall(game, actor, flag)): cops out of police cars */
void __attribute__((cdecl)) ga_log(u32 ret, u32 a) {
    static u32 n, t0, nsec; u32 now = GetTickCount();
    if (now - t0 > 1000) { t0 = now; nsec = 0; }
    if (n > 600 || nsec++ > 15) return;
    n++;
    u32 f = okp(a, 0x70) ? rdf(a + 0x68) : 0;
    put("GAMEADD: caller "); putx(ret); put(" actor "); putx(a); put(" vt "); putx(okp(a, 4) ? rdf(a) : 0); put(" type "); putn(okp(a, 0x14) ? rdf(a + 0x10) : 0);
    put(" \""); putsafe(frame_name(f), 24); put("\"");
    if (okp(f, 0x50)) { float *w = (float *)(f + 0x40); put(" at "); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); }
    put(" t="); putn(now - g_t0); put("\r\n");
}
__attribute__((naked)) static void ga_stub(void) {
    __asm__ volatile(
        "pushl %eax\n\t"
        "pushl %ecx\n\t"
        "pushl %edx\n\t"
        "pushl 16(%esp)\n\t"
        "pushl 16(%esp)\n\t"
        "call _ga_log\n\t"
        "addl $8, %esp\n\t"
        "popl %edx\n\t"
        "popl %ecx\n\t"
        "popl %eax\n\t"
        "pushl %ebx\n\t"
        "pushl %ebp\n\t"
        "pushl %esi\n\t"
        "pushl %edi\n\t"
        "movl %ecx, %edi\n\t"
        "pushl $0x0053FEA6\n\t"
        "ret\n\t");
}
/* 0.131 diagnostic: every human built (ctor 0x5071A0, thiscall) and every actor made by the factory 0x53F7D0(type),
   with the caller: where the cops come from */
static u32 g_rb_collect, g_rb_hum[64], g_rb_nh;   /* 0.144: was 16, every first call hit it: the rest stayed "road_bl_E", untracked */
void __attribute__((cdecl)) hc_log(u32 ret, u32 self, u32 kind) {
    if (g_rb_collect && !kind && g_rb_nh < 64) g_rb_hum[g_rb_nh++] = self;
    static u32 n, t0, nsec; u32 now = GetTickCount();
    if (now - t0 > 1000) { t0 = now; nsec = 0; }
    if (n > 600 || nsec++ > 20) return;
    n++;
    put(kind ? "FACTORY: caller " : "HUMANCTOR: caller "); putx(ret); put(kind ? " type " : " this "); kind ? putn(self) : putx(self);
    float *me = player_pos(); if (me) { put(" me at "); putf(me[0]); put(" "); putf(me[2]); }
    put(" t="); putn(now - g_t0); put("\r\n");
}
__attribute__((naked)) static void hc_stub(void) {
    __asm__ volatile(
        "pushl %eax\n\t" "pushl %ecx\n\t" "pushl %edx\n\t"
        "pushl $0\n\t" "pushl %ecx\n\t" "pushl 20(%esp)\n\t"
        "call _hc_log\n\t" "addl $12, %esp\n\t"
        "popl %edx\n\t" "popl %ecx\n\t" "popl %eax\n\t"
        "pushl $0xFFFFFFFF\n\t" "pushl $0x0061EF25\n\t" "pushl $0x005071A7\n\t" "ret\n\t");
}
__attribute__((naked)) static void fa_stub(void) {
    __asm__ volatile(
        "pushl %eax\n\t" "pushl %ecx\n\t" "pushl %edx\n\t"
        "pushl $1\n\t" "pushl 20(%esp)\n\t" "pushl 20(%esp)\n\t"
        "call _hc_log\n\t" "addl $12, %esp\n\t"
        "popl %edx\n\t" "popl %ecx\n\t" "popl %eax\n\t"
        "movl %fs:0, %eax\n\t" "pushl $0x0053F7D6\n\t" "ret\n\t");
}
/* 0.135: police = roadblocks. 0.134 log: when the cops "get out", the police manager (mission+0x2DA0) runs 0x49B860
   (thiscall, 3 args, ret 0xC; the police script's command 0x4723D9: args 1, n, flag): the traffic police car is hidden and
   a roadblock car ("road_bl_C_15", poli00) is put in its place with cops "road_bl_E" (pol12 / pol13; humans built at
   0x49C5F8, kept in the police manager, not in the actor list). The client never ran it (its scripts are the host's).
   Host: sends "MRB1" {args}; the client runs the same call (its own calls are refused). The cops a call builds are
   renamed "rbcop_<call>_<i>" on both sides in build order and tracked, so the NPC stream moves the client's ones. */
static u8 g_rb_tramp[16];
static u32 g_rb_seq, g_rb_allow;
typedef struct { u32 magic, epoch, seq, a1, a2, a3; } pkt_rb;
static pkt_rb g_rb_last, g_rb_hlast; static u32 g_rb_applied_m;
/* 0.372: the host's last roadblock call again every 5 s (same seq: the client takes it once). Lucas 2 from the menu: the
   roadblock the mission makes at its start was sent while the client still loaded; it never got it, had no "rbcop" pool,
   and the cops that got out of the police car after the crash ("rbcop_001_11", "_15") were missing here. */
static void rb_host_resend(u32 now) {
    static u32 last;
    if (g_role != 0 || g_sock == 0xFFFFFFFFu || !g_rb_hlast.seq || g_rb_hlast.epoch != g_epoch || now - last < 5000) return;
    last = now;
    sendto(g_sock, (const char *)&g_rb_hlast, sizeof(g_rb_hlast), 0, &g_peer, sizeof(g_peer));
}
static void THISCALL rb_wrap(u32 self, u32 a1, u32 a2, u32 a3) {
    if (g_role == 1 && !g_rb_allow) { put("RB: my own roadblock call refused (args "); putn(a1); put(" "); putn(a2); put(" "); putn(a3); put(")\r\n"); return; }
    u32 seq = ++g_rb_seq;
    if (g_role == 0 && g_sock != 0xFFFFFFFFu) {
        pkt_rb pk = { RB_MAGIC, g_epoch, seq, a1, a2, a3 };
        for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        for (u32 k = 0; k < sizeof(pk); k++) ((u8 *)&g_rb_hlast)[k] = ((u8 *)&pk)[k];   /* 0.372: sent again every 5 s */
    }
    g_rb_collect = 1; g_rb_nh = 0;
    ((void(THISCALL *)(u32, u32, u32, u32))(void *)g_rb_tramp)(self, a1, a2, a3);
    g_rb_collect = 0;
    /* 0.151: after a host Retry the pool keeps some of its humans (0.150 log: RB #2..#4 built 2, 3, 6 new humans on the
       host, 36 on the client), so build order no longer matches. The pool itself is the vector at pm+0x70..0x74
       (8-byte entries, human first; up to 36). Name by pool index instead, the same on both sides. */
    {
        u32 b = rdf(self + 0x70), e = rdf(self + 0x74), n = 0;
        if (b && e > b && (e - b) / 8 <= 64) {
            for (u32 a = b; a < e; a += 8) { u32 h = rdf(a); if (okp(h, 0x700) && rdf(h + 0x10) == 27) g_rb_hum[n++] = h; }
            put("RB: pool has "); putn((e - b) / 8); put(" entries, "); putn(n); put(" humans (built now "); putn(g_rb_nh); put(")\r\n");
            if (n) g_rb_nh = n;
        } else put("RB: pool vector not readable, naming by build order\r\n");
    }
    put("RB: roadblock #"); putn(seq); put(" args "); putn(a1); put(" "); putn(a2); put(" "); putn(a3); put(" -> "); putn(g_rb_nh); put(" cops:");
    for (u32 i = 0; i < g_rb_nh; i++) {
        u32 h = g_rb_hum[i], f = okp(h, 0x700) ? rdf(h + 0x68) : 0;
        if (!okp(f, 0x130)) continue;
        char nm[24] = "rbcop_"; int k = 6;
        { u32 v = seq % 1000; nm[k++] = (char)('0' + v / 100); nm[k++] = (char)('0' + v / 10 % 10); nm[k++] = (char)('0' + v % 10); }
        nm[k++] = '_'; nm[k++] = (char)('0' + i / 10); nm[k++] = (char)('0' + i % 10); nm[k] = 0;
        ((void(WINAPI *)(u32, const char *))vfn(f, 0x28))(f, nm);
        drv_track(h);
        put(" "); put(nm); put("(type "); putn(rdf(h + 0x10)); put(" vt "); putx(rdf(h)); put(")");
    }
    put("\r\n");
    g_nc_built = 0;
}
static void rb_recv(void *buf, int len) {
    pkt_rb *pk = (pkt_rb *)buf;
    static u32 last;
    if (g_role != 1 || len != (int)sizeof(pkt_rb) || pk->epoch != g_host_epoch || pk->seq == last) return;
    last = pk->seq;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) return;
    if (m == g_rb_applied_m && g_rb_last.seq == pk->seq && g_rb_last.epoch == pk->epoch) return;   /* 0.372: already have it (replayed) */
    /* 0.179: not during / right after a restart (0.178: the host's roadblock #5 renamed my old pool in the middle of my
       restart, then the scene reload: the client crashed). Kept; rb_replay_tick replays it 10 s later if needed. */
    if (g_dark || g_restart_pending || g_reload_t || (g_scene_t && GetTickCount() - g_scene_t < 10000)) {   /* 0.241: + g_reload_t (crash: roadblock applied while my Retry load was running) */
        g_rb_last = *pk; g_rb_lift_t = GetTickCount(); put("RB: host roadblock during my restart, kept for later\r\n"); return;
    }
    if (pk->seq != g_rb_seq + 1) { put("RB: host roadblock #"); putn(pk->seq); put(", mine at #"); putn(g_rb_seq); put(": numbering follows the host\r\n"); g_rb_seq = pk->seq - 1; }
    g_rb_allow = 1;
    rb_wrap(m + 0x2DA0, pk->a1, pk->a2, pk->a3);
    g_rb_allow = 0;
    g_rb_last = *pk; g_rb_applied_m = m;
}
/* 0.153: 0.152 log: the host's RB #2 (after its Retry) reached the client while it was still in the old mission (pool
   kept, "built now 0"); then the client restarted into a new mission with an empty pool and no roadblock call, so it had
   no cops at all (npc cache 7 humans). Client: replay the host's last roadblock call once per mission, 2 s after the
   mission changed and the client is no longer dark. */
static void rb_replay_tick(u32 now) {
    static u32 lm, tm;
    if (g_role != 1 || !g_rb_last.seq || g_dark || g_reload_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (m != lm) { lm = m; tm = now; }
    /* 0.154: 0.153 log: the client's Retry keeps the same mission object (no pointer change, no replay), but its pool
       humans are not usable after its restart (npc cache 7). Also replay 2 s after the client comes back from dark. */
    int lifted = g_rb_lift_t && now - g_rb_lift_t >= 10000;
    /* 0.178: after a restart the client's own scripts now run until the host plays and make their own roadblock call:
       replay only if my pool is still empty 10 s later (0.177: replaying 36 cops right after the restart, the client hung) */
    if (lifted && rdf(m + 0x2DA0 + 0x74) != rdf(m + 0x2DA0 + 0x70)) { g_rb_lift_t = 0; put("RB: back from dark, my own pool exists, no replay\r\n"); return; }
    if (g_rb_last.epoch != g_host_epoch) return;
    if (!lifted && (m == g_rb_applied_m || now - tm < 2000)) return;
    g_rb_lift_t = 0;
    put(lifted ? "RB: I am back from dark after the host's roadblock #" : "RB: my mission changed after the host's roadblock #"); putn(g_rb_last.seq); put(" -> replaying it\r\n");
    g_rb_seq = g_rb_last.seq - 1;
    g_rb_allow = 1;
    rb_wrap(m + 0x2DA0, g_rb_last.a1, g_rb_last.a2, g_rb_last.a3);
    g_rb_allow = 0;
    g_rb_applied_m = m;
}
static void install_rb_hook(void) {
    u8 *q = (u8 *)0x0049B860u;
    if (!(q[0] == 0x6A && q[1] == 0xFF && q[2] == 0x68 && *(u32 *)(q + 3) == 0x0061E6A9u)) { put("RB: unexpected bytes\r\n"); return; }
    static const u8 t[13] = { 0x6A, 0xFF, 0x68, 0xA9, 0xE6, 0x61, 0x00, 0x68, 0x67, 0xB8, 0x49, 0x00, 0xC3 };   /* push -1; push 0x61E6A9; push 0x49B867; ret */
    u32 old; for (int k = 0; k < 13; k++) g_rb_tramp[k] = t[k];
    VirtualProtect(g_rb_tramp, sizeof(g_rb_tramp), 0x40, &old);
    put(detour(0x0049B860u, 7, (void *)rb_wrap) ? "RB: roadblock hook installed\r\n" : "RB: hook FAILED\r\n");
}
static void install_aa_hook(void) {
    install_rb_hook();
    {   u8 *q = (u8 *)0x005071A0u;
        if (q[0] == 0x6A && q[1] == 0xFF && q[2] == 0x68 && *(u32 *)(q + 3) == 0x0061EF25u)
            put(detour(0x005071A0u, 7, (void *)hc_stub) ? "human-ctor log: installed\r\n" : "human-ctor log: FAILED\r\n");
        else put("human-ctor log: unexpected bytes\r\n"); }
    {   u8 *q = (u8 *)0x0053F7D0u;
        if (q[0] == 0x64 && q[1] == 0xA1 && *(u32 *)(q + 2) == 0)
            put(detour(0x0053F7D0u, 6, (void *)fa_stub) ? "factory log: installed\r\n" : "factory log: FAILED\r\n");
        else put("factory log: unexpected bytes\r\n"); }
    {   u8 *q = (u8 *)0x0053FEA0u;
        if (q[0] == 0x53 && q[1] == 0x55 && q[2] == 0x56 && q[3] == 0x57 && q[4] == 0x8B && q[5] == 0xF9)
            put(detour(0x0053FEA0u, 6, (void *)ga_stub) ? "game-add log: installed\r\n" : "game-add log: FAILED\r\n");
        else put("game-add log: unexpected bytes\r\n"); }
    u8 *p = (u8 *)0x005A77C0u;
    if (p[0] != 0x51 || p[1] != 0x53 || p[2] != 0x55 || p[3] != 0x56 || p[4] != 0x57) { put("add-actor log: unexpected bytes\r\n"); return; }
    put(detour(0x005A77C0u, 5, (void *)aa_stub) ? "add-actor log: installed\r\n" : "add-actor log: FAILED\r\n");
}
/* 0.233 diagnostic: who sets a detector running (zbrane wakes at ip 96 only for the host; 0.230's stack scan gave stale
   values). 0x406DA0 (set state, refused when the state is 2) and 0x406DD0 (2 -> 0) rewritten here with the same effect,
   logging type-5 actors' changes with the caller. */
static void THISCALL st_set(u32 a, u32 st) {
    u32 cur = *(u32 *)(a + 0x1C);
    if (cur == 2 || cur == st) return;
    if (*(u32 *)(a + 0x10) == 5) {
        static u32 n; if (n++ < 300) { u32 f = *(u32 *)(a + 0x68); put("DETSTATE \""); putsafe(f && !IsBadReadPtr((void *)f, 0x104) ? frame_name(f) : "?", 31); put("\" "); putn(cur); put(" -> "); putn(st); put(" by "); putx((u32)__builtin_return_address(0)); put(" t="); putn(GetTickCount() - g_t0);
            u32 ra = (u32)__builtin_return_address(0);
            if ((ra == 0x0046E111u || ra == 0x0046E105u || ra == 0x0046E11Du) && g_1a_script && !IsBadReadPtr(g_1a_script, 0x48)) {
                u32 ow = *(u32 *)(g_1a_script + 0x44), of = ow && !IsBadReadPtr((void *)ow, 0x70) ? *(u32 *)(ow + 0x68) : 0;
                put(" from script of \""); putsafe(of && !IsBadReadPtr((void *)of, 0x104) ? frame_name(of) : "?", 31); put("\" ip="); putn(g_1a_ip);
                /* the script that woke a sleeping detector: dump it once (which condition it waited for) */
                static u8 *dumped[16]; static int nd;
                int k = 0; for (; k < nd && dumped[k] != g_1a_script; k++) ;
                if (cur == 1 && st == 0 && k == nd && nd < 16) {
                    dumped[nd++] = g_1a_script;
                    u32 b = *(u32 *)(g_1a_script + 0x10), e = *(u32 *)(g_1a_script + 0x14), cnt = (b && e > b) ? (e - b) / 8 : 0;
                    put("\r\nWAKEDUMP "); putn(cnt); put(" commands");
                    for (u32 i = 0; i < cnt && i < 300; i++) {
                        if (IsBadReadPtr((void *)(b + i * 8), 8)) break;
                        u32 o = *(u32 *)(b + i * 8), ar = *(u32 *)(b + i * 8 + 4);
                        put("\r\nWD "); putn(i); put(" "); putx(o);
                        if (ar && !IsBadReadPtr((void *)ar, 24)) { put(" "); const u8 *q = (const u8 *)ar; for (int j = 0; j < 24; j++) { const char *hx = "0123456789abcdef"; char t[3] = {hx[q[j] >> 4], hx[q[j] & 15], 0}; put(t); } put(" \""); putsafe((const char *)ar, 24); put("\""); }
                    }
                    flush();
                }
            }
            put("\r\n"); }
    }
    u32 g = *(u32 *)0x0063788Cu; *(u8 *)(*(u32 *)(g + 0x24) + 0x10C) = 1;
    *(u32 *)(a + 0x1C) = st;
}
static void THISCALL st_wake(u32 a) {
    if (*(u32 *)(a + 0x1C) != 2) return;
    if (*(u32 *)(a + 0x10) == 5) {
        static u32 n; if (n++ < 300) { u32 f = *(u32 *)(a + 0x68); put("DETSTATE \""); putsafe(f && !IsBadReadPtr((void *)f, 0x104) ? frame_name(f) : "?", 31); put("\" 2 -> 0 by "); putx((u32)__builtin_return_address(0)); put(" t="); putn(GetTickCount() - g_t0); put("\r\n"); }
    }
    *(u32 *)(a + 0x1C) = 0;
    u32 g = *(u32 *)0x0063788Cu; *(u8 *)(*(u32 *)(g + 0x24) + 0x10C) = 1;
}
static void install_state_hooks(void) {
    const u8 *a = (const u8 *)0x00406DA0u, *b = (const u8 *)0x00406DD0u;
    int oa = a[0] == 0x8B && a[1] == 0x41 && a[2] == 0x1C && a[3] == 0x83 && a[4] == 0xF8;
    int ob = b[0] == 0x83 && b[1] == 0x79 && b[2] == 0x1C && b[3] == 0x02 && b[4] == 0x75;
    if (oa && ob) { detour(0x00406DA0u, 5, (void *)st_set); detour(0x00406DD0u, 5, (void *)st_wake); put("DETSTATE hooks: installed\r\n"); }
    else put("DETSTATE hooks: bytes differ, not installed\r\n");
}
static void install_menu_hook(void) {
    u8 *p = (u8 *)0x005EBA40u;
    if (p[0] != 0x83 || p[1] != 0xEC || p[2] != 0x18 || p[3] != 0x55 || p[4] != 0x56) { put("menu hook: unexpected bytes, not installed\r\n"); return; }
    { static const u8 t[11] = {0x83, 0xEC, 0x18, 0x55, 0x56, 0x68, 0x45, 0xBA, 0x5E, 0x00, 0xC3}; u32 old;
      for (int k = 0; k < 11; k++) g_menu_tramp[k] = t[k];
      VirtualProtect(g_menu_tramp, sizeof(g_menu_tramp), 0x40, &old); }
    put(detour(0x005EBA40u, 5, (void *)menu_stub) ? "menu hook: installed (client game-over menu waits for the host)\r\n" : "menu hook: FAILED\r\n");
}
static void dead_recv(void *buf, int len) {
    pkt_dead *d = (pkt_dead *)buf;
    static u32 last_seq, last_t;
    /* 0.342: the client's death counter starts again with each client game; "seq <= last" dropped every death of a
       client that was restarted while the host kept running (no line at all, the host never faded, the client stayed
       dark). Now only the same death within 10 s is a repeat. */
    if (len != (int)sizeof(pkt_dead) || d->magic != DEAD_MAGIC || (d->seq == last_seq && GetTickCount() - last_t < 10000)) return;
    last_seq = d->seq; last_t = GetTickCount();
    if (g_role != 0) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    put("DEATH: the client died (its epoch "); putn(d->epoch); put(", mine "); putn(g_epoch); put(")");
    if (!me || d->epoch != g_epoch || *(float *)(me + 0x644) <= 0.0f || g_wipe) { put(" -> ignored\r\n"); return; }
    g_wipe = 1;
    wipe_send();
    put(" -> team down: host fades out and shows the menu\r\n");
}
/* diagnostic: every add to / remove from the usable list (mission+0x29EC) of a weapon item, with the caller address */
void __attribute__((cdecl)) item_list_log(u32 list, u32 it, u32 ret, u32 add);
static const char *item_model(u32 it);
static void ev_push(u32 add, u32 it, u32 caller);
/* 0.287 diagnostic: who put each usable item on the list (two "Open door" entries for one door) */
static struct { u32 it, caller, t; } g_uadd[1024]; static u32 g_uadd_n;
static u32 uadd_caller(u32 it, u32 *t) { for (u32 k = 0; k < 1024; k++) if (g_uadd[k].it == it) { if (t) *t = g_uadd[k].t; return g_uadd[k].caller; } return 0; }
void __attribute__((cdecl)) item_list_log(u32 list, u32 it, u32 ret, u32 add) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (m && list == m + 0x29EC && it && add) { u32 k = g_uadd_n++ & 1023; g_uadd[k].it = it; g_uadd[k].caller = ret; g_uadd[k].t = GetTickCount() - g_t0; }
    if (!m || list != m + 0x29EC || !it || IsBadReadPtr((void *)it, 0x38)) return;
    const char *b = item_model(it);
    if (!b) return;
    float *w = (float *)(rdf(it + 0x18) + 0x40);
    ev_push(add, it, ret);
    put(add ? "IADD " : "IDEL "); putx(it); put(" \""); putsafe(b, 30); put("\" caller="); putx(ret);
    put(" t="); putn(GetTickCount() - g_t0); put(" w="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put("\r\n");
}
__attribute__((naked)) static void iadd_stub(void) {
    __asm__ volatile(
        "pushal\n\t"
        "pushl $1\n\t"
        "pushl 36(%esp)\n\t"   /* return address (32 + 4) */
        "pushl 44(%esp)\n\t"   /* item (32 + 4 + 8) */
        "pushl %ecx\n\t"
        "call _item_list_log\n\t"
        "addl $16, %esp\n\t"
        "popal\n\t"
        "subl $8, %esp\n\t"
        "pushl %ebx\n\t"
        "pushl %esi\n\t"
        "pushl $0x0055DD65\n\t"
        "ret\n\t");
}
__attribute__((naked)) static void idel_stub(void) {
    __asm__ volatile(
        "pushal\n\t"
        "pushl $0\n\t"
        "pushl 36(%esp)\n\t"
        "pushl 44(%esp)\n\t"
        "pushl %ecx\n\t"
        "call _item_list_log\n\t"
        "addl $16, %esp\n\t"
        "popal\n\t"
        "movl 4(%esp), %edx\n\t"
        "pushl %ebx\n\t"
        "pushl $0x0055DF15\n\t"
        "ret\n\t");
}
static void usable_dup_scan(u32 m) {
    static u32 last, nlog; static u32 seen[64][2]; static u32 nseen;
    u32 now = GetTickCount();
    if (now - last < 2000 || nlog >= 30) return;
    last = now;
    u32 lb = rdf(m + 0x29F0), le = rdf(m + 0x29F4);
    if (!lb || le <= lb || (le - lb) / 4 > 4096) return;
    static u32 v[4096]; u32 n = 0, cnt = (le - lb) / 4;
    for (u32 i = 0; i < cnt; i++) { u32 a = rdf(lb + i * 4); if (okp(a, 0x40)) v[n++] = a; }
    for (u32 i = 0; i < n; i++) {
        u32 a = v[i];
        for (u32 j = i + 1; j < n; j++) {
            u32 b = v[j]; if (a == b) continue;
            if (rdf(a + 0x10) != rdf(b + 0x10) || rdf(a + 0x18) != rdf(b + 0x18)) continue;
            float dx = *(float *)a - *(float *)b, dy = *(float *)(a + 4) - *(float *)(b + 4), dz = *(float *)(a + 8) - *(float *)(b + 8);
            if (dx * dx + dy * dy + dz * dz > 0.04f) continue;
            int old = 0; for (u32 q = 0; q < nseen; q++) if (seen[q][0] == a && seen[q][1] == b) old = 1;
            if (old) continue;
            if (nseen < 64) { seen[nseen][0] = a; seen[nseen][1] = b; nseen++; }
            nlog++;
            for (int w = 0; w < 2; w++) {
                u32 x = w ? b : a, t = 0, c = uadd_caller(x, &t);
                put(w ? "  B " : "USEDUP: two usable items at one spot\r\n  A "); putx(x); put(" added by "); putx(c); put(" t="); putn(t); put(" :");
                for (int q = 0; q < 16; q++) { put(" "); putx(rdf(x + q * 4)); }
                u32 e = rdf(x + 0x28); if (okp(e, 0x70)) { put(" | +28 vt "); putx(rdf(e)); put(" type "); putn(rdf(e + 0x10)); put(" \""); putsafe(frame_name(rdf(e + 0x68)), 24); put("\""); }
                put("\r\n");
            }
            if (nlog >= 30) return;
        }
    }
}
static void install_item_hooks(void) {
    u8 *a = (u8 *)0x0055DD60u, *d = (u8 *)0x0055DF10u;
    if (a[0] == 0x83 && a[1] == 0xEC && a[2] == 0x08 && a[3] == 0x53 && a[4] == 0x56) detour(0x0055DD60u, 5, (void *)iadd_stub); else put("item hooks: add bytes differ\r\n");
    if (d[0] == 0x8B && d[1] == 0x54 && d[2] == 0x24 && d[3] == 0x04 && d[4] == 0x53) detour(0x0055DF10u, 5, (void *)idel_stub); else put("item hooks: remove bytes differ\r\n");
    put("item hooks: installed (IADD/IDEL)\r\n");
}
/* ---- ground weapons ----
   Usable objects live in the vector at mission+0x29EC (begin +0x29F0, end +0x29F4); add = 0x55DD60(list, item),
   remove = 0x55DF10(list, item), which also frees the frame (item flags bit 1) and the item (bit 0).
   Item (0x38 bytes, zeroed by 0x47AEF0): [0..2] pos, [3] radius 0.5, [5] flags 3, [6] frame, [8] sector, byte [9] = 1,
   short [10] weapon id, [11] ammo, [12] ammo 2, [13] self (as CREATEWEAPONFROMFRAME, op 0x58, builds them).
   A ground weapon's frame: unnamed type 9, model "2*.i3d", parent = primary sector.
   Rule (owner): weapons a mission puts out stay per-player. Only run-time drops are single, owned by the host. A drop is a new
   ground weapon whose model just vanished from some actor's hand. */
static u32 g_items_on = 1;
static u32 g_shared_id[MAX_SHARED], g_shared_item[MAX_SHARED], g_nshared, g_next_id = 1;   /* host */
static char g_shared_model[MAX_SHARED][40]; static float g_shared_pos[MAX_SHARED][3];
static u32 g_mir_id[MAX_SHARED], g_mir_item[MAX_SHARED], g_nmir;                            /* client */
static u32 g_mine[64], g_nmine;                                                             /* items we spawned */
static u32 item_list_begin(u32 m) { return rdf(m + 0x29F0); }
static u32 item_list_end(u32 m) { return rdf(m + 0x29F4); }
static const char *item_model(u32 it) {
    u32 f = rdf(it + 0x18);
    if (!f || rdf(f + 0x110) != 9) return 0;
    const char *mdl = (const char *)rdf(f + 0x154);
    if (!mdl || IsBadReadPtr(mdl, 8)) return 0;
    const char *b = mdl; for (const char *q = mdl; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
    return b[0] == '2' ? b : 0;
}
static int item_present(u32 m, u32 it) {
    for (u32 q = item_list_begin(m); q && q < item_list_end(m); q += 4) if (rdf(q) == it) return 1;
    return 0;
}
static void item_fill(u32 it, item_ent *e) {
    const char *b = item_model(it); u32 f = rdf(it + 0x18);
    int k = 0; if (b) for (; k < 39 && b[k]; k++) e->model[k] = b[k]; e->model[k] = 0;
    e->wid = *(u16 *)(it + 0x28); e->ammo1 = rdf(it + 0x2C); e->ammo2 = rdf(it + 0x30);
    for (k = 0; k < 3; k++) e->pos[k] = ((float *)(f + 0x40))[k];
    for (k = 0; k < 4; k++) e->rot[k] = ((float *)(f + 0x9C))[k];
}
static void item_remove(u32 m, u32 it) {
    if (m && it && item_present(m, it)) ((void(THISCALL *)(u32, u32))0x0055DF10u)(m + 0x29EC, it);
}
/* make an item invisible and out of reach without freeing it (a falling item may still be held by physics) */
static void item_ghost(u32 it) {
    u32 f = rdf(it + 0x18);
    if (f) ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, 0);
    float *ip = (float *)it; if (ip[1] > -5000.0f) ip[1] -= 10000.0f;
}
static u32 g_taken_ids[32], g_ntaken, g_ghost_now;   /* host: shared ids the client took (their successors are ghosted and removed) */
static int id_taken(u32 id) { for (u32 i = 0; i < g_ntaken; i++) if (g_taken_ids[i] == id) return 1; return 0; }
/* 0.225: the sector a mirrored ground weapon goes under. 0.224 and before: always the scene's primary sector, and inside a
   building (parking lot halls) the indoor sectors are drawn, not the primary one: the mirrors were built but never seen.
   Now the sector of the nearest human (the one who dropped it), else of my Tommy, else the primary sector. */
static u32 item_sector_for(const float *p, u32 dflt) {
    u32 best = 0; float bd = 64.0f;
    for (u32 i = 0; i < g_nc_n; i++) {
        u32 f = g_nc[i].frame; if (!okp(f, 0x130)) continue;
        float *w = (float *)(f + 0x40), dx = w[0] - p[0], dy = w[1] - p[1], dz = w[2] - p[2], d = dx * dx + dy * dy + dz * dz;
        u32 par = rdf(f + 0x120);
        if (d < bd && okp(par, 0x130)) { bd = d; best = par; }
    }
    if (!best) {
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, mf = me ? rdf(me + 0x68) : 0;
        if (okp(mf, 0x130)) { float *w = (float *)(mf + 0x40), dx = w[0] - p[0], dz = w[2] - p[2]; u32 par = rdf(mf + 0x120); if (dx * dx + dz * dz < 1600.0f && okp(par, 0x130)) best = par; }
    }
    return best ? best : dflt;
}
static u32 item_spawn(u32 m, item_ent *e) {
    u32 g = rdf(0x0063788Cu), scene = g ? rdf(g + 0x10) : 0, sec = scene ? rdf(scene + 0x210) : 0, drv = rd(I3D_DRIVER);
    if (!m || !sec || !drv) return 0;
    sec = item_sector_for(e->pos, sec);
    u32 f = ((create_frame_t)vfn(drv, 0x50))(drv, 9);
    if (!f) return 0;
    if (((load_model_t)FN_LOAD_MODEL)(MODEL_CACHE, f, e->model, 0, 0, 0, 0) != 0) { put("ITEM: model load failed\r\n"); return 0; }
    ((frame_set_pos_t)FN_SET_POS)(f, e->pos);
    ((frame_set_rot_t)FN_SET_ROT)(f, e->rot);
    ((frame_link_t)vfn(f, 0x2C))(f, sec, 0);
    ((frame_update_t)vfn(f, 0x18))(f);
    u32 it = ((u32(__cdecl *)(u32))0x006106FCu)(0x38);
    if (!it) return 0;
    ((void(__attribute__((fastcall)) *)(u32))0x0047AEF0u)(it);
    float *ip = (float *)it;
    ip[0] = e->pos[0]; ip[1] = e->pos[1] + 0.0f; ip[2] = e->pos[2]; ip[3] = 0.5f;
    *(u32 *)(it + 0x10) = 0; *(u32 *)(it + 0x14) = 3; *(u32 *)(it + 0x18) = f; *(u32 *)(it + 0x1C) = 0; *(u32 *)(it + 0x20) = sec;
    *(u8 *)(it + 0x24) = 1; *(u16 *)(it + 0x28) = (u16)e->wid; *(u32 *)(it + 0x2C) = e->ammo1; *(u32 *)(it + 0x30) = e->ammo2; *(u32 *)(it + 0x34) = it;
    ((void(THISCALL *)(u32, u32))0x0055DD60u)(m + 0x29EC, it);
    if (g_nmine < 64) g_mine[g_nmine++] = it; else g_mine[g_nmine - 1] = it;
    return it;
}
/* models held by actors right now (weapon frames under any actor's tree), with counts */
static struct { char model[40]; u32 n; } g_held[48], g_held_prev[48];
static u32 g_nheld, g_nheld_prev;
static struct { char model[40]; u32 t, mine; } g_van[16]; /* models that left someone's hand recently */
static char g_my_held[40], g_my_held_prev[40];
static void held_add(const char *b) {
    for (u32 i = 0; i < g_nheld; i++) if (lstrcmpiA(g_held[i].model, b) == 0) { g_held[i].n++; return; }
    if (g_nheld < 48) { int k = 0; for (; k < 39 && b[k]; k++) g_held[g_nheld].model[k] = b[k]; g_held[g_nheld].model[k] = 0; g_held[g_nheld++].n = 1; }
}
static u32 held_count(const char *b, int prev) {
    u32 n = prev ? g_nheld_prev : g_nheld;
    for (u32 i = 0; i < n; i++) if (lstrcmpiA(prev ? g_held_prev[i].model : g_held[i].model, b) == 0) return prev ? g_held_prev[i].n : g_held[i].n;
    return 0;
}
static void held_scan(u32 mission, u32 me) {
    for (u32 i = 0; i < g_nheld; i++) g_held_prev[i] = g_held[i];
    g_nheld_prev = g_nheld; g_nheld = 0;
    { int k = 0; for (; g_my_held[k]; k++) g_my_held_prev[k] = g_my_held[k]; g_my_held_prev[k] = 0; }
    g_my_held[0] = 0;
    static u32 acts[1024]; u32 n = npc_list(mission, acts, 1024);
    for (u32 i = 0; i < n; i++) {
        u32 t = rdf(acts[i] + 0x10); if (t != 27 && t != 2) continue;
        u32 src = rdf(acts[i] + 0x68); if (!src) continue;
        att_ent tmp[MAX_ATT]; u32 c = 0;
        att_collect(src, rd(src + 0x154), tmp, &c, 0);
        {   /* diagnostic: log which actor's hand gains a weapon (to see who picks things up) */
            static u32 la[64], lsig[64]; u32 sig = c;
            for (u32 j = 0; j < c; j++) for (int k = 0; tmp[j].model[k]; k++) sig = sig * 31 + (u8)tmp[j].model[k];
            int slot = -1; for (int k = 0; k < 64; k++) if (la[k] == acts[i]) { slot = k; break; }
            if (slot < 0) { for (int k = 0; k < 64; k++) if (!la[k]) { slot = k; la[k] = acts[i]; lsig[k] = sig; break; } }
            else if (lsig[slot] != sig) {
                lsig[slot] = sig;
                if (c) { put("HELD: \""); putsafe(acts[i] == g_proxy ? "PROXY" : frame_name(src), 24); put("\" now holds \""); putsafe(tmp[0].model, 39); put("\"\r\n"); }
            }
        }
        for (u32 j = 0; j < c; j++) {
            held_add(tmp[j].model);
            if (acts[i] == me && !g_my_held[0]) { int k = 0; for (; k < 39 && tmp[j].model[k]; k++) g_my_held[k] = tmp[j].model[k]; g_my_held[k] = 0; }
        }
    }
    u32 now = GetTickCount();
    for (u32 i = 0; i < g_nheld_prev; i++) {
        u32 before = g_held_prev[i].n, after = held_count(g_held_prev[i].model, 0);
        for (u32 d = after; d < before; d++) {
            int slot = 0; for (int k = 1; k < 16; k++) if (g_van[k].t < g_van[slot].t) slot = k;
            int k = 0; for (; k < 39 && g_held_prev[i].model[k]; k++) g_van[slot].model[k] = g_held_prev[i].model[k]; g_van[slot].model[k] = 0;
            g_van[slot].t = now;
            g_van[slot].mine = g_my_held_prev[0] && lstrcmpiA(g_my_held_prev, g_held_prev[i].model) == 0 && lstrcmpiA(g_my_held, g_held_prev[i].model) != 0;
        }
    }
}
/* a ground weapon of this model appeared: was it just in someone's hand? consumes the match. 0 = no, 1 = someone, 2 = my Tommy */
static int van_take(const char *b) {
    u32 now = GetTickCount();
    for (int k = 0; k < 16; k++) if (g_van[k].t && now - g_van[k].t < 3000 && lstrcmpiA(g_van[k].model, b) == 0) {
        int r = g_van[k].mine ? 2 : 1; g_van[k].t = 0; return r;
    }
    return 0;
}
/* ---- cars (actor type 4, vtable 0x623618; Update = slot +0x38 = 0x41FAC0, thiscall(car, dt)) ----
   step 1: the car the peer drives (its Tommy+0x98 = car) follows the peer: its Update is suppressed while the stream is
   fresh and its frame is moved toward the received position and rotation (smoothed). */
static u32 g_car_upd_orig, g_car_tx, g_car_rx;
static struct { u32 actor, hash, last_rx; float a[7], b[7]; u32 ta, tb, final, cflags, npt; float pt[10][3]; u32 use[8]; float park[3]; u32 scanned; u32 nx; u32 xo[8]; float xl[8][3]; u32 xrot[8]; u32 st_rx, st_new, st_len, st_loads, st_lastlen, pdoors; u8 st[8192]; } g_rc[4];   /* cars the peer drives */
static void rc_apply(int i, u32 now);
static u32 g_send_car;   /* the car I stream as its driver */
/* 0.66: the peer-driven car's Update runs again (0.56-0.65 skipped it: collision, shadow and "get in" points stayed where it
   was parked, and the hand-back re-registration piled up). Before and after it the car (frame + simulation) is put on the
   stream, so the game keeps its own bookkeeping and the car still goes exactly where the driver is. */
static u32 g_car_dt = 16, g_trf_native_upd, g_trf_own_upd;
static u32 g_trf_cars[16]; static u32 g_trf_cars_upd[16];
static void THISCALL car_update(u32 self, u32 dt) {
    u32 now = GetTickCount();
    if (dt && dt < 200) g_car_dt = dt;
    if (g_cc_nold && cc_is_old(self)) return;   /* 0.182: an old coop car, parked under the map */
    for (int i = 0; i < 16; i++) if (g_trf_cars[i] == self) { g_trf_cars_upd[i] = now; g_trf_native_upd++; break; }
    /* 0.66 ran the game's Update between two placements: worse (still not solid, both-at-the-wheel went wild, cars lost
       after a retry). Back to skipping it while the stream is fresh. */
    for (int i = 0; i < 4; i++) if (g_rc[i].actor == self && self != g_send_car && ((g_rc[i].last_rx && now - g_rc[i].last_rx < 600) || (g_rc[i].st_rx && now - g_rc[i].st_rx < 400))) {
        /* 0.72: with the full state stream (MCV2) the game's own Update runs: it carries the car between loads
           (velocities included), and keeps its collision and shadow */
        if (g_rc[i].st_rx && now - g_rc[i].st_rx < 400) break;
        return;
    }
    ((void(THISCALL *)(u32, u32))g_car_upd_orig)(self, dt);
}
static int g_passenger;   /* coop.ini passenger=1: while the peer drives, the other doors stay open (ride along) */
static int g_def_allow; static u32 g_def_blocked; u32 g_def_block_now;
static int rc_fed(u32 car);
static int aic_fed(u32 car);
void deform_check(u32 sim) {   /* called from the stubs: block damage for stream-fed cars */
    g_def_block_now = 0;
    { extern int g_pcd_block; if (g_pcd_block) { g_def_block_now = 1; return; } }
    if (g_def_allow || !sim) return;
    if (rc_fed(sim - 0x70) || aic_fed(sim - 0x70)) { g_def_block_now = 1; g_def_blocked++; }   /* 0.346: + chase cars (AIC) */
}
__attribute__((naked)) static void deform_stub(void) {   /* 0x4D5610: thiscall(sim, 6 args), ret 0x18 */
    __asm__ volatile(
        "pushal\n\t"
        "pushl %ecx\n\t"
        "call _deform_check\n\t"
        "addl $4, %esp\n\t"
        "popal\n\t"
        "cmpl $0, _g_def_block_now\n\t"
        "jne 1f\n\t"
        "subl $0x160, %esp\n\t"
        "pushl $0x004D5616\n\t"
        "ret\n\t"
        "1:\n\t"
        "xorl %eax, %eax\n\t"
        "ret $0x18\n\t");
}
int g_pcd_glass;   /* 0.266: a parked-car load is running: no glass breaking (it re-broke the broken ones every load) */
void glass_check(u32 sim) { deform_check(sim); if (g_pcd_glass) g_def_block_now = 1; }
__attribute__((naked)) static void glass_stub(void) {   /* 0x4D6670: thiscall(sim, part, impulse*), ret 8 */
    __asm__ volatile(
        "pushal\n\t"
        "pushl %ecx\n\t"
        "call _glass_check\n\t"
        "addl $4, %esp\n\t"
        "popal\n\t"
        "cmpl $0, _g_def_block_now\n\t"
        "jne 1f\n\t"
        "pushl %ebx\n\t"
        "movl 8(%esp), %ebx\n\t"
        "pushl $0x004D6675\n\t"
        "ret\n\t"
        "1:\n\t"
        "xorl %eax, %eax\n\t"
        "ret $8\n\t");
}
/* passenger getting out: the player's get-out (0x594FA0) first requires car speed +0x60C below a limit, then, if the
   engine runs (car+0xC9C), the key only switches the engine off (0x4CB5B0) and returns. A passenger's copy gets the
   driver's running engine back with every state load, so it never gets out (0.85: only after the driver stops the engine
   or leaves). For a player not in seat 0 the engine test is skipped: straight to the get-out at 0x59505F. */
__attribute__((naked)) static void exit_stub(void) {
    __asm__ volatile(
        "cmpl $0, 0xac(%edi)\n\t"
        "jne 1f\n\t"
        "cmpb %bl, 0xc9c(%ecx)\n\t"
        "je 1f\n\t"
        "pushl $0x00595042\n\t"
        "ret\n\t"
        "1:\n\t"
        "pushl $0x0059505F\n\t"
        "ret\n\t");
}
static void install_exit_hook(void) {
    u8 *a = (u8 *)0x0059503Au;
    if (a[0] == 0x38 && a[1] == 0x99 && a[2] == 0x9C && a[3] == 0x0C && a[6] == 0x74 && a[7] == 0x1D) {
        detour(0x0059503Au, 8, (void *)exit_stub); put("exit hook: passengers get out with the engine running\r\n");
    } else put("exit hook: bytes differ, not installed\r\n");
}
static void install_damage_hooks(void) {
    u8 *a = (u8 *)0x004D5610u, *b = (u8 *)0x004D6670u;
    if (a[0] == 0x81 && a[1] == 0xEC && *(u32 *)(a + 2) == 0x160) detour(0x004D5610u, 6, (void *)deform_stub); else { put("damage hooks: deform bytes differ\r\n"); return; }
    if (b[0] == 0x53 && b[1] == 0x8B && b[2] == 0x5C && b[3] == 0x24 && b[4] == 0x08) detour(0x004D6670u, 5, (void *)glass_stub); else put("damage hooks: glass bytes differ\r\n");
    put("damage hooks: installed (stream-fed cars take no local damage)\r\n");
}
static void install_car_hook(void) {
    u32 *slot = (u32 *)(0x00623618u + 0x38), old;
    if (*slot != 0x0041FAC0u) { put("car hook: unexpected vtable, not installed\r\n"); return; }
    g_car_upd_orig = *slot;
    VirtualProtect(slot, 4, 0x04, &old); *slot = (u32)car_update; VirtualProtect(slot, 4, old, &old);
    put("car hook: type-4 Update hooked\r\n");
}
/* the peer's Tommy inside a car: the puppet is placed from the car (not from the position stream), so it stays in the seat */
u32 g_pup_car, g_pup_car_t; static u32 g_pup_ride, g_pup_seat; static float g_pup_loc[3];
static u32 g_pxs_state, g_pxs_car, g_pxs_seat;
/* a car's usable points ("get in" per door): car+0x21CC vector, stride 0xA0, item at +0x14 (pos = item+0), plus the
   extra item at base+0xEC. The car's Update keeps them on the car; with Update off (peer drives) we carry them ourselves. */
static u32 car_pts(u32 car, float **out, u32 max) {
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = 0;
    if (!b || e < b || (e - b) / 0xA0 > 8 || IsBadReadPtr((void *)b, e - b)) return 0;
    for (u32 i = 0; i < (e - b) / 0xA0 && n < max; i++) out[n++] = (float *)(b + i * 0xA0 + 0x14);
    if ((e - b) / 0xA0 > 1 && n < max) out[n++] = (float *)(b + 0xEC);
    return n;
}
static void car_pts_save(int i) {   /* item positions in the car's axes */
    float *p[10]; u32 f = rdf(g_rc[i].actor + 0x68), n = f ? car_pts(g_rc[i].actor, p, 10) : 0;
    g_rc[i].npt = n;
    float *cw = f ? (float *)(f + 0x10) : 0;
    for (u32 k = 0; k < n; k++) for (int r = 0; r < 3; r++) {
        float *ax = cw + r * 4, l2 = ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2];
        float d0 = p[k][0] - cw[12], d1 = p[k][1] - cw[13], d2 = p[k][2] - cw[14];
        g_rc[i].pt[k][r] = l2 > 0.0001f ? (d0 * ax[0] + d1 * ax[1] + d2 * ax[2]) / l2 : 0;
    }
}
static void car_pts_move(int i) {
    float *p[10]; u32 f = rdf(g_rc[i].actor + 0x68), n = f ? car_pts(g_rc[i].actor, p, 10) : 0;
    if (n != g_rc[i].npt) return;
    float *cw = (float *)(f + 0x10);
    for (u32 k = 0; k < n; k++) for (int j = 0; j < 3; j++)
        p[k][j] = cw[12 + j] + g_rc[i].pt[k][0] * cw[j] + g_rc[i].pt[k][1] * cw[4 + j] + g_rc[i].pt[k][2] * cw[8 + j];
}
/* lock finder: snapshot a car when I first come within 6 m of it, diff it when I start driving it (the picklock happens
   in between), so the log shows which fields breaking in changes */
#define CSNAP_SZ 0x2240u
static u32 g_csnap_car[12]; static u8 g_csnap[12][CSNAP_SZ]; static u32 g_csnap_lines; static u8 g_cseat[12][0xA0 * 8]; static u32 g_cseat_n[12];
static void car_snap_tick(u32 mission, u32 me, u32 incar) {
    static u32 last, lastm; static u32 acts[1024];
    u32 now = GetTickCount();
    static u32 lgen; if (mission != lastm || lgen != g_scene_gen) { lastm = mission; lgen = g_scene_gen; for (int i = 0; i < 12; i++) g_csnap_car[i] = 0; }
    if (incar) {
        for (int i = 0; i < 12; i++) if (g_csnap_car[i] == incar) {
            g_csnap_car[i] = 0;
            put("CARDIFF \""); putsafe(frame_name(rdf(incar + 0x68)), 30); put("\"\r\n");
            {   /* the seats/doors (car+0x21CC, stride 0xA0: +0xC enabled, +0x10 occupant): the lock may live there */
                u32 b = rdf(incar + 0x21CC), e = rdf(incar + 0x21D0), *so = (u32 *)g_cseat[i];
                if (b && e > b && e - b <= sizeof(g_cseat[0]) && e - b == g_cseat_n[i] && !IsBadReadPtr((void *)b, e - b))
                    for (u32 k = 0; k < (e - b) / 4 && g_csnap_lines < 400; k++) {
                        u32 a = so[k], c2 = ((u32 *)b)[k];
                        if (a == c2) continue;
                        g_csnap_lines++; put("  seat"); putn(k * 4 / 0xA0); put(" +"); putx((k * 4) % 0xA0); put(" "); putx(a); put(" -> "); putx(c2); put("\r\n");
                    }
                else { put("  seats: size changed "); putn(g_cseat_n[i]); put(" -> "); putn(e - b); put("\r\n"); }
            }
            u32 *o = (u32 *)g_csnap[i], *nw = (u32 *)incar;
            for (u32 k = 0; k < CSNAP_SZ / 4 && g_csnap_lines < 400; k++) {
                if (o[k] == nw[k]) continue;
                u32 a = o[k], b = nw[k];
                if (k * 4 >= 0x70 && k * 4 < 0x70 + 0x1F00) {   /* skip the simulation's moving floats */
                    float fa = *(float *)&a, fb = *(float *)&b;
                    if ((a & 0x7F800000u) && (b & 0x7F800000u) && fa > -1e6f && fa < 1e6f && fb > -1e6f && fb < 1e6f) continue;
                }
                g_csnap_lines++; put("  +"); putx(k * 4); put(" "); putx(a); put(" -> "); putx(b); put("\r\n");
            }
        }
        return;
    }
    if (now - last < 500) return;
    last = now;
    float *mp = player_pos(); if (!mp) return;
    u32 n = npc_list(mission, acts, 1024);
    for (u32 i = 0; i < n; i++) {
        u32 c = acts[i];
        if (rdf(c + 0x10) != 4) continue;
        u32 f = rdf(c + 0x68); if (!f) continue;
        float *cp = (float *)(f + 0x40), dx = cp[0] - mp[0], dy = cp[1] - mp[1], dz = cp[2] - mp[2];
        if (dx * dx + dy * dy + dz * dz > 36.0f) continue;
        int have = 0, fr = -1;
        for (int k = 0; k < 12; k++) { if (g_csnap_car[k] == c) have = 1; if (!g_csnap_car[k] && fr < 0) fr = k; }
        if (have || fr < 0 || IsBadReadPtr((void *)c, CSNAP_SZ)) continue;
        u8 *src = (u8 *)c; for (u32 k = 0; k < CSNAP_SZ; k++) g_csnap[fr][k] = src[k];
        g_csnap_car[fr] = c;
        {
            u32 b = rdf(c + 0x21CC), e = rdf(c + 0x21D0); g_cseat_n[fr] = 0;
            if (b && e > b && e - b <= sizeof(g_cseat[0]) && !IsBadReadPtr((void *)b, e - b)) {
                for (u32 k = 0; k < e - b; k++) g_cseat[fr][k] = ((u8 *)b)[k];
                g_cseat_n[fr] = e - b;
            }
        }
        put("CARSNAP \""); putsafe(frame_name(f), 30); put("\" seats="); putn(g_cseat_n[fr] / 0xA0); put(" flags="); putx(rdf(c + 0x18C)); put("\r\n");
    }
}
/* "used by the player" state: 0.62 CARDIFF, fields that change on the first (picklock) entry and stay so, but not on
   the second entry. The lock is one of them; the hand-back copies the driver's values. */
static const u32 k_use_off[8] = { 0x1C, 0x5C, 0x110, 0x118, 0x378, 0xCD0, 0xCD8, 0xCDC };
static void car_unlock(u32 car) {   /* the peer got in, so it is open: drop the picklock here too */
    if (*(u8 *)(car + 0x20F6)) { *(u8 *)(car + 0x20F6) = 0; put("CAR: unlocked (peer broke in)\r\n"); }
}
/* where does the simulation keep the car's position? log every float triple in car+0x70..+0x2200 near the frame position */
static void car_pos_scan(u32 car) {
    static u32 n; if (n++ >= 6) return;
    u32 f = rdf(car + 0x68); if (!f) return;
    float *w = (float *)(f + 0x40);
    put("CARPOS ""); putsafe(frame_name(f), 30); put("" frame="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put(" at:");
    for (u32 o = 0x70; o + 12 <= 0x2200; o += 4) {
        float *v = (float *)(car + o);
        float dx = v[0] - w[0], dy = v[1] - w[1], dz = v[2] - w[2];
        if (dx > -0.6f && dx < 0.6f && dy > -1.5f && dy < 1.5f && dz > -0.6f && dz < 0.6f) { put(" +"); putx(o); }
    }
    u32 sim = car + 0x70;
    put("\r\n  sim+0xDA8:"); for (int k = 0; k < 16; k++) { put(" "); putf(((float *)(sim + 0xDA8))[k]); }
    put("\r\n  frame+0x10:"); for (int k = 0; k < 16; k++) { put(" "); putf(((float *)(f + 0x10))[k]); }
    put("\r\n");
}
/* put the car's simulation where its frame is. 0.64 CARPOS: the world position is held at car+0x78 (sim+0x08), +0xD8,
   +0x2AC, +0x2F4, +0x390, +0x408, +0xD88, +0xE88, +0x2120 (+ the actor position +0x24); sim+0xDA8 is the rotation, the
   transpose of the frame's 3x3. Shift all of them by the same delta, write the rotation, then 0x4C31E0(sim, 0) copies the
   rotation on (as ACTOR_SETPOS does). Else the car stays solid (and casts its shadow) at the parking spot. */
static const u32 k_simpos[10] = { 0x24, 0x78, 0xD8, 0x2AC, 0x2F4, 0x390, 0x408, 0xD88, 0xE88, 0x2120 };
static void car_sim_follow(u32 car) {
    u32 f = rdf(car + 0x68); if (!f) return;
    float *w = (float *)(f + 0x40), *sp = (float *)(car + 0x78);
    float d[3] = { w[0] - sp[0], w[1] - sp[1], w[2] - sp[2] };
    for (int k = 0; k < 10; k++) { float *v = (float *)(car + k_simpos[k]); v[0] += d[0]; v[1] += d[1]; v[2] += d[2]; }
    float *m = (float *)(f + 0x10), *r = (float *)(car + 0x70 + 0xDA8);
    for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) r[a * 4 + b] = m[b * 4 + a];
    ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
    /* the last step of ACTOR_SETPOS (0x470EE4): scene (game+0x10) vtbl+0xBC(scene, frame, &(world pos + (0, 0.5, 0))),
       the scene's re-placing of a moved frame (sector / collision grid). Every 4th call. */
    static u32 n;
    if (0 && (n++ & 3) == 0) {   /* 0.68: no effect on the shadow/collision, and after it the car could not be entered */
        u32 g = rdf(0x0063788Cu), sc = g ? rdf(g + 0x10) : 0;
        if (sc && rdf(sc)) {
            float sum[3] = { w[0], w[1] + 0.5f, w[2] };
            ((void(__attribute__((stdcall)) *)(u32, u32, float *))vfn(sc, 0xBC))(sc, f, sum);
        }
    }
}
static void car_extras_move(int i, const float *q);
static void rc_apply(int i, u32 now) {
    u32 f = rdf(g_rc[i].actor + 0x68); if (!f) return;
    float t = 1.0f;
    if (g_rc[i].tb > g_rc[i].ta) { t = (float)(now - g_rc[i].last_rx) / (float)(g_rc[i].tb - g_rc[i].ta); if (t > 1.0f) t = 1.0f; }
    float v[7]; lerp7(g_rc[i].a, g_rc[i].b, t, v);
    ((frame_set_rot_t)FN_SET_ROT)(f, v + 3);
    ((frame_set_pos_t)FN_SET_POS)(f, v);
    ((frame_update_t)vfn(f, 0x18))(f);
    car_sim_follow(g_rc[i].actor);
    car_extras_move(i, v + 3);
}
/* stale-position finder: once the peer's car is > 6 m from where it stood, list everything that still holds the old
   place (car struct, and one pointer deep): the shadow / collision copy the game did not move */
static int near3(const float *v, const float *p) {
    float dx = v[0] - p[0], dy = v[1] - p[1], dz = v[2] - p[2];
    return dx > -0.6f && dx < 0.6f && dy > -1.6f && dy < 1.6f && dz > -0.6f && dz < 0.6f;
}
static void stale_scan(u32 car, const float *park) {
    static u32 lines;
    u32 f = rdf(car + 0x68);
    put("STALE ""); putsafe(frame_name(f), 30); put("" park="); putf(park[0]); put(" "); putf(park[1]); put(" "); putf(park[2]);
    put(" now="); putf(((float *)(f + 0x40))[0]); put(" "); putf(((float *)(f + 0x40))[2]); put("\r\n  car:");
    for (u32 o = 0; o + 12 <= 0x221C; o += 4) if (near3((float *)(car + o), park)) { put(" +"); putx(o); }
    put("\r\n");
    for (u32 o = 0; o + 4 <= 0x221C && lines < 300; o += 4) {
        u32 p = rdf(car + o);
        if (p < 0x01000000u || p > 0x7FFE0000u || (p & 3) || (p >= car && p < car + 0x2300) || IsBadReadPtr((void *)p, 0x1000)) continue;
        int any = 0;
        for (u32 k = 0; k + 12 <= 0x1000; k += 4) if (near3((float *)(p + k), park)) {
            if (!any) { put("  ptr +"); putx(o); put("="); putx(p); put(" vt="); putx(rdf(p)); put(":"); any = 1; lines++; }
            put(" +"); putx(k);
        }
        if (any) put("\r\n");
    }
}
/* 0.70 STALE: on the watcher, frames the car owns outside its own frame tree keep the old place: car+0xC98 (an LS3D frame,
   vtable 0x1009C348, world pos +0x40 — most likely the shadow), car+0xED8 (vtable 0x1009B920). The car's Update moves
   them; with Update off we do. Found generically: pointers in the car whose object has a frame-like world pos at +0x40
   next to the car and that are not under the car's frame. */
static int under_frame(u32 x, u32 root) {
    for (int d = 0; x && d < 32; d++) { if (x == root) return 1; x = rdf(x + 0x120); }
    return 0;
}
static void car_extras_save(int i) {
    u32 car = g_rc[i].actor, f = rdf(car + 0x68);
    g_rc[i].nx = 0;
    if (!f) return;
    float *cw = (float *)(f + 0x10);
    put("CAR: extras");
    for (u32 o = 0x70; o + 4 <= 0x221C && g_rc[i].nx < 8; o += 4) {   /* 0.193: the car is 0x221C bytes (0x2300 read past it: client crash) */
        u32 p = rdf(car + o), vt;
        if (p < 0x01000000u || p > 0x7FFE0000u || (p & 3) || (p >= car && p < car + 0x2300) || IsBadReadPtr((void *)p, 0x130)) continue;
        vt = rdf(p);
        if (vt != 0x1009C348u && vt != 0x1009B920u) continue;
        if (!near3((float *)(p + 0x40), (float *)(f + 0x40)) || under_frame(p, f)) continue;
        int dup = 0; for (u32 k = 0; k < g_rc[i].nx; k++) if (rdf(car + g_rc[i].xo[k]) == p) dup = 1;
        if (dup) continue;
        u32 n = g_rc[i].nx++;
        g_rc[i].xo[n] = o;
        float *w = (float *)(p + 0x40), d[3] = { w[0] - cw[12], w[1] - cw[13], w[2] - cw[14] };
        for (int r = 0; r < 3; r++) {
            float *ax = cw + r * 4, l2 = ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2];
            g_rc[i].xl[n][r] = l2 > 0.0001f ? (d[0] * ax[0] + d[1] * ax[1] + d[2] * ax[2]) / l2 : 0;
        }
        /* same orientation as the car? then it turns with it */
        float *pm = (float *)(p + 0x10), e = 0;
        for (int k = 0; k < 11; k++) if (k != 3 && k != 7) { float q = pm[k] - cw[k]; e += q * q; }
        g_rc[i].xrot[n] = e < 0.01f;
        put(" +"); putx(o); put("(vt "); putx(vt); put(g_rc[i].xrot[n] ? ", turns)" : ")");
    }
    put("\r\n");
}
static void car_extras_move(int i, const float *q) {
    u32 car = g_rc[i].actor, f = rdf(car + 0x68);
    if (!f) return;
    float *cw = (float *)(f + 0x10);
    for (u32 n = 0; n < g_rc[i].nx; n++) {
        u32 p = rdf(car + g_rc[i].xo[n]);
        if (!p || IsBadReadPtr((void *)p, 0x130)) continue;
        float w[3];
        for (int j = 0; j < 3; j++) w[j] = cw[12 + j] + g_rc[i].xl[n][0] * cw[j] + g_rc[i].xl[n][1] * cw[4 + j] + g_rc[i].xl[n][2] * cw[8 + j];
        u32 par = rdf(p + 0x120);
        if (par && !IsBadReadPtr((void *)(par + 0x40), 12)) { float *pw = (float *)(par + 0x40); w[0] -= pw[0]; w[1] -= pw[1]; w[2] -= pw[2]; }
        if (g_rc[i].xrot[n]) ((frame_set_rot_t)FN_SET_ROT)(p, q);
        ((frame_set_pos_t)FN_SET_POS)(p, w);
        ((frame_update_t)vfn(p, 0x18))(p);
    }
}
/* ---- full car state (0.72): the game's own save/load of a car. Car vtable 0x623618: +0x58 save size (0x42BBD0),
   +0x5C Save(&p) (0x42BBF0: actor base 0x406870, simulation 0x4CEE00 — positions, rotation, velocities, wheels —, then
   0x7B bytes of car fields), +0x60 Load(&p) (0x42BDC0: empties the seats, 0x406B00, 0x4CFAB0, car fields). Car part:
   +3 = car+0x20F4 (passed to 0x429580: 1 = take the door points off), +0x23 = car+0x21C0 (registered points mask). */
typedef struct { u32 magic, seq, epoch, hash, len; u8 d[9000]; } pkt_cars;   /* 0.186: 9000 (the raw car diag is 0x221C) */
static u32 g_cars_tx, g_cars_bad;
static u32 g_st_car;   /* 0.268: tentative, defined below */
static void car_state_send(u32 car, u32 hash, u32 epoch) {
    static pkt_cars c; static u32 seq, logged;
    /* 0.268: host crash at F3 Retry right after getting out of a traffic car: the 2.5 s "after I got out" sends ran on
       the car the reload had just freed (vtable 0: call [eax+0x58]) */
    if (!okp(car, 0x2300) || rdf(car) != 0x00623618u || rdf(car + 0x10) != 4) { g_st_car = 0; return; }
    u32 sz = ((u32(THISCALL *)(u32))vfn(car, 0x58))(car);
    if (!sz || sz > sizeof(c.d)) {
        if (g_cars_bad++ < 12) {
            /* 0.390: what grows (client, the truck after each Retry: 2928 -> 95191 -> 283666 -> 452037, then 5 fps):
               size = sim (car+0x70) parts + 0x7B + actor base (0x406770). sim: +0x100/+0x104 (32-byte items, x12),
               +0x218/+0x21C (0x34, x18), +0xCA4/+0xCA8 (0x24, x18), +0x4C4 (x100) */
            u32 sm = car + 0x70;
            u32 a0 = rdf(sm + 0x100), a1 = rdf(sm + 0x104), b0 = rdf(sm + 0x218), b1 = rdf(sm + 0x21C), c0 = rdf(sm + 0xCA4), c1 = rdf(sm + 0xCA8);
            put("CARS: save size "); putn(sz); put(" too big for \""); putsafe(frame_name(rdf(car + 0x68)), 24);
            put("\": sim +0x100 n="); putn(a0 ? (a1 - a0) >> 5 : 0); put(" +0x218 n="); putn(b0 ? (b1 - b0) / 0x34 : 0);
            put(" +0xCA4 n="); putn(c0 ? (c1 - c0) / 0x24 : 0); put(" +0x4C4="); putn(rdf(sm + 0x4C4));
            put(" actor part="); putn(((u32(THISCALL *)(u32))0x00406770u)(car)); put("\r\n");
            {   /* the actor part saves the car frame's model children (type 9, list +0x140, count +0x148): which ones */
                u32 cf = rdf(car + 0x68), lst = cf ? rdf(cf + 0x140) : 0, cnt = cf ? rdf(cf + 0x148) : 0;
                put("CARS:   frame children "); putn(cnt);
                static u32 hs[8], hn[8]; static const char *nm8[8]; u32 nu = 0, t9 = 0;
                for (u32 k = 0; k < cnt && k < 20000 && lst; k++) {
                    u32 ch = rdf(lst + k * 4); if (!okp(ch, 0x160)) continue;
                    if (rdf(ch + 0x110) != 9) continue; t9++;
                    const char *n = frame_name(ch); u32 h = n ? str_hash(n) : 0, j = 0;
                    for (; j < nu && hs[j] != h; j++) ;
                    if (j < nu) hn[j]++; else if (nu < 8) { hs[nu] = h; hn[nu] = 1; nm8[nu] = n; nu++; }
                }
                put(", type 9: "); putn(t9);
                for (u32 j = 0; j < nu; j++) { put(" \""); putsafe(nm8[j] ? nm8[j] : "?", 24); put("\" x"); putn(hn[j]); }
                put("\r\n");
            }
        }
        return;
    }
    u8 *p = c.d;
    if (!((u8(THISCALL *)(u32, u8 **))vfn(car, 0x5C))(car, &p)) { if (g_cars_bad++ < 5) put("CARS: save failed\r\n"); return; }
    u32 n = (u32)(p - c.d);
    if (n != sz && logged < 3) { put("CARS: save wrote "); putn(n); put(" of "); putn(sz); put("\r\n"); }
    if (!logged++) { put("CARS: state "); putn(n); put(" bytes\r\n"); }
    c.magic = CARS_MAGIC; c.seq = ++seq; c.epoch = epoch; c.hash = hash; c.len = n;
    sendto(g_sock, (const char *)&c, (int)(20 + n), 0, &g_peer, sizeof(g_peer));
    g_cars_tx++;
}
/* 0.391: a car's saved state begins with the actor part (0x406870): 13 bytes (count of child models at +9), then per
   child: u16+model, u16+frame name, u16+parent name, pos 12, scale 12, quat 16. Its Load (0x406B00) makes a NEW frame for
   every child entry: each state load into a car that already has them added them again. mise12-mesto's truck "ForApic"
   carries 5 crates ("bednakl".."bednakl5"): the client's copy had 13,000 of them after a few Retries (5 fps, slow
   restarts). Before any of our state loads the child entries are cut out (count 0; the rest moved up). */
static void blob_strip_children(u8 *d, u32 n) {
    if (!d || n < 13 || d[0] != 3) return;
    u32 cnt = *(u32 *)(d + 9); if (!cnt) return;
    u32 o = 13;
    for (u32 k = 0; k < cnt; k++) {
        for (int s3 = 0; s3 < 3; s3++) { if (o + 2 > n) return; u32 l = *(u16 *)(d + o); o += 2 + l; if (o > n) return; }
        o += 40; if (o > n) return;
    }
    u32 cut = o - 13;
    for (u32 k = 13; k + cut < n; k++) d[k] = d[k + cut];
    *(u32 *)(d + 9) = 0;
    static u32 nl; if (nl++ < 10) { put("CARS: "); putn(cnt); put(" child model(s) left out of a state load\r\n"); }
}
static void car_state_load(int i) {
    u32 car = g_rc[i].actor, n = g_rc[i].st_len;
    if (!car || n < 0x7B + 8) return;
    u8 *cp = g_rc[i].st + n - 0x7B;   /* the car part is the last 0x7B bytes */
    if (*(u16 *)cp != 3) { if (g_cars_bad++ < 5) put("CARS: car part version mismatch\r\n"); return; }
    if (g_rc[i].pdoors || (g_passenger && rdf(car + 0x21C0))) {   /* passenger test: keep my own door registration as it is */
        cp[3] = 0; *(u32 *)(cp + 0x23) = rdf(car + 0x21C0);
    } else {
        cp[3] = 1;                         /* doors off here while the peer drives (Load calls 0x429580(car, 1)) */
        *(u32 *)(cp + 0x23) = 0;           /* ... and none registered */
    }
    cp[0x4C] = 0;                      /* unlocked (+0x20F6) */
    u8 keep215c = *(u8 *)(car + 0x215C);
    u8 *p = g_rc[i].st;
    /* damage on the watcher's copy: the game's own collisions between loads dent it and break its glass (the health
       bar stays 0, the driver's car is clean), and the Load re-breaks every broken glass part (0x4D6670 at 0x4D0700).
       While a car is fed by the stream, 0x4D5610 (deform at a hit) and 0x4D6670 (break a glass part) are blocked for it,
       except during the first load of a stream and loads where the state grew (the driver's own new damage). */
    g_def_allow = g_rc[i].st_loads == 0 || n > g_rc[i].st_lastlen;
    g_rc[i].st_lastlen = n;
    /* passenger test: the car Load empties every seat first (0x42BDC7 loop, 0x41D810(car, 0, seat, 0)) — that would throw
       me out of the passenger seat 30 times a second. Jump over the loop to 0x42BDFD while loading. */
    u8 *ls = (u8 *)0x0042BDC7u; u32 lold; int lp = 0;
    if (g_passenger && ls[0] == 0x8B && ls[1] == 0x83 && VirtualProtect(ls, 6, 0x40, &lold)) {
        ls[0] = 0xE9; *(u32 *)(ls + 1) = 0x0042BDFDu - (0x0042BDC7u + 5); ls[5] = 0x90; lp = 1;
    }
    /* passenger test: the doors other than the driver's are mine (I may be opening one to get out): keep their sim
       entries (car+0xD14 vector, stride 0x24; +0x18 = opening) across the load. 0.76: a passenger could not get out
       until the driver had left. */
    static u8 dsave[16][0x24]; u32 db = rdf(car + 0xD14), de = rdf(car + 0xD18), dn = 0;
    if (g_passenger && db && de > db && (de - db) / 0x24 <= 16 && !IsBadReadPtr((void *)db, de - db)) {
        dn = (de - db) / 0x24;
        for (u32 k = 0; k < dn; k++) for (u32 j = 0; j < 0x24; j++) dsave[k][j] = ((u8 *)db)[k * 0x24 + j];
    }
    /* riding: the game slid me into seat 0, so door 0 is mine too (0.78: still could not get out before the driver) */
    u32 dfirst = 1;
    { u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, me = mm ? rdf(mm + 0xE4) : 0; if (me && rdf(me + 0x98) == car && rdf(me + 0xAC) == 0) dfirst = 0; }
    blob_strip_children(p, n);   /* 0.391 */
    u8 ok = ((u8(THISCALL *)(u32, u8 **))vfn(car, 0x60))(car, &p);
    if (dn && rdf(car + 0xD14) == db && rdf(car + 0xD18) == de)
        for (u32 k = dfirst; k < dn; k++) for (u32 j = 0; j < 0x24; j++) ((u8 *)db)[k * 0x24 + j] = dsave[k][j];
    if (lp) { ls[0] = 0x8B; ls[1] = 0x83; ls[2] = 0xCC; ls[3] = 0x21; ls[4] = 0x00; ls[5] = 0x00; VirtualProtect(ls, 6, lold, &lold); }
    g_def_allow = 0;
    *(u8 *)(car + 0x215C) = keep215c;
    if (!ok && g_cars_bad++ < 5) put("CARS: load failed\r\n");
    {   /* 0.423 (user): the peer's car was seen but walked through (mise15-pristav): after a load the car frame is filed
           again in the scene (0x47ADF0, as ACTOR_SETPOS / tp_me do), at most every 100 ms per car */
        static u32 lref[4]; u32 nw = GetTickCount();
        if (nw - lref[i] >= 100) { lref[i] = nw; u32 g = rdf(0x0063788Cu), sc = g ? rdf(g + 0x10) : 0, f = rdf(car + 0x68);
            if (sc && rdf(sc) && okp(f, 0x130)) ((void(THISCALL *)(u32, u32))0x0047ADF0u)(sc, f); }
    }
    if (g_rc[i].st_loads++ == 0) { put("CARS: first load into \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\", read "); putn((u32)(p - g_rc[i].st)); put(" of "); putn(n); put("\r\n"); }
}
static int rc_fed(u32 car) {
    u32 now = GetTickCount();
    for (int i = 0; i < 4; i++) if (g_rc[i].actor == car && car != g_send_car && g_rc[i].st_rx && now - g_rc[i].st_rx < 1500) return 1;
    return 0;
}
static int rc_fresh(u32 actor, u32 now) {
    for (int i = 0; i < 4; i++) if (g_rc[i].actor == actor && g_rc[i].last_rx && now - g_rc[i].last_rx < 600) return 1;
    return 0;
}
static u32 g_st_last, g_st_car, g_st_hash, g_st_out;
static u32 g_peer_car, g_peer_car_t, g_peer_incar, g_peer_seat;   /* the car the peer sits in (riding or driving) */
/* world census (0.88): what does the game's traffic consist of? Every 10 s: every car (type 4) and every type-27 human
   with name, frame model file, vtable, position, and whether it sits in the actor list; new names since the last census
   are marked. Decides how the client can mirror the host's traffic. */
/* 0.89: traffic cars and pedestrians are not in the actor list; they belong to the managers (type 12 "doprava_auta",
   type 18 "...people"). Look inside: every (begin, end, capacity) triple in the manager's first 0x2000 bytes that holds
   pointers, with a sample of what they point at (vtable, +0x10, frame name, position). */
static void mgr_dump(u32 a) {
    u32 f = rdf(a + 0x68);
    put("MGR "); putx(a); put(" type="); putn(rdf(a + 0x10)); put(" \""); putsafe(frame_name(f), 30); put("\" vt="); putx(rdf(a)); put("\r\n");
    if (IsBadReadPtr((void *)a, 0x2000)) return;
    u32 lines = 0;
    for (u32 o = 0; o + 12 <= 0x2000 && lines < 40; o += 4) {
        u32 b = rdf(a + o), e = rdf(a + o + 4), c = rdf(a + o + 8);
        if (b < 0x01000000u || b > 0x7FFE0000u || e < b || c < e || (e - b) % 4 || (e - b) / 4 > 2048 || e == b) continue;
        if (IsBadReadPtr((void *)b, e - b)) continue;
        u32 n = (e - b) / 4, x0 = rdf(b);
        if (x0 < 0x01000000u || x0 > 0x7FFE0000u || IsBadReadPtr((void *)x0, 0x70)) continue;
        lines++;
        put("  +"); putx(o); put(" n="); putn(n); put(":");
        for (u32 k = 0; k < n && k < 6; k++) {
            u32 x = rdf(b + k * 4);
            if (x < 0x01000000u || x > 0x7FFE0000u || IsBadReadPtr((void *)x, 0x70)) { put(" ?"); continue; }
            u32 xf = rdf(x + 0x68);
            put(" ["); putx(rdf(x)); put(" t="); putx(rdf(x + 0x10));
            /* 0.89 crashed here: objects of the LS3D dll (vtables 0x1009xxxx) are no actors; names only for game vtables */
            u32 vt = rdf(x);
            if (vt >= 0x00620000u && vt < 0x00640000u && xf >= 0x01000000u && xf < 0x7FFE0000u && !IsBadReadPtr((void *)xf, 0x110)) {
                u32 nm = rdf(xf + 0x100);
                if (nm >= 0x10000u && nm < 0x7FFF0000u && !IsBadReadPtr((void *)nm, 24)) { put(" \""); putsafe((const char *)nm, 16); put("\""); }
                put(" "); putf(((float *)(xf + 0x40))[0]); put(","); putf(((float *)(xf + 0x40))[2]);
            }
            put("]");
        }
        put("\r\n");
        o += 8;
    }
}

/* 0.91: traffic pool of "doprava_auta" (type 12, vt 0x624C98). M+0x220 slot count, M+0x74 -> slot pointers,
   slot = 0x158-byte record: +0 active byte, +0xC car actor, +0x14 driver human. 0x4AB140(M, idx, 0) despawns. */
static int okp(u32 p, u32 n) { return p >= 0x01000000u && p < 0x7FFE0000u && !IsBadReadPtr((void *)p, n); }
static void traf_dump(u32 m) {
    if (!okp(m, 0x240) || rdf(m) != 0x00624C98u) return;
    u32 n = rdf(m + 0x220), tab = rdf(m + 0x74), act = 0;
    if (n > 256 || !okp(tab, n * 4 + 4)) { put("TRAF bad n="); putn(n); put("\r\n"); return; }
    for (u32 i = 0; i < n; i++) { u32 e = rdf(tab + i * 4); if (okp(e, 0x158) && *(unsigned char *)e) act++; }
    float *mp = player_pos();
    put("TRAF t="); putn(GetTickCount() - g_t0); put(" slots="); putn(n); put(" active="); putn(act);
    put(" models="); putn(rdf(m + 0x238)); put("\r\n");
    for (u32 i = 0; i < n; i++) {
        u32 e = rdf(tab + i * 4);
        if (!okp(e, 0x158)) { put("  #"); putn(i); put(" -\r\n"); continue; }
        unsigned char *b = (unsigned char *)e;
        u32 car = rdf(e + 0xC), drv = rdf(e + 0x14);
        put("  #"); putn(i); put(b[0] ? " ON " : " off "); putx(e);
        put(" car="); putx(car);
        if (okp(car, 0x2200) && rdf(car) == 0x00623618u) {
            u32 f = rdf(car + 0x68);
            put(" \""); if (okp(f, 0x110)) putsafe(frame_name(f), 20); put("\"");
            if (okp(f, 0x50)) { float *w = (float *)(f + 0x40); put(" w="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]);
                if (mp) { float dx = w[0] - mp[0], dz = w[2] - mp[2]; put(" d2="); putn((u32)(dx * dx + dz * dz)); } }
            put(" v="); putf(*(float *)(car + 0x60C)); put(" st="); putn(rdf(car + 0x1C));
        } else { put(" vt="); putx(okp(car, 4) ? rdf(car) : 0); }
        put(" drv="); putx(drv); put(" f151="); putn(b[0x151]); put(" f154="); putn(b[0x154]);
        put(" h:"); for (int k = 0; k < 8; k++) { put(" "); putx(rdf(e + k * 4)); }
        put("\r\n");
    }
}

/* 0.106: pedestrians are not mission actors: 4 managers of type 18 (vt 0x623FA0, Update 0x44EDB0), each with
   M+0x84 slots of 0x200 bytes at M+0x7C (M+0x80 out now, M+0xA8 at most, spawn 0x4577F0(slot, ...)).
   PEDS dump every 15 s, both sides: per slot the flags and any pointer in it to a human (vt 0x625090) with its
   frame name and position. Plus the traffic drivers (record+0x14). */
static u32 g_trf_m, g_ped_dump = 0;
static void peds_dump(u32 mission, u32 now) {
    static u32 last; if (now - last < 15000) return; last = now;
    static u32 acts[2048]; u32 n = npc_list(mission, acts, 2048);
    float *mp = player_pos();
    for (u32 a = 0; a < n; a++) {
        u32 m = acts[a];
        if (rdf(m + 0x10) != 18 || rdf(m) != 0x00623FA0u || !okp(m, 0x100)) continue;
        u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
        put("PEDS mgr "); putx(m); put(" \""); putsafe(frame_name(rdf(m + 0x68)), 20); put("\" slots="); putn(cnt); put(" out="); putn(rdf(m + 0x80));
        put(" max="); putn(rdf(m + 0xA8)); put(" +8c="); putx(rdf(m + 0x8C)); put(" +90="); putx(rdf(m + 0x90)); put(" +b4="); putn(rdf(m + 0xB4)); put("\r\n");
        if (cnt > 256 || !okp(tab, cnt * 0x200)) continue;
        for (u32 i = 0; i < cnt; i++) {
            u32 e = tab + i * 0x200;
            u8 *b = (u8 *)e;
            int any = 0;
            for (u32 o = 0; o < 0x200; o += 4) {
                u32 v = rdf(e + o);
                if (!okp(v, 0x100) || rdf(v) != 0x00625090u) continue;
                if (!any) { put("  #"); putn(i); put(" c="); putn(b[0xC]); put(" 40="); putx(rdf(e + 0x40)); put(" 15a="); putn(b[0x15A]); put(" 1a5="); putn(b[0x1A5]); put(" 1f4="); putn(*(u16 *)(e + 0x1F4)); any = 1; }
                u32 f = rdf(v + 0x68);
                put(" [+"); putx(o); put(" hum "); putx(v); put(" \""); if (okp(f, 0x110)) putsafe(frame_name(f), 20); put("\"");
                if (okp(f, 0x50)) { float *w = (float *)(f + 0x40); put(" "); putf(w[0]); put(" "); putf(w[2]);
                    if (mp) { float dx = w[0] - mp[0], dz = w[2] - mp[2]; put(" d2="); putn((u32)(dx * dx + dz * dz)); } }
                put(" on="); putn(okp(f, 0xB0) ? (rdf(f + 0xAC) & 1) : 9); put(" st="); putn(rdf(v + 0x1C)); put("]");
            }
            if (!any) { put("  #"); putn(i); put(" c="); putn(b[0xC]); put(" 40="); putx(rdf(e + 0x40)); put(" 15a="); putn(b[0x15A]); put(" 1a5="); putn(b[0x1A5]); put(" no human"); }
            put(" h:"); for (int k = 0; k < 8; k++) { put(" "); putx(rdf(e + k * 4)); }
            {   /* 0.107: an out slot has its pedestrian at +0x8 (+0xC = 1, +0x10.. its spot): what is it */
                u32 pd = rdf(e + 8);
                if (b[0xC] && okp(pd, 0x100)) {
                    u32 vt = rdf(pd); put(" ped "); putx(pd); put(" vt="); putx(vt);
                    if (vt >= 0x00620000u && vt < 0x00640000u) {
                        u32 f = rdf(pd + 0x68); put(" type="); putn(rdf(pd + 0x10));
                        if (okp(f, 0x110)) { u32 nm = rdf(f + 0x100); if (okp(nm, 24)) { put(" \""); putsafe((const char *)nm, 20); put("\""); }
                            float *w = (float *)(f + 0x40); put(" "); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); }
                    }
                    put(" w:"); for (int k = 1; k < 12; k++) { put(" "); putx(rdf(pd + k * 4)); }
                }
            }
            put("\r\n");
        }
    }
    u32 tm = g_trf_m;
    if (tm && okp(tm, 0x240)) {
        u32 nn = rdf(tm + 0x220), tab = rdf(tm + 0x74);
        if (nn <= 16 && okp(tab, nn * 4)) for (u32 i = 0; i < nn; i++) {
            u32 e = rdf(tab + i * 4); if (!okp(e, 0x158) || !*(u8 *)e) continue;
            u32 d = rdf(e + 0x14), d2 = rdf(e + 0x18);
            put("PEDS traffic slot "); putn(i); put(" +14 "); putx(d);
            /* 0.107: +0x14 is not a human (0.106 died reading a name off it): only words, and a name only for a game vtable */
            if (okp(d, 0x80)) { u32 vt = rdf(d); put(" vt="); putx(vt); put(" w:"); for (int k = 1; k < 8; k++) { put(" "); putx(rdf(d + k * 4)); } }
            put(" +18="); putx(d2);
            for (u32 o = 0; o < 0x158; o += 4) { u32 v = rdf(e + o); if (okp(v, 0x100) && rdf(v) == 0x00625090u) {
                u32 f = rdf(v + 0x68); put(" [rec+"); putx(o); put(" human "); putx(v); put(" type="); putn(rdf(v + 0x10));
                if (okp(f, 0x110)) { u32 nm = rdf(f + 0x100); if (okp(nm, 24)) { put(" \""); putsafe((const char *)nm, 20); put("\""); } }
                put("]"); } }
            {   u32 car = rdf(e + 0xC); if (okp(car, 0x2200)) for (u32 st = 0; st < 4; st++) {   /* seats' occupants */
                u32 sb = rdf(car + 0x21CC), se = rdf(car + 0x21D0); if (!okp(sb, 0xA0) || sb + st * 0xA0 >= se) break;
                u32 oc = rdf(sb + st * 0xA0 + 0x10); if (okp(oc, 0x100)) { put(" seat"); putn(st); put("="); putx(oc); put(" vt="); putx(rdf(oc)); } } }
            put("\r\n");
        }
    }
    flush();
}
static void world_census(u32 mission) {
    static u32 last, seen_n; static u32 seen[512];
    u32 now = GetTickCount();
    if (now - last < 10000) return;
    last = now;
    static u32 acts[2048]; u32 n = npc_list(mission, acts, 2048), cars = 0, humans = 0; static u32 other[64]; for (int k = 0; k < 64; k++) other[k] = 0;
    float *mp = player_pos();
    put("WORLD t="); putn(now - g_t0); put(" actors="); putn(n); put("\r\n");
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i], t = rdf(a + 0x10), f = rdf(a + 0x68);
        if (t < 64) other[t]++;
        if (t != 4 && t != 27) continue;
        if (t == 4) cars++; else humans++;
        float *w = f ? (float *)(f + 0x40) : 0;
        float d = 0; if (w && mp) { float dx = w[0] - mp[0], dz = w[2] - mp[2]; d = dx * dx + dz * dz; }
        int isnew = 1; for (u32 k = 0; k < seen_n; k++) if (seen[k] == a) { isnew = 0; break; }
        if (isnew && seen_n < 512) seen[seen_n++] = a;
        if (t == 27 && !isnew && d > 2500.0f) continue;   /* humans: only new ones or within 50 m */
        put(isnew ? " +" : "  "); put(t == 4 ? "car " : "hum "); putx(a); put(" \""); putsafe(frame_name(f), 24); put("\"");
        u32 vis = f ? rdf(f + 0x10C) : 0;   /* frame's model/visual name pointer, if any */
        (void)vis;
        put(" vt="); putx(rdf(a)); if (w) { put(" w="); putf(w[0]); put(" "); putf(w[2]); }
        if (t == 4) { put(" drv="); putx(rdf(rdf(a + 0x21CC) + 0x10)); }
        put("\r\n");
    }
    {   static u32 lastm; if (now - lastm > 30000) { lastm = now; for (u32 i = 0; i < n; i++) { u32 t = rdf(acts[i] + 0x10); (void)t; } } }
    for (u32 i = 0; i < n; i++) if (rdf(acts[i] + 0x10) == 12) traf_dump(acts[i]);
    put("  cars="); putn(cars); put(" humans="); putn(humans); put(" types:"); for (u32 t = 0; t < 64; t++) if (other[t]) { put(" "); putn(t); put("x"); putn(other[t]); } put("\r\n");
}

/* ===== 0.92 traffic mirror: the host's 10 traffic slots are copied to the client =====
   host: every 50 ms "MTR1" {slot on, model index, frame pos + rot quaternion}.
   client: its own spawning is off (byte 0x63D808), the far-despawn of the update loop is skipped (0x4B3071 jnp -> jmp),
   and for each host slot it takes a free record of the same model (M+0x7C[m], M+0x80[m] records of 0x158 bytes), puts it
   in its own slot and lets the game place it (0x4AB910(M, 0, slot)); then the car is moved onto the host's car every frame.
   A slot the host emptied (or that holds another model) is emptied with the game's own despawn (0x4AB140(M, slot, 0)). */
#define TRF_MAX 16
typedef struct { u8 on, model; u16 rec; float p[3]; float q[4]; float d[3]; u32 cid; } trf_slot;   /* cid: the car's actor id (+0x18) on the host */
typedef struct { u32 magic, seq, epoch, n, t; trf_slot s[TRF_MAX]; } pkt_trf;
typedef struct { u32 on, model, rec, ta, tb, rx; float a[7], b[7], dir[3]; u32 act_t, car, upd_t, scene_t, lastrec, hcid; } trf_rc;
static trf_rc g_trs[TRF_MAX];
static u32 g_trf_rx, g_trf_seq_rx, g_trf_on = 1, g_trf_m, g_trf_mission;
static u32 g_trf_spawn_ok, g_trf_spawn_fail, g_trf_despawn, g_trf_upd = 1, g_trf_scene = 1, g_trf_init = 1, g_trf_mats = 1, g_trf_phys = 1, g_trf_native = 0;
static int trf_model_of(u32 m, u32 e, u32 *rec) {
    u32 nm = rdf(m + 0x238), arr = rdf(m + 0x7C), cnt = rdf(m + 0x80);
    if (nm > 64 || !okp(arr, nm * 4) || !okp(cnt, nm * 4)) return -1;
    for (u32 k = 0; k < nm; k++) {
        u32 b = rdf(arr + k * 4), c = rdf(cnt + k * 4);
        if (b && c < 512 && e >= b && e < b + c * 0x158 && (e - b) % 0x158 == 0) { if (rec) *rec = (e - b) / 0x158; return (int)k; }
    }
    return -1;
}
static u32 trf_find_mgr(u32 mission) {
    static u32 acts[2048];
    u32 n = npc_list(mission, acts, 2048);
    for (u32 i = 0; i < n; i++) if (rdf(acts[i] + 0x10) == 12 && rdf(acts[i]) == 0x00624C98u) return acts[i];
    return 0;
}
static void bpatch(u32 site, u8 v) {
    u32 old; if (!VirtualProtect((void *)site, 1, 0x40, &old)) return;
    *(u8 *)site = v; VirtualProtect((void *)site, 1, old, &old);
    FlushInstructionCache(GetCurrentProcess(), (void *)site, 1);
}

/* 0.99: the mirrored car has no physics body (CARDUMP: its sim frames at +0xD78.., +0xE58.. stay zero, even with its
   Update run): as for the driven car (MCV2), the host streams each traffic car's own save, 4x a second round-robin,
   and the client loads it into its copy (seats kept: the 0x42BDC7 loop is jumped over; doors / lock as the host's). */
typedef struct { u32 magic, seq, epoch, slot, model, rec, len; u8 d[4096]; } pkt_trs;
typedef struct { u32 len, model, rx, loaded_seq, seq, loads; u8 d[4096]; } trs_buf;
static trs_buf g_trsb[TRF_MAX];
static u32 g_trs_tx, g_trs_rx, g_trs_loads, g_trs_bad, g_trs_on = 1;
static void trs_send_one(u32 m, u32 i) {
    static pkt_trs pk; static u32 seq;
    u32 tab = rdf(m + 0x74), e = rdf(tab + i * 4);
    if (!okp(e, 0x158) || !*(u8 *)e) return;
    u32 car = rdf(e + 0xC), rec = 0;
    if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) return;
    int md = trf_model_of(m, e, &rec); if (md < 0) return;
    u32 sz = ((u32(THISCALL *)(u32))vfn(car, 0x58))(car);
    if (!sz || sz > sizeof(pk.d)) { if (g_trs_bad++ < 5) { put("TRS: save size "); putn(sz); put("\r\n"); } return; }
    u8 *p = pk.d;
    if (!((u8(THISCALL *)(u32, u8 **))vfn(car, 0x5C))(car, &p)) return;
    pk.magic = TRS_MAGIC; pk.seq = ++seq; pk.epoch = g_epoch; pk.slot = i; pk.model = (u32)md; pk.rec = rec; pk.len = (u32)(p - pk.d);
    sendto(g_sock, (const char *)&pk, (int)(28 + pk.len), 0, &g_peer, sizeof(g_peer));
    g_trs_tx++;
}
static void trs_recv(void *buf, int len) {
    pkt_trs *pk = (pkt_trs *)buf;
    if (g_role != 1 || len < 28 || pk->slot >= TRF_MAX || pk->len > sizeof(pk->d) || len < (int)(28 + pk->len)) return;
    if (pk->epoch != g_host_epoch) return;
    trs_buf *b = &g_trsb[pk->slot];
    if (pk->seq <= b->seq) return;
    b->seq = pk->seq; b->len = pk->len; b->model = pk->model; b->rx = GetTickCount();
    for (u32 k = 0; k < pk->len; k++) b->d[k] = pk->d[k];
    g_trs_rx++;
}
static void trs_load(u32 i, u32 car, u32 model) {
    trs_buf *b = &g_trsb[i];
    if (!g_trs_on || !b->len || b->loaded_seq == b->seq || b->model != model || GetTickCount() - b->rx > 1000) return;
    b->loaded_seq = b->seq;
    u32 n = b->len;
    if (n < 0x7B + 8) return;
    u8 *cp = b->d + n - 0x7B;
    if (*(u16 *)cp != 3) { if (g_trs_bad++ < 5) put("TRS: car part version mismatch\r\n"); return; }
    /* 0.100: the lock is mine (+0x20F6): the host's state re-locked it 4x a second, the picklock never finished */
    cp[0x4C] = *(u8 *)(car + 0x20F6);
    u8 *ls = (u8 *)0x0042BDC7u; u32 lold; int lp = 0;
    if (ls[0] == 0x8B && ls[1] == 0x83 && VirtualProtect(ls, 6, 0x40, &lold)) {
        ls[0] = 0xE9; *(u32 *)(ls + 1) = 0x0042BDFDu - (0x0042BDC7u + 5); ls[5] = 0x90; lp = 1;
    }
    u8 *p = b->d;
    blob_strip_children(p, n);   /* 0.391 */
    u8 ok = ((u8(THISCALL *)(u32, u8 **))vfn(car, 0x60))(car, &p);
    if (lp) { ls[0] = 0x8B; ls[1] = 0x83; ls[2] = 0xCC; ls[3] = 0x21; ls[4] = 0x00; ls[5] = 0x00; VirtualProtect(ls, 6, lold, &lold); }
    g_trs_loads++;
    if (!ok && g_trs_bad++ < 5) put("TRS: load failed\r\n");
    if (b->loads++ == 0 && g_trs_loads <= 5) { put("TRS: first load slot "); putn(i); put(" read "); putn((u32)(p - b->d)); put(" of "); putn(n); put("\r\n"); }
}

/* ===== 0.118 drivers in traffic cars: the same model as on the host =====
   The traffic picks the driver (record+0x1C) and passenger (+0x20) models at random when it spawns, on each side.
   host: every 100 ms one slot: "MDM1" {record id, the two model files}. client: when a mirrored record's model differs,
   a new model frame is made with the host's file, put where the old one was (same parent, local place and pose), the old
   one hidden and the new one put into the record; the old one is kept and put back before the record is despawned, so the
   game releases its own frame as before. Pulled out, the new one goes with the human (drv_recv uses record+0x1C). */
typedef struct { u32 magic, epoch, id; char m[2][32]; } pkt_dm;
#define DM_N 48
static struct { u32 id; char m[2][32]; } g_dm[DM_N];
static u32 g_dm_n, g_dm_rx, g_dm_swaps, g_dm_fail;
typedef struct { u32 rec, old, nw, nb; u32 sb[MAX_BONES], db[MAX_BONES]; float mot; u32 ticks; } dm_swap;
static dm_swap g_dsw[TRF_MAX][2];
static const char *base_name(const char *p) { const char *b = p; for (; *p; p++) if (*p == '\\' || *p == '/') b = p + 1; return b; }
static const char *frame_model(u32 f) { const char *m = okp(f, 0x158) ? (const char *)rdf(f + 0x154) : 0; return m && !IsBadReadPtr(m, 1) ? base_name(m) : ""; }
static void dm_send(u32 m, u32 now) {
    static u32 last, rr;
    if (now - last < 100) return;
    last = now;
    u32 n = rdf(m + 0x220), tab = rdf(m + 0x74);
    if (!n || n > TRF_MAX || !okp(tab, n * 4)) return;
    for (u32 t = 0; t < n; t++) {
        u32 i = rr++ % n, e = rdf(tab + i * 4), rec = 0;
        if (!okp(e, 0x158) || !*(u8 *)e) continue;
        int md = trf_model_of(m, e, &rec);
        if (md < 0) continue;
        pkt_dm pk; pk.magic = DM_MAGIC; pk.epoch = g_epoch; pk.id = 0x7F000000u | ((u32)md << 12) | rec;
        for (int w = 0; w < 2; w++) {
            const char *nm = frame_model(rdf(e + 0x1C + w * 4)); int k = 0;
            for (; k < 31 && nm[k]; k++) pk.m[w][k] = nm[k];
            for (; k < 32; k++) pk.m[w][k] = 0;
        }
        sendto(g_sock, &pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        { static u32 nl; if (nl++ < 8) { put("DM host: record "); putx(pk.id); put(" driver \""); putsafe(pk.m[0], 31); put("\" passenger \""); putsafe(pk.m[1], 31);
            u32 df = rdf(e + 0x1C); put("\" frame "); putx(df); put(" name \""); putsafe(frame_name(df), 24); put("\" type "); putn(okp(df, 0x114) ? rdf(df + 0x110) : 0); put("\r\n"); } }
        return;
    }
}
static void dm_recv(void *buf, int len) {
    pkt_dm *pk = (pkt_dm *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_dm) || pk->epoch != g_host_epoch) return;
    pk->m[0][31] = pk->m[1][31] = 0; g_dm_rx++;
    u32 k = 0; for (; k < g_dm_n && g_dm[k].id != pk->id; k++) ;
    if (k == g_dm_n) { if (g_dm_n < DM_N) g_dm_n++; else { for (u32 q = 0; q + 1 < DM_N; q++) g_dm[q] = g_dm[q + 1]; k = DM_N - 1; } }
    g_dm[k].id = pk->id;
    for (int w = 0; w < 2; w++) for (int q = 0; q < 32; q++) g_dm[k].m[w][q] = pk->m[w][q];
}
static void dm_release(u32 f) {   /* as the game's despawn does it: unlink, then [vtbl+0] */
    ((void(WINAPI *)(u32, u32, u32))vfn(f, 0x2C))(f, 0, 0);
    ((void(WINAPI *)(u32))vfn(f, 0))(f);
}
/* put the game's own frame back (before a despawn, or before another swap) */
static void dm_restore(u32 i) {
    if (i >= TRF_MAX) return;
    for (int w = 0; w < 2; w++) {
        dm_swap *d = &g_dsw[i][w];
        if (!d->rec) continue;
        if (okp(d->rec, 0x158) && rdf(d->rec + 0x1C + w * 4) == d->nw && okp(d->old, 0x158)) {
            *(u32 *)(d->rec + 0x1C + w * 4) = d->old;
            ((void(WINAPI *)(u32, u32))vfn(d->old, 0x24))(d->old, 1);
            dm_release(d->nw);
        }   /* else the frame went somewhere else (pulled out with his human, or the game despawned it): not mine any more */
        d->rec = d->old = d->nw = 0;
    }
}
static void dm_forget(u32 f, u32 e, u32 which) {
    for (int i = 0; i < TRF_MAX; i++) for (int w = 0; w < 2; w++) {
        dm_swap *d = &g_dsw[i][w];
        if (!d->rec || d->nw != f) continue;
        if (okp(d->rec, 0x158) && rdf(d->rec + 0x1C + w * 4) == f && !(which && w == 1)) *(u32 *)(d->rec + 0x1C + w * 4) = d->old;
        d->rec = d->old = d->nw = 0;
    }
    (void)e;
}
/* 0.119: bone pairs (game's model -> mine) by bone name; the pose is copied every frame (0.118 copied it once: T-pose) */
static u32 dm_map_bones(u32 src, u32 dst, u32 *so, u32 *dout) {
    u32 sb[MAX_BONES], db[MAX_BONES], ns = 0, nd = 0, n = 0;
    collect_bones(src, sb, &ns, 0); collect_bones(dst, db, &nd, 0);
    for (u32 j = 0; j < nd; j++) { u32 h = bone_hash(db[j]);
        for (u32 q = 0; q < ns; q++) if (bone_hash(sb[q]) == h) { so[n] = sb[q]; dout[n] = db[j]; n++; break; } }
    return n;
}
static float dm_pose_copy(dm_swap *d) {
    float mot = 0;
    for (u32 j = 0; j < d->nb; j++) {
        float *sq = (float *)(d->sb[j] + 0x9C), *dq = (float *)(d->db[j] + 0x9C);
        for (int k = 0; k < 4; k++) { float df = sq[k] - dq[k]; mot += df < 0 ? -df : df; dq[k] = sq[k]; }
        for (int k = 0; k < 3; k++) ((float *)(d->db[j] + 0x80))[k] = ((float *)(d->sb[j] + 0x80))[k];
        *(u32 *)(d->db[j] + 0xAC) |= 0x40000000u;
    }
    return mot;
}
static void dm_copy_pose(u32 src, u32 dst) { (void)src; (void)dst; }
/* 0.120: the traffic init (0x4B54A0) gives every driver model the sitting animation: anim object from the cache
   0x647D88 (8-byte entries {obj, name}, obj+4 = refs), then frame vfn 0x60(anim, 0, 1.0, 0), 0x14(100), 0x68(0) (all
   stdcall, frame first; 0x4B7B3A). The game's model holds that anim object: find which cache object it points to
   (in the frame or one pointer deeper) and give mine the same. 0.119 copied the hidden one's bones: not animated -> T-pose. */
static u32 g_dm_anim;
static int dm_holds(u32 f, u32 obj) {
    for (u32 o = 0; o < 0x400; o += 4) {
        if (IsBadReadPtr((void *)(f + o), 4)) return 0;
        u32 p = rd(f + o);
        if (p == obj) return 1;
    }
    for (u32 o = 0; o < 0x400; o += 4) {
        u32 p = rd(f + o);
        if (p < 0x10000 || p >= 0x7FFF0000u || (p & 3) || IsBadReadPtr((void *)p, 0x100)) continue;
        for (u32 q = 0; q < 0x100; q += 4) if (rd(p + q) == obj) return 1;
    }
    return 0;
}
static u32 dm_find_anim(u32 old) {
    u32 b = rdf(0x00647D88u), e = rdf(0x00647D8Cu);
    if (!b || e < b || (e - b) / 8 > 4096) return 0;
    if (g_dm_anim) for (u32 a = b; a < e; a += 8) if (rd(a) == g_dm_anim) return g_dm_anim;
    g_dm_anim = 0;
    for (u32 a = b; a < e; a += 8) { u32 obj = rd(a); if (okp(obj, 8) && dm_holds(old, obj)) { g_dm_anim = obj; break; } }
    put("DM: sitting anim "); putx(g_dm_anim); put(" (cache "); putn((e - b) / 8); put(")\r\n");
    return g_dm_anim;
}
static void dm_animate(u32 f, u32 old) {
    u32 an = dm_find_anim(old);
    if (!an) return;
    *(u32 *)(an + 4) += 1;
    float one = 1.0f;
    ((void(WINAPI *)(u32, u32, u32, u32, u32))vfn(f, 0x60))(f, an, 0, *(u32 *)&one, 0);
    ((void(WINAPI *)(u32, u32))vfn(f, 0x14))(f, 100);
    ((void(WINAPI *)(u32, u32))vfn(f, 0x68))(f, 0);
}
static void dm_tick(u32 i, u32 e, u32 model, u32 rec) {
    if (i >= TRF_MAX || !okp(e, 0x158)) return;
    u32 id = 0x7F000000u | (model << 12) | rec, k = 0;
    for (; k < g_dm_n && g_dm[k].id != id; k++) ;
    if (k == g_dm_n) return;
    for (int w = 0; w < 2; w++) {
        dm_swap *d = &g_dsw[i][w];
        if (d->rec && (d->rec != e || rdf(e + 0x1C + w * 4) != d->nw)) {
            if (d->rec != e) { u32 r0 = d->rec, o = d->old, nw0 = d->nw; (void)r0; (void)o; (void)nw0; }
            d->rec = d->old = d->nw = 0;   /* not this record / not my frame any more: forget it (do not touch) */
        }
        u32 cur = rdf(e + 0x1C + w * 4);
        if (d->rec == e && cur == d->nw && d->nb && okp(d->old, 0x158)) {
            float mt = dm_pose_copy(d);
            ((frame_update_t)vfn(d->nw, 0x18))(d->nw);
            if (d->ticks < 200) { d->mot += mt; if (++d->ticks == 200 && g_dm_swaps < 30) { put("DM: game's (hidden) model pose motion over 200 ticks "); putf(d->mot); put("\r\n"); } }
        }
        const char *want = g_dm[k].m[w];
        if (!okp(cur, 0x158) || !want[0]) continue;
        if (lstrcmpiA(frame_model(cur), want) == 0) continue;
        if (d->rec && okp(d->old, 0x158) && lstrcmpiA(frame_model(d->old), want) == 0) {   /* the host's is the one I had: back */
            *(u32 *)(e + 0x1C + w * 4) = d->old; ((void(WINAPI *)(u32, u32))vfn(d->old, 0x24))(d->old, 1);
            dm_release(d->nw); d->rec = d->old = d->nw = 0; continue;
        }
        static u32 failid[8], failn;
        { int bad = 0; for (u32 q = 0; q < 8; q++) if (failid[q] == (id ^ (u32)w)) bad = 1; if (bad) continue; }
        u32 drv = rdf(I3D_DRIVER), par = rdf(cur + 0x120);
        if (!drv || !okp(par, 0x130)) continue;
        u32 f = ((create_frame_t)vfn(drv, 0x50))(drv, 9);
        if (!okp(f, 0x158)) continue;
        if (((load_model_t)FN_LOAD_MODEL)(MODEL_CACHE, f, want, 0, 0, 0, 0) != 0) {
            ((void(WINAPI *)(u32))vfn(f, 0))(f);
            failid[failn++ % 8] = id ^ (u32)w; g_dm_fail++;
            put("DM: model load failed \""); putsafe(want, 31); put("\"\r\n");
            continue;
        }
        ((frame_set_name_t)vfn(f, 0x28))(f, frame_name(cur));
        ((frame_link_t)vfn(f, 0x2C))(f, par, 0);
        ((frame_set_rot_t)FN_SET_ROT)(f, (float *)(cur + 0x9C));
        ((frame_set_pos_t)FN_SET_POS)(f, (float *)(cur + 0x80));
        for (int q = 0; q < 3; q++) ((float *)(f + 0x8C))[q] = ((float *)(cur + 0x8C))[q];   /* scale */
        dm_copy_pose(cur, f);
        ((frame_update_t)vfn(f, 0x18))(f);
        u32 vis = (rdf(cur + 0xAC) & 0x80) ? 0 : 1;   /* (not needed: he is in the car, visible) */
        (void)vis;
        u32 old = d->rec ? d->old : cur;
        if (d->rec) dm_release(d->nw);   /* a second swap: drop the previous one of mine, keep the game's */
        ((void(WINAPI *)(u32, u32))vfn(old, 0x24))(old, 0);
        if (old != cur) ((void(WINAPI *)(u32, u32))vfn(cur, 0x24))(cur, 0);
        *(u32 *)(e + 0x1C + w * 4) = f;
        d->rec = e; d->old = old; d->nw = f; d->ticks = 0; d->mot = 0;
        d->nb = 0;
        dm_animate(f, old); ((frame_update_t)vfn(f, 0x18))(f);
        if (g_dm_swaps < 30) { put("DM: bones matched "); putn(d->nb); put("\r\n"); }
        if (g_dm_swaps++ < 30) { put("DM: record "); putx(id); put(w ? " passenger " : " driver "); putsafe(frame_model(old), 31); put(" -> "); putsafe(want, 31); put("\r\n"); }
    }
}
/* 0.133: police. The cops that get out of a police car are street pedestrians (the "dummy3" manager, two police models)
   whose state names the car by its actor id (+0x18, entry +0xB8). The client's copy of a host traffic car has another
   id, so ped_apply found no such car and dropped them (no cops on the client). Map: host car id -> my car. */
#define CIDN 64
static u32 g_cid_h[CIDN], g_cid_c[CIDN], g_cid_n;
static void cid_map(u32 hid, u32 car) {
    if (!hid || !car) return;
    for (u32 i = 0; i < g_cid_n; i++) if (g_cid_h[i] == hid) { g_cid_c[i] = car; return; }
    if (g_cid_n < CIDN) { g_cid_h[g_cid_n] = hid; g_cid_c[g_cid_n] = car; g_cid_n++; return; }
    for (u32 i = 0; i + 1 < CIDN; i++) { g_cid_h[i] = g_cid_h[i + 1]; g_cid_c[i] = g_cid_c[i + 1]; }
    g_cid_h[CIDN - 1] = hid; g_cid_c[CIDN - 1] = car;
}
static u32 cid_local(u32 hid) {
    for (u32 i = 0; i < g_cid_n; i++) if (g_cid_h[i] == hid) { u32 c = g_cid_c[i]; if (okp(c, 0x2200) && rdf(c) == 0x00623618u) return rdf(c + 0x18); }
    return hid;
}
/* host: a car a pedestrian targets that is not one of my traffic slots (a parked / scene police car): its place, so the
   client puts its own car of that id there ("MPC1") */
typedef struct { u32 magic, epoch, id; float p[3], q[4]; } pkt_pcar;
static void pcar_send(u32 id, u32 now) {
    static u32 ids[8], ts[8];
    u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0;
    if (!mm || g_sock == 0xFFFFFFFFu) return;
    int k = 0; for (; k < 8 && ids[k] != id; k++) ;
    if (k < 8 && now - ts[k] < 200) return;
    if (k == 8) { for (k = 0; k < 8 && ids[k] && now - ts[k] < 3000; k++) ; if (k == 8) k = 0; }
    ids[k] = id; ts[k] = now;
    u32 car = ((u32(THISCALL *)(u32, u32))0x005B4790u)(mm, id);
    if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) return;
    u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) return;
    if (rdf(f + 0x100) && lstrcmpiA(frame_name(f), "traffic_element") == 0) return;   /* a traffic slot car: mapped by id */
    pkt_pcar pk; pk.magic = PCAR_MAGIC; pk.epoch = g_epoch; pk.id = id;
    for (int q = 0; q < 3; q++) pk.p[q] = ((float *)(f + 0x40))[q];
    for (int q = 0; q < 4; q++) pk.q[q] = ((float *)(f + 0x9C))[q];
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    static u32 nl; if (nl++ < 20) { put("PCAR host: target car id "); putx(id); put(" \""); putsafe(frame_name(f), 24); put("\" at "); putf(pk.p[0]); put(" "); putf(pk.p[2]); put("\r\n"); }
}
static void pcar_recv(void *buf, int len) {
    pkt_pcar *pk = (pkt_pcar *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_pcar) || pk->epoch != g_host_epoch) return;
    u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0;
    if (!mm) return;
    u32 car = ((u32(THISCALL *)(u32, u32))0x005B4790u)(mm, pk->id);
    static u32 nl;
    if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) { if (nl++ < 20) { put("PCAR: no car of id "); putx(pk->id); put(" here\r\n"); } return; }
    u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) return;
    if (lstrcmpiA(frame_name(f), "traffic_element") == 0) return;
    ((frame_set_rot_t)FN_SET_ROT)(f, pk->q);
    ((frame_set_pos_t)FN_SET_POS)(f, pk->p);
    for (int q = 0; q < 3; q++) ((float *)(car + 0x24))[q] = pk->p[q];
    ((frame_update_t)vfn(f, 0x18))(f);
    if (nl++ < 20) { put("PCAR: placed my car id "); putx(pk->id); put(" \""); putsafe(frame_name(f), 24); put("\" at "); putf(pk->p[0]); put(" "); putf(pk->p[2]); put("\r\n"); }
}
/* 0.313: the race cars. The race runs on the host only (the client's race module never starts): the host's AI cars
   "racing_car*" stand still on the client. Host, during the race, every 40 ms: each racing_car's world place (not the
   one I drive: that one has its own stream) -> "RCM1"; the client moves its car of that name between the last two
   places (frame + simulation, as the peer's driven car). */
#define RCMN 16
typedef struct { u32 hash; float p[3], q[4]; } rcm_ent;
typedef struct { u32 magic, epoch, n; rcm_ent e[RCMN]; } pkt_rcm;
static struct { u32 hash, car, ta, tb; float a[7], b[7]; } g_rcm[RCMN];
static volatile u32 g_rcm_rx_t;   /* 0.319: the client's last race-car packet (the race runs on the host) */
static void car_model_name(u32 car, char *out);
static int name_racecar(const char *n) { return n && n[0] == 'r' && n[1] == 'a' && n[2] == 'c' && n[3] == 'i' && n[4] == 'n' && n[5] == 'g' && n[6] == '_' && n[7] == 'c' && n[8] == 'a' && n[9] == 'r'; }
/* 0.317: a car of the race module's own list named "racing_car*" (only during the race mission) */
static int race_listed(u32 car) {
    if (!car || !okp(car, 0x2300) || rdf(car) != 0x00623618u || !name_racecar(frame_name(rdf(car + 0x68)))) return 0;
    u32 rc = rdf(0x00646DBCu), rn = rc ? rdf(rc + 0x29C) : 0; if (rn > 32) rn = 32;
    for (u32 j = 0; j < rn; j++) { u32 en = rdf(rc + 0x238 + j * 4); if (en && rdf(en + 0x28) == car) return 1; }
    return 0;
}
static void rcm_send(u32 now) {
    static u32 last;
    if (!g_in_race || g_sock == 0xFFFFFFFFu || now - last < 40) return;
    last = now;
    /* 0.314: the race module's own list (0.313: none in the game's actor list during the race): racer [0x646DBC]
       +0x238 entries (4 bytes each, count +0x29C), entry +0x28 = the car (as 0x556237 reads it) */
    static u32 acts[64]; u32 na = 0, rc = rdf(0x00646DBCu), cnt = rc ? rdf(rc + 0x29C) : 0;
    if (cnt > 32) cnt = 32;
    for (u32 i = 0; i < cnt; i++) { u32 en = rdf(rc + 0x238 + i * 4), car = en ? rdf(en + 0x28) : 0; if (car) acts[na++] = car; }
    pkt_rcm pk; pk.magic = RCM_MAGIC; pk.epoch = g_epoch; pk.n = 0;
    static u32 nlog;
    for (u32 i = 0; i < na && pk.n < RCMN; i++) {
        u32 a = acts[i]; if (!okp(a, 0x2300) || rdf(a) != 0x00623618u || a == g_send_car) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x130)) continue;
        const char *nm = frame_name(f);
        if (nlog < 20) { nlog++; put("RCM host: race car "); putn(i); put(" \""); putsafe(nm, 24); put("\"\r\n"); }
        rcm_ent *e = &pk.e[pk.n++]; e->hash = str_hash(nm);
        for (int q = 0; q < 3; q++) e->p[q] = ((float *)(f + 0x40))[q];
        for (int q = 0; q < 4; q++) e->q[q] = ((float *)(f + 0x9C))[q];
    }
    if (pk.n) sendto(g_sock, (const char *)&pk, (int)(12 + pk.n * sizeof(rcm_ent)), 0, &g_peer, sizeof(g_peer));
    static u32 nl; if (nl++ == 0) { put("RCM host: "); putn(pk.n); put(" race cars streamed\r\n"); }
}
static void rcm_recv(void *buf, int len) {
    pkt_rcm *pk = (pkt_rcm *)buf;
    { static u32 nl; if (nl++ == 0) { put("RCM: first race-car packet, len "); putn((u32)len); put(" n "); putn(pk->n); put("\r\n"); } }
    if (g_role != 1 || len < 12 || pk->n > RCMN || len != (int)(12 + pk->n * sizeof(rcm_ent))) return;
    if (g_reload_t || g_restart_pending || pk->epoch != g_host_epoch) return;   /* 0.317: not from before a Retry */
    g_rcm_rx_t = GetTickCount() | 1;
    {   static u32 ep; if (ep != pk->epoch) { ep = pk->epoch; for (int i = 0; i < RCMN; i++) { g_rcm[i].hash = 0; g_rcm[i].car = 0; g_rcm[i].tb = 0; } put("RCM: new epoch, race cars forgotten\r\n"); } }
    u32 now = GetTickCount();
    for (u32 k = 0; k < pk->n; k++) {
        rcm_ent *e = &pk->e[k];
        int s2 = -1; for (int i = 0; i < RCMN; i++) if (g_rcm[i].hash == e->hash) { s2 = i; break; }
        if (s2 < 0) for (int i = 0; i < RCMN; i++) if (!g_rcm[i].hash || now - g_rcm[i].tb > 10000) { s2 = i; g_rcm[i].hash = e->hash; g_rcm[i].car = 0; g_rcm[i].tb = 0; break; }
        if (s2 < 0) continue;
        float v[7] = { e->p[0], e->p[1], e->p[2], e->q[0], e->q[1], e->q[2], e->q[3] };
        if (!g_rcm[s2].tb || now - g_rcm[s2].tb > 500) { for (int q = 0; q < 7; q++) g_rcm[s2].a[q] = v[q]; g_rcm[s2].ta = now - 40; }
        else { for (int q = 0; q < 7; q++) g_rcm[s2].a[q] = g_rcm[s2].b[q]; g_rcm[s2].ta = g_rcm[s2].tb; }
        for (int q = 0; q < 7; q++) g_rcm[s2].b[q] = v[q];
        g_rcm[s2].tb = now;
    }
}
static void rcm_apply(u32 now) {
    static u32 last, scan_t;
    if (now - last < 15) return;
    last = now;
    if (g_reload_t || g_restart_pending || g_dark) {   /* 0.317: the world is being rebuilt: old car pointers die (after F3 the cars went mad) */
        for (int i = 0; i < RCMN; i++) { g_rcm[i].car = 0; g_rcm[i].tb = 0; }
        scan_t = 0; return;
    }
    int any = 0; for (int i = 0; i < RCMN; i++) if (g_rcm[i].hash && g_rcm[i].tb && now - g_rcm[i].tb < 1000) any = 1;
    if (!any) return;
    /* find my cars of those names (actor list, at most every 2 s for missing ones) */
    int miss = 0; for (int i = 0; i < RCMN; i++) if (g_rcm[i].hash && (!g_rcm[i].car || !okp(g_rcm[i].car, 0x2300) || rdf(g_rcm[i].car) != 0x00623618u || !okp(rdf(g_rcm[i].car + 0x68), 0x130) || str_hash(frame_name(rdf(g_rcm[i].car + 0x68))) != g_rcm[i].hash)) { g_rcm[i].car = 0; miss = 1; }
    if (miss && now - scan_t > 2000) {
        scan_t = now;
        /* 0.315: the game's car list (0x63D2BC, as the roadblock cars): the race cars are not in the actor list */
        u32 lb = rdf(0x0063D2BCu), le = rdf(0x0063D2C0u); u32 nl0 = (lb && le > lb && (le - lb) / 4 < 4096) ? (le - lb) / 4 : 0;
        static u32 cand[4200]; u32 na = 0;
        for (u32 j = 0; j < nl0 && na < 4096; j++) cand[na++] = rdf(lb + j * 4);
        u32 rc = rdf(0x00646DBCu), rn = rc ? rdf(rc + 0x29C) : 0; if (rn > 32) rn = 32;   /* and the race module's list (it exists here too: 0xA7 ran) */
        for (u32 j = 0; j < rn; j++) { u32 en = rdf(rc + 0x238 + j * 4), car = en ? rdf(en + 0x28) : 0; if (car) cand[na++] = car; }
        static u32 nsc; if (nsc++ < 12) { put("RCM: scanning "); putn(nl0); put(" cars + "); putn(rn); put(" race module cars\r\n"); }
        for (u32 j = 0; j < na; j++) {
            u32 a = cand[j]; if (!okp(a, 0x2300) || rdf(a) != 0x00623618u) continue;
            u32 f = rdf(a + 0x68); if (!okp(f, 0x130)) continue;
            const char *nm = frame_name(f); if (!name_racecar(nm)) continue;
            u32 h = str_hash(nm);
            for (int i = 0; i < RCMN; i++) if (g_rcm[i].hash == h && !g_rcm[i].car) { g_rcm[i].car = a; static u32 nl; if (nl++ < 64) { put("RCM: following my \""); putsafe(nm, 20); put("\"\r\n"); } }
        }
    }
    u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, me = mm ? rdf(mm + 0xE4) : 0, mycar = me ? rdf(me + 0x98) : 0;
    for (int i = 0; i < RCMN; i++) {
        u32 car = g_rcm[i].car; if (!car || !g_rcm[i].tb || now - g_rcm[i].tb > 1000 || car == mycar) continue;
        for (int r = 0; r < 4; r++) if (g_rc[r].actor == car && g_rc[r].last_rx && now - g_rc[r].last_rx < 600) car = 0;   /* the peer drives it */
        if (!car) continue;
        u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) continue;
        u32 span = g_rcm[i].tb - g_rcm[i].ta; if (!span) span = 40;
        float t = (float)(now - g_rcm[i].tb) / (float)span; if (t > 1.5f) t = 1.5f;
        float o[7]; lerp7(g_rcm[i].a, g_rcm[i].b, 1.0f + t > 2.0f ? 1.0f : (t < 0 ? 0.0f : (t > 1.0f ? 1.0f : t)), o);
        ((frame_set_rot_t)FN_SET_ROT)(f, o + 3);
        ((frame_set_pos_t)FN_SET_POS)(f, o);
        for (int q = 0; q < 3; q++) ((float *)(car + 0x24))[q] = o[q];
        ((frame_update_t)vfn(f, 0x18))(f);
        car_sim_follow(car);
    }
}

/* ---- 0.319: a race car for the client ----
   The 13 race cars all have drivers (the host's own and the game's racers), so the client gets a car of its own: both
   sides build "coopr_car" (the host's race car model) at a free spot beside the host's start place. The client is
   seated at its wheel; its ordinary car stream (by name) moves the host's copy, the puppet rides in it. Only during the
   race (host: g_in_race; client: race-car packets fresh). When the race stops the client is put out of it (else the
   scene change could carry the car on). A copy already in the mission (from the race autosave) is reused. */
typedef struct { u32 magic, epoch; char model[40]; float p[3], q[4]; } pkt_rcc;
static pkt_rcc g_rcc_rx; static volatile u32 g_rcc_rx_t;
static u32 g_rcc_car, g_rcc_ep;
static void rcc_recv(void *buf, int len) {
    pkt_rcc *pk = (pkt_rcc *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_rcc)) return;
    g_rcc_rx = *pk; g_rcc_rx.model[39] = 0; g_rcc_rx_t = GetTickCount() | 1;
}
static u32 rcc_find(u32 mission) {
    u32 vb = rdf(mission + 0x124), ve = rdf(mission + 0x128);
    for (u32 a = vb; vb && ve > vb && a < ve && (ve - vb) / 4 < 8192; a += 4) {
        u32 c = rdf(a);
        if (c && okp(c, 0x221C) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4 && okp(rdf(c + 0x68), 0x130) && lstrcmpiA(frame_name(rdf(c + 0x68)), "coopr_car") == 0) return c;
    }
    return 0;
}
static void rcc_place(u32 car, const float *p, const float *q) {
    u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) return;
    u32 par = rdf(f + 0x120); float pw[3] = { 0, 0, 0 };
    if (okp(par, 0x50)) for (int k = 0; k < 3; k++) pw[k] = ((float *)(par + 0x40))[k];
    float loc[3] = { p[0] - pw[0], p[1] - pw[1], p[2] - pw[2] };
    ((frame_set_rot_t)FN_SET_ROT)(f, q);
    ((frame_set_pos_t)FN_SET_POS)(f, loc);
    for (int k = 0; k < 3; k++) ((float *)(car + 0x24))[k] = p[k];
    ((frame_update_t)vfn(f, 0x18))(f);
    { u32 g = rdf(0x0063788Cu), sc = g ? rdf(g + 0x10) : 0; if (sc && rdf(sc)) ((void(THISCALL *)(u32, u32))0x0047ADF0u)(sc, f); }
    ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
    ((void(THISCALL *)(u32))0x00422EE0u)(car);
}
static u32 rcc_build(u32 mission, const char *model, const float *p, const float *q) {
    u32 c = rcc_find(mission);
    if (c) { rcc_place(c, p, q); put("RCC: \"coopr_car\" already here (save), placed\r\n"); return c; }
    u32 ref = 0, rc = rdf(0x00646DBCu), rn = rc ? rdf(rc + 0x29C) : 0; if (rn > 32) rn = 32;
    for (u32 j = 0; j < rn && !ref; j++) { u32 en = rdf(rc + 0x238 + j * 4), a = en ? rdf(en + 0x28) : 0; if (okp(a, 0x2300) && rdf(a) == 0x00623618u && okp(rdf(a + 0x68), 0x160)) ref = rdf(a + 0x68); }
    u32 g = rdf(0x0063788Cu), fac = rdf(0x00647ED8u);
    if (!ref || !g || !fac || !model[0]) { put("RCC: nothing to build from\r\n"); return 0; }
    put("RCC: building \"coopr_car\" model \""); putsafe(model, 39); put("\" at "); putf(p[0]); put(" "); putf(p[1]); put(" "); putf(p[2]); put("\r\n"); flush();
    u32 f = ((u32(WINAPI *)(u32, u32))vfn(fac, 0x50))(fac, 9);
    if (!f) { put("RCC: frame factory returned 0\r\n"); return 0; }
    if (((u32(THISCALL *)(u32, u32, const char *, u32, u32, u32, u32))0x004087E0u)(0x00647DD0u, f, model, 0, 0, 0, 0) != 0) {
        put("RCC: model did not load\r\n"); ((void(WINAPI *)(u32))vfn(f, 0))(f); return 0;
    }
    ((void(WINAPI *)(u32, const char *))vfn(f, 0x28))(f, "coopr_car");
    ((void(WINAPI *)(u32, u32, u32))vfn(f, 0x2C))(f, rdf(ref + 0x120), 0);
    {   float *sw = (float *)(ref + 0x40), *sl = (float *)(ref + 0x80), lp[3];
        for (int j = 0; j < 3; j++) lp[j] = sl[j] + (p[j] - sw[j]);
        ((void(THISCALL *)(u32, const float *))0x00460980u)(f, lp);
        ((void(THISCALL *)(u32, const float *))0x0043BCE0u)(f, q);
    }
    ((frame_update_t)vfn(f, 0x18))(f);
    u32 car = ((u32(THISCALL *)(u32, u32))0x0053F7D0u)(g, 4);
    if (!car) { put("RCC: actor factory returned 0\r\n"); ((void(WINAPI *)(u32))vfn(f, 0))(f); return 0; }
    if (!((u8(THISCALL *)(u32, u32))vfn(car, 0x48))(car, f)) { put("RCC: car Init failed\r\n"); ((void(THISCALL *)(u32))vfn(car, 0x44))(car); return 0; }
    ((void(THISCALL *)(u32, u32))0x0047AFE0u)(car, 1);
    ((void(THISCALL *)(u32, u32))0x005A77C0u)(mission, car);
    put("RCC: built "); putx(car); put("\r\n"); flush();
    return car;
}
/* 0.323: the race panel on the right (time, lap, position): the HUD (0x6BF980) keeps it as five texts of 0x40 bytes at
   +0x44D4 (0x5FAEA0 / 0x5FAEE0 / 0x5FAF20 / 0x5FAF60 / 0x5FAF90 write them) and shows it while +0x40A4 has 0x200000
   (0x5FADF0: 0 = on, 4 = off). The client's race does not run, so the host sends its texts; the client's own HUD draws them. */
#define RHD_TXT 0x44D4u
typedef struct { u32 magic, epoch, on; char t[5][0x40]; } pkt_rhd;
static pkt_rhd g_rhd_rx; static volatile u32 g_rhd_rx_t;
static void rhd_recv(void *buf, int len) {
    if (g_role != 1 || len != (int)sizeof(pkt_rhd)) return;
    { volatile u8 *d = (volatile u8 *)&g_rhd_rx; const u8 *sb = (const u8 *)buf; for (u32 k = 0; k < sizeof(pkt_rhd); k++) d[k] = sb[k]; }
    g_rhd_rx_t = GetTickCount() | 1;
}
static void rhd_tick(u32 now) {
    static u32 last, shown;
    if (now - last < 100) return;
    last = now;
    u32 hud = 0x006BF980u;
    if (g_role == 0) {
        if (!g_in_race) return;
        static pkt_rhd pk;
        pk.magic = RHD_MAGIC; pk.epoch = g_epoch; pk.on = (rdf(hud + 0x40A4) & 0x200000u) ? 1 : 0;
        for (int i = 0; i < 5; i++) { const char *src = (const char *)(hud + RHD_TXT + i * 0x40); for (int k = 0; k < 0x40; k++) pk.t[i][k] = src[k]; pk.t[i][0x3F] = 0; }
        sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        return;
    }
    int fresh = g_rhd_rx_t && now - g_rhd_rx_t < 1500 && g_rhd_rx.epoch == g_host_epoch && !g_dark && !g_reload_t && !cs_playing();
    if (fresh && g_rhd_rx.on) {
        for (int i = 0; i < 5; i++) { char *dst = (char *)(hud + RHD_TXT + i * 0x40); for (int k = 0; k < 0x40; k++) dst[k] = g_rhd_rx.t[i][k]; }
        if (!(rdf(hud + 0x40A4) & 0x200000u)) ((void(THISCALL *)(u32, u32))0x005FADF0u)(hud, 0);
        if (!shown) { shown = 1; put("RHD: race panel shown with the host's texts\r\n"); }
    } else if (shown) {
        shown = 0;
        if (rdf(hud + 0x40A4) & 0x200000u) ((void(THISCALL *)(u32, u32))0x005FADF0u)(hud, 4);
        put("RHD: race panel hidden\r\n");
    }
}
static void rcc_tick(u32 now) {
    if (g_sock != 0xFFFFFFFFu) rhd_tick(now);   /* 0.323 */
    static u32 last, sent_t, seat_t, seat_tries, was_on, lastm, lift_t;
    if (g_sock == 0xFFFFFFFFu || now - last < 100) return;
    last = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    u32 ep = g_role == 0 ? g_epoch : g_host_epoch;
    if (!m || m != lastm || ep != g_rcc_ep || g_reload_t || g_restart_pending) {   /* new world: the old car is gone */
        if (g_rcc_car) put("RCC: world changed, car forgotten\r\n");
        lastm = m; g_rcc_ep = ep; g_rcc_car = 0; seat_tries = 0; was_on = 0;
        if (g_role == 0) sent_t = 0;
        return;
    }
    if (!me || g_dark || cs_playing()) return;
    if (g_rcc_car && (!okp(g_rcc_car, 0x2300) || rdf(g_rcc_car) != 0x00623618u)) g_rcc_car = 0;
    if (g_role == 0) {
        static pkt_rcc pk;
        if (!g_in_race) { was_on = 0; lift_t = 0; return; }
        u32 mc = rdf(me + 0x98);
        if (!was_on) {   /* race start: my race car stands on the grid -> the spot and the model, once */
            if (!mc || !race_listed(mc)) return;
            u32 f = rdf(mc + 0x68); if (!okp(f, 0x160)) return;
            float *cw = (float *)(f + 0x10);
            float rx = cw[0], rz = cw[2], fx = cw[8], fz = cw[10];
            static const float off[][2] = { {-4,0},{4,0},{-4,-8},{4,-8},{0,-8},{-8,0},{8,0},{0,-16},{-4,-16},{4,-16},{0,8},{-4,8},{4,8} };
            u32 rc = rdf(0x00646DBCu), rn = rc ? rdf(rc + 0x29C) : 0; if (rn > 32) rn = 32;
            int pick = -1;
            for (int o = 0; o < (int)(sizeof(off) / sizeof(off[0])) && pick < 0; o++) {
                float px = cw[12] + rx * off[o][0] + fx * off[o][1], pz = cw[14] + rz * off[o][0] + fz * off[o][1];
                int ok = 1;
                for (u32 j = 0; j < rn && ok; j++) { u32 en = rdf(rc + 0x238 + j * 4), a = en ? rdf(en + 0x28) : 0; u32 af = a ? rdf(a + 0x68) : 0;
                    if (!okp(af, 0x50)) continue; float dx = ((float *)(af + 0x40))[0] - px, dz = ((float *)(af + 0x40))[2] - pz; if (dx * dx + dz * dz < 3.5f * 3.5f) ok = 0; }
                if (ok) { pick = o; pk.p[0] = px; pk.p[1] = cw[13] + 0.5f; pk.p[2] = pz; }
            }
            if (pick < 0) { pk.p[0] = cw[12] - fx * 24.0f; pk.p[1] = cw[13] + 0.5f; pk.p[2] = cw[14] - fz * 24.0f; }
            for (int k = 0; k < 4; k++) pk.q[k] = ((float *)(f + 0x9C))[k];
            car_model_name(mc, pk.model);
            pk.magic = RCC_MAGIC;
            was_on = 1;
            put("RCC host: client's car spot "); putn((u32)(pick + 1)); put(" at "); putf(pk.p[0]); put(" "); putf(pk.p[2]); put(" model \""); putsafe(pk.model, 39); put("\"\r\n");
            g_rcc_car = rcc_build(m, pk.model, pk.p, pk.q);
            lift_t = now | 1;
        }
        if (lift_t && now - lift_t >= 1500) {   /* 0.321 (user's idea): 1.5 s into the race my race car goes 1 m up and drops: whatever
                                                   holds it at the start after a Retry lets go */
            lift_t = 0;
            if (mc && race_listed(mc) && okp(rdf(mc + 0x68), 0x160)) {
                u32 f = rdf(mc + 0x68); float *cw = (float *)(f + 0x10);
                float p[3] = { cw[12], cw[13] + 1.0f, cw[14] }, q[4];
                for (int k = 0; k < 4; k++) q[k] = ((float *)(f + 0x9C))[k];
                rcc_place(mc, p, q);
                put("RCC host: my race car lifted 1 m at "); putf(p[0]); put(" "); putf(p[1]); put(" "); putf(p[2]); put("\r\n");
            }
        }
        pk.epoch = g_epoch;
        if (now - sent_t > 500) { sent_t = now; sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer)); }
        return;
    }
    /* client */
    int racing = g_rcm_rx_t && now - g_rcm_rx_t < 1500;
    u32 mc = rdf(me + 0x98);
    if (!racing) {
        if (was_on && g_rcc_car && mc == g_rcc_car && rdf(me + 0x40C) == 9) {   /* the race stopped: out of the car */
            u32 cf = rdf(g_rcc_car + 0x68);
            if (okp(cf, 0x130)) {
                float *cw = (float *)(cf + 0x10);
                float tgt[3] = { cw[12] - cw[0] * 2.5f, cw[13] + 0.3f, cw[14] - cw[2] * 2.5f };
                ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
                put("RCC: the race stopped, out of my race car"); put(rdf(me + 0x98) == 0 ? " (ok)\r\n" : " (FAILED)\r\n");
                if (rdf(me + 0x98) == 0) tp_me(me, tgt, "RCC");
            }
        }
        if (!rdf(me + 0x98)) was_on = 0;
        return;
    }
    if (!g_rcc_rx_t || now - g_rcc_rx_t > 3000 || g_rcc_rx.epoch != g_host_epoch) return;
    if (!g_scene_t || now - g_scene_t < 2000) return;
    if (!g_rcc_car) {
        if (mc) return;   /* still in the host's race car: RACECAR puts me out first */
        static u32 try_t; if (now - try_t < 3000) return; try_t = now;
        g_rcc_car = rcc_build(m, g_rcc_rx.model, g_rcc_rx.p, g_rcc_rx.q);
        seat_t = 0; seat_tries = 0;
        return;
    }
    was_on = 1;
    if (mc == g_rcc_car || seat_tries >= 6 || now - seat_t < 1000) return;
    if (mc) return;
    seat_t = now; seat_tries++;
    u32 cf = rdf(g_rcc_car + 0x68); if (!okp(cf, 0x130)) return;
    {   float *cw = (float *)(cf + 0x10), d[3] = { cw[12] - ((float *)(me + 0x24))[0], 0, cw[14] - ((float *)(me + 0x24))[2] };
        if (d[0] * d[0] + d[2] * d[2] > 25.0f) { float tgt[3] = { cw[12] - cw[0] * 2.5f, cw[13] + 0.3f, cw[14] - cw[2] * 2.5f }; tp_me(me, tgt, "RCC"); return; } }
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, g_rcc_car, 0);
    put("RCC: seated at the wheel of my race car"); put(rdf(me + 0x98) == g_rcc_car ? " (ok)\r\n" : " (not yet)\r\n");
}
/* 0.136: roadblock cars. The police manager takes a scene car "road_bl_C_<n>" (poli00) and puts it where the traffic
   police car was (that one is hidden). Host: every 200 ms each road_bl_C car: shown flag, place ("MRC1"); the client puts
   its car of the same name there. */
typedef struct { u32 magic, epoch, hash, vis; float p[3], q[4]; u32 mhash, id; } pkt_rbc;   /* 0.438: + id = the host car itself (the game renames it: road_bl_C_3 -> corepoli_0002 when the cops get back in) */
static int name_rbc0(const char *n) { return n[0] == 'r' && n[1] == 'o' && n[2] == 'a' && n[3] == 'd' && n[4] == '_' && n[5] == 'b' && n[6] == 'l' && n[7] == '_' && n[8] == 'C'; }
/* 0.437 (user): + the traffic police cars "corepoli_<n>" (0.436 log: the host's corepoli_0001 with two cops in it was not
   streamed, the client had none there) */
static int name_rbc(const char *n) { return name_rbc0(n) || (n[0] == 'c' && n[1] == 'o' && n[2] == 'r' && n[3] == 'e' && n[4] == 'p' && n[5] == 'o' && n[6] == 'l' && n[7] == 'i' && n[8] == '_'); }
static u32 g_rbc_rx;   /* 0.437: client: last police car packet */
static void rbc_send(u32 now) {
    static u32 last, lastsig[32], lastsnd[32];
    if (g_role != 0 || g_sock == 0xFFFFFFFFu || now - last < 50) return;   /* 0.407 (user): 200 -> 50 ms, the chasing cop car went at 5 fps */
    last = now;
    u32 b = rdf(0x0063D2BCu), e = rdf(0x0063D2C0u), k = 0;
    if (!b || e < b || (e - b) / 4 > 4096) return;
    for (u32 a = b; a < e && k < 32; a += 4) {
        u32 car = rdf(a); if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) continue;
        u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) continue;
        const char *nm = frame_name(f); if (!name_rbc(nm)) continue;
        pkt_rbc pk; pk.magic = RBC_MAGIC; pk.epoch = g_epoch; pk.hash = str_hash(nm); pk.vis = rdf(f + 0xAC) & 1; pk.mhash = str_hash(frame_model(f)); pk.id = car;
        for (int q = 0; q < 3; q++) pk.p[q] = ((float *)(f + 0x40))[q];
        for (int q = 0; q < 4; q++) pk.q[q] = ((float *)(f + 0x9C))[q];
        if (pk.p[0] * pk.p[0] + pk.p[2] * pk.p[2] < 1.0f) pk.vis = 0; /* 0.140: unplaced pool car at 0,0 */
        u32 sig = pk.vis * 7 + *(u32 *)&pk.p[0] * 3 + *(u32 *)&pk.p[2];
        if (sig != lastsig[k] || now - lastsnd[k] >= 1000) {   /* 0.438: every car at least once a second (was: one 50 ms slot in 2 s) */
            lastsnd[k] = now;
            sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
            if (sig != lastsig[k] && pk.vis) { static u32 nl; if (nl++ < 20) { put("RBC host: "); put(nm); put(" at "); putf(pk.p[0]); put(" "); putf(pk.p[2]); put("\r\n"); } }
            lastsig[k] = sig;
        }
        k++;
    }
}
/* 0.141: the pool cars road_bl_C_<n> get a random police model on each side (0.140 log: host road_bl_C_15 poli00,
   client road_bl_C_15 polimTud00), so the car "changed model" on the client. The host sends the model too; the client maps
   each host car to one of its own road_bl_C cars with the same model (same name first, else a free hidden one). */
static u32 g_rbm_h[24], g_rbm_car[24], g_rbm_t[24];   /* 0.438: g_rbm_h = host car id (was its name hash), g_rbm_t = last packet */
/* 0.407: client smoothing of the streamed cop cars: last two packets per mapping, the car extrapolated every tick */
static float g_rbs_p0[24][3], g_rbs_p1[24][3], g_rbs_q[24][4]; static u32 g_rbs_t0[24], g_rbs_t1[24];
static void rbc_place(u32 car, const float *p, const float *q) {
    u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) return;
    ((frame_set_rot_t)FN_SET_ROT)(f, q);
    ((frame_set_pos_t)FN_SET_POS)(f, p);
    for (int k = 0; k < 3; k++) ((float *)(car + 0x24))[k] = p[k];
    ((frame_update_t)vfn(f, 0x18))(f);
    ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
    ((void(THISCALL *)(u32))0x00422EE0u)(car);
}
static void rbc_smooth(u32 now) {
    if (g_role != 1) return;
    for (int i = 0; i < 24; i++) {
        if (!g_rbm_h[i] || !g_rbs_t1[i] || now - g_rbs_t1[i] > 300) continue;
        u32 car = g_rbm_car[i]; if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) { g_rbs_t1[i] = 0; continue; }
        u32 f = rdf(car + 0x68); if (!okp(f, 0x130) || !(rdf(f + 0xAC) & 1)) continue;
        u32 dtp = g_rbs_t1[i] - g_rbs_t0[i]; if (!g_rbs_t0[i] || dtp < 10 || dtp > 400) continue;
        u32 dt = now - g_rbs_t1[i]; if (dt > 150) dt = 150;
        float k = (float)dt / (float)dtp, p[3];
        for (int j = 0; j < 3; j++) p[j] = g_rbs_p1[i][j] + (g_rbs_p1[i][j] - g_rbs_p0[i][j]) * k;
        float *w = (float *)(f + 0x40), dx = w[0] - p[0], dz = w[2] - p[2];
        if (dx * dx + dz * dz < 0.0004f) continue;
        rbc_place(car, p, g_rbs_q[i]);
    }
}
static int rbc_mapped(u32 car) { for (int i = 0; i < 24; i++) if (g_rbm_h[i] && g_rbm_car[i] == car) return 1; return 0; }
static void rbc_recv(void *buf, int len) {
    pkt_rbc *pk = (pkt_rbc *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_rbc) || pk->epoch != g_host_epoch) return;
    g_rbc_rx = GetTickCount() | 1;
    { static u32 lm, le; u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0; static u32 lgen; if (m0 != lm || pk->epoch != le || lgen != g_scene_gen) { lm = m0; lgen = g_scene_gen; le = pk->epoch; for (int i = 0; i < 24; i++) g_rbm_h[i] = 0; } }   /* 0.152 */
    u32 b = rdf(0x0063D2BCu), e = rdf(0x0063D2C0u);
    if (!b || e < b || (e - b) / 4 > 4096) return;
    int mi = -1; for (int i = 0; i < 24; i++) if (g_rbm_h[i] == pk->id) { mi = i; break; }
    u32 car = 0, same = 0, alt = 0;
    if (mi >= 0) {
        u32 c = g_rbm_car[mi];
        int ok = 0; for (u32 a = b; a < e; a += 4) if (rdf(a) == c) { ok = 1; break; }
        if (ok && okp(c, 0x2200) && rdf(c) == 0x00623618u && okp(rdf(c + 0x68), 0x130)) car = c; else { g_rbm_h[mi] = 0; mi = -1; }
    }
    if (!car) {
        for (u32 a = b; a < e; a += 4) {
            u32 c = rdf(a); if (!okp(c, 0x2200) || rdf(c) != 0x00623618u) continue;
            u32 f = rdf(c + 0x68); if (!okp(f, 0x130)) continue;
            const char *nm = frame_name(f); if (!name_rbc(nm)) continue;
            int mok = str_hash(frame_model(f)) == pk->mhash;
            if (str_hash(nm) == pk->hash) { same = c; if (mok && !rbc_mapped(c)) { car = c; break; } }
            else if (mok && !alt && !rbc_mapped(c) && !(rdf(f + 0xAC) & 1)) alt = c;
        }
        if (!car) car = alt;
        if (!car && same && !rbc_mapped(same)) car = same;
        if (!car) return;
        if (!pk->vis && car != same) return;   /* nothing to hide yet */
        if (pk->vis) {
            int k = 0; for (; k < 24 && g_rbm_h[k]; k++) ;
            if (k < 24) { g_rbm_h[k] = pk->id; g_rbm_car[k] = car; g_rbm_t[k] = GetTickCount() | 1; }
            static u32 nm2; if (nm2++ < 20) { put("RBC: host car -> my "); putsafe(frame_name(rdf(car + 0x68)), 20); put(" model "); putsafe(frame_model(rdf(car + 0x68)), 31); put(car == alt ? " (other name, same model)\r\n" : "\r\n"); }
        }
    }
    u32 f = rdf(car + 0x68);
    u32 was = rdf(f + 0xAC) & 1;
    if (was != (pk->vis & 1)) ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, pk->vis & 1);
    if (pk->vis) {   /* 0.407: kept for rbc_smooth */
        int si = -1; for (int i = 0; i < 24; i++) if (g_rbm_h[i] == pk->id) { si = i; break; }
        if (si >= 0) g_rbm_t[si] = GetTickCount() | 1;
        if (si >= 0) { u32 nw = GetTickCount();
            if (g_rbs_t1[si] && nw - g_rbs_t1[si] < 400 && was) { for (int j = 0; j < 3; j++) g_rbs_p0[si][j] = g_rbs_p1[si][j]; g_rbs_t0[si] = g_rbs_t1[si]; } else g_rbs_t0[si] = 0;
            for (int j = 0; j < 3; j++) g_rbs_p1[si][j] = pk->p[j]; for (int j = 0; j < 4; j++) g_rbs_q[si][j] = pk->q[j]; g_rbs_t1[si] = nw | 1; }
    }
    if (pk->vis) {
        float *w = (float *)(f + 0x40), dx = w[0] - pk->p[0], dz = w[2] - pk->p[2];
        if (dx * dx + dz * dz > 0.04f || !was) {
            ((frame_set_rot_t)FN_SET_ROT)(f, pk->q);
            ((frame_set_pos_t)FN_SET_POS)(f, pk->p);
            for (int q = 0; q < 3; q++) ((float *)(car + 0x24))[q] = pk->p[q];
            ((frame_update_t)vfn(f, 0x18))(f);
            /* 0.351: and the car's simulation with it, as ACTOR_SETPOS does (tp_me): a pool police car that drives (the cop
               car that stopped the host for speeding) was only a frame moved every 200 ms, its physics kept it elsewhere:
               the client saw the cops but no car */
            ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
            ((void(THISCALL *)(u32))0x00422EE0u)(car);
        }
    } else {
        for (int i = 0; i < 24; i++) if (g_rbm_h[i] == pk->id) g_rbm_h[i] = 0;   /* hidden: free the mapping */
    }
    if (was != (pk->vis & 1)) { static u32 nl; if (nl++ < 20) { put("RBC: "); putsafe(frame_name(f), 20); put(pk->vis ? " shown at " : " hidden at "); putf(pk->p[0]); put(" "); putf(pk->p[2]); put(" under \""); putsafe(frame_name(rdf(f + 0x120)), 24); put("\"\r\n"); } }
}
/* 0.137 diagnostic: the police manager (mission+0x2DA0) keeps a list of watched actors at +0x40 (entries: [0] actor,
   +0x9 flags (bit 8 set by 0x49D0B0 e.g. after a car theft), +0xC timer, +0x50 byte, +0x70 vector). Dump every change
   of an entry's first 0x80 bytes, both sides: how a crime is stored and whether the client's Tommy is watched on the host. */
static void pol_dump(u32 now) {
    static u32 last, sig[64], nlog;
    if (now - last < 250 || nlog > 600) return;
    last = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) return;
    u32 pm = m + 0x2DA0, b = rdf(pm + 0x40), e = rdf(pm + 0x44);
    if (!b || e < b || (e - b) / 4 > 64) return;
    for (u32 i = 0; i < (e - b) / 4; i++) {
        u32 en = rdf(b + i * 4); if (!okp(en, 0x80)) continue;
        u32 h = 2166136261u; for (u32 o = 0; o < 0x80; o += 4) { if (o == 0x34 || o == 0x38) continue; h = (h ^ rdf(en + o)) * 16777619u; }
        if (h == sig[i]) continue;
        sig[i] = h; nlog++;
        u32 a = rdf(en), f = okp(a, 0x70) ? rdf(a + 0x68) : 0;
        put("POLMGR #"); putn(i); put(" of "); putn((e - b) / 4); put(" actor "); putx(a); put(" \""); putsafe(frame_name(f), 20); put("\" type "); putn(okp(a, 0x14) ? rdf(a + 0x10) : 0);
        put(" t="); putn(now - g_t0); put(" :");
        for (u32 o = 4; o < 0x80; o += 4) { put(" "); putx(rdf(en + o)); }
        u32 vb = rdf(en + 0x74), ve = rdf(en + 0x78); put(" | v70 n="); putn(vb && ve >= vb ? (ve - vb) / 4 : 0);
        if (vb && ve > vb && (ve - vb) / 4 < 16) for (u32 q = vb; q < ve; q += 4) { put(" "); putx(rdf(q)); }
        put("\r\n");
    }
}
/* 0.138: the client's crimes for the host's police. 0.137 log: the police manager watches one actor, the player (an
   entry made by 0x49C7E0(manager, actor), ret 4, the police script's command); a crime shows as entry +0x8 = 1 and
   +0x3C = level, the cops chasing it in the +0x70 vector. Host: the client's Tommy (proxy) is registered the same way.
   Client: its own police still notices its crimes: its player's entry (+0x8, +0xA, +0xC, +0x28, +0x3C, +0x3E, +0x50,
   +0x51; no pointers / positions) goes to the host ("MCR1"), written into the proxy's entry. */
/* 0.147: the police see a drawn weapon in their own update (0x49AACA: actor+0x4A0 in 5..15 -> entry flag 1, level 2);
   the proxy holds no weapon on the host. The client sends the weapon in its hand; for the proxy that value is used. */
volatile u32 g_cxw_proxy, g_cxw_t; volatile u16 g_cxw_wpn;
__attribute__((naked)) static void cxw_stub(void) {
    __asm__ volatile("movw 0x20(%ecx), %ax\n\t" "pushl %ecx\n\t" "subl $0x480, %ecx\n\t" "cmpl _g_cxw_proxy, %ecx\n\t" "popl %ecx\n\t"
        "jne 1f\n\t" "cmpw $0, _g_cxw_wpn\n\t" "je 1f\n\t" "movw _g_cxw_wpn, %ax\n\t" "1:\n\t" "cmpl $5, %eax\n\t" "pushl $0x0049AAD1\n\t" "ret\n\t");
}
static void install_cxw_hook(void) {
    static const u8 pr[7] = { 0x66, 0x8B, 0x41, 0x20, 0x83, 0xF8, 0x05 };
    const u8 *q = (const u8 *)0x0049AACAu; int ok = 1; for (int k = 0; k < 7; k++) if (q[k] != pr[k]) ok = 0;
    put("CX: weapon check 0x49aaca"); put(ok && detour(0x0049AACAu, 7, (void *)cxw_stub) ? " hooked\r\n" : " NOT hooked (bytes)\r\n");
}
/* 0.148: the cop's arrest action (state code ~0x517180, cop = esi, action = edi, target = [edi+0x58], [edi+0x44] 0 = arrest,
   1 = fine) plays "PolicajtZatykany.I3D" / "PolicajtPokutovany.I3D" on the target (0x585E80), switches the camera to the
   arrest view (0x5F3A70(cam, cop, target), 0x5171A8) and for an arrest starts the 12 s game-over countdown 0x53CBE0 on
   0x646D10 (0x51725B). With the proxy as target the host's camera froze and the host got the game over. Host: for the
   proxy both are skipped and "MAR1" {kind, cop name} goes to the client, which runs the same on its own player. */
typedef struct { u32 magic, epoch, kind; char cop[32]; } pkt_ar;
static u32 g_ar_go_t;
static void arrested(u32 caller);
void __attribute__((cdecl)) ar_host(u32 cop, u32 act) {
    if (g_sock == 0xFFFFFFFFu) return;
    pkt_ar pk; pk.magic = AR_MAGIC; pk.epoch = g_epoch; pk.kind = rdf(act + 0x44);
    for (int i = 0; i < 32; i++) pk.cop[i] = 0;
    if (okp(cop, 0x70) && okp(rdf(cop + 0x68), 0x130)) { const char *n = drv_orig_name(cop, frame_name(rdf(cop + 0x68))); for (int i = 0; i < 31 && n[i]; i++) pk.cop[i] = n[i]; }
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    put("ARREST: my cop \""); put(pk.cop); put(pk.kind ? "\" fines" : "\" arrests"); put(" the client -> sent; my camera and game over skipped\r\n");
}
__attribute__((naked)) static void ar_stub1(void) {   /* at 0x5171A8 (10 bytes) */
    __asm__ volatile("movl 0x58(%edi), %eax\n\t" "cmpl _g_cxw_proxy, %eax\n\t" "jne 1f\n\t" "testl %eax, %eax\n\t" "je 1f\n\t"
        "pushal\n\t" "pushl %edi\n\t" "pushl %esi\n\t" "call _ar_host\n\t" "addl $8, %esp\n\t" "popal\n\t" "pushl $0x005171C6\n\t" "ret\n\t"
        "1:\n\t" "movl 0x58(%edi), %ecx\n\t" "pushl %ecx\n\t" "movl 0x0063788C, %ecx\n\t" "pushl $0x005171B2\n\t" "ret\n\t");
}
__attribute__((naked)) static void ar_stub2(void) {   /* at 0x51725B (10 bytes) */
    __asm__ volatile("movl 0x58(%edi), %eax\n\t" "cmpl _g_cxw_proxy, %eax\n\t" "jne 1f\n\t" "testl %eax, %eax\n\t" "jne 2f\n\t"
        "1:\n\t" "movl $0x00646D10, %ecx\n\t" "movl $0x0053CBE0, %eax\n\t" "call *%eax\n\t" "2:\n\t" "pushl $0x00517265\n\t" "ret\n\t");
}
static void install_ar_hooks(void) {
    static const u8 p1[10] = { 0x8B, 0x4F, 0x58, 0x51, 0x8B, 0x0D, 0x8C, 0x78, 0x63, 0x00 }, p2[10] = { 0xB9, 0x10, 0x6D, 0x64, 0x00, 0xE8, 0x7B, 0x59, 0x02, 0x00 };
    int ok1 = 1, ok2 = 1; for (int k = 0; k < 10; k++) { if (((u8 *)0x005171A8u)[k] != p1[k]) ok1 = 0; if (((u8 *)0x0051725Bu)[k] != p2[k]) ok2 = 0; }
    if (g_role != 0) { put("ARREST hooks: client, not needed\r\n"); return; }
    if (ok1 && ok2) { detour(0x005171A8u, 10, (void *)ar_stub1); detour(0x0051725Bu, 10, (void *)ar_stub2); put("ARREST hooks: installed\r\n"); }
    else put("ARREST hooks: NOT installed (bytes)\r\n");
}
static void ar_recv(void *buf, int len) {
    pkt_ar *pk = (pkt_ar *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_ar) || pk->epoch != g_host_epoch) return;
    pk->cop[31] = 0;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!okp(me, 0x700)) return;
    u32 cop = 0, h = str_hash(pk->cop);
    for (int i = 0; i < DRVN && !cop; i++) { u32 a = g_drv_act[i]; if (a && !IsBadReadPtr((void *)a, 0x700) && rdf(a) == g_drv_vt[i] && okp(rdf(a + 0x68), 0x130) && str_hash(frame_name(rdf(a + 0x68))) == h) cop = a; }
    put("ARREST: the host's cop \""); put(pk->cop); put(pk->kind ? "\" fines me" : "\" arrests me"); put(cop ? " (my cop found)\r\n" : " (my cop NOT found, no camera)\r\n");
    if (pk->kind == 0) ((void(__attribute__((fastcall)) *)(u32))0x00585C60u)(me);
    ((u32(THISCALL *)(u32, const char *, u32, u32))0x00585E80u)(me, pk->kind ? "PolicajtPokutovany.I3D" : "PolicajtZatykany.I3D", 1, 1);
    if (cop) {
        u32 x = ((u32(THISCALL *)(u32))0x0047AE50u)(g); u32 cam = x ? ((u32(THISCALL *)(u32))0x0047B510u)(x) : 0;
        if (cam) ((void(THISCALL *)(u32, u32, u32))0x005F3A70u)(cam, cop, me);
    }
    /* 0.149: no 0x53CBE0 here: its countdown opens the game-over menu (Retry) on the client. After the anim: as arrested() */
    if (pk->kind == 0) g_ar_go_t = GetTickCount() + 7000;
}
/* 0.150: the red crime text on the left: in the cop dispatch 0x49F980 the game shows text 0x866 + entry+0x64 (reason;
   0x89A in one case) at 0x49FF0E and 0x898 at 0x49FFD9 via 0x5F9DE0(0x6BF980, id, 0xFFFF0000), only when the entry's
   actor is the player. Host: for the proxy the id goes to the client ("MTX1"), which shows it the same way. */
/* 0.155: cutscenes together. Playback is script driven (RECLOAD 44 / RECLOADFULL 45 start it, RECWAITFOREND 46 waits on
   the recorder 0x647900: playing = 0x59E2D0). The skip key (Space / Enter, 0x5BE9C9) calls 0x59E2A0(0x647900) at 0x5BE9E1.
   - Start: a script reaching RECLOAD/RECLOADFULL waits (WAIT path, ip not advanced) until the other player is also at it
     or already in a cutscene; the host gives up after 60 s and goes on alone; a client whose host is already playing
     (not in a cutscene) goes on and skips its cutscene at once (it joined late).
   - Skip: a press only marks "wants to skip"; the cutscene is skipped once the other player also wants to, or is not in
     a cutscene, or has sent nothing for 1 s. Both sides send their state every 250 ms. */
/* ---- 0.214: co-op HUD ----
   HUD object 0x6BF980. Bottom-left health boxes: +0x40A4 flags (0x08000000 = my box, 0x10000000 << slot = friend slot
   0..3), +0x424C + slot*4 box type (texture row of 1int.tga, &7; 0 = my red one), +0x425C + slot*4 the number shown.
   The script op that links a friend (0x471B70) sets exactly these three, and the hit code only refreshes a slot that
   some actor holds in +0x6D8: so a slot nobody's actor holds stays ours.
   The whole HUD is drawn by 0x5FB060 (fastcall, ecx = HUD) from 0x5BD8E8; text: 0x603880 thiscall(HUD, text, x, y, box
   width, height, ARGB, flags (2 = centre in the box), font, 0) ret 0x24. Driver [0x647EE0]: vtbl+0x0C SetTexture(tex),
   vtbl+0x58 Draw(type (3 = triangles, 2 = line strip), count, verts (x,y,z,rhw,ARGB,spec,u,v), 1).
   Camera: [[0x63788C]+0x10]+0x17C, an I3D frame (world matrix rows at +0x10/+0x20/+0x30, position +0x40), +0x140 fov
   (the x scale is cot(fov/2), the y scale cot(fov/2) * [+0x158]).
   Map (TAB): drawn when flags & 0x2000 and HUD+0x46EC; u = x * 0.00022986 + 0.734642, v = z * -0.00050728 + 0.470246,
   a 0.4 x 0.55 window around my own spot, on screen over 0.1..0.9 x 0.13..0.87 of the HUD rect [0x6C4500..0x6C44F8] x
   [0x6C4504..0x6C44FC]; my arrow is yellow (0xFFFFFF3F). */
static char g_peer_name[24];
static u32 g_peer_hp, g_peer_hp_t;
static u32 g_hb_slot = 0xFFFFFFFFu, g_hb_type_w, g_hb_hp_w, g_hb_calib = 1, g_hb_calib_t, g_hud_logged;
#define HUD_OBJ 0x006BF980u
static u32 hud_my_hp(void) {   /* 0xC1000000 | alive << 16 | the number my own box shows */
    u32 g = rd(0x0063788Cu), m = g ? rd(g + 0x24) : 0, p = m ? rd(m + 0xE4) : 0;
    if (!p || IsBadReadPtr((void *)p, 0x660)) return 0;
    float mx = *(float *)(p + 0x604);
    if (!(mx > 0.0f)) return 0;
    int v = x87_trunc(*(float *)(p + 0x644) / mx * 100.0f);
    int alive = *(char *)(p + 0x5D) != 0;
    if (alive && v < 1) v = 1;
    if (v < 0) v = 0;
    if (v > 999) v = 999;
    return 0xC1000000u | (alive ? 0x10000u : 0) | (u32)v;
}
static void hud_box_tick(u32 now) {
    u32 *flags = (u32 *)(HUD_OBJ + 0x40A4);
    int *types = (int *)(HUD_OBJ + 0x424C), *hps = (int *)(HUD_OBJ + 0x425C);
    int want = g_role >= 0 && g_puppet && g_peer_hp_t && now - g_peer_hp_t < 3000 && player_pos() && !g_dark && !g_reload_t;
    u32 s = g_hb_slot;
    if (s < 4) {
        u32 bit = 0x10000000u << s;
        if (types[s] != (int)g_hb_type_w || hps[s] != (int)g_hb_hp_w) {   /* someone else wrote the slot (a mission friend) or the HUD was reset */
            put("HUD: friend box slot "); putn(s); put((*flags & bit) ? " taken by the mission, moving\r\n" : " reset\r\n");
            g_hb_slot = 0xFFFFFFFFu; s = 0xFFFFFFFFu;
        } else if (!want) {
            *flags &= ~bit; g_hb_slot = 0xFFFFFFFFu;
            put("HUD: friend box slot "); putn(s); put(" hidden\r\n");
            return;
        }
    }
    if (!want) return;
    if (s >= 4) {
        for (int k = 3; k >= 0; k--) if (!(*flags & (0x10000000u << k))) { s = (u32)k; break; }
        if (s >= 4) return;   /* all four in use by the mission */
        g_hb_slot = s; if (!g_hb_calib_t) g_hb_calib_t = now;
        put("HUD: friend box for the other player in slot "); putn(s); put("\r\n");
    }
    u32 type, hp;
    if (g_hb_calib) {   /* 0.214 test: cycle the box rows, the number tells which: 10 = row 0 ... 80 = row 7 */
        type = ((now - g_hb_calib_t) / 2500u) % 8u; hp = (type + 1) * 10;
        static u32 last_type = 99; if (type != last_type) { last_type = type; put("HUD: box row "); putn(type); put(" (shows "); putn(hp); put(")\r\n"); }
    } else {
        type = 2; hp = g_peer_hp & 0xFFFFu;
    }
    types[s] = (int)type; hps[s] = (int)hp; g_hb_type_w = type; g_hb_hp_w = hp;
    *flags |= 0x10000000u << s;
}
static float x87_tan(float x) { float r; __asm__("fptan\n\tfstp %%st(0)" : "=t"(r) : "0"(x)); return r; }
typedef struct { float x, y, z, rhw; u32 c, spec; float u, v; } hud_vtx;
static void hud_text_at(const char *t, float cx, float y, float w, float h, u32 argb) {
    ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, cx - w * 0.5f, y, w, h, argb, 2, 3, 0);
}
/* 0.325: left-aligned text with a dark shadow 1 px down-right. 0x603880(text, x, y, w, h, argb, flags, font, ?):
   flags & 6 == 0 -> starts at x (0.327: 0.325 used 4 = right-aligned to x + w, the chat stood in the middle);
   2 -> centred in x..x+w; 4 -> right-aligned. */
static void hud_text_at_l(const char *t, float x, float y, float w, float h, u32 argb) {
    ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, x + 1.0f, y + 1.0f, w, h, 0xC0000000u, 0, 1, 0);
    ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, x, y, w, h, argb, 0, 1, 0);
}

/* ---- 0.325: chat (T) ----
   T opens a line at the left middle of the screen; Enter sends it to the other player, Esc closes. Typing: the game
   window's WM_CHAR (the game runs TranslateMessage), the window procedure is subclassed for it. While the chat is open
   (and 0.4 s after) the game gets no keyboard / mouse: IDirectInputDevice8::GetDeviceState / GetDeviceData (slots 9 /
   10 of the vtable all dinput8 devices share, taken from a device of our own) hand back empty input. Drawn with the
   game's text function (0x603880) from the HUD hook. */
#define CHAT_LINES 8
#define CHAT_LEN 100
typedef struct { u32 magic, seq; char name[24]; char text[CHAT_LEN]; } pkt_cht;
static struct { char t[CHAT_LEN + 32]; u32 col, at; } g_chat[CHAT_LINES];
static u32 g_chat_n;
static volatile u32 g_chat_open, g_chat_close_t;
static char g_chat_in[CHAT_LEN]; static u32 g_chat_inlen;
static void *g_chat_oldproc;
static u32 g_di_gds, g_di_gdd;
static int chat_busy(void) { return g_chat_open || (g_chat_close_t && GetTickCount() - g_chat_close_t < 400); }
static void chat_add(const char *a, const char *b, u32 col) {
    u32 k = g_chat_n++ % CHAT_LINES, j = 0;
    for (; a && *a && j < CHAT_LEN + 30; a++) g_chat[k].t[j++] = *a;
    for (; b && *b && j < CHAT_LEN + 30; b++) g_chat[k].t[j++] = *b;
    g_chat[k].t[j] = 0; g_chat[k].col = col; g_chat[k].at = GetTickCount() | 1;
}
static void chat_recv(void *buf, int len) {
    pkt_cht *pk = (pkt_cht *)buf; static u32 last_seq;
    if (len != (int)sizeof(pkt_cht) || pk->seq == last_seq) return;
    last_seq = pk->seq;
    pk->name[23] = 0; pk->text[CHAT_LEN - 1] = 0;
    char nm[32]; int j = 0; for (; j < 23 && pk->name[j]; j++) nm[j] = pk->name[j];
    if (!j) { const char *d = "Player"; for (; d[j]; j++) nm[j] = d[j]; }
    nm[j++] = ':'; nm[j++] = ' '; nm[j] = 0;
    chat_add(nm, pk->text, 0xFFF0D060u);
    put("CHAT rx: "); putsafe(nm, 30); putsafe(pk->text, CHAT_LEN); put("\r\n");
}
static void chat_send(void) {
    if (!g_chat_inlen) return;
    static u32 seq; static pkt_cht pk;
    pk.magic = CHT_MAGIC; pk.seq = (GetTickCount() & 0xFFFF0000u) | (++seq & 0xFFFF);
    for (int k = 0; k < 24; k++) pk.name[k] = 0;
    for (int k = 0; k < 23 && g_lb_name[k]; k++) pk.name[k] = g_lb_name[k];
    for (int k = 0; k < CHAT_LEN; k++) pk.text[k] = 0;
    for (u32 k = 0; k < g_chat_inlen && k < CHAT_LEN - 1; k++) pk.text[k] = g_chat_in[k];
    if (g_sock != 0xFFFFFFFFu) for (int i = 0; i < 3; i++) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    char nm[32]; int j = 0; for (; j < 23 && pk.name[j]; j++) nm[j] = pk.name[j];
    nm[j++] = ':'; nm[j++] = ' '; nm[j] = 0;
    chat_add(nm, pk.text, 0xFFFFFFFFu);
    put("CHAT tx: "); putsafe(pk.text, CHAT_LEN); put("\r\n");
}
static void chat_close(void) { g_chat_open = 0; g_chat_close_t = GetTickCount() | 1; g_chat_inlen = 0; g_chat_in[0] = 0; }
static int chat_can_open(void) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    return g_role >= 0 && m && me && !g_dark && !g_reload_t && !g_menu_open && !cs_playing();
}
static long WINAPI chat_proc(HANDLE h, u32 msg, u32 wp, long lp) {
    if (msg == 0x102 /* WM_CHAR */ && 0) {
        if (g_chat_open) {
            u8 c = (u8)wp;
            if (c == 13) { chat_send(); chat_close(); }
            else if (c == 27) chat_close();
            else if (c == 8) { if (g_chat_inlen) g_chat_in[--g_chat_inlen] = 0; }
            else if (c >= 32 && c != 127 && g_chat_inlen < CHAT_LEN - 2) {
                /* Turkish letters the game's font may not have (cp1254) -> plain ones */
                if (c == 0xFE) c = 's'; else if (c == 0xDE) c = 'S'; else if (c == 0xF0) c = 'g'; else if (c == 0xD0) c = 'G';
                else if (c == 0xFD) c = 'i'; else if (c == 0xDD) c = 'I';
                g_chat_in[g_chat_inlen++] = (char)c; g_chat_in[g_chat_inlen] = 0;
            }
            return 0;
        }
        if ((wp == 't' || wp == 'T') && !chat_busy() && chat_can_open()) {
            g_chat_open = 1; g_chat_inlen = 0; g_chat_in[0] = 0;
            return 0;
        }
    }
    if (chat_busy() && (msg == 0x100 || msg == 0x101 || msg == 0x102 || msg == 0x104 || msg == 0x105)) return 0;   /* keys: not to the game */
    return CallWindowProcA(g_chat_oldproc, h, msg, wp, lp);
}
static u32 WINAPI di_gds(u32 self, u32 cb, void *data) {
    u32 r = ((u32(WINAPI *)(u32, u32, void *))g_di_gds)(self, cb, data);
    if (chat_busy() && data && cb <= 4096) { u8 *d = (u8 *)data; for (u32 k = 0; k < cb; k++) d[k] = 0; }
    return r;
}
static u32 WINAPI di_gdd(u32 self, u32 cbo, void *rg, u32 *inout, u32 fl) {
    u32 r = ((u32(WINAPI *)(u32, u32, void *, u32 *, u32))g_di_gdd)(self, cbo, rg, inout, fl);
    if (chat_busy() && inout) *inout = 0;
    return r;
}
static void chat_di_hook(void) {
    static int done; if (done) return; done = 1;
    HANDLE dm = GetModuleHandleA("dinput8.dll"); if (!dm) dm = LoadLibraryA("dinput8.dll");
    void *cr = dm ? GetProcAddress(dm, "DirectInput8Create") : 0;
    if (!cr) { put("CHAT: no DirectInput8Create, the game keeps its input while typing\r\n"); return; }
    static const u32 iid_di8a[4] = { 0xBF798030u, 0x4DA2483Au, 0x645D99AAu, 0x009736EDu };
    static const u32 guid_kb[4] = { 0x6F1D2B61u, 0x11CFD5A0u, 0x4544C7BFu, 0x00005453u };
    u32 di = 0, dev = 0;
    u32 hr = ((u32(WINAPI *)(HANDLE, u32, const void *, u32 *, void *))cr)(GetModuleHandleA(0), 0x0800, iid_di8a, &di, 0);
    if (hr || !di) { put("CHAT: DirectInput8Create failed "); putx(hr); put("\r\n"); return; }
    hr = ((u32(WINAPI *)(u32, const void *, u32 *, void *))vfn(di, 0x0C))(di, guid_kb, &dev, 0);
    if (hr || !dev) { put("CHAT: CreateDevice failed "); putx(hr); put("\r\n"); ((u32(WINAPI *)(u32))vfn(di, 8))(di); return; }
    u32 *vt = (u32 *)rdf(dev), old;
    if (vt && VirtualProtect(vt + 9, 8, 0x40, &old)) {
        g_di_gds = vt[9]; g_di_gdd = vt[10];
        vt[9] = (u32)di_gds; vt[10] = (u32)di_gdd;
        VirtualProtect(vt + 9, 8, old, &old);
        put("CHAT: input hook on the dinput8 device vtable "); putx((u32)vt); put("\r\n");
    }
    ((u32(WINAPI *)(u32))vfn(dev, 8))(dev);
    ((u32(WINAPI *)(u32))vfn(di, 8))(di);
}
/* 0.326: 0.325 waited for WM_CHAR 't' from the game window: nothing came (the log: hooks in, never opened). Now the keys
   are read here (game thread, every frame): T opens, the typed keys become letters with ToAscii (the keyboard layout
   and Shift / Caps / AltGr state of this thread). */
static void chat_char(u8 c) {
    if (c == 13) { chat_send(); chat_close(); return; }
    if (c == 27) { chat_close(); return; }
    if (c == 8) { if (g_chat_inlen) g_chat_in[--g_chat_inlen] = 0; return; }
    if (c < 32 || c == 127 || g_chat_inlen >= CHAT_LEN - 2) return;
    if (c == 0xFE) c = 's'; else if (c == 0xDE) c = 'S'; else if (c == 0xF0) c = 'g'; else if (c == 0xD0) c = 'G';
    else if (c == 0xFD) c = 'i'; else if (c == 0xDD) c = 'I';
    g_chat_in[g_chat_inlen++] = (char)c; g_chat_in[g_chat_inlen] = 0;
}
static void chat_keys(u32 now) {
    static u8 down[256]; static u32 rep_t, rep_vk, last;
    if (now - last < 10) return;   /* tick() runs for every script command */
    last = now;
    int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd;
    if (!fg) { for (int i = 0; i < 256; i++) down[i] = 0; return; }
    if (!g_chat_open) {
        int t = (GetAsyncKeyState('T') & 0x8000) ? 1 : 0;
        if (t && !down['T']) {
            if (!chat_busy() && chat_can_open()) {
                g_chat_open = 1; g_chat_inlen = 0; g_chat_in[0] = 0;
                for (int i = 0; i < 256; i++) down[i] = (GetAsyncKeyState(i) & 0x8000) ? 1 : 0;
                put("CHAT: opened\r\n");
                return;
            }
            static u32 nl; if (nl++ < 10) { put("CHAT: T, not now (menu "); putn(g_menu_open); put(", dark "); putn(g_dark); put(", reload "); putn(g_reload_t ? 1 : 0); put(", cutscene "); putn(cs_playing() ? 1 : 0); put(")\r\n"); }
        }
        down['T'] = (u8)t;
        return;
    }
    u8 ks[256];
    for (int i = 0; i < 256; i++) ks[i] = 0;
    int sh = (GetKeyState(0x10) & 0x8000) != 0, ct = (GetKeyState(0x11) & 0x8000) != 0, al = (GetKeyState(0x12) & 0x8000) != 0;
    if (sh) { ks[0x10] = 0x80; ks[0xA0] = 0x80; }
    if (ct) { ks[0x11] = 0x80; ks[0xA2] = 0x80; }
    if (al) { ks[0x12] = 0x80; ks[0xA5] = 0x80; }
    if (GetKeyState(0x14) & 1) ks[0x14] = 1;
    for (int vk = 8; vk < 0xFF && g_chat_open; vk++) {
        if (vk == 0x10 || vk == 0x11 || vk == 0x12 || (vk >= 0xA0 && vk <= 0xA5) || vk == 0x14 || vk == 0x5B || vk == 0x5C) continue;
        int d = (GetAsyncKeyState(vk) & 0x8000) ? 1 : 0;
        int press = d && !down[vk];
        if (d && down[vk] && vk == rep_vk && now - rep_t > 450) { press = 1; rep_t = now - 400; }   /* held: repeat */
        down[vk] = (u8)d;
        if (!press) continue;
        if (!(d && vk == rep_vk)) { rep_vk = vk; rep_t = now; }
        if (vk == 0x0D) { chat_char(13); continue; }
        if (vk == 0x1B) { chat_char(27); continue; }
        if (vk == 0x08) { chat_char(8); continue; }
        u16 out = 0; ks[vk] = 0x80;
        int n = ToAscii((u32)vk, MapVirtualKeyA((u32)vk, 0), ks, &out, 0);
        ks[vk] = 0;
        if (n == 1) chat_char((u8)(out & 0xFF));
    }
}
static void chat_tick(u32 now) {
    chat_keys(now);
    if (!g_chat_oldproc && g_game_hwnd) {
        g_chat_oldproc = (void *)SetWindowLongA(g_game_hwnd, -4 /* GWL_WNDPROC */, (long)chat_proc);
        put(g_chat_oldproc ? "CHAT: T opens the chat\r\n" : "CHAT: window hook FAILED\r\n");
        chat_di_hook();
    }
    if (g_chat_open && !chat_can_open()) chat_close();
}
static void chat_draw(void) {
    if (g_role < 0) return;
    u32 now = GetTickCount();
    float sx = *(float *)(HUD_OBJ + 0x40C0), sy = *(float *)(HUD_OBJ + 0x40C4);
    float ox = *(float *)0x006C4500u, oy = *(float *)0x006C4504u, rw = *(float *)0x006C44F8u, rh = *(float *)0x006C44FCu;
    if (!(sx > 0.1f && sx < 20.0f && sy > 0.1f && sy < 20.0f && rw > 100.0f && rh > 100.0f)) return;
    float x = ox + 16.0f * sx, y = oy + rh * 0.40f, lh = 16.0f * sy, w = 520.0f * sx;
    int open = g_chat_open != 0;
    if (open) {
        hud_text_at_l("Press F6 to see the co-op commands", x, y, w, lh, 0xFFA0A0A0u); y += lh * 1.2f;
    }
    u32 first = g_chat_n > CHAT_LINES ? g_chat_n - CHAT_LINES : 0;
    if (!open && g_chat_n > first + 5) first = g_chat_n - 5;
    for (u32 i = first; i < g_chat_n; i++) {
        u32 k = i % CHAT_LINES;
        u32 age = now - g_chat[k].at;
        if (!open && age > 12000) continue;
        hud_text_at_l(g_chat[k].t, x, y, w, lh, g_chat[k].col); y += lh;
    }
    if (open) {
        char b[CHAT_LEN + 8]; int j = 0; const char *pre = "Say: ";
        for (; pre[j]; j++) b[j] = pre[j];
        for (u32 k = 0; k < g_chat_inlen; k++) b[j++] = g_chat_in[k];
        if ((now / 400) & 1) b[j++] = '_';
        b[j] = 0;
        hud_text_at_l(b, x, y + lh * 0.3f, w, lh, 0xFFFFFFFFu);
    }
}
static void hud_arrow(float cx, float cy, float fx, float fz, float sy, u32 argb) {
    float n = x87_sqrt(fx * fx + fz * fz);
    if (n < 0.001f) { fx = 0; fz = 1; } else { fx /= n; fz /= n; }
    float s8 = sy * 8.0f, s5 = sy * 5.0f, a = s8 * fx, b = -fz * s8, f2 = fz * s5, f1 = fx * s5;
    hud_vtx v[4];
    float px[3] = { cx + f2 - a, cx - f2 - a, cx + a + a }, py[3] = { cy + f1 - b, cy - f1 - b, cy + b + b };
    for (int k = 0; k < 4; k++) { int j = k % 3; v[k].x = px[j]; v[k].y = py[j]; v[k].z = 0; v[k].rhw = 1.0f; v[k].c = argb; v[k].spec = 0; v[k].u = 0; v[k].v = 0; }
    u32 drv = rd(0x00647EE0u);
    if (!drv) return;
    ((void(__stdcall *)(u32, u32))vfn(drv, 0x0C))(drv, 0);
    ((void(__stdcall *)(u32, u32, u32, void *, u32))vfn(drv, 0x58))(drv, 3, 1, v, 1);
    for (int k = 0; k < 4; k++) v[k].c = 0xFF000000u;
    ((void(__stdcall *)(u32, u32, u32, void *, u32))vfn(drv, 0x58))(drv, 2, 3, v, 1);
}
/* 0.341 (user): in a cutscene the HUD lines are off; the wait / skip-vote texts go to the empty black bar at the top,
   centred, the game's font with a shadow (drawn from the HUD hook, which also runs in cutscenes: it draws the subtitles).
   Not in the subtitle line: no flicker against the dialogue. */
static void cs_bar_text(void) {
    /* 0.380: also while the screen is faded to black (HUD +0x40A4 bit 0x8000, set by 0x5FA370): the game's HUD lines are not
       drawn then, a "Both players..." wait behind a script's fade was invisible (garage exit, Bill's checkpoint). Centred. */
    int faded = g_role >= 0 && !cs_playing() && g_ovl_sk && (rdf(0x006BF980u + 0x40A4) & 0x8000u);
    if (g_role < 0 || (!cs_playing() && !faded)) return;
    const char *t = (const char *)(g_ovl_sk ? g_ovl_sk : (g_ovl_cs ? g_ovl_text : 0));
    if (!t || !t[0]) return;
    if (faded) {
        float sx = *(float *)(HUD_OBJ + 0x40C0), sy = *(float *)(HUD_OBJ + 0x40C4);
        float ox = *(float *)0x006C4500u, oy = *(float *)0x006C4504u, rw = *(float *)0x006C44F8u, rh = *(float *)0x006C44FCu;
        if (!(sx > 0.1f && sx < 20.0f && sy > 0.1f && sy < 20.0f && rw > 100.0f && rh > 100.0f)) return;
        float w = rw * 0.9f, x = ox + (rw - w) * 0.5f, y = oy + rh * 0.5f, h = 16.0f * sy;
        ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, x + 1.0f, y + 1.0f, w, h, 0xC0000000u, 2, 1, 0);
        ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, x, y, w, h, 0xFFE0E0E0u, 2, 1, 0);
        static u32 nl; if (nl++ < 5) put("HUDTEXT: drawn over the fade\r\n");
        return;
    }
    float sx = *(float *)(HUD_OBJ + 0x40C0), sy = *(float *)(HUD_OBJ + 0x40C4);
    float ox = *(float *)0x006C4500u, oy = *(float *)0x006C4504u, rw = *(float *)0x006C44F8u, rh = *(float *)0x006C44FCu;
    if (!(sx > 0.1f && sx < 20.0f && sy > 0.1f && sy < 20.0f && rw > 100.0f && rh > 100.0f)) return;
    float w = rw * 0.9f, x = ox + (rw - w) * 0.5f, y = oy + rh * 0.035f, h = 16.0f * sy;
    ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, x + 1.0f, y + 1.0f, w, h, 0xC0000000u, 2, 1, 0);
    ((float(THISCALL *)(u32, const char *, float, float, float, float, u32, u32, u32, u32))0x00603880u)(HUD_OBJ, t, x, y, w, h, 0xFFE0E0E0u, 2, 1, 0);
}
void __attribute__((cdecl, used)) hud_draw(void) {
    chat_draw();   /* 0.325 */
    slow_frame_tick();   /* 0.390: once a drawn frame (the tick runs per script command: 0.385's counts were not frames) */
    cs_bar_text();   /* 0.341 */
    if (g_role < 0 || !g_puppet || g_dark || g_reload_t || cs_playing()) return;
    if (IsBadReadPtr((void *)g_puppet, 0x50)) return;
    float sx = *(float *)(HUD_OBJ + 0x40C0), sy = *(float *)(HUD_OBJ + 0x40C4);
    float ox = *(float *)0x006C4500u, oy = *(float *)0x006C4504u, rw = *(float *)0x006C44F8u, rh = *(float *)0x006C44FCu;
    if (!(sx > 0.1f && sx < 20.0f && sy > 0.1f && sy < 20.0f && rw > 100.0f && rh > 100.0f)) return;
    float *pp = (float *)(g_puppet + 0x40), *pf = (float *)(g_puppet + 0x30);
    const char *nm = g_peer_name[0] ? g_peer_name : "Player";
    u32 g = rd(0x0063788Cu), cam = g ? rd(rd(g + 0x10) + 0x17C) : 0;
    if (!cam || IsBadReadPtr((void *)cam, 0x160)) return;
    if (!g_hud_logged) {
        g_hud_logged = 1;
        put("HUD: draw hook live sx="); putf(sx); put(" sy="); putf(sy); put(" rect="); putf(ox); put(","); putf(oy); put(" "); putf(rw); put("x"); putf(rh);
        put(" fov="); putf(*(float *)(cam + 0x140)); put(" asp="); putf(*(float *)(cam + 0x158)); put(" name=\""); putsafe(nm, 23); put("\"\r\n");
    }
    if ((rdf(HUD_OBJ + 0x40A4) & 0x2000u) && *(u8 *)(HUD_OBJ + 0x46EC)) {   /* the TAB map is open: the other player's arrow */
        float mu, mv; u32 m = rd(g + 0x24), fa = m ? rdf(m + 0x58) : 0;
        if (fa && !IsBadReadPtr((void *)fa, 0x40)) { mu = *(float *)(fa + 0x24); mv = *(float *)(fa + 0x2C); }
        else { mu = *(float *)(cam + 0x40); mv = *(float *)(cam + 0x48); }
        mu = mu * 0.00022986f + 0.73464239f; mv = mv * -0.00050728f + 0.47024599f;
        if (mu < 0) mu = 0; if (mu > 1) mu = 1; if (mv < 0) mv = 0; if (mv > 1) mv = 1;
        float u0 = mu - 0.2f, v0 = mv - 0.275f;
        if (u0 < 0) u0 = 0; if (u0 + 0.4f > 1.0f) u0 = 0.6f;
        if (v0 < 0) v0 = 0; if (v0 + 0.55f > 1.0f) v0 = 0.45f;
        float pu = pp[0] * 0.00022986f + 0.73464239f, pv = pp[2] * -0.00050728f + 0.47024599f;
        float wd = rw - ox, hd = rh - oy;
        float cx = wd * 0.5f + ox + 2.0f * (pu - u0 - 0.2f) * wd, cy = oy + hd * 0.5f + (pv - v0 - 0.275f) * hd * 1.3454546f;
        float x0 = ox + wd * 0.1f + 10.0f * sy, x1 = ox + wd * 0.9f - 10.0f * sy, y0 = oy + hd * 0.13f + 10.0f * sy, y1 = oy + hd * 0.87f - 10.0f * sy;
        if (cx < x0) cx = x0; if (cx > x1) cx = x1; if (cy < y0) cy = y0; if (cy > y1) cy = y1;   /* off the map window: pinned to its edge */
        hud_arrow(cx, cy, pf[0], pf[2], sy, 0xFF40E040u);
        hud_text_at(nm, cx, cy - 12.0f * sy, 200.0f * sx, 14.0f * sy, 0xFF40E040u);
        return;
    }
    /* the name over the other player's head */
    float *R = (float *)(cam + 0x10), *U = (float *)(cam + 0x20), *F = (float *)(cam + 0x30), *C = (float *)(cam + 0x40);
    float d[3] = { pp[0] - C[0], pp[1] + 2.1f - C[1], pp[2] - C[2] };
    float lr = x87_sqrt(R[0] * R[0] + R[1] * R[1] + R[2] * R[2]), lu = x87_sqrt(U[0] * U[0] + U[1] * U[1] + U[2] * U[2]), lf = x87_sqrt(F[0] * F[0] + F[1] * F[1] + F[2] * F[2]);
    if (lr < 0.01f || lu < 0.01f || lf < 0.01f) return;
    float cx = (d[0] * R[0] + d[1] * R[1] + d[2] * R[2]) / lr, cy = (d[0] * U[0] + d[1] * U[1] + d[2] * U[2]) / lu, cz = (d[0] * F[0] + d[1] * F[1] + d[2] * F[2]) / lf;
    if (cz < 0.5f || cz > 150.0f) return;
    float fov = *(float *)(cam + 0x140), asp = *(float *)(cam + 0x158);
    if (!(fov > 0.1f && fov < 3.0f)) return;
    if (!(asp > 0.3f && asp < 4.0f)) asp = 1.0f;
    float t = x87_tan(fov * 0.5f);
    if (!(t > 0.01f)) return;
    float xn = cx / (t * cz), yn = cy * asp / (t * cz);
    if (xn < -1.05f || xn > 1.05f || yn < -1.05f || yn > 1.05f) return;
    float vw = rw + ox, vh = rh + oy;
    float px = vw * 0.5f * (1.0f + xn), py = vh * 0.5f * (1.0f - yn);
    hud_text_at(nm, px, py, 300.0f * sx, 16.0f * sy, 0xF0FFFFFFu);
    if (g_peer_hp_t && GetTickCount() - g_peer_hp_t < 3000) {   /* 0.215: health under the name: >= 75 green, >= 30 yellow, else red */
        u32 hp = g_peer_hp & 0xFFFFu; char b[8]; int n = 0;
        if (hp > 999) hp = 999;
        if (hp >= 100) b[n++] = (char)('0' + hp / 100);
        if (hp >= 10) b[n++] = (char)('0' + hp / 10 % 10);
        b[n++] = (char)('0' + hp % 10); b[n] = 0;
        u32 col = hp >= 75 ? 0xF040E040u : hp >= 30 ? 0xF0FFE030u : 0xF0FF3030u;
        hud_text_at(b, px, py + 15.0f * sy, 100.0f * sx, 14.0f * sy, col);
    }
}
__attribute__((naked)) static void hud_stub(void) {   /* replaces 0x5BD8E8 call 0x5FB060 (ecx = HUD) */
    __asm__ volatile("movl $0x005FB060, %eax\n\t" "call *%eax\n\t" "pushal\n\t" "call _hud_draw\n\t" "popal\n\t" "ret\n\t");
}
static void install_hud_hook(void) {
    u8 *p = (u8 *)0x005BD8E8u;
    if (p[0] == 0xE8 && *(u32 *)(p + 1) == 0x005FB060u - 0x005BD8EDu && p[-5] == 0xB9 && *(u32 *)(p - 4) == HUD_OBJ) {
        call_site(0x005BD8E8u, 5, (void *)hud_stub); put("HUD: draw hook installed\r\n");
    } else put("HUD: draw hook NOT installed (bytes)\r\n");
}
static int cs_playing(void) { return ((u8(THISCALL *)(u32))0x0059E2D0u)(0x00647900u) != 0; }
static void cs_recv(void *buf, int len) {
    if (len != (int)sizeof(pkt_cs)) return;
    pkt_cs *pk = (pkt_cs *)buf;
    if (pk->waiting != g_cs_peer.waiting || pk->playing != g_cs_peer.playing || pk->skipwant != g_cs_peer.skipwant) {
        put("CUTSCENE: other player waiting="); putn(pk->waiting); put(" playing="); putn(pk->playing); put(" wants skip="); putn(pk->skipwant); put("\r\n");
    }
    g_cs_peer = *pk; g_cs_peer_t = GetTickCount();
    if ((pk->pad3 & 0xFF000000u) == 0xC1000000u) { g_peer_hp = pk->pad3 & 0x1FFFFu; g_peer_hp_t = g_cs_peer_t; }   /* 0.214 */
    if (pk->playing || pk->waiting) g_cs_peer_busy_t = g_cs_peer_t;
    if (pk->skipwant) { g_cs_peer_skip_t = g_cs_peer_t; g_cs_peer_skip_id = pk->csid; }   /* 0.255: the vote is for this cutscene */
}
static u32 g_csz_t, g_csz_last, g_csz_dist, g_cs_end_t;   /* 0.218 */
static u32 g_csz_seen, g_csz_show; static float g_csz_anchor[3];   /* 0.230 */
static u32 g_samhint_t, g_samhint_dist;   /* 0.281 */
/* 0.219: a mid-mission scene change waits for both players. 0.218 held RECLOADFULL, but by then the script had already
   faded to black (ZATMYSE 0xEA, first arg 1 = to black), locked the players and the client had replayed it: nobody could
   move, a deadlock (taxi mission, detector_konec: ZATMYSE, traffic off, CAR_BREAKMOTOR, ACTOR_SETPLACEMENT, ...,
   LOADDIFFERENCES, RECLOADFULL). Now the host holds the fade itself (WAIT path, the game runs on) until the client is
   within 10 m: 15 s+ into the mission, 20 s+ after the last cutscene, the client heard from and not in a cutscene, my
   player alive. */
/* 0.229: a checkpoint reached by the client first. DETECTOR_INRANGE (op 0x1D, handler 0x433D10, not seen by the base hook)
   zeroes var[idx] (+0x48 floats, +0x4C count) and adds 1 for each player-like actor of mission+0xEC within r of the
   detector frame ([script-8]+0x40) whose behaviour ANDs with the mask (+0x68). The proxy did not count (client first at
   detector_zbrane: nothing happened). The IF right after it reads the count: here, before that IF runs, the client counts
   when it stands within r (its streamed position), the detector looks for the player (mask bit 1), and the count is short
   of what the host's own Tommy plus the client would give. Then the script goes on as when the host gets there first and
   its fade waits (csz_hold) with the checkpoint text until both are within 10 m. */
static void det_proxy_fix(u8 *script, u32 *instr) {
    u32 *pv = instr - 2;
    if (IsBadReadPtr(pv, 8) || pv[0] != 0x1D || !okp(pv[1], 8)) return;
    u32 now = GetTickCount();
    /* 0.266: both players in range counted 2 (my Tommy + the proxy, behaviour 1 like Tommy), and scripts test "= 1":
       Molotov Party "prijezd k baru" (detector_inrange 0,50 / if flt[0]=1) never fired with the client beside me, so
       no bar autosave, no damage bars on Morello's cars, the mission stood still. The two players count as one player,
       as in the single-player game. */
    {
        u32 idx = rd(pv[1]); float r = *(float *)(pv[1] + 4);
        u32 vars = rd((u32)script + 0x48), nv = rd((u32)script + 0x4C), mask = rd((u32)script + 0x68), fr = rd((u32)script - 8);
        if (idx < nv && okp(vars + idx * 4, 4) && okp(fr + 0x40, 12) && r > 0.0f && r < 1000.0f && (mask & 1u) && g_proxy && okp(g_proxy, 0x70)) {
            float *d = (float *)(fr + 0x40), *v = (float *)(vars + idx * 4);
            float *me = player_pos(); u32 pf = rdf(g_proxy + 0x68);
            int hin = 0, pin = 0;
            if (me) { float a = me[0] - d[0], b = me[1] - d[1], c = me[2] - d[2]; hin = a * a + b * b + c * c < r * r; }
            if (okp(pf, 0x50)) { float *q = (float *)(pf + 0x40); float a = q[0] - d[0], b = q[1] - d[1], c = q[2] - d[2]; pin = a * a + b * b + c * c < r * r; }
            {   /* 0.276: "rescue sam" (mise04-krajina): the game itself counts the proxy (behaviour 1): with the client at
                   Sam and me away the count was 1, my controls were taken 16 m away. Here the proxy does not count. */
                u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; const char *on = of ? frame_name(of) : 0;
                if (on && lstrcmpiA(on, "rescue sam") == 0 && pin && !hin) {   /* 0.281: the "both players" text meanwhile */
                    float *mp = player_pos(); u32 pf2 = rdf(g_proxy + 0x68);
                    g_samhint_t = now;
                    if (mp && okp(pf2, 0x50)) { float *q = (float *)(pf2 + 0x40), ex = q[0] - mp[0], ez = q[2] - mp[2]; g_samhint_dist = (u32)x87_sqrt(ex * ex + ez * ez); }
                }
                if (on && lstrcmpiA(on, "rescue sam") == 0 && pin && !hin && *v >= 1.0f) {
                    *v -= 1.0f;
                    static u32 lg3; if (now - lg3 > 10000) { lg3 = now; put("DETFIX: \"rescue sam\": the client at Sam does not count, only I do\r\n"); }
                    return;
                }
            }
            /* 0.353: mise09-prejimka "Samy" only (wounded Sam in the barn loft, detector_inrange 0,3 -> Paulie comes and the
               camera dialogue starts): only both players there set it off. One of them alone: not counted, and the
               "Both players must be at the checkpoint" text on both sides. */
            u32 sow = rd((u32)script + 0x44), sof = sow ? rd(sow + 0x68) : 0; const char *son = sof ? frame_name(sof) : 0;
            static u32 samy_t;   /* 60 s alone: go on (no punishing an AFK player) */
            int samy = son && lstrcmpiA(son, "Samy") == 0;
            if (samy && hin == pin) samy_t = 0;
            else if (samy && !samy_t) samy_t = now;
            if (son && lstrcmpiA(son, "Samy") == 0 && hin != pin && now - samy_t < 60000) {
                float *mp = player_pos(); u32 pf2 = rdf(g_proxy + 0x68);
                g_samhint_t = now;
                if (mp && okp(pf2, 0x50)) { float *q = (float *)(pf2 + 0x40), ex = q[0] - mp[0], ez = q[2] - mp[2]; g_samhint_dist = (u32)x87_sqrt(ex * ex + ez * ez); }
                if (*v >= 1.0f) *v = 0.0f;
                static u32 lg4; if (now - lg4 > 10000) { lg4 = now; put("DETFIX: \"Samy\": "); put(hin ? "the host" : "the client"); put(" is at Sam alone: waiting for both\r\n"); }
                return;
            }
            if (hin && pin && *v >= 2.0f) {
                *v -= 1.0f;
                static u32 lg2, nl2; if (now - lg2 > 3000 && nl2 < 40) { lg2 = now; nl2++; put("DETFIX: \""); putsafe(frame_name(fr), 31); put("\" both players in range: counted once (var"); putn(idx); put(" -> "); putf(*v); put(")\r\n"); }
                return;
            }
        }
    }
    if (!g_rx || now - g_tb > 3000 || !g_peer_hp_t || now - g_peer_hp_t > 3000 || !(g_peer_hp & 0x10000u)) return;   /* client in play, alive */
    {   /* 0.275: Clark motel, wounded Sam: "rescue sam" takes the player's controls before its fade. Set off by the client
           it locked me 16 m away while the checkpoint waited for me. Here only my own arrival counts (the client walks
           in freely afterwards: its scripts are frozen). */
        u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0;
        const char *on = of ? frame_name(of) : 0;
        if (on && (lstrcmpiA(on, "rescue sam") == 0 || lstrcmpiA(on, "Samy") == 0)) {
            static u32 lg; if (now - lg > 10000) { lg = now; put("DETFIX: \""); put(on); put("\": only the host's arrival counts here (the client is not counted)\r\n"); }
            return;
        }
    }
    if (!g_epoch_t || now - g_epoch_t < 15000) return;   /* 0.234: not right after a (re)start or Retry: the client's old position */
    u32 idx = rd(pv[1]); float r = *(float *)(pv[1] + 4);
    u32 vars = rd((u32)script + 0x48), nv = rd((u32)script + 0x4C), mask = rd((u32)script + 0x68);
    u32 fr = rd((u32)script - 8);
    if (idx >= nv || !okp(vars + idx * 4, 4) || !okp(fr + 0x40, 12) || !(r > 0.0f && r < 1000.0f)) return;
    float *d = (float *)(fr + 0x40), *v = (float *)(vars + idx * 4);
    float x = g_rpos[0] - d[0], y = g_rpos[1] - d[1], z = g_rpos[2] - d[2];
    float cd2 = x * x + y * y + z * z;
    if (cd2 >= r * r) return;
    static u32 lg, nlog;
    if (!(mask & 1u)) {
        if (now - lg > 3000 && nlog < 40) { lg = now; nlog++; put("DETFIX: client in range of \""); putsafe(frame_name(fr), 31); put("\" but its mask "); putx(mask); put(" does not take the player\r\n"); }
        return;
    }
    float *me = player_pos(); int hin = 0;
    if (me) { float a = me[0] - d[0], b = me[1] - d[1], c = me[2] - d[2]; hin = a * a + b * b + c * c < r * r; }
    float want = 1.0f;   /* 0.266: one player, as in the single-player game (was 2 with the host in range too) */
    if (*v >= want) return;
    if (now - lg > 3000 && nlog < 40) {
        lg = now; nlog++;
        put("DETFIX: \""); putsafe(frame_name(fr), 31); put("\" r="); putf(r); put(" var"); putn(idx); put("="); putf(*v);
        put(" -> client counted (host "); put(hin ? "in" : "out"); put(", mask "); putx(mask);
        if (g_proxy) { put(", proxy beh "); putx(rdf(g_proxy + 0x5FC)); }
        put(")\r\n");
    }
    *v += 1.0f;
    g_detfix_t = now; g_detfix_script = script; g_detfix_trace = 60;
}
/* 0.231: the checkpoint itself. A detector that waits for the player (op 0x21, +0xDE; or op 0x15A event mode, +0xDF) builds
   collision volumes from its frame (0x4330B0): +0x118 list, +0x124 count; each 0x48-byte volume: +0 type 0x40, +0x10 world
   centre, +0x1C radius, +0x24 box min, +0x30 box max (frame space, scaled), +0x3C world matrix, +0x40 inverse, +0x44 the
   detector. Only the host's Tommy moving through physics touches them (0x5CBED0 -> the detector's vtable +0x7C = 0x433020,
   which wakes it): the client (proxy, placed by hand) never did. Host, every 100 ms: if the client stands in such a box,
   call the detector's +0x7C the same way. The box (last seen) is also the zone the fade waits for both players in. */
typedef struct { u32 det; float inv[16], mn[3], mx[3], c[3]; u32 t; int inside; } detvol;
static detvol g_dv[32]; static int g_ndv; static detvol *g_csz_box; static u32 g_csz_area;
static int box_in(const detvol *v, const float *p, float m) {
    float y = p[1] + 0.9f;   /* the body's middle, not the feet */
    float lx = p[0] * v->inv[0] + y * v->inv[4] + p[2] * v->inv[8] + v->inv[12];
    float ly = p[0] * v->inv[1] + y * v->inv[5] + p[2] * v->inv[9] + v->inv[13];
    float lz = p[0] * v->inv[2] + y * v->inv[6] + p[2] * v->inv[10] + v->inv[14];
    return lx > v->mn[0] - m && lx < v->mx[0] + m && ly > v->mn[1] - m - 0.9f && ly < v->mx[1] + m + 0.9f && lz > v->mn[2] - m && lz < v->mx[2] + m;
}
static detvol *dv_find(u32 det) { for (int i = 0; i < g_ndv; i++) if (g_dv[i].det == det) return &g_dv[i]; return 0; }
/* 0.232: 0.231 log: zbrane never had +0xDE/+0xDF volumes. It sleeps with ACT_SETSTATE(self, 2) = actor state +0x1C 1
   (0x46E0B8: arg 0 -> state 2 off, 1 -> 0 running, 2 -> 1 asleep) and the collision code (0x5CC025) sets it running when
   the host's Tommy touches the detector's own frame box. So: a detector asleep (state 1) whose frame box the client stands
   in is set running the same way (0x406DA0(0), what ACT_SETSTATE(det, 1) does). Frame box: type 6 frames +0x140 (min,
   max), others the bound volume +0xB0, in frame space; world matrix at frame +0x10 (translation +0x40). */
static int frame_box(u32 f, detvol *v) {
    if (!okp(f, 0x160)) return 0;
    const float *bx;
    if (rdf(f + 0x110) == 6) bx = (const float *)(f + 0x140);
    else { if (!(rdf(f + 0xAC) & 0x40)) return 0; bx = (const float *)(f + 0xB0); }
    const float *w = (const float *)(f + 0x10);
    float a = w[0], b = w[1], c = w[2], d = w[4], e = w[5], g = w[6], h = w[8], i = w[9], k = w[10];
    float det = a * (e * k - g * i) - b * (d * k - g * h) + c * (d * i - e * h);
    if (det > -1e-6f && det < 1e-6f) return 0;
    float r = 1.0f / det;   /* inverse of the 3x3 rows (row vectors: world = local * M + T) */
    float m[9] = { (e * k - g * i) * r, (c * i - b * k) * r, (b * g - c * e) * r,
                   (g * h - d * k) * r, (a * k - c * h) * r, (c * d - a * g) * r,
                   (d * i - e * h) * r, (b * h - a * i) * r, (a * e - b * d) * r };
    for (int q = 0; q < 16; q++) v->inv[q] = 0.0f;
    v->inv[0] = m[0]; v->inv[1] = m[1]; v->inv[2] = m[2];
    v->inv[4] = m[3]; v->inv[5] = m[4]; v->inv[6] = m[5];
    v->inv[8] = m[6]; v->inv[9] = m[7]; v->inv[10] = m[8];
    float tx = w[12], ty = w[13], tz = w[14];
    v->inv[12] = -(tx * m[0] + ty * m[3] + tz * m[6]);
    v->inv[13] = -(tx * m[1] + ty * m[4] + tz * m[7]);
    v->inv[14] = -(tx * m[2] + ty * m[5] + tz * m[8]);
    v->inv[15] = 1.0f;
    for (int q = 0; q < 3; q++) { v->mn[q] = bx[q]; v->mx[q] = bx[3 + q]; }
    if (!(v->mx[0] > v->mn[0] && v->mx[1] > v->mn[1] && v->mx[2] > v->mn[2])) return 0;
    float cl[3] = { (v->mn[0] + v->mx[0]) * 0.5f, (v->mn[1] + v->mx[1]) * 0.5f, (v->mn[2] + v->mx[2]) * 0.5f };
    for (int q = 0; q < 3; q++) v->c[q] = cl[0] * w[q] + cl[1] * w[4 + q] + cl[2] * w[8 + q] + w[12 + q];
    return 1;
}
static void det_vol_tick(u32 now) {
    static u32 last, mis;
    if (now - last < 100) return;
    last = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (m != mis) { mis = m; g_ndv = 0; }
    int peer_ok = g_rx && now - g_tb < 3000 && g_peer_hp_t && now - g_peer_hp_t < 3000 && (g_peer_hp & 0x10000u);
    u32 acts[512], n = npc_list_game(m, acts, 512);
    for (u32 i = 0; i < n; i++) {
        u32 d = acts[i];
        if (!okp(d, 0x128) || rdf(d + 0x10) != 5) continue;
        u32 st = rdf(d + 0x1C), f = rdf(d + 0x68);
        const char *dn = frame_name(f);
        if (!(dn[0] == 'd' && dn[1] == 'e' && dn[2] == 't')) continue;   /* 0.233: detectors only (not the radio / medkits) */
        {   /* 0.233 diagnostic: where each detector stands (its frame) */
            static u32 seen[96], ns, nl, smis;
            if (smis != m) { smis = m; ns = 0; }
            u32 q = 0; for (; q < ns && seen[q] != d; q++) ;
            if (q == ns && ns < 96 && nl < 300) { seen[ns++] = d; nl++; put("DETPOS ""); putsafe(dn, 31); put("" frame "); putf(*(float *)(f + 0x40)); put(" "); putf(*(float *)(f + 0x44)); put(" "); putf(*(float *)(f + 0x48)); put(" type "); putn(rdf(f + 0x110)); put(" state "); putn(st); put("\r\n"); }
        }
        detvol *v = dv_find(d);
        if (st != 1) { if (v) v->inside = 0; continue; }
        detvol tmp;
        if (!frame_box(f, &tmp)) continue;
        if (!v) {
            if (g_ndv >= 32) continue;
            v = &g_dv[g_ndv++]; v->det = d; v->inside = 0;
            static u32 nb; if (nb++ < 60) { put("DETBOX \""); putsafe(frame_name(f), 31); put("\" asleep, box centre "); putf(tmp.c[0]); put(" "); putf(tmp.c[1]); put(" "); putf(tmp.c[2]);
                put(" size "); putf(tmp.mx[0] - tmp.mn[0]); put(" "); putf(tmp.mx[1] - tmp.mn[1]); put(" "); putf(tmp.mx[2] - tmp.mn[2]); put(" type "); putn(rdf(f + 0x110)); put("\r\n"); }
        }
        { u32 dd = v->det; int ins = v->inside; *v = tmp; v->det = dd; v->inside = ins; v->t = now; }
        int in = peer_ok && box_in(v, g_rpos, 0.4f);
        if (in && !v->inside) {
            static u32 nlog;
            if (nlog++ < 60) { put("DETVOL: the client is in the box of \""); putsafe(frame_name(f), 31); put("\" (asleep) at "); putf(g_rpos[0]); put(" "); putf(g_rpos[1]); put(" "); putf(g_rpos[2]); put(" (not woken)\r\n"); }
            /* 0.234: no longer woken here: on a Retry the client's old position woke the bottom-floor detectors and the
               mission jumped ahead. All detector wakes are ACT_SETSTATE from scripts (DETSTATE: 0x46E111), not touches. */
        }
        v->inside = in;
    }
}
/* 0.235: the parking-lot checkpoint (0.234 WAKEDUMP): detector_prestrelka loops FRM_GETWORLDPOS(frame 1 -> flt[1..3]),
   ISPOINTINAREA (op 0x143, 0x47759F: args point var, area frame index (type 0xE), result var; the frame's vtable +0x5C
   tests a point), IF result -> ACT_SETSTATE(zbrane, 1) wakes the scene. Frame 1 is the host's own player/camera, so the
   client never counted. Before that IF: if the host is not in the area but the (alive, fresh) client is, set the result to
   1. The area that went true (for either) is remembered: the fade waits for both players inside it. */
static int area_has(u32 fr, const float *p) {
    if (!okp(fr, 0x160) || !okp(rdf(fr), 0x60)) return 0;
    float q[3] = { p[0], p[1], p[2] };
    if (((u8(WINAPI *)(u32, float *))vfn(fr, 0x5C))(fr, q) & 0xFF) return 1;   /* 0.236: stdcall (frame, point) on the stack, as 0x47761D calls it */
    q[1] = p[1] + 1.0f;
    return (((u8(WINAPI *)(u32, float *))vfn(fr, 0x5C))(fr, q) & 0xFF) != 0;
}
/* 0.377: the script tests the CAMERA (behind and above the player), not the player: a player standing where the camera
   would count was still outside (mise12-garage "prichod_k_Billovi": the client first there, nothing happened, no text).
   Also 1-2 m higher and 2.5 m round him. */
static int area_near(u32 fr, const float *p) {
    if (area_has(fr, p)) return 1;
    static const float o[6][3] = { {0, 2.0f, 0}, {2.5f, 1.5f, 0}, {-2.5f, 1.5f, 0}, {0, 1.5f, 2.5f}, {0, 1.5f, -2.5f}, {0, 0.5f, 0} };
    for (int k = 0; k < 6; k++) { float q[3] = { p[0] + o[k][0], p[1] + o[k][1] - 1.0f, p[2] + o[k][2] }; if (area_has(fr, q)) return 1; }
    return 0;
}
/* 0.393 (user: after Retries Sam was gone on the host, Paulie ran off on foot, the client crashed near the warehouse):
   mise12-mesto "detector_prijezd" tests whether Tommy's frame is in the area "skladiste" (the warehouse) and then moves
   Sam's car "nesahat_chemaFor" there (position_Sam), tells Paulie to go (event 1) and stops his car lines. Right after a
   Retry Tommy's frame stands for a moment at the scene's default spot 599.18 / 547.44, inside that area: the arrival
   fired at the start (host log: position_Sam on at t+0.6 s, Sam's car 1.4 km away at the warehouse ever after). Both
   sides: its area test reads "not in" during a scene's first 10 s. */
static void prijezd_fix(u8 *script, u32 *instr) {
    u32 *pv = instr - 2;
    if (IsBadReadPtr(pv, 8) || pv[0] != 0x143 || !okp(pv[1], 12)) return;
    u32 now0 = GetTickCount();
    int young = (g_scene_t && now0 - g_scene_t < 10000) || (g_reload_t != 0) || (g_reload_done_t && now0 - g_reload_done_t < 10000) || (g_role == 1 && g_my_start_t && now0 - g_my_start_t < 10000);
    if (!young) return;
    u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0; const char *on = okp(of, 0x104) ? frame_name(of) : 0;
    if (!on || IsBadReadPtr(on, 17) || lstrcmpiA(on, "detector_prijezd") != 0) return;
    u32 ri = rd(pv[1] + 8), vars = rd((u32)script + 0x48), nv = rd((u32)script + 0x4C);
    if (ri >= nv || !okp(vars + ri * 4, 4)) return;
    float *v = (float *)(vars + ri * 4);
    if (*v != 0.0f) { *v = 0.0f; static u32 nl; if (nl++ < 20) put("PRIJEZD: the warehouse arrival test in the scene's first 10 s: not counted (Tommy at the default spot)\r\n"); }
}
static void area_fix(u8 *script, u32 *instr) {
    u32 *pv = instr - 2;
    if (IsBadReadPtr(pv, 8) || pv[0] != 0x143 || !okp(pv[1], 12)) return;
    u32 now = GetTickCount();
    u32 ri = rd(pv[1] + 8), fi = rd(pv[1] + 4);
    u32 vars = rd((u32)script + 0x48), nv = rd((u32)script + 0x4C), frs = rd((u32)script + 0x50), nf = rd((u32)script + 0x54);
    if (ri >= nv || fi >= nf || !okp(vars + ri * 4, 4) || !okp(frs + fi * 4, 4)) return;
    u32 fr = rd(frs + fi * 4), pi = rd(pv[1]);
    float *v = (float *)(vars + ri * 4);
    {   /* only when the point tested is the host's own player (or camera next to him), not a car / NPC check */
        float *me = player_pos();
        if (pi + 2 >= nv || !me) return;
        float *pt = (float *)(vars + pi * 4), dx = pt[0] - me[0], dy = pt[1] - me[1], dz = pt[2] - me[2];
        if (dx * dx + dy * dy + dz * dz > 36.0f) return;
    }
    if (*v != 0.0f) { g_area_fr = fr; g_area_t = now; return; }   /* the host is in it */
    if (!g_rx || now - g_tb > 3000 || !g_peer_hp_t || now - g_peer_hp_t > 3000 || !(g_peer_hp & 0x10000u)) return;
    if (!g_epoch_t || now - g_epoch_t < 15000) return;   /* not from the client's old position right after a (re)start */
    if (!area_near(fr, g_rpos)) {
        static u32 dl, dn; float *ap = okp(fr, 0x50) ? (float *)(fr + 0x40) : 0;
        if (ap && now - dl > 5000 && dn < 30) {
            float ax = ap[0] - g_rpos[0], az = ap[2] - g_rpos[2];
            if (ax * ax + az * az < 400.0f) { dl = now; dn++; put("AREAFIX: the client is "); putn((u32)x87_sqrt(ax * ax + az * az)); put(" m from area \""); putsafe(frame_name(fr), 31); put("\" but not in it, at "); putf(g_rpos[0]); put(" "); putf(g_rpos[1]); put(" "); putf(g_rpos[2]); put("\r\n"); }
        }
        return;
    }
    *v = 1.0f; g_area_fr = fr; g_area_t = now; g_detfix_t = now;
    static u32 nlog;
    if (nlog++ < 40) {
        u32 ow = rd((u32)script + 0x44), of = ow ? rd(ow + 0x68) : 0;
        put("AREAFIX: the client is in area \""); putsafe(frame_name(fr), 31); put("\" of \""); putsafe(of ? frame_name(of) : "?", 31); put("\" at ");
        putf(g_rpos[0]); put(" "); putf(g_rpos[1]); put(" "); putf(g_rpos[2]); put(": counted\r\n");
    }
}
/* 0.409: mise14-parnik = the scene that has the script "poplach detector" (0.414: was "load mise15-saliery", which
   mise15-mesto's garage exit is called too: its fade did not wait for the client) */
static int parnik_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 20) && lstrcmpiA(nm, "poplach detector") == 0) on = 1; } }
    }
    return on;
}
static int parnik_on(void);
static int csz_hold(u8 *script) {
    if (g_sock == 0xFFFFFFFFu) return 0;
    u32 now = GetTickCount();
    /* 0.409 (user): mise14-parnik (the ship): no "both players at the checkpoint" wait for a scene fade (the toilet key
       man's talk faded and waited, both screens black while the game went on). Cutscenes and the scene exit keep theirs. */
    if (g_role == 0 && parnik_on()) { static u32 lg; if (now - lg > 10000) { lg = now; put("CSZONE: mise14-parnik: fade not held for both players\r\n"); } g_csz_t = 0; g_csz_seen = 0; g_csz_show = 0; return 0; }
    int fresh = g_cs_peer_t && now - g_cs_peer_t < 1000;
    if (g_role == 0) {
        float *me = player_pos();
        int pfresh = g_rx && now - g_tb < 3000, busy = fresh && (g_cs_peer.waiting || g_cs_peer.playing);
        if (g_csz_seen && now - g_csz_seen > 2000) { g_csz_t = 0; g_csz_seen = 0; g_csz_show = 0; }
        u32 gg = rd(0x0063788Cu), mm = gg ? rd(gg + 0x24) : 0, pl = mm ? rd(mm + 0xE4) : 0;
        int alive = pl && !IsBadReadPtr((void *)pl, 0x660) && *(float *)(pl + 0x644) > 0.0f;
        if (me && alive && pfresh && !busy && g_mission_t_any && now - g_mission_t_any > 10000 && (!g_cs_end_t || now - g_cs_end_t > 5000)) {
            /* 0.230: both must be at the checkpoint itself (the spot where the fade was reached), not merely next to each
               other: the host walked from the checkpoint to the client 100 m away and the scene started there. */
            if (!g_csz_t) {
                /* 0.231: the zone is the checkpoint's own box when the fading script's detector has one (seen in the
                   last 2 minutes), otherwise a 6 m circle round whoever set it off */
                u32 owner = script ? rd((u32)script + 0x44) : 0;
                detvol *dv = owner ? dv_find(owner) : 0;
                g_csz_box = (dv && now - dv->t < 120000) ? dv : 0;
                g_csz_area = (g_area_fr && now - g_area_t < 10000 && okp(g_area_fr, 0x160)) ? g_area_fr : 0;   /* 0.235: the checkpoint's own area */
                if (g_csz_area) g_csz_box = 0;
                int cl = g_detfix_t && now - g_detfix_t < 5000;   /* the client set it off */
                float *src = g_csz_box ? g_csz_box->c : cl ? g_rpos : me;
                {   /* 0.278: "rescue sam": the checkpoint is that script's own spot (not wherever I stand) */
                    u32 of = owner ? rd(owner + 0x68) : 0; const char *on = of ? frame_name(of) : 0;
                    if (on && lstrcmpiA(on, "rescue sam") == 0 && okp(of, 0x50)) { src = (float *)(of + 0x40); g_csz_box = 0; g_csz_area = 0; }
                }
                g_csz_anchor[0] = src[0]; g_csz_anchor[1] = src[1]; g_csz_anchor[2] = src[2];
            }
            float hx = me[0] - g_csz_anchor[0], hy = me[1] - g_csz_anchor[1], hz = me[2] - g_csz_anchor[2];
            float cx = g_rpos[0] - g_csz_anchor[0], cy = g_rpos[1] - g_csz_anchor[1], cz = g_rpos[2] - g_csz_anchor[2];
            float hd2 = hx * hx + hy * hy + hz * hz, cd2 = cx * cx + cy * cy + cz * cz;
            float dx = me[0] - g_rpos[0], dy = me[1] - g_rpos[1], dz = me[2] - g_rpos[2];
            g_csz_dist = (u32)x87_sqrt(dx * dx + dy * dy + dz * dz);
            int hin, cin, hnear, cnear;
            if (g_csz_area) { hin = area_near(g_csz_area, me); cin = area_near(g_csz_area, g_rpos); hnear = hin; cnear = cin; }
            else if (g_csz_box) { hin = box_in(g_csz_box, me, 1.5f); cin = box_in(g_csz_box, g_rpos, 1.5f); hnear = hin; cnear = cin; }
            else {
                /* 0.277: "rescue sam" (mise04-krajina) fades from the door of Sam's room; the client stood at Sam, 8 m in,
                   outside the 6 m circle: both waited (the host's controls taken at the door). There: 12 m. */
                float rr = 10.0f;   /* 0.337: 6 -> 10 m (mise07b-chuligani end: the client stood 6-8 m from the host, both saw themselves together, both waited) */
                { u32 ow = script ? rd((u32)script + 0x44) : 0, of = ow ? rd(ow + 0x68) : 0; const char *on = of ? frame_name(of) : 0;
                  if (on && lstrcmpiA(on, "rescue sam") == 0) rr = 12.0f;
                  /* 0.378 (user): the garage's exit (detector_vstup stops the truck outside): 10 -> 60 m for both */
                  if (on && lstrcmpiA(on, "detector_vstup") == 0 && garage_on()) rr = 60.0f; }
                hin = hd2 < rr * rr; cin = cd2 < rr * rr; hnear = hin; cnear = cin;
                /* 0.340: since 0.339 the wait no longer freezes the frame, so the host's car rolls on past the spot (garage
                   exit: host 33 m from it, the client beside him, both waited for ever). Together (10 m) and the host
                   within 40 m of the spot counts too. */
                if (!(hin && cin) && dx * dx + dy * dy + dz * dz < 100.0f && hd2 < 1600.0f) { hin = cin = 1; hnear = cnear = 1; }
                /* 0.366: my controls taken by the script (I cannot walk there): the client within 12 m of the lock's spot,
                   or within 20 m of me, counts */
                if (!(hin && cin) && g_hlock_t && now - g_hlock_t < 180000) {
                    float sx = g_hlock_ok ? g_rpos[0] - g_hlock_spot[0] : 1e4f, sz = g_hlock_ok ? g_rpos[2] - g_hlock_spot[2] : 0.0f;
                    if (sx * sx + sz * sz < 144.0f || dx * dx + dz * dz < 400.0f) { hin = cin = 1; hnear = cnear = 1; put("CSZONE: my controls are locked: the client at the spot / near me counts\r\n"); }
                }
            }   /* 0.233: the text only where it counts */
            /* 0.344: an area / box from another script can be wrong for this checkpoint (mise07b-chuligani service
               station: the area was detector_Tommy's "service_station_area", both stood together at the fade spot and
               still waited for ever). Together (10 m) and someone in it, or the host within 40 m of the spot, counts. */
            if (!(hin && cin) && dx * dx + dy * dy + dz * dz < 100.0f && (hin || cin || hd2 < 1600.0f)) { hin = cin = 1; hnear = cnear = 1; }
            /* 0.421 (user): mise15-mesto (the port after the chase): twice the zone: both within 20 m of the spot, or
               together within 20 m with someone in it / the host within 80 m of the spot */
            if (!(hin && cin) && chase_part() && ((hd2 < 400.0f && cd2 < 400.0f) || (dx * dx + dy * dy + dz * dz < 400.0f && (hin || cin || hd2 < 6400.0f)))) { hin = cin = 1; hnear = cnear = 1; }
            if (!hin || !cin) {
                if (!g_csz_t) { g_csz_t = now; put("CSZONE: scene fade reached at "); putf(g_csz_anchor[0]); put(" "); putf(g_csz_anchor[1]); put(" "); putf(g_csz_anchor[2]); put(", host "); putn((u32)x87_sqrt(hd2)); put(" m / client "); putn((u32)x87_sqrt(cd2)); put(" m from it"); put(g_csz_area ? " (the area \"" : g_csz_box ? " (its detector box)" : " (10 m circle)"); if (g_csz_area) { putsafe(frame_name(g_csz_area), 31); put("\")"); } put(": waiting until both are in it\r\n"); }
                { static u32 lt; if (now - lt > 5000) { lt = now; put("CSZONE: still waiting, host "); putn((u32)x87_sqrt(hd2)); put(" m / client "); putn((u32)x87_sqrt(cd2)); put(" m from the checkpoint\r\n"); } }
                g_csz_seen = now;
                g_csz_show = hnear || cnear;   /* the text only while someone is at the checkpoint */
                /* 0.376: or someone within 15 m of the spot (mise12-garage "prichod_k_Billovi": the script tests the CAMERA in
                   that area, not the player: nobody counted as in it, the host waited 49 s at the spot without the text) */
                if (!g_csz_show && (hd2 < 225.0f || cd2 < 225.0f)) g_csz_show = 1;
                if (g_csz_show) g_csz_last = now;
                return 1;
            }
            if (g_csz_t) { g_csz_both_t = now | 1; put("CSZONE: both players at the checkpoint after "); putn(now - g_csz_t); put(" ms\r\n"); g_csz_t = 0; g_csz_last = 0; g_csz_seen = 0; g_csz_show = 0; }
        } else if (g_csz_t) { put("CSZONE: going on (the other player is not in play)\r\n"); g_csz_t = 0; g_csz_last = 0; g_csz_seen = 0; g_csz_show = 0; }
    }
    return 0;
}
/* 0.330: mise07-sara's alley ("detector_prepadeni"): between its detector loop and RECLOADFULL the script hides "Tommy"
   (frm_seton 4, 0), locks the controls, loads differences: all replayed on the client, whose own Tommy vanished; the
   wait at RECLOADFULL (0.329) came after them, so only the host had the text. Now the host waits one op earlier: at the
   first op of a straight run (no LABEL / GOTO / GOSUB / RETURN / IF / WAIT / EVENT / SETEVENT / DETECTOR_INRANGE) that
   ends in RECLOAD / RECLOADFULL within 14 ops, until the client is within 15 m. The scene-checkpoint text shows on
   both sides ("Both players must be at the checkpoint"). 60 s at most (AFK), then alone. */
static u32 g_prehold_go_t;   /* 0.368 */
static int cs_prehold(void *script) {
    static u32 on_t, on_sc, on_ip, done_sc, done_ip, done_end;
    u32 sc = (u32)script, now = GetTickCount();
    if (!sc || !rd(sc + 0x44) || g_sock == 0xFFFFFFFFu || cs_playing()) return 0;
    u32 vb = rdf(sc + 0x10), ip = rdf(sc + 0x1C), n = script_count((u8 *)script);
    if (!vb || ip >= n || n > 8192) return 0;
    /* 0.333: once a run was let go, none of its later ops waits again (0.332 log: the client came near at the run's first
       op, then stepped back; the next op, inside "commandblock 1", was held: re-run in the same frame for ever, host frozen) */
    if (sc == done_sc && ip >= done_ip && ip <= done_end) return 0;
    int found = 0; u32 endip = ip;
    /* 0.343: mise07b "animace_v_Service_station": label SEND / setevent / zatmyse 1 / wait 500 / camera_lock /
       player_lockcontrols 1 / ... / label SEND3 / setevent / ... / recloadfull. 0.330 stopped at WAIT / LABEL / SETEVENT
       and held after the fade, the camera and the controls lock: host black and locked while waiting. These three no
       longer end the run (jumps, calls, IF, detectors, EVENT still do); up to 40 ops. */
    for (u32 k = ip; k < n && k < ip + 40; k++) {
        u32 o = rdf(vb + k * 8);
        if (o == 44 || o == 45) { found = 1; endip = k; break; }
        if ((o >= 1 && o <= 3) || o == 9 || o == 29 || o == 73) break;
    }
    if (!found) { if (on_sc == sc && on_ip == ip) on_t = 0; return 0; }
    int fresh = g_rx && now - g_tb < 3000;
    float *me = player_pos(); float d2 = 0;
    if (me && fresh) { float dx = me[0] - g_rpos[0], dy = me[1] - g_rpos[1], dz = me[2] - g_rpos[2]; d2 = dx * dx + dy * dy + dz * dz; }
    if (on_sc != sc || on_ip != ip) { on_sc = sc; on_ip = ip; on_t = 0; }
    float pr = 25.0f;
    {   /* 0.369: mise10-letiste "Animace 10.5" (the host talks to Frank, his family's cutscene): the client must really come */
        const char *on = script_owner_name((u8 *)script);
        if (on && lstrcmpiA(on, "Animace 10.5") == 0) pr = 8.0f;
    }
    if (chase_part()) pr *= 2.0f;   /* 0.421 (user): mise15-mesto (the port after the chase): twice the circle */
    int go = !me || !fresh || d2 < pr * pr || (on_t && now - on_t > 60000);   /* 0.368: 15 -> 25 m (mise10-letiste "film": the client stood 16-17 m away in the black, both waited) */
    if (go) {
        g_prehold_go_t = now;   /* 0.368: the RECLOADFULL hold right after does not wait for the distance again */
        if (on_t) { put("CUTSCENE: "); put(d2 < pr * pr ? "the client is here" : "60 s, going on alone"); put(" after "); putn(now - on_t); put(" ms\r\n"); g_csz_t = 0; g_csz_last = 0; g_csz_seen = 0; g_csz_show = 0; }
        on_t = 0; done_sc = sc; done_ip = ip; done_end = endip;
        return 0;
    }
    if (!on_t) { on_t = now; put("CUTSCENE: \""); putsafe(script_owner_name((u8 *)script), 31); put("\" is about to start one, the client is "); putn((u32)x87_sqrt(d2)); put(" m away: waiting until it is within "); putn((u32)pr); put(" m\r\n"); }
    if (!g_csz_t) g_csz_t = now;
    g_csz_last = now; g_csz_seen = now; g_csz_show = 1; g_csz_dist = (u32)x87_sqrt(d2);
    *(u8 *)(sc + 0x64) = 0;   /* 0.333: never held inside a commandblock (the executor would re-run it in the same frame) */
    return 1;
}
static int cs_hold(u32 op) {
    if (g_role < 0 || g_sock == 0xFFFFFFFFu) return 0;   /* 0.158: no lobby choice / no network: never hold */
    u32 now = GetTickCount();
    int fresh = g_cs_peer_t && now - g_cs_peer_t < 1000;
    if (g_cs_hold_last && now - g_cs_hold_last > 2000) g_cs_wait_t = 0;   /* a new wait */
    g_cs_hold_last = now;
    if (!g_cs_wait_t) { g_cs_wait_t = now; put("CUTSCENE: my script reached "); put(op == 45 ? "RECLOADFULL" : "RECLOAD"); put(", waiting for the other player\r\n"); }
    const char *why = 0;
    /* 0.244: new game: the client skipped the intro alone, loaded the first mission and reached its first cutscene while
       the host was still in the intro cutscene; "the other player is ready" (host playing) let it start: the client ran a
       whole scene ahead. Ready only when the other player is at / in the same cutscene file. */
    int same = !g_cs_peer.csid || !g_cs_id || g_cs_peer.csid == g_cs_id;
    if (fresh && (g_cs_peer.waiting || g_cs_peer.playing) && !same) {
        static u32 lg; if (now - lg > 5000) { lg = now; put("CUTSCENE: the other player is in another cutscene, waiting\r\n"); }
        if (now - g_cs_wait_t < 120000) { g_ovl_text = g_role == 0 ? "Waiting for the client..." : "Waiting for the host..."; g_ovl_cs = 1;
            { MSG_ msg; int k = 0; while (k++ < 50 && PeekMessageA(&msg, 0, 0, 0, 1)) { if (msg.msg == 0x0012) break; TranslateMessage(&msg); DispatchMessageA(&msg); } }
            Sleep(15); return 1; }
        why = "2 minutes in different cutscenes, going on alone";
    }
    else if (fresh && (g_cs_peer.waiting || g_cs_peer.playing)) why = "the other player is ready";
    /* 0.173: after a Retry the client's scripts are frozen (it follows my effects): it never reaches its own RECLOADFULL,
       it plays mine when the effect comes. 0.172: the host waited at "Waiting for the client..." for ever */
    else if (g_role == 0 && fresh && g_cs_peer.pad) {
        /* 0.329: mise07-sara's alley ("detector_prepadeni"): the host walked in, its cutscene started at once while the
           client was 50 m back; the client played it from there, frozen until it ended. The client follows my script,
           but first it has to be here: within 15 m (60 s at most, then alone, as below). */
        float *me = player_pos(); int near = 1; float d2 = 0;
        if (me && g_rx && now - g_tb < 3000) { float dx = me[0] - g_rpos[0], dy = me[1] - g_rpos[1], dz = me[2] - g_rpos[2]; d2 = dx * dx + dy * dy + dz * dz; near = d2 < (chase_part() ? 50.0f * 50.0f : 25.0f * 25.0f); }   /* 0.421: x2 in mise15-mesto */
        if (g_prehold_go_t && now - g_prehold_go_t < 30000) near = 1;   /* 0.368: the pre-hold just waited (or gave up after 60 s) */
        if (near || now - g_cs_wait_t >= 60000) why = near ? "the client follows my script" : "60 s, the client did not come, going on alone";
        else {
            static u32 lg; if (now - lg > 5000) { lg = now; put("CUTSCENE: the client is "); putn((u32)x87_sqrt(d2)); put(" m away, waiting until it is within 25 m\r\n"); }
            g_ovl_text = "Waiting for the client..."; g_ovl_cs = 1;
            { MSG_ msg; int k = 0; while (k++ < 50 && PeekMessageA(&msg, 0, 0, 0, 1)) { if (msg.msg == 0x0012) break; TranslateMessage(&msg); DispatchMessageA(&msg); } }
            Sleep(15); return 1;
        }
    }
    else if (g_role == 0 && !fresh && (!g_tb || now - g_tb > 20000) && now - g_cs_wait_t >= 3000) why = "the client is gone (nothing heard for 20 s), going on alone";   /* 0.244: 5 s -> 20 s (the client was still loading the new game) */   /* 0.219 */
    else if (g_role == 0 && now - g_cs_wait_t >= 60000) why = "60 s without the client, going on alone";
    /* 0.285: never in the first 60 s after a CHANGE_MISSION: the host left at the same moment and waits at its own first
       RECLOADFULL for me. Log (mise04 -> intermezzo02): the client loaded faster, the host was still loading ("waiting=0
       playing=0"), the client skipped intermezzo's first cutscene as "joined late", went on to the second one and waited
       there, the host waited at the first: "the other player is in another cutscene" on both sides for ever. */
    else if (g_role == 1 && fresh && !g_cs_peer.waiting && !g_cs_peer.playing && now - g_cs_wait_t >= 1500
             && (!(g_cm_seen_t && now - g_cm_seen_t < 60000) || (g_reload_done_t && (int)(g_reload_done_t - g_cm_seen_t) > 0))) { why = "the host is already playing: my cutscene will be skipped"; g_cs_autoskip = 1; }
    /* 0.429 (user): the host's F3 right after a mission change (mise08-mesto): my restart loaded my own autosave, my
       script started a cutscene the host never played; the guard above (60 s after a CHANGE_MISSION) kept me waiting
       in the black for ever. A restart since that change lifts the guard; and 20 s with the host neither waiting nor
       playing skips mine in any case. */
    else if (g_role == 1 && fresh && !g_cs_peer.waiting && !g_cs_peer.playing && now - g_cs_wait_t >= 20000) { why = "20 s, the host plays no cutscene: mine is skipped"; g_cs_autoskip = 1; }
    else if (g_role == 1 && !fresh && now - g_cs_wait_t >= 60000) why = "60 s without the host, going on alone";
    if (why) { put("CUTSCENE: start ("); put(why); put(")\r\n"); g_cs_wait_t = 0; g_cs_hold_last = 0; g_ovl_cs = 0; g_ovl_text = "Waiting for host..."; return 0; }
    /* 0.156: 0.155 log: the host's RECLOADFULL hold happens while the mission is still loading: no frames, no message
       pump -> "not responding". Keep the window alive here and show our own overlay (the HUD is not drawn). */
    g_ovl_text = g_role == 0 ? "Waiting for the client..." : "Waiting for the host...";
    g_ovl_cs = 1;
    { MSG_ msg; int k = 0; while (k++ < 50 && PeekMessageA(&msg, 0, 0, 0, 1)) { if (msg.msg == 0x0012) break; TranslateMessage(&msg); DispatchMessageA(&msg); } }
    Sleep(15);
    return 1;
}
void __attribute__((cdecl)) cs_skip_press(void) {
    if (!g_cs_skipwant) put("CUTSCENE: I pressed skip\r\n");
    g_cs_skipwant = 1;
}
/* 0.384: client crash in mise12-mesto (twice, same spot: the host near the warehouse, the client 1.4 km away at the start):
   0x47C092 copying ~256 MB (a u16 vector of a road path) in the path search 0x55B710 (thiscall, 5 args), called by the
   car-driver AI 0x4AB910 at 0x4AC004 (esi = the driver). Here the host's NPC drivers (their cars follow the host's by
   the AIC stream) still run their own driving AI, chasing MY Tommy far away. Client: for a driver the host streams
   (an NPC slot fed within 5 s) the search says "no path"; the car is the host's anyway. Others unchanged. */
volatile u32 g_path_drv;
volatile u32 g_path_bypass;   /* 0.398 */
static u32 g_path_n, g_path_skip;
static npc_slot *npc_cache_find_actor(u32 actor);
u8 THISCALL path_wrap(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    u32 drv = g_path_drv; g_path_n++;
    /* 0.398: not while we spawn a host traffic car (TRF, 0x4AB910 re-place mode): the "far" rule (0.388) refused those road
       snaps (the new car's driver stands elsewhere until placed): spawn_ok=0 spawn_fail=2266, no traffic on the client */
    if (g_role == 1 && drv && okp(drv, 0x700) && !g_path_bypass) {
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
        if (drv != me) {
            npc_slot *c = npc_cache_find_actor(drv);
            u32 now = GetTickCount();
            /* 0.388: also any driver far from my Tommy (> 300 m): the crash came again with none of the host's NPCs asking
               (18360: the host at the railway by the warehouse, the client 1.6 km away; the host's roadblock is replayed
               here, its cops chase MY Tommy across the city). A driver that far is not mine to run. */
            int far = 0;
            /* 0.392: crashed again with no "PATH:" line: a seated driver's own frame keeps a stale world position when it is
               not drawn (far away). Every position we have counts: the driver's frame and actor, its car's frame and actor;
               any one over 300 m from me = far. */
            { u32 mf = okp(me, 0x100) ? rdf(me + 0x68) : 0;
              if (okp(mf, 0x50)) {
                  float *b = (float *)(mf + 0x40);
                  u32 car = rdf(drv + 0x98), df = rdf(drv + 0x68), cf = (car && okp(car, 0x100)) ? rdf(car + 0x68) : 0;
                  float *pts[4] = { okp(df, 0x50) ? (float *)(df + 0x40) : 0, (float *)(drv + 0x24),
                                    okp(cf, 0x50) ? (float *)(cf + 0x40) : 0, (car && okp(car, 0x30)) ? (float *)(car + 0x24) : 0 };
                  for (int k = 0; k < 4 && !far; k++) { float *a = pts[k]; if (!a) continue; float dx = a[0] - b[0], dz = a[2] - b[2]; if (dx * dx + dz * dz > 300.0f * 300.0f) far = 1; }
              } }
            {   /* who asks (each new name once, flushed: if the search still blows up, the last line names it) */
                static u32 seenh[32], ns; u32 f2 = rdf(drv + 0x68); const char *n2 = okp(f2, 0x110) ? frame_name(f2) : 0; u32 h2 = n2 ? str_hash(n2) : 0, k = 0;
                for (; k < ns && seenh[k] != h2; k++) ;
                if (k == ns && ns < 32) { seenh[ns++] = h2; put("PATH: asked by \""); putsafe(n2 ? n2 : "?", 31); put(far ? "\" (far)" : "\" (near)"); put(c && c->last_rx ? ", host-streamed\r\n" : "\r\n"); flush(); }
            }
            if (far || (c && c->last_rx && now - c->last_rx < 5000)) {
                g_path_skip++;
                static u32 lh[16], nl; u32 f = rdf(drv + 0x68); const char *nm = okp(f, 0x110) ? frame_name(f) : 0; u32 h = nm ? str_hash(nm) : 0, k = 0;
                for (; k < nl && lh[k] != h; k++) ;
                if (k == nl && nl < 16) { lh[nl++] = h; put("PATH: \""); putsafe(nm ? nm : "?", 31); put(far ? "\" (over 300 m from me) asked for a road path here: none given\r\n" : "\" (the host's NPC) asked for a road path here: none given\r\n"); }
                return 0;
            }
        }
    }
    return ((u8(THISCALL *)(u32, u32, u32, u32, u32, u32))0x0055B710u)(self, a1, a2, a3, a4, a5);
}
__attribute__((naked)) static void path_stub(void) {   /* call site 0x4AC004: esi = the driver */
    __asm__ volatile("movl %esi, _g_path_drv\n\t" "jmp *_g_path_fn\n\t");
}
u32 g_path_fn;
__attribute__((naked)) static void cs_skip_stub(void) {   /* at 0x5BE9E1 (10 bytes) */
    __asm__ volatile("pushal\n\t" "call _cs_skip_press\n\t" "popal\n\t" "pushl $0x005BE9EB\n\t" "ret\n\t");
}
/* 0.161: the game's frame (0x5BE8C0.., runs the recorder 0x599610 every frame, also while a cutscene plays and no script
   command runs). 0.160 log: the client ran no script command for 9 s in its cutscene: no state went out, the host
   decided "no word from the other player" and skipped alone. Now the state goes out and comes in from the frame too. */
/* 0.354: mise09-krajina only (the truck's bed, the three hunter cars): the Thompson (weapon 10) never runs dry and never
   reloads, on both sides, every frame: 50 in the drum, 200 spare. The mission is known by its "dummy_Sam" script object. */
static void inf_ammo_frame(u32 now) {
    static u32 lm, lchk, on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!m || !me) { lm = 0; on = 0; return; }
    if (m != lm || now - lchk > 5000) {
        lm = m; lchk = now; u32 was = on; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) {
            u32 a = acts[i], fr = rdf(a + 0x68);
            if (rdf(a + 0x10) != 5 || !okp(fr, 0x104)) continue;
            const char *nm = frame_name(fr);
            if (nm && !IsBadReadPtr(nm, 10) && lstrcmpiA(nm, "dummy_Sam") == 0) on = 1;
        }
        if (on != was) put(on ? "AMMO: mise09-krajina: endless Thompson on\r\n" : "AMMO: endless Thompson off\r\n");
    }
    if (!on || !okp(me, 0x4B0)) return;
    if (*(u16 *)(me + 0x4A0) == 10) { if (*(int *)(me + 0x4A4) < 50) *(int *)(me + 0x4A4) = 50; if (*(int *)(me + 0x4A8) < 200) *(int *)(me + 0x4A8) = 200; }
}
/* 0.368: mise10-letiste only (known by its "unik1" script object): 3 s after a cutscene ends, the camera is put back
   on the player the way CAMERA_UNLOCK (op 0x78) does: 0x5F3FD0(mission+0x4C, 0), 0x5B5D40(mission). The client's
   camera stayed zoomed in on Tommy after the Frank cutscene until the mission ended. Both sides. */
static void cam_reset_frame(u32 now) {
    static u32 lm, lchk, on, was_cs, end_t;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!m || !me || g_sock == 0xFFFFFFFFu) { lm = 0; on = 0; end_t = 0; return; }
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) {
            u32 a = acts[i], fr = rdf(a + 0x68);
            if (rdf(a + 0x10) != 5 || !okp(fr, 0x104)) continue;
            const char *nm = frame_name(fr);
            if (nm && !IsBadReadPtr(nm, 6) && lstrcmpiA(nm, "unik1") == 0) on = 1;
        }
    }
    if (!on) { end_t = 0; return; }
    int cs = cs_playing();
    if (was_cs && !cs) end_t = now | 1;
    was_cs = cs;
    if (end_t && now - end_t > 3000) {
        end_t = 0;
        if (cs || g_dark || g_reload_t || rdf(me + 0x98)) return;
        ((void(THISCALL *)(u32, u32))0x005F3FD0u)(m + 0x4C, 0);
        ((void(THISCALL *)(u32))0x005B5D40u)(m);
        put("CAMRESET: mise10-letiste: 3 s after the cutscene, camera back on the player\r\n");
    }
}
void __attribute__((cdecl)) cs_frame(void) {
    u32 now = GetTickCount();
    inf_ammo_frame(now);   /* 0.354 */
    cam_reset_frame(now);  /* 0.368 */
    if (g_sock != 0xFFFFFFFFu && g_role >= 0 && now - g_tick_t > 200 && now - g_net_rx_t >= 30) net_rx(now);
    cs_tick(now);
    /* 0.221: no script command for a while (a replayed cutscene, skipped: the game waits for RECUNLOAD and runs no
       script until then; 0.220 log: 60 s without a single command, the host's RECUNLOAD and the rest stuck in my queue,
       the picture frozen on the cutscene camera, the window "not responding"). Apply the host's effects from the frame. */
    if (g_role == 1 && g_replay_on && !g_replaying && now - g_tick_t > 300 && g_eq_tail != g_eq_head) {
        static u32 lg; if (now - lg > 5000) { lg = now; put("EFX: no script command for "); putn(now - g_tick_t); put(" ms, applying the host's effects from the frame\r\n"); }
        eff_apply_queue();
    }
}
__attribute__((naked)) static void frame_stub(void) {   /* at 0x5BE8EF: mov ecx,0x647900; mov edx,[esp+0x10] (9 bytes) */
    __asm__ volatile("pushal\n\t" "call _cs_frame\n\t" "popal\n\t" "movl $0x00647900, %ecx\n\t" "movl 0x10(%esp), %edx\n\t"
                     "pushl $0x005BE8F8\n\t" "ret\n\t");
}
/* 0.205: ESC must not pause the game in co-op. The menu routine 0x5EBA40 takes DL = "keep the world running": with DL
   set it calls the world update 0x5407E0(game, frame ms) every menu frame (else only a redraw, 0x5ED4C0). The ESC
   menu's call (0x5BE973: push 1; xor dl,dl; ... call 0x5EBA40) passes 0: patched to mov dl,1. Only this call site. */
static void install_esc_nopause(void) {
    u8 *p = (u8 *)0x005BE975u; u32 old;
    if ((p[0] == 0x30 || p[0] == 0x32) && p[1] == 0xD2 && *(u8 *)0x005BE97Fu == 0xE8 && VirtualProtect(p, 2, 0x40, &old)) {
        p[0] = 0xB2; p[1] = 0x01;
        VirtualProtect(p, 2, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 2);
        put("ESC: the in-game menu no longer pauses the game\r\n");
    } else put("ESC: menu call site unexpected, left as is\r\n");
}
/* 0.318: the race's own pause menu (race loop 0x5493D0: 0x54973C push 1; xor dl,dl; ... call 0x5EBA40 at 0x54974A) paused
   the host's world in co-op (the client's race cars stood still). Same patch as the ESC menu: mov dl,1. */

/* ---- 0.324: F6 = co-op help, shown like F1's objectives ----
   F1 (0x60B8F0) clears the HUD's objective lines (0x5F99B0), adds each objective by text id (0x5F9A00: the text comes from
   the text table 0x60FB40, this 0x6D8714) and sets how long they stay (0x5F9CE0, ms). The help lines get ids of their own:
   0x60FB40 is hooked to answer them with our texts, every other id goes on to the game's table. */
#define HELP_ID0 0x7C0F0600u
static const char *const g_help_txt[] = {
    "F3: restart the mission (host only)",
    "F10: teleport to the other player",
};
#define HELP_N (sizeof(g_help_txt) / sizeof(g_help_txt[0]))
static u8 g_txt_tramp[16];
u32 __attribute__((used)) g_help_ret;
__attribute__((naked)) static void txt_stub(void) {
    __asm__ volatile(
        "movl 4(%esp), %eax\n\t"
        "subl $0x7C0F0600, %eax\n\t"
        "cmpl $8, %eax\n\t"
        "jae 1f\n\t"
        "movl _g_help_tab(,%eax,4), %eax\n\t"
        "ret $4\n\t"
        "1:\n\t"
        "jmp *_g_txt_tramp_p\n\t");
}
u32 __attribute__((used)) g_help_tab[8];
u32 __attribute__((used)) g_txt_tramp_p;
static void install_help_hook(void) {
    u8 *p = (u8 *)0x0060FB40u; u32 old;
    static const u8 want[8] = { 0x8B, 0x51, 0x04, 0xB8, 0x00, 0x10, 0x00, 0x00 };
    for (int k = 0; k < 8; k++) if (p[k] != want[k]) { put("HELP: text lookup bytes differ, F6 off\r\n"); return; }
    for (u32 i = 0; i < 8; i++) g_help_tab[i] = (u32)(i < HELP_N ? g_help_txt[i] : "");
    for (int k = 0; k < 8; k++) g_txt_tramp[k] = want[k];
    g_txt_tramp[8] = 0xE9; *(u32 *)(g_txt_tramp + 9) = 0x0060FB48u - ((u32)g_txt_tramp + 13);
    VirtualProtect(g_txt_tramp, sizeof(g_txt_tramp), 0x40, &old);
    g_txt_tramp_p = (u32)g_txt_tramp;
    put(detour(0x0060FB40u, 8, (void *)txt_stub) ? "HELP: F6 help installed\r\n" : "HELP: hook FAILED\r\n");
}
static void help_key(u32 now) {
    static int was; static u32 last;
    if (!g_txt_tramp_p) return;
    int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd && !chat_busy();
    int down = fg && (GetAsyncKeyState(0x75 /* VK_F6 */) & 0x8000) ? 1 : 0, edge = down && !was; was = down;
    if (!edge || now - last < 500 || g_reload_t || g_dark || cs_playing()) return;
    last = now;
    u32 hud = 0x006BF980u;
    ((void(THISCALL *)(u32))0x005F99B0u)(hud);
    for (u32 i = 0; i < HELP_N; i++) ((void(THISCALL *)(u32, u32))0x005F9A00u)(hud, HELP_ID0 + i);
    ((void(THISCALL *)(u32, u32))0x005F9CE0u)(hud, 6000);
    put("HELP: F6 shown\r\n");
}

/* 0.335 (user's idea): during a camera dialogue of the host's (DIALOG_BEGIN replayed here) the client walked away, the
   scene checkpoint wait came up and the dialogue camera stuck. Every 2 s, while the dialogue is on, the client (on foot)
   is put 1.5 m beside the host when it is more than 3 m away. Ends with DIALOG_END, a scene change or after 5 min. */
static void dlg_tp_tick(u32 now) {
    static u32 last, lm;
    if (g_role != 1 || !g_dlgtp_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (m != lm) { if (lm) { g_dlgtp_t = 0; lm = m; return; } lm = m; }
    if ((int)(now - g_dlgtp_t) > 300000) { g_dlgtp_t = 0; put("DLGTP: no dialogue end in 5 min, stopped\r\n"); return; }
    if ((int)(now - last) < 1000) return;   /* 0.345: 2 s -> 1 s */
    last = now;
    if (!me || rdf(me + 0x98) || g_dark || g_reload_t || !g_rx || now - g_tb > 2000) return;
    float *p = (float *)(me + 0x24);
    float dx = p[0] - g_rpos[0], dz = p[2] - g_rpos[2];
    if (dx * dx + dz * dz < 9.0f) return;
    float tgt[3] = { g_rpos[0] + 1.5f, g_rpos[1] + 0.3f, g_rpos[2] };
    tp_me(me, tgt, "DLGTP");
}
/* 0.361: the inventory screens (built on human+0x480 by 0x5E2A90, called at 0x59015A / 0x592028 / 0x592C7C) paused
   the world like ESC did: DL 0 -> 1 there too. The action menu (Pick up / Use, 0x594887) is left as it is. */
static void install_inv_nopause(void) {
    static int done; if (done) return; done = 1;
    static const u32 sites[3] = { 0x0059014Eu, 0x0059201Cu, 0x00592C70u };
    int n = 0;
    for (int i = 0; i < 3; i++) {
        u8 *p = (u8 *)sites[i]; u32 old;
        if ((p[0] == 0x30 || p[0] == 0x32) && p[1] == 0xD2 && p[2] == 0x8B && p[3] == 0xC8 && VirtualProtect(p, 2, 0x40, &old)) {
            p[0] = 0xB2; p[1] = 0x01; VirtualProtect(p, 2, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 2); n++;
        }
    }
    put("INV: "); putn((u32)n); put(" of 3 inventory screens no longer pause the game\r\n");
}
static void install_race_esc_nopause(void) {
    u8 *p = (u8 *)0x0054973Eu; u32 old;
    if ((p[0] == 0x30 || p[0] == 0x32) && p[1] == 0xD2 && *(u8 *)0x0054974Au == 0xE8 && VirtualProtect(p, 2, 0x40, &old)) {
        p[0] = 0xB2; p[1] = 0x01;
        VirtualProtect(p, 2, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 2);
        put("ESC: the race pause menu no longer pauses the game\r\n");
    } else put("ESC: race menu call site unexpected, left as is\r\n");
}
static void install_path_hook(void) {   /* 0.384 */
    u8 *a = (u8 *)0x004AC004u;
    g_path_fn = (u32)path_wrap;
    if (a[0] == 0xE8 && 0x004AC004u + 5 + *(int *)(a + 1) == 0x0055B710u) { call_site(0x004AC004u, 5, (void *)path_stub); put("PATH: driver path hook installed\r\n"); }
    else put("PATH: driver path call site unexpected\r\n");
}
static void install_cs_hook(void) {
    static const u8 pr[10] = { 0xB9, 0x00, 0x79, 0x64, 0x00, 0xE8, 0xB5, 0xF8, 0xFD, 0xFF };
    int ok = 1; for (int k = 0; k < 10; k++) if (((u8 *)0x005BE9E1u)[k] != pr[k]) ok = 0;
    put(ok && detour(0x005BE9E1u, 10, (void *)cs_skip_stub) ? "CUTSCENE: skip hook installed\r\n" : "CUTSCENE: skip hook NOT installed (bytes)\r\n");
    static const u8 pf[9] = { 0xB9, 0x00, 0x79, 0x64, 0x00, 0x8B, 0x54, 0x24, 0x10 };
    ok = 1; for (int k = 0; k < 9; k++) if (((u8 *)0x005BE8EFu)[k] != pf[k]) ok = 0;
    put(ok && detour(0x005BE8EFu, 9, (void *)frame_stub) ? "CUTSCENE: frame hook installed\r\n" : "CUTSCENE: frame hook NOT installed (bytes)\r\n");
}
/* ---- 0.197: leaving a scene together (garage exit -> city) ----
   Most missions start in the garage behind the bar; a script ("load do mise09-mesto") runs CHANGE_MISSION (op 52) when a
   player drives out, and the city loads. The host holds that command (WAIT path, ip not advanced) until both players are
   within 25 m of each other (SA:COOP style "be at the same place"); both see why at the bottom of the screen. No hold
   when the client is not heard from, or during a cutscene.
   Each side also reports how it is leaving (on foot / riding with the other / at the wheel of a car, with its model).
   At the CHANGE_MISSION both freeze that; after the load the client's own car (cc_tick) is built from the client's model,
   or not at all when the client rode with the host (it rides in the host's car, as the seat rules already do). */
#define ZONE_R 10.0f   /* 0.198: 25 m let a player standing at the back of the garage count as "here" */
static u32 g_zone_t, g_zone_last, g_zone_dist;
/* 0.458 (user): mise17-vezeni, the sewer: the host climbs the far ladder, "load mise17-vezeni" fades both to black and
   reaches CHANGE_MISSION; the client was 43 m away (it had dropped into the sewer elsewhere) and could not move in the
   black: "Both players must be at the exit" for ever. The new scene places both anyway: that exit does not wait. */
static int vezi_on(void);
static int vezeni_exit(u8 *script) {
    /* 0.476 (user): mise17-vezeni, the prison gate after Politik: "load mise17-mesto" fades (CSZONE: both met within 10 m),
       then HUMAN_FORCE_SETTOCAR puts the host in its car 30 m on and the CHANGE_MISSION waited for the client in the dark
       (log: 10 s, until the client pressed F10). That exit does not wait either. */
    if (vezi_on() && lstrcmpiA(script_owner_name(script), "load mise17-mesto") == 0) {
        static u32 lg2; if (GetTickCount() - lg2 > 5000) { lg2 = GetTickCount(); put("ZONE: mise17-vezeni prison gate exit: the scene change does not wait for the client\r\n"); }
        return 1;
    }
    if (lstrcmpiA(script_owner_name(script), "load mise17-vezeni") != 0) return 0;
    static u32 lg; if (GetTickCount() - lg > 5000) { lg = GetTickCount(); put("ZONE: mise17-vezeni sewer exit: the scene change does not wait for the client\r\n"); }
    return 1;
}
static int zone_hold(void) {
    /* 0.422 (user): mise15-mesto, the port: both met at the checkpoint, its fade moved the host 129 m on, then the scene
       exit waited for both within 10 m (the client in the dark could not walk there). Within 30 s of such a meeting the
       scene exit does not wait (this mission only). */
    if (g_csz_both_t && GetTickCount() - g_csz_both_t < 30000 && chase_part()) {
        static u32 lg; if (GetTickCount() - lg > 5000) { lg = GetTickCount(); put("ZONE: mise15-mesto, both met at the checkpoint just now: the scene exit does not wait\r\n"); }
        return 0;
    }
    if (g_role != 0 || g_sock == 0xFFFFFFFFu) return 0;
    u32 now = GetTickCount();
    float *me = player_pos();
    int fresh = g_rx && now - g_tb < 3000;
    if (g_zone_last && now - g_zone_last > 2000) g_zone_t = 0;   /* a new wait */
    if (!me || !fresh || cs_playing() || (g_cs_peer_t && now - g_cs_peer_t < 1000 && (g_cs_peer.playing || g_cs_peer.waiting))) {
        if (g_zone_t) put("ZONE: going on (the other player is not in play)\r\n");
        g_zone_t = 0; g_zone_last = 0; return 0;
    }
    float dx = me[0] - g_rpos[0], dy = me[1] - g_rpos[1], dz = me[2] - g_rpos[2], d2 = dx * dx + dy * dy + dz * dz;
    g_zone_dist = (u32)x87_sqrt(d2);
    g_zone_last = now;
    if (!g_zone_t) {
        g_zone_t = now;
        put("ZONE: CHANGE_MISSION reached, the players are "); putn(g_zone_dist); put(" m apart: waiting until both are within 10 m\r\n");
        hud_text("Both players must be here to continue");
    }
    float zr = ZONE_R;
    /* 0.380 (user): mise12-garage's exit: detector_vstup fades and stops the truck BEFORE this CHANGE_MISSION: the host sat in
       the black, locked, the client 53 m away saw black too and could not drive over: both stuck. There: 60 m. */
    if (garage_on()) zr = 60.0f;
    if (d2 < zr * zr) {
        put("ZONE: both players here ("); putn(g_zone_dist); put(" m) after "); putn(now - g_zone_t); put(" ms, loading\r\n");
        g_zone_t = 0; g_zone_last = 0; return 0;
    }
    { static u32 lt; if (now - lt > 5000) { lt = now; put("ZONE: still waiting, "); putn(g_zone_dist); put(" m apart\r\n"); } }
    return 1;
}
static int near_oslava(void) {
    float *p = player_pos();
    if (!(p && (p[0] + 1775.1f) * (p[0] + 1775.1f) + (p[2] - 27.6f) * (p[2] - 27.6f) < 1600.0f)) return 0;
    /* 0.328: the celebration is at Salieri's bar: the bar's back door (mise06-mesto "load do mise07-sara") faded the host
       alone. Only in the scene that has "animace_oslava" (mise06-oslava's one script). */
    static u32 lt, lm, yes; u32 now = GetTickCount(), g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (m != lm || now - lt > 2000) {
        lm = m; lt = now; yes = 0;
        static u32 acts[2048]; u32 n = npc_list_game(m, acts, 2048);
        for (u32 i = 0; i < n && !yes; i++) { u32 f = rdf(acts[i] + 0x68); if (okp(f, 0x104) && lstrcmpiA(frame_name(f), "animace_oslava") == 0) yes = 1; }
    }
    return yes != 0;
}
/* 0.289: a "Both players must be..." wait is on (host: its own holds; client: the host's state packet) */
static int checkpoint_wait(u32 now) {
    /* only the cutscene checkpoint ("...at the checkpoint"), not a scene exit (CHANGE_MISSION carries the car on) */
    if (g_role == 0) return (g_csz_t && now - g_csz_seen < 2000) || (g_samhint_t && now - g_samhint_t < 2000);
    if (g_role == 1) return g_cs_peer_t && now - g_cs_peer_t < 2000 && (g_cs_peer.pad2 & 0xC0000000u) == 0xC0000000u;
    return 0;
}
static const char *zone_text(u32 dist) { (void)dist; return "Both players must be at the exit"; }   /* 0.202: no distance */
typedef struct { u32 magic, mode; char model[40]; char cname[32]; } pkt_carry;   /* 0.198: + my car's frame name */
static u32 g_my_mode, g_peer_mode, g_peer_mode_t, g_carry_my, g_carry_peer, g_carry_t;
static char g_my_model[40], g_peer_model[40], g_carry_my_model[40], g_carry_peer_model[40], g_my_cname[32], g_peer_cname[32];
static void car_model_name(u32 car, char *out) {
    out[0] = 0;
    u32 f = car ? rdf(car + 0x68) : 0;
    const char *path = okp(f, 0x160) ? (const char *)rdf(f + 0x154) : 0;
    if (!path || IsBadReadPtr(path, 4)) return;
    const char *base = path; for (const char *q = path; *q && q - path < 200; q++) if (*q == '\\') base = q + 1;
    int k = 0; for (; k < 39 && base[k]; k++) out[k] = base[k]; out[k] = 0;
}
static void carry_tick(u32 me, u32 now) {
    static u32 last;
    u32 car = rdf(me + 0x98);
    if (car && (rdf(car + 0x10) != 4 || rdf(car) != 0x00623618u)) car = 0;
    u32 mode = !car ? 0 : (rdf(me + 0xAC) != 0 ? 1 : 2);
    if (mode == 2) car_model_name(car, g_my_model); else g_my_model[0] = 0;
    g_my_cname[0] = 0;
    if (mode == 2) { const char *nm = frame_name(rdf(car + 0x68)); int k = 0; if (nm && !IsBadReadPtr(nm, 4)) for (; k < 31 && nm[k]; k++) g_my_cname[k] = nm[k]; g_my_cname[k] = 0; }
    if (mode == 2 && g_my_cname[0] && !(g_peer_mode == 2 && lstrcmpiA(g_my_cname, g_peer_cname) == 0) && !(g_role == 0 && g_keep_cname[0] && lstrcmpiA(g_my_cname, g_keep_cname) == 0)) for (int k = 0; k < 32; k++) g_last_wheel[k] = g_my_cname[k];   /* 0.211 */
    if (mode != g_my_mode) { put("CARRY: I am now "); put(mode == 0 ? "on foot" : mode == 1 ? "riding" : "at the wheel of "); if (mode == 2) putsafe(g_my_model, 39); put("\r\n"); }
    g_my_mode = mode;
    if (g_sock == 0xFFFFFFFFu || now - last < 500) return;
    last = now;
    pkt_carry pk; pk.magic = CARRY_MAGIC; pk.mode = mode; for (int k = 0; k < 40; k++) pk.model[k] = g_my_model[k];
    for (int k = 0; k < 32; k++) pk.cname[k] = g_my_cname[k];
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
}
static void carry_recv(void *buf, int len) {
    if (len != (int)sizeof(pkt_carry)) return;
    pkt_carry *pk = (pkt_carry *)buf;
    if (pk->mode > 2) return;
    g_peer_mode = pk->mode; for (int k = 0; k < 39; k++) g_peer_model[k] = pk->model[k]; g_peer_model[39] = 0;
    for (int k = 0; k < 31; k++) g_peer_cname[k] = pk->cname[k]; g_peer_cname[31] = 0;
    g_peer_mode_t = GetTickCount();
}
/* 0.357: client, 6..60 s into a scene: still "on a car's bed" (seat -1) in a car the host is not in, and more than 50 m
   from the host: off it and next to the host (once per scene) */
static void bed_fix(u32 now) {
    static u32 done_scene;
    if (g_role != 1 || !g_scene_t || done_scene == g_scene_t || now - g_scene_t < 6000 || now - g_scene_t > 60000) return;
    if (g_dark || g_reload_t || cs_playing() || !g_rx || now - g_tb > 2000) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, car = me ? rdf(me + 0x98) : 0, cf = car ? rdf(car + 0x68) : 0;
    if (!car || rdf(me + 0xAC) != 0xFFFFFFFFu || !okp(cf, 0x130)) return;
    if (g_peer_car == car && now - g_peer_car_t < 2000) return;   /* the host rides it too */
    float *p = (float *)(me + 0x24), dx = p[0] - g_rpos[0], dz = p[2] - g_rpos[2];
    if (dx * dx + dz * dz < 2500.0f) return;
    done_scene = g_scene_t;
    ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
    put("BEDFIX: still on a car's bed in the new scene, far from the host: off it"); put(rdf(me + 0x98) ? " (FAILED)\r\n" : "\r\n");
    if (!rdf(me + 0x98)) { float t[3] = { g_rpos[0] + 1.5f, g_rpos[1] + 0.5f, g_rpos[2] }; tp_me(me, t, "BEDFIX"); }
}
static void carry_freeze(const char *why) {
    /* 0.373: a "the client's own car will follow" request still pending at the mission change is dropped. mise11-vila's end
       seated the host at the wheel of "g_car_3" right before CHANGE_MISSION; the request crossed into mise11-mesto and
       a "coop_car" copy was built next to the host (the client's car: the host could not drive it, the client never saw
       it), while the real car stood where the script put it. */
    if (g_cc_req_t && g_cc_done_src != g_cc_src) { g_cc_req_t = 0; g_cc_done_src = g_cc_src; put("CC: pending car request dropped at the mission change\r\n"); }
    /* 0.410 (user): any kept / pending Tommy is dropped, not only my own snapshot: the host's .cl from the menu load of
       mise14-parnik (sailor, energy 200) was applied again in mise15-saliery (max 400: the client at half health) and
       written into that mission's .cl */
    if (g_role == 1 && g_cls_have_t) { g_cls_have_t = 0; g_cls_have_own = 0; put("CLSAVE: mission change: the kept Tommy is dropped (the change carries me as I am)\r\n"); }   /* 0.406 */
    u32 now = GetTickCount();
    if (g_carry_t && now - g_carry_t < 5000) return;   /* once per change */
    if (g_role == 1) {   /* 0.471 */
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
        if (me && *(float *)(me + 0x644) > 0.0f) { g_cm_e = *(float *)(me + 0x644); g_cm_e_t = now | 1; put("ENCARRY: my energy at the mission change "); putf(g_cm_e); put("\r\n"); }
    }
    int pf = g_peer_mode_t && now - g_peer_mode_t < 3000;
    g_carry_my = g_my_mode; g_carry_peer = pf ? g_peer_mode : 0;
    /* 0.445 (user): mise16-mesto -> mise16-krajina: the next scene starts with the chase going on (the car moving). The
       client, put on foot by 0.402 or left behind, fell through the world there. Now the client is seated in the host's
       car right before the change, any free seat but the wheel (out of its own car the CC way: 0x41D810 then 0x57E020),
       and rides along into the next scene (carry mode 1). The host's scene exit no longer waits for both there. */
    /* 0.489 (user): mise18-pristav -> mise18-mesto with the client riding in the host's truck: the client's copy of the
       truck was carried too and the load put it (renamed "TruckB_") at 0,0,0, out of the map, with the client in it.
       The client gets out right before the change: no car is carried, it arrives on foot at the start. */
    if (g_cm_m18m && g_role == 1) {
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, c = me ? rdf(me + 0x98) : 0, cf = c ? rdf(c + 0x68) : 0;
        if (c && okp(cf, 0x130)) { ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf); g_my_mode = 0; put("M18M: out of the car for the load (no car carried)\r\n"); }
        g_carry_my = 0;
    }
    if (g_cm_m16k) {
        if (g_role == 1) {
            u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, hc = g_peer_car;
            if (me && *(float *)(me + 0x644) > 0.0f && hc && now - g_peer_car_t < 3000 && okp(hc, 0x2300) && rdf(hc) == 0x00623618u && rdf(me + 0x98) != hc) {
                u32 b = rdf(hc + 0x21CC), e = rdf(hc + 0x21D0), ns = b && e > b ? (e - b) / 0xA0 : 0; int seat = -1;
                for (u32 k = 1; k < ns && k < 8 && seat < 0; k++) if (!rdf(b + k * 0xA0 + 0x10)) seat = (int)k;
                if (seat < 0) put("M16K: no free seat in the host's car\r\n");
                else {
                    u32 mc = rdf(me + 0x98);
                    if (mc && okp(mc, 0x2300) && rdf(mc) == 0x00623618u) { ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(mc, 0, rdf(me + 0xAC), 0); if (mc == g_cc_car) g_cc_car = 0; }
                    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, hc, (u32)seat);
                    int ok = rdf(me + 0x98) == hc;
                    put("M16K: into the host's car for the load, seat "); putn((u32)seat); put(ok ? " (ok)\r\n" : " (NOT in it)\r\n");
                    if (ok) { g_carry_my = 1; g_my_mode = 1; if (mc && mc != hc && okp(mc, 0x2300)) cc_park(mc); }
                }
            } else if (me && rdf(me + 0x98) == hc && hc) { g_carry_my = 1; put("M16K: already in the host's car\r\n"); }
            else put("M16K: the host's car is not known here, nothing done\r\n");
        } else if (g_carry_peer == 2) g_carry_peer = 1;   /* host: the client rides with me */
    }
    for (int k = 0; k < 40; k++) { g_carry_my_model[k] = g_my_model[k]; g_carry_peer_model[k] = pf ? g_peer_model[k] : 0; }
    g_carry_t = now ? now : 1;
    g_carry_garage = garage_on();   /* 0.378 */
    g_from_pristav = pristav_on();   /* 0.425 */
    g_cls_menu_cm = 1;   /* 0.432 */
    g_carry_mark_t = now | 1;   /* 0.382 */
    if (g_role == 1) g_reseat_t = g_carry_t;   /* 0.201 */
    g_keep_mode = g_role == 1 ? g_carry_my : g_carry_peer;   /* 0.202 */
    for (int k = 0; k < 40; k++) g_keep_model[k] = g_role == 1 ? g_carry_my_model[k] : g_carry_peer_model[k];
    for (int k = 0; k < 32; k++) g_keep_cname[k] = g_role == 1 ? g_my_cname[k] : g_peer_cname[k];   /* 0.209 */
    /* 0.402 (user): a checkpoint (any mission change but a garage exit) reached with the client at the wheel of a car the
       host is not riding in: the client is taken out of it, the car goes away, and its name is kept (memory, the save's
       .cc as mode 3, savecocl\coopcar_last.txt). The game carried that car into the next scene and the client's camera
       stayed with it in an empty street while the client itself stood by the host. Garage exits keep the old carry. */
    {   int cl_drv = g_role == 1 ? g_carry_my : g_carry_peer, ho = g_role == 1 ? g_carry_peer : g_carry_my;
        g_ej_model[0] = 0; g_ej_cname[0] = 0;   /* 0.439: the last checkpoint's car is forgotten unless this one ejects again */
        if (cl_drv == 2 && ho != 1 && !g_cm_garage_exit && !g_carry_garage) {
            const char *md = g_role == 1 ? g_carry_my_model : g_carry_peer_model, *cn = g_role == 1 ? g_my_cname : g_peer_cname;
            for (int k = 0; k < 40; k++) g_ej_model[k] = md[k]; g_ej_model[39] = 0;
            for (int k = 0; k < 32; k++) g_ej_cname[k] = cn[k]; g_ej_cname[31] = 0;
            if (g_role == 1) {
                u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, car = me ? rdf(me + 0x98) : 0, cf = car ? rdf(car + 0x68) : 0;
                if (car && okp(car, 0x2200) && rdf(car) == 0x00623618u && okp(cf, 0x130)) {
                    ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
                    put(rdf(me + 0x98) ? "EJECT: out of my car FAILED\r\n" : "EJECT: out of my car at the checkpoint\r\n");
                    if (!rdf(me + 0x98)) { if (car == g_cc_car) g_cc_car = 0; cc_park(car); }
                }
                HANDLE h = CreateFileA("savecocl\\coopcar_last.txt", 0x40000000u, 0, 0, 2, 0x80, 0);
                if (h != (HANDLE)-1 && h) { u32 w = 0, l1 = 0, l2 = 0; while (l1 < 39 && g_ej_model[l1]) l1++; while (l2 < 31 && g_ej_cname[l2]) l2++;
                    WriteFile(h, g_ej_model, l1, &w, 0); WriteFile(h, "\r\n", 2, &w, 0); WriteFile(h, g_ej_cname, l2, &w, 0); WriteFile(h, "\r\n", 2, &w, 0); CloseHandle(h); }
                g_carry_my = 0;
                ej_arm(g_scene_t, "checkpoint");   /* 0.439 (user): the car is made again in the next scene */
            } else g_carry_peer = 0;
            g_keep_mode = 0; g_keep_model[0] = 0; g_keep_cname[0] = 0;
            put("EJECT: the client's car \""); putsafe(g_ej_cname, 31); put("\" model \""); putsafe(g_ej_model, 39); put("\" kept by name, not carried\r\n");
        }
    }
    if (g_role == 0) {   /* 0.338: the seat plan for the next scene and its Retries */
        int d = g_carry_my == 2 ? 0 : g_carry_peer == 2 ? 1 : -1;
        g_spl_driver = d;
        HANDLE h = CreateFileA("savecoop\\coopseat.txt", 0x40000000u, 0, 0, 2 /* CREATE_ALWAYS */, 0x80, 0);
        if (h != (HANDLE)-1 && h) { char b[2] = { (char)(d < 0 ? 'n' : '0' + d), '\n' }; u32 w = 0; WriteFile(h, b, 2, &w, 0); CloseHandle(h); }
        put("SEATPLAN: next scene: "); put(d == 0 ? "the host drives" : d == 1 ? "the client drives" : "nobody drives (no plan)"); put("\r\n");
    }
    if (g_role == 1 && g_carry_peer == 0) {
        /* 0.357: standing on a car's bed (+0x98 = the car, seat -1: mise09-krajina's truck) while the host goes on foot:
           off it first. The game carried me with the truck into the next scene (mise09-mesto), at the old truck's
           place in the void: the truck fell, I died, Retry, the same again. */
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, car = me ? rdf(me + 0x98) : 0, cf = car ? rdf(car + 0x68) : 0;
        if (car && rdf(me + 0xAC) == 0xFFFFFFFFu && okp(cf, 0x130)) {
            ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
            put(rdf(me + 0x98) ? "CARRY: off the car's bed FAILED\r\n" : "CARRY: off the car's bed before the mission change (the host is on foot)\r\n");
            if (!rdf(me + 0x98)) g_carry_my = 0;
        }
    }
    inv_log_me(g_role == 1 ? "client, at the mission change" : "host, at the mission change");
    put("CARRY: "); put(why); put(": me "); putn(g_carry_my); put(" \""); putsafe(g_carry_my_model, 39);
    put("\", other player "); putn(g_carry_peer); put(" \""); putsafe(g_carry_peer_model, 39); put("\"\r\n");
}
/* 0.281: Clark motel (mise04-*): the intro cutscene drives the car the host arrives in to the pump (-2.69, 6.24);
   cut short (skipped here, or by the other side, or joined late) it stays on the road. At the end of any cutscene in the
   first 90 s of the mission: the car I sit in at the wheel goes to the pump if it is 3..120 m from it. (0.272 did this
   only on my own skip with "FordA".) */
/* 0.378 (user): mise12-garage: detector_posledni_grupa puts "fordtFor2" (Bolt Ace Fordor, fordtFor11.i3d) at
   "posledni_grupa_auto_schody", right in front of the stairs (2.13, -120.30): NPCs get stuck on it. Host only: 5 s after
   it stands there (no driver), 15 m back (against its heading), same height and heading. PCD carries it to the client. */
static int pcd_name_ok(const char *nm);
/* 0.387 (user): mise12-mesto (the truck to the warehouse, known by "detector_hlasky_auto"): after an F3 Retry Paulie stood
   by the truck, never got in (the client's car is made next to it) and walked off to the objective on foot. Host, once per
   scene: at the wheel of "ForApic", Paulie on foot within 25 m for 3 s, seat 1 free -> Paulie put in seat 1. */
static void mesto_paulie_tick(u32 now) {
    /* 0.389 (user): within 50 m, 2 s on foot, checked again every 5 s for the whole mission (he also got out when the truck
       stopped and ran off) */
    static u32 lm, lchk, on, since, last_try, nlog;
    if (g_role != 0 || cs_playing() || g_dark || g_reload_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!m || !me) return;
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 22) && lstrcmpiA(nm, "detector_hlasky_auto") == 0) on = 1; } }
    }
    if (!on || !g_scene_t || now - g_scene_t < 2000) return;
    u32 car = rdf(me + 0x98);
    if (!car || !okp(car, 0x2300) || rdf(car) != 0x00623618u || rdf(me + 0xAC) != 0 || rdf(me + 0x40C) != 9) { since = 0; return; }
    const char *cn = frame_name(rdf(car + 0x68)); if (!cn || lstrcmpiA(cn, "ForApic") != 0) { since = 0; return; }
    static u32 pa_c, pa_m, pa_s;
    u32 pa = (pa_m == m && pa_s == g_scene_t && okp(pa_c, 0x700) && rdf(pa_c) == 0x00625090u) ? pa_c : 0;   /* a Retry keeps the mission object: the scene too */
    if (!pa) {
        u32 acts[512], n = npc_list(m, acts, 512);
        for (u32 i = 0; i < n && !pa; i++) { u32 h = acts[i]; if (okp(h, 0x700) && rdf(h + 0x10) == 27) { const char *hn = frame_name(rdf(h + 0x68)); if (hn && lstrcmpiA(hn, "Paulie") == 0) pa = h; } }
        pa_c = pa; pa_m = m; pa_s = g_scene_t;
    }
    if (!pa || *(float *)(pa + 0x644) <= 0.0f) { since = 0; return; }
    if (rdf(pa + 0x98) == car) { since = 0; return; }   /* in */
    float *pw = (float *)(pa + 0x24), *cw = (float *)(rdf(car + 0x68) + 0x40), dx = pw[0] - cw[0], dz = pw[2] - cw[2];
    u32 st = rdf(pa + 0x40C);
    if (rdf(pa + 0x98) || (st != 1 && st != 2) || dx * dx + dz * dz > 50.0f * 50.0f) { since = 0; return; }
    if (!since) { since = now | 1; return; }
    if (now - since < 2000 || (last_try && now - last_try < 5000)) return;
    last_try = now | 1; since = 0;
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), ns = b && e > b ? (e - b) / 0xA0 : 0;
    if (ns < 2 || rdf(b + 0xA0 + 0x10)) { if (nlog++ < 20) put("PAULIE: seat 1 of the truck is taken: left\r\n"); return; }
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(pa, car, 1);
    if (nlog++ < 40) { put("PAULIE: on foot near the truck: put in seat 1"); put(rdf(pa + 0x98) == car ? " (ok)\r\n" : " (FAILED)\r\n"); }
}
static void garage_car_tick(u32 now) {
    static u32 seen_t, lscene; static int moved;
    if (g_role != 0 || cs_playing() || g_dark) return;
    if (g_scene_t != lscene) { lscene = g_scene_t; seen_t = 0; moved = 0; }
    static u32 lchk; if (now - lchk < 500) return; lchk = now;
    if (!garage_on()) return;
    u32 gg = rdf(0x0063788Cu), mm = gg ? rdf(gg + 0x24) : 0;
    u32 acts[512], n = mm ? npc_list(mm, acts, 512) : 0, car = 0;
    for (u32 i = 0; i < n; i++) {
        u32 c = acts[i];
        if (!okp(c, 0x2300) || rdf(c) != 0x00623618u || rdf(c + 0x10) != 4) continue;
        u32 f = rdf(c + 0x68); const char *cn = okp(f, 0x130) ? frame_name(f) : 0;
        if (cn && lstrcmpiA(cn, "fordtFor2") == 0) { car = c; break; }
    }
    if (!car) return;
    u32 f = rdf(car + 0x68); float *w = (float *)(f + 0x40), *z = (float *)(f + 0x30);
    float dx = w[0] - 2.13f, dz = w[2] - (-120.30f);
    u32 b = rdf(car + 0x21CC); int driven = okp(b, 0xA0) && rdf(b + 0x10);
    if (dx * dx + dz * dz > 2.5f * 2.5f || driven) { seen_t = 0; return; }
    if (!seen_t) { seen_t = now | 1; put("GCAR: \"fordtFor2\" stands at the stairs: moved away in 5 s\r\n"); return; }
    if (now - seen_t < 5000 || moved > 3) return;
    moved++;
    float hl = z[0] * z[0] + z[2] * z[2], inv = 1.0f;
    if (hl > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * hl * r * r); inv = r; }
    float tgt[3] = { w[0] - z[0] * inv * 15.0f, w[1] + 0.2f, w[2] - z[2] * inv * 15.0f };
    u32 par = rdf(f + 0x120); float pw[3] = { 0, 0, 0 };
    if (okp(par, 0x50)) { pw[0] = *(float *)(par + 0x40); pw[1] = *(float *)(par + 0x44); pw[2] = *(float *)(par + 0x48); }
    float loc[3] = { tgt[0] - pw[0], tgt[1] - pw[1], tgt[2] - pw[2] };
    { float *ap = (float *)(car + 0x24); ap[0] = tgt[0]; ap[1] = tgt[1]; ap[2] = tgt[2]; }
    ((frame_set_pos_t)FN_SET_POS)(f, loc);
    ((frame_update_t)vfn(f, 0x18))(f);
    { u32 sc = gg ? rdf(gg + 0x10) : 0; if (sc && rdf(sc)) ((void(THISCALL *)(u32, u32))0x0047ADF0u)(sc, f); }
    ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
    ((void(THISCALL *)(u32))0x00422EE0u)(car);
    seen_t = 0;
    put("GCAR: \"fordtFor2\" moved 15 m back to "); putf(tgt[0]); put(" "); putf(tgt[1]); put(" "); putf(tgt[2]); put("\r\n");
}
static void cs_end_place_car(u32 now) {
    /* 0.283: after a Retry the mission object stays the same (g_mission_t_any not renewed): 90 s from the mission start
       as each side sees it (host: its epoch, client: when its player appeared) */
    u32 st = g_role == 0 ? g_epoch_t : g_my_start_t;
    if (!st) st = g_mission_t_any;
    if (g_role < 0 || !st || now - st > 90000 || !mission_is("mise04-")) { if (g_role >= 0 && st && now - st <= 90000) put("CSSKIP: not a mise04 mission here\r\n"); return; }
    u32 gg = rdf(0x0063788Cu), mm = gg ? rdf(gg + 0x24) : 0, me = mm ? rdf(mm + 0xE4) : 0, car = me ? rdf(me + 0x98) : 0;
    u32 cf = car && okp(car, 0x2200) && rdf(car + 0x10) == 4 ? rdf(car + 0x68) : 0;
    if (g_role == 0 && cf && rdf(me + 0xAC) == 0) {
        float *w = (float *)(cf + 0x40), dx = w[0] - (-2.69f), dz = w[2] - 6.24f, d2 = dx * dx + dz * dz;
        if (d2 > 9.0f && d2 < 120.0f * 120.0f) { float tgt[3] = { -2.69f, w[1], 6.24f }; tp_me(me, tgt, "CSSKIP: intro over, my car to the motel's pump"); }
        return;
    }
    /* already out of it (the script lets Tommy out at the end): the mission's "FordA", nobody in it. The client does the
       same with its own copy (a parked car is not streamed). */
    if (g_role == 1 && cf) return;
    u32 acts[512], n = mm ? npc_list(mm, acts, 512) : 0;
    for (u32 i = 0; i < n; i++) {
        u32 c = acts[i];
        if (!okp(c, 0x2300) || rdf(c) != 0x00623618u || rdf(c + 0x10) != 4) continue;
        u32 f = rdf(c + 0x68); const char *cn = okp(f, 0x130) ? frame_name(f) : 0;
        if (!cn || lstrcmpiA(cn, "FordA") != 0) continue;
        u32 b = rdf(c + 0x21CC); if (okp(b, 0xA0) && rdf(b + 0x10)) break;
        float *w = (float *)(f + 0x40), dx = w[0] - (-2.69f), dz = w[2] - 6.24f, d2 = dx * dx + dz * dz;
        if (!(d2 > 9.0f && d2 < 120.0f * 120.0f)) break;
        u32 par = rdf(f + 0x120); float pw[3] = { 0, 0, 0 };
        if (okp(par, 0x50)) { pw[0] = *(float *)(par + 0x40); pw[1] = *(float *)(par + 0x44); pw[2] = *(float *)(par + 0x48); }
        float tgt[3] = { -2.69f, w[1], 6.24f }, loc[3] = { tgt[0] - pw[0], tgt[1] - pw[1], tgt[2] - pw[2] };
        { float *ap = (float *)(c + 0x24); ap[0] = tgt[0]; ap[1] = tgt[1]; ap[2] = tgt[2]; }
        ((frame_set_pos_t)FN_SET_POS)(f, loc);
        ((frame_update_t)vfn(f, 0x18))(f);
        { u32 sc = gg ? rdf(gg + 0x10) : 0; if (sc && rdf(sc)) ((void(THISCALL *)(u32, u32))0x0047ADF0u)(sc, f); }
        ((void(THISCALL *)(u32, u32))0x004C31E0u)(c + 0x70, 0);
        ((void(THISCALL *)(u32))0x00422EE0u)(c);
        put("CSSKIP: intro over, \"FordA\" (empty) to the motel's pump\r\n");
        break;
    }
}
static void cs_tick(u32 now) {
    static u32 last, lt;
    int playing = cs_playing();
    int fresh = g_cs_peer_t && now - g_cs_peer_t < 1000;
    int waiting = g_cs_hold_last && now - g_cs_hold_last < 500;
    if (g_ovl_cs && !waiting) { g_ovl_cs = 0; g_ovl_text = "Waiting for host..."; }
    static u32 play_t;   /* 0.501 (user): when my cutscene began */
    static u32 g_cs_lock_ms = 8000;   /* 0.513: galery 8 s, motel intro 10 s */
    /* 0.502 (user): only the first cutscene of the mise20-galery scene (each load / Retry) */
    { static int was; static u32 csc; if (was && !playing) { g_cs_end_t = now; g_cs_end_t_pub = now | 1; cs_end_place_car(now); }
      if (!was && playing) { play_t = 0; if (csc != g_scene_t) { csc = g_scene_t; if (galery_on()) { play_t = now | 1; g_cs_lock_ms = 8000; } else if (mission_is("mise04-krajina") && mission_is("mise04-mesto")) { play_t = now | 1; g_cs_lock_ms = 10000; put("CUTSCENE: the motel intro: no skip for 10 s\r\n"); } } }   /* 0.513 (user): + the mise04-motorest intro, 10 s (FordA left on the road when skipped at once) */
      was = playing; }   /* 0.218 */
    if (!playing) g_cs_skipwant = 0;
    if (playing && g_cs_autoskip) { g_cs_autoskip = 0; put("CUTSCENE: skipped (joined late)\r\n"); ((void(THISCALL *)(u32))0x0059E2A0u)(0x00647900u); playing = 0; }
    const char *sk = 0;
    if (playing && g_cs_skipwant) {
        /* 0.161: only when both pressed (as in SA:COOP); alone only if the other player is plainly in the game (not
           waiting, not in a cutscene, heard from within 1 s) or has been silent for 10 s (gone) */
        /* 0.169: "in the game" only after 3 s without any cutscene there: the intro is several cutscenes in a row and
           0.168 skipped alone in the gap between two of them (the host went on to the next mission and crashed) */
        int ingame = fresh && !g_cs_peer.playing && !g_cs_peer.waiting && now - g_cs_peer_busy_t > 5000;
        int gone = !g_cs_peer_t || now - g_cs_peer_t > 10000;
        /* 0.255: Molotov Party opens with record03a/b/c in a row: a skip vote from the previous cutscene (still inside the
           2.5 s window, or the last packet's flag) counted for the next one: one side skipped alone, the other went on
           watching (and waited at the next RECLOADFULL "in another cutscene"). A vote now counts only when it was given for
           the cutscene I am playing (same file hash), or when either id is unknown (0). */
        int same = !g_cs_id || !g_cs_peer_skip_id || g_cs_peer_skip_id == g_cs_id;
        int pvote = same && (g_cs_peer.skipwant || now - g_cs_peer_skip_t < 2500);
        /* 0.501 (user): no skip in a cutscene's first 8 s (mise20-galery: skipped at once, the first enemies came from
           the host only ~4 s later and the client's hits were lost; after 8 s of watching it was fine). The vote stays. */
        int early = play_t && (int)(now - play_t) < (int)g_cs_lock_ms;
        if (early) { static char msg[64]; u32 left = (g_cs_lock_ms - (now - play_t) + 999) / 1000; const char *a = "The cutscene can be skipped in "; int k = 0; for (; a[k]; k++) msg[k] = a[k]; if (left > 99) left = 99; if (left >= 10) msg[k++] = (char)('0' + left / 10); msg[k++] = (char)('0' + left % 10); msg[k++] = ' '; msg[k++] = 's'; msg[k] = 0; sk = msg; }
        else if ((fresh && pvote) || ingame || gone) {   /* 0.171: the other side may already have skipped (it saw my vote first) */
            put("CUTSCENE: skipped ("); put(gone ? "no other player" : ingame ? "the other player is not in a cutscene" : "both pressed skip"); put(")\r\n");
            /* 0.173: tell the other side at once that I voted too (0.172: my vote was cleared before it went out, the other
               side only went on after its 5 s "not in a cutscene" rule: the 3 s lag) */
            if (g_sock != 0xFFFFFFFFu) { pkt_cs v = { CS_MAGIC, 0, 1, 1, 0, 0, 0, g_cs_id }; for (int k = 0; k < 3; k++) sendto(g_sock, (const char *)&v, sizeof(v), 0, &g_peer, sizeof(g_peer)); }
            g_cs_skipwant = 0;
            ((void(THISCALL *)(u32))0x0059E2A0u)(0x00647900u);
            playing = 0;
        } else sk = "Waiting for the other player to skip...";
    } else if (playing && fresh && g_cs_peer.playing && g_cs_peer.skipwant && (!g_cs_id || !g_cs_peer.csid || g_cs_peer.csid == g_cs_id)) sk = "The other player wants to skip: press Space";
    (void)lt;
    if (!sk && !playing) {   /* 0.197: the scene-exit wait (host: my own hold; client: the host's, from its state packet) */
        if (g_role == 0 && ((g_csz_t && (now - g_csz_last < 500 || now - g_csz_seen < 500)) || (g_samhint_t && now - g_samhint_t < 900))) sk = "Both players must be at the checkpoint";   /* 0.218 */
        else if (g_role == 0 && g_zone_t && now - g_zone_last < 500) sk = zone_text(g_zone_dist);
        else if (g_role == 1 && fresh && (g_cs_peer.pad2 & 0x80000000u)) sk = (g_cs_peer.pad2 & 0x40000000u) ? "Both players must be at the checkpoint" : zone_text(g_cs_peer.pad2 & 0xFFFFu);
    }
    g_ovl_sk = sk;
    static u32 sent_want;
    /* 0.505 (user): during my own 8 s no-skip window (galery only) my skip vote is not sent: the client's window was
       sometimes not armed after its restart (old scene stamp) and the host's held vote made the client skip alone */
    int vote = g_cs_skipwant && !(playing && play_t && (int)(now - play_t) < (int)g_cs_lock_ms);
    int changed = (vote ? 1u : 0u) != sent_want;   /* 0.173: a new vote goes out at once, not with the next 250 ms */
    if (g_sock == 0xFFFFFFFFu || (now - last < 250 && !changed)) return;
    last = now; sent_want = vote ? 1 : 0;
    pkt_cs pk = { CS_MAGIC, (u8)waiting, (u8)playing, (u8)(vote ? 1 : 0), (u8)(g_role == 1 && (g_gating || g_cs_replay_hold) ? 1 : 0), 0, 0, (waiting || playing) ? g_cs_id : 0 };   /* pad = my scripts are frozen */
    /* 0.248: or I follow the host's cutscenes (g_cs_replay_hold: a host cutscene was replayed here and my scripts are not
       frozen again yet). End of mission 1 at the bar: the host's cutscene record01b was replayed here (my scripts released),
       then the host's next RECLOADFULL (record01c) came within seconds: pad was 0, the host waited for my own RECLOADFULL,
       which my scripts never reach (they follow the host): host "Waiting for the client", client black screen for ever. */
    if (g_role == 0 && g_zone_t && now - g_zone_last < 500) pk.pad2 = 0x80000000u | (g_zone_dist > 0xFFFF ? 0xFFFF : g_zone_dist);   /* 0.197: waiting at a scene exit */
    /* 0.379: the text whenever the wait holds (g_csz_seen), not only while someone counts as at the spot: the client first at
       mise12-garage's "prichod_k_Billovi" waited 12 s without it */
    if (g_role == 0 && g_csz_t && (now - g_csz_last < 500 || now - g_csz_seen < 500)) pk.pad2 = 0xC0000000u | (g_csz_dist > 0xFFFF ? 0xFFFF : g_csz_dist);   /* 0.218: waiting at a cutscene */
    else if (g_role == 0 && g_samhint_t && now - g_samhint_t < 900) pk.pad2 = 0xC0000000u | (g_samhint_dist > 0xFFFF ? 0xFFFF : g_samhint_dist);   /* 0.281 */
    pk.pad3 = hud_my_hp();   /* 0.214: my health for the other player's HUD box */
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
}
typedef struct { u32 magic, epoch, id; } pkt_tx;
void __attribute__((cdecl)) tx_host(u32 id) {
    if (g_sock == 0xFFFFFFFFu) return;
    pkt_tx pk = { TX_MAGIC, g_epoch, id };
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    put("HUD: crime text "); putx(id); put(" for the client -> sent\r\n");
}
void __attribute__((cdecl)) tx_host_a(u32 flag, u32 reason) { tx_host(flag & 0xFF ? 0x89Au : 0x866u + reason); }
__attribute__((naked)) static void tx_stub_a(void) {   /* 0x49FEFF: cmp edx,[esi+0xE4]; jne 0x49FF33 */
    __asm__ volatile("cmpl 0xE4(%esi), %edx\n\t" "jne 1f\n\t" "pushl $0x0049FF07\n\t" "ret\n\t"
        "1:\n\t" "testl %edx, %edx\n\t" "je 2f\n\t" "cmpl _g_cxw_proxy, %edx\n\t" "jne 2f\n\t"
        "pushal\n\t" "movzbl 0xA8(%esp), %eax\n\t" "pushl %ecx\n\t" "pushl %eax\n\t" "call _tx_host_a\n\t" "addl $8, %esp\n\t" "popal\n\t"
        "2:\n\t" "pushl $0x0049FF33\n\t" "ret\n\t");
}
__attribute__((naked)) static void tx_stub_b(void) {   /* 0x49FFD1: cmp eax,[edx+0xE4]; jne 0x4A0027 */
    __asm__ volatile("cmpl 0xE4(%edx), %eax\n\t" "jne 1f\n\t" "pushl $0x0049FFD9\n\t" "ret\n\t"
        "1:\n\t" "testl %eax, %eax\n\t" "je 2f\n\t" "cmpl _g_cxw_proxy, %eax\n\t" "jne 2f\n\t"
        "pushal\n\t" "pushl $0x898\n\t" "call _tx_host\n\t" "addl $4, %esp\n\t" "popal\n\t"
        "2:\n\t" "pushl $0x004A0027\n\t" "ret\n\t");
}
static void install_tx_hooks(void) {
    static const u8 pa[8] = { 0x3B, 0x96, 0xE4, 0x00, 0x00, 0x00, 0x75, 0x2C }, pb[8] = { 0x3B, 0x82, 0xE4, 0x00, 0x00, 0x00, 0x75, 0x4E };
    if (g_role != 0) return;
    int oa = 1, ob = 1; for (int k = 0; k < 8; k++) { if (((u8 *)0x0049FEFFu)[k] != pa[k]) oa = 0; if (((u8 *)0x0049FFD1u)[k] != pb[k]) ob = 0; }
    if (oa && ob) { detour(0x0049FEFFu, 8, (void *)tx_stub_a); detour(0x0049FFD1u, 8, (void *)tx_stub_b); put("HUD: crime text hooks installed\r\n"); }
    else put("HUD: crime text hooks NOT installed (bytes)\r\n");
}
static void tx_recv(void *buf, int len) {
    pkt_tx *pk = (pkt_tx *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_tx) || pk->epoch != g_host_epoch || pk->id < 0x800 || pk->id > 0x900 || g_dark) return;
    ((void(THISCALL *)(u32, u32, u32))0x005F9DE0u)(0x006BF980u, pk->id, 0xFFFF0000u);
    put("HUD: crime text "); putx(pk->id); put(" from the host shown\r\n");
}
typedef struct { u32 magic, epoch; u16 f8, fa; u32 fc, f28; u16 f3c, f3e; u8 f50, f51, pad[2]; } pkt_crime;
static u32 pol_entry(u32 actor) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !actor) return 0;
    u32 pm = m + 0x2DA0, b = rdf(pm + 0x40), e = rdf(pm + 0x44);
    if (!b || e < b || (e - b) / 4 > 64) return 0;
    for (u32 a = b; a < e; a += 4) { u32 en = rdf(a); if (okp(en, 0x80) && rdf(en) == actor) return en; }
    return 0;
}
/* 0.149: HUD. The handcuff icon (0x47A300 on 0x6BF980, shown while 0x6C3A24 bit 0x4000000) is driven in 0x49A300 from
   the PLAYER's own police entry; the client's stays at level 0 (its police never see it). The host sends the proxy's
   entry; the client shows the icon from it (same formula as 0x49B4xx). */
typedef struct { u32 magic, epoch; u16 f8, f3c; u8 f50, f51, pad[2]; } pkt_ws;
static pkt_ws g_ws; static u32 g_ws_t;
static void ws_recv(void *buf, int len) {
    pkt_ws *pk = (pkt_ws *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_ws) || pk->epoch != g_host_epoch) return;
    if (pk->f3c != g_ws.f3c) { put("HUD: host says my wanted level is "); putn(pk->f3c); put("\r\n"); }
    g_ws = *pk; g_ws_t = GetTickCount();
}
static void ws_hud(u32 now) {
    if (g_role != 1 || !g_ws_t || now - g_ws_t > 1500 || g_dark) return;
    u32 v = g_ws.f3c;
    if ((g_ws.f8 & 0x4000) && g_ws.f50 && v < 2) v = 2;
    if ((g_ws.f8 & 0x2000) && v <= 2) v = 3;
    if (!v) return;
    if (g_ws.f50) v += 3;
    u32 icon = v > 3 ? v - 3 : v;
    if (g_ws.f51) icon = 4;
    *(u32 *)0x006C3A24u |= 0x04000000u;
    ((void(THISCALL *)(u32, u32, float))0x0047A300u)(0x006BF980u, icon, 1.0f);
}
static void ws_send(u32 now, u32 m) {
    static u32 last, lastl;
    if (g_role != 0 || !g_proxy || now - last < 250) return;
    u32 en = pol_entry(g_proxy); if (!en) return;
    last = now;
    pkt_ws pk = { WS_MAGIC, g_epoch, *(u16 *)(en + 0x8), *(u16 *)(en + 0x3C), *(u8 *)(en + 0x50), *(u8 *)(en + 0x51), {0, 0} };
    if (pk.f3c != lastl) { lastl = pk.f3c; put("HUD: the client's wanted level is "); putn(pk.f3c); put(" -> client\r\n"); }
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    (void)m;
}
static void crime_tick(u32 now) {
    static u32 last, lastsig, lastsend, regd_for;
    if (g_sock == 0xFFFFFFFFu) return;
    if (g_role == 1) {
        if (g_ar_go_t && (int)(now - g_ar_go_t) >= 0) { g_ar_go_t = 0; arrested(0x0049A459u); }
        ws_hud(now);
    }
    if (now - last < 250) return;
    last = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (g_role == 0) ws_send(now, m);
    if (g_role == 0 && g_cxw_wpn && now - g_cxw_t > 2500) g_cxw_wpn = 0;
    if (g_role == 0) {   /* register the proxy as a watched actor once the police run */
        if (g_proxy && *(u8 *)(m + 0x2DA0) && !pol_entry(g_proxy) && regd_for != g_proxy) {
            regd_for = g_proxy;
            ((void(THISCALL *)(u32, u32))0x0049C7E0u)(m + 0x2DA0, g_proxy);
            put("CRIME: the client's Tommy (proxy) is now watched by my police: entry "); putx(pol_entry(g_proxy)); put("\r\n");
        }
        return;
    }
    u32 me = rdf(m + 0xE4), en = pol_entry(me); if (!en) return;
    pkt_crime pk; pk.magic = CRIME_MAGIC; pk.epoch = g_host_epoch;
    pk.f8 = *(u16 *)(en + 0x8); pk.fa = *(u16 *)(en + 0xA); pk.fc = rdf(en + 0xC); pk.f28 = rdf(en + 0x28);
    pk.f3c = *(u16 *)(en + 0x3C); pk.f3e = *(u16 *)(en + 0x3E); pk.f50 = *(u8 *)(en + 0x50); pk.f51 = *(u8 *)(en + 0x51); { u16 w = okp(me, 0x4A4) ? *(u16 *)(me + 0x4A0) : 0; pk.pad[0] = (u8)w; pk.pad[1] = (u8)(w >> 8); }
    u32 sig = pk.f8 * 7 + pk.fa * 13 + pk.f28 * 17 + pk.f3c * 19 + pk.f3e * 23 + pk.f50 * 29 + pk.f51 * 31 + (pk.pad[0] | pk.pad[1] << 8) * 37;
    if (sig == lastsig && now - lastsend < 1000) return;
    if (sig != lastsig) { put("CRIME: my police state f8="); putx(pk.f8); put(" fa="); putx(pk.fa); put(" f28="); putx(pk.f28); put(" level="); putn(pk.f3c); put(" f3e="); putn(pk.f3e); put(" f50="); putn(pk.f50); put(" f51="); putn(pk.f51); put("\r\n"); }
    lastsig = sig; lastsend = now;
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
}
static void crime_recv(void *buf, int len) {
    pkt_crime *pk = (pkt_crime *)buf;
    if (g_role != 0 || len != (int)sizeof(pkt_crime) || pk->epoch != g_epoch || !g_proxy) return;
    u32 en = pol_entry(g_proxy); if (!en) return;
    { u16 w = (u16)(pk->pad[0] | pk->pad[1] << 8); g_cxw_proxy = g_proxy; g_cxw_t = GetTickCount();
      if (w != g_cxw_wpn) { put("CRIME: client's weapon in hand "); putn(w); put(w >= 5 && w <= 15 ? " (police see a weapon)\r\n" : "\r\n"); }
      g_cxw_wpn = w; }
    static u32 lastsig;
    u32 sig = pk->f8 * 7 + pk->fa * 13 + pk->f28 * 17 + pk->f3c * 19 + pk->f3e * 23 + pk->f50 * 29 + pk->f51 * 31;
    /* 0.139: 0.138 copied every field each second: my own police update clears the crime flags again at once and the
       client's level never rises (no cop of its own sees it), so nothing happened. Now only on a new crime flag from
       the client: the flag, and the level raised to at least 2 (what the host's own chase had: +0x3C = 2), once; my
       police then own the entry (cops, chase, escape). */
    if (sig != lastsig) {
        lastsig = sig;
        /* 0.145: no writes here any more (the reporter calls are replayed, cx_*); log only */
        put("CRIME: client police state f8="); putx(pk->f8); put(" level "); putn(pk->f3c); put(" f3e "); putn(pk->f3e); put(" | proxy entry f8="); putx(*(u16 *)(en + 0x8)); put(" level "); putn(*(u16 *)(en + 0x3C)); put(" f3e "); putn(*(u16 *)(en + 0x3E)); put("\r\n");
    }
}

/* 0.145: the police learn of a crime from "reporter" calls made by the criminal's own actions (thiscall on the police
   manager mission+0x2DA0, first arg the actor): 0x49D030 (hit someone: f3e>=2, flag 0x200, timer +0x20), 0x49CB20
   (f3e>=3, flag 0x2, timer +0x10), 0x49D1A0 (f3e>=1, flag 0x1000, timer +0x24), 0x49D220 (+0x68 counter), 0x49D0B0
   (actor, b, b: flag 0x800, timer +0xC). On the client they run for its own Tommy and only its police (which has no
   cops of its own) hear them. Client: each such call about my player goes to the host ("MCX1"); host: the same call
   with the proxy, so the host's police and cops handle the client's crimes like the host's own. */
typedef struct { u32 magic, epoch, id, a2, a3; } pkt_cx;
static const u32 g_cx_fn[5] = { 0x0049D030u, 0x0049CB20u, 0x0049D1A0u, 0x0049D220u, 0x0049D0B0u };
static u32 g_cx_rx[5], g_cx_tx[5];
void __attribute__((cdecl)) cx_log(u32 id, u32 self, u32 a1, u32 a2, u32 a3) {
    if (g_role != 1 || g_sock == 0xFFFFFFFFu || id > 4) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m || self != m + 0x2DA0 || !a1 || a1 != rdf(m + 0xE4)) return;
    pkt_cx pk = { CX_MAGIC, g_host_epoch, id, id == 4 ? (a2 & 0xFF) : 0, id == 4 ? (a3 & 0xFF) : 0 };
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    if (g_cx_tx[id]++ < 20) { put("CX: my police heard about me: "); putx(g_cx_fn[id]); if (id == 4) { put(" "); putn(pk.a2); put(" "); putn(pk.a3); } put(" -> host\r\n"); }
}
#define CX_STUB_HEAD(ID) "pushl %eax\n\t" "pushl %ecx\n\t" "pushl %edx\n\t" "pushl 24(%esp)\n\t" "pushl 24(%esp)\n\t" "pushl 24(%esp)\n\t" \
    "pushl %ecx\n\t" "pushl $" #ID "\n\t" "call _cx_log\n\t" "addl $20, %esp\n\t" "popl %edx\n\t" "popl %ecx\n\t" "popl %eax\n\t"
__attribute__((naked)) static void cx_stub0(void) { __asm__ volatile(CX_STUB_HEAD(0) "pushl %ebx\n\t" "pushl %esi\n\t" "pushl %edi\n\t" "movl 0x10(%esp), %edi\n\t" "pushl $0x0049D037\n\t" "ret\n\t"); }
__attribute__((naked)) static void cx_stub1(void) { __asm__ volatile(CX_STUB_HEAD(1) "pushl %ebx\n\t" "pushl %esi\n\t" "pushl %edi\n\t" "movl 0x10(%esp), %edi\n\t" "pushl $0x0049CB27\n\t" "ret\n\t"); }
__attribute__((naked)) static void cx_stub2(void) { __asm__ volatile(CX_STUB_HEAD(2) "pushl %ebp\n\t" "movl 8(%esp), %ebp\n\t" "pushl $0x0049D1A5\n\t" "ret\n\t"); }
__attribute__((naked)) static void cx_stub3(void) { __asm__ volatile(CX_STUB_HEAD(3) "pushl %esi\n\t" "movl 8(%esp), %esi\n\t" "pushl $0x0049D225\n\t" "ret\n\t"); }
__attribute__((naked)) static void cx_stub4(void) { __asm__ volatile(CX_STUB_HEAD(4) "pushl %ebx\n\t" "pushl %esi\n\t" "pushl %edi\n\t" "movl 0x10(%esp), %edi\n\t" "pushl $0x0049D0B7\n\t" "ret\n\t"); }
static void install_cx_hooks(void) {
    static const u8 p7[7] = { 0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10 }, p2[5] = { 0x55, 0x8B, 0x6C, 0x24, 0x08 }, p3[5] = { 0x56, 0x8B, 0x74, 0x24, 0x08 };
    void *st[5] = { (void *)cx_stub0, (void *)cx_stub1, (void *)cx_stub2, (void *)cx_stub3, (void *)cx_stub4 };
    const u8 *pr[5] = { p7, p7, p2, p3, p7 }; u32 ln[5] = { 7, 7, 5, 5, 7 };
    for (int i = 0; i < 5; i++) {
        const u8 *q = (const u8 *)g_cx_fn[i]; int ok = 1;
        for (u32 k = 0; k < ln[i]; k++) if (q[k] != pr[i][k]) ok = 0;
        put("CX: reporter "); putx(g_cx_fn[i]); put(ok && detour(g_cx_fn[i], ln[i], st[i]) ? " hooked\r\n" : " NOT hooked (bytes)\r\n");
    }
}
/* 0.146 (log only): why do the host's police not react to a replayed client crime? The game only sends cops that can
   see the criminal (0x49F980): foot cops (ped list 0x63D768, kind 1/3) and police cars (list 0x63D848) inside 25/45/65 m
   (level 1/2/3), with a free line of sight, and for a car the criminal must be in FRONT of it (level < 3). Log what
   was around the proxy when the crime was replayed. */
static void pol_diag(u32 en) {
    static u32 nd; if (nd++ >= 40 || !g_proxy) return;
    u32 pf = rdf(g_proxy + 0x68); if (!okp(pf, 0x130)) return;
    float *pp = (float *)(pf + 0x40);
    u32 cv = rdf(en + 0x74), cn = cv ? (rdf(en + 0x78) - cv) / 4 : 0;
    put("POLDIAG proxy at "); putf(pp[0]); put(" "); putf(pp[2]); put(" level "); putn(*(u16 *)(en + 0x3C)); put(" f3e "); putn(*(u16 *)(en + 0x3E));
    put(" seen(f50) "); putn(*(u8 *)(en + 0x50)); put(" f51 "); putn(*(u8 *)(en + 0x51)); put(" chasing "); putn(cn); put(" pedmgr_on "); putn(*(u8 *)0x0063D730u); put("\r\n");
    u32 b = rdf(0x0063D848u), e = rdf(0x0063D84Cu); int shown = 0;
    if (b && e >= b && (e - b) / 4 < 512) for (u32 a = b; a < e && shown < 6; a += 4) {
        u32 pc = rdf(a); if (!okp(pc, 0x160)) continue;
        u32 car = rdf(pc + 0xC); if (!okp(car, 0xCC0)) continue;
        float *cp = (float *)(car + 0x24), dx = pp[0] - cp[0], dz = pp[2] - cp[2], d2 = dx * dx + dz * dz;
        if (d2 > 100.0f * 100.0f) continue;
        float dot = dx * *(float *)(car + 0xCAC) + dz * *(float *)(car + 0xCB4);
        float d = 0; { float x = d2; if (x > 0) { d = x; for (int k = 0; k < 12; k++) d = 0.5f * (d + x / d); } }
        put("POLDIAG  police car at "); putf(cp[0]); put(" "); putf(cp[2]); put(" dist "); putf(d); put(dot >= 0 ? " proxy IN FRONT" : " proxy BEHIND");
        put(" on="); putn(*(u8 *)pc); put(" f150="); putn(*(u8 *)(pc + 0x150)); put(" frame="); putn(rdf(pc + 4) != 0); put("\r\n"); shown++;
    }
    if (!shown) put("POLDIAG  no police car within 100 m\r\n");
    b = rdf(0x0063D768u); e = rdf(0x0063D76Cu); shown = 0;
    if (b && e >= b && (e - b) / 4 < 512) for (u32 a = b; a < e && shown < 6; a += 4) {
        u32 q = rdf(a); if (!okp(q, 0x1B0)) continue;
        u8 kind = *(u8 *)(q + 0x15A); if (!*(u8 *)(q + 0xC) || *(u8 *)q || (kind != 1 && kind != 3)) continue;
        u32 f = rdf(q + 0x40); if (!okp(f, 0x130)) continue;
        float *cp = (float *)(f + 0x40), dx = pp[0] - cp[0], dz = pp[2] - cp[2], d2 = dx * dx + dz * dz;
        if (d2 > 100.0f * 100.0f) continue;
        float d = 0; { float x = d2; if (x > 0) { d = x; for (int k = 0; k < 12; k++) d = 0.5f * (d + x / d); } }
        put("POLDIAG  foot cop (ped) at "); putf(cp[0]); put(" "); putf(cp[2]); put(" dist "); putf(d); put(" busy="); putn(*(u8 *)(q + 0x1A5)); put("\r\n"); shown++;
    }
    if (!shown) put("POLDIAG  no foot cop within 100 m\r\n");
}
static void cx_recv(void *buf, int len) {
    pkt_cx *pk = (pkt_cx *)buf;
    if (g_role != 0 || len != (int)sizeof(pkt_cx) || pk->epoch != g_epoch || pk->id > 4 || !g_proxy) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !*(u8 *)(m + 0x2DA0)) return;
    u32 en = pol_entry(g_proxy); if (!en) return;
    u32 pm = m + 0x2DA0;
    if (pk->id == 4) ((void(THISCALL *)(u32, u32, u32, u32))g_cx_fn[4])(pm, g_proxy, pk->a2 & 0xFF, pk->a3 & 0xFF);
    else ((void(THISCALL *)(u32, u32))g_cx_fn[pk->id])(pm, g_proxy);
    if (g_cx_rx[pk->id]++ < 30) { put("CX: client's crime "); putx(g_cx_fn[pk->id]); put(" replayed for the proxy: entry f8="); putx(*(u16 *)(en + 0x8)); put(" level "); putn(*(u16 *)(en + 0x3C)); put(" f3e "); putn(*(u16 *)(en + 0x3E)); put("\r\n"); }
    pol_diag(en);
}
static void trf_send(u32 m, u32 now) {
    rbc_send(now);
    static u32 last, seq;
    if (now - last < 50) return;
    last = now;
    u32 n = rdf(m + 0x220), tab = rdf(m + 0x74);
    if (n > TRF_MAX || !okp(tab, n * 4)) return;
    pkt_trf pk; pk.magic = TRF_MAGIC; pk.seq = ++seq; pk.epoch = g_epoch; pk.n = n; pk.t = now;
    for (u32 i = 0; i < n; i++) {
        trf_slot *d = &pk.s[i]; d->on = 0; d->model = 0; d->rec = 0; d->cid = 0;
        u32 e = rdf(tab + i * 4);
        if (!okp(e, 0x158) || !*(u8 *)e) continue;
        u32 car = rdf(e + 0xC), f = okp(car, 0x2200) && rdf(car) == 0x00623618u ? rdf(car + 0x68) : 0, rec = 0;
        int md = trf_model_of(m, e, &rec);
        if (!okp(f, 0x110) || md < 0) continue;
        if (i < 16) g_trf_cars[i] = car;
        d->on = 1; d->model = (u8)md; d->rec = (u16)rec; d->cid = rdf(car + 0x18);
        for (int k = 0; k < 3; k++) d->p[k] = ((float *)(f + 0x40))[k];
        for (int k = 0; k < 4; k++) d->q[k] = ((float *)(f + 0x9C))[k];
        for (int k = 0; k < 3; k++) d->d[k] = ((float *)(car + 0x30))[k];
    }
    sendto(g_sock, &pk, (int)(20 + n * sizeof(trf_slot)), 0, &g_peer, sizeof(g_peer));
    /* dm_send(m, now);  0.121: driver model sync off (0.118-0.120: T-pose / two models), back to 0.117 */
    if (g_trs_on && n) { static u32 rr; for (int q = 0; q < 2; q++) { trs_send_one(m, rr % n); rr++; } }
    {   static u32 lastlog; if (now - lastlog > 10000) { lastlog = now; put("TRF host: native_upd="); putn(g_trf_native_upd); put(" trs_tx="); putn(g_trs_tx); put(" dt="); putn(g_car_dt); put(" trs_rx="); putn(g_trs_rx); put(" trs_loads="); putn(g_trs_loads); put("\r\n"); } }
}
static void trf_recv(void *buf, int len) {
    pkt_trf *pk = (pkt_trf *)buf;
    if (g_role != 1 || len < 20 || pk->n > TRF_MAX || len < (int)(20 + pk->n * sizeof(trf_slot))) return;
    if (pk->epoch != g_host_epoch || pk->seq <= g_trf_seq_rx) return;
    g_trf_seq_rx = pk->seq; g_trf_rx = GetTickCount();
    u32 now = g_trf_rx;
    for (u32 i = 0; i < pk->n; i++) {
        trf_rc *c = &g_trs[i]; trf_slot *d = &pk->s[i];
        u32 was = c->on && c->model == d->model;
        if (d->on && (d->model != c->model || d->rec != c->rec)) c->lastrec = 0;   /* another car in this host slot now */
        c->on = d->on; c->model = d->model; c->rec = d->rec; if (d->on) c->hcid = d->cid;
        if (!d->on) continue;
        float v[7] = { d->p[0], d->p[1], d->p[2], d->q[0], d->q[1], d->q[2], d->q[3] };
        if (was && c->rx && now - c->rx < 500) {
            float dx = v[0] - c->b[0], dz = v[2] - c->b[2];
            if (dx * dx + dz * dz < 400.0f) { for (int k = 0; k < 7; k++) c->a[k] = c->b[k]; c->ta = c->tb; }
            else { for (int k = 0; k < 7; k++) c->a[k] = v[k]; c->ta = pk->t - 50; }   /* respawned elsewhere: jump */
        } else { for (int k = 0; k < 7; k++) c->a[k] = v[k]; c->ta = pk->t - 50; }
        for (int k = 0; k < 7; k++) c->b[k] = v[k];
        for (int k = 0; k < 3; k++) c->dir[k] = d->d[k];
        c->tb = pk->t; c->rx = now;
    }
    for (u32 i = pk->n; i < TRF_MAX; i++) g_trs[i].on = 0;
}

/* 0.97: one full dump of a traffic car (the first slot that is on), both sides, ~40 s and ~80 s into the mission,
   to diff the mirrored car against the host's real one (what makes a traffic car solid / enterable) */
static void trf_cardump(u32 m, u32 now) {
    static u32 t0, done, lastm;
    if (m != lastm) { lastm = m; t0 = now; done = 0; }
    if (done >= 2 || now - t0 < (done ? 80000u : 40000u)) return;
    done++;
    u32 n = rdf(m + 0x220), tab = rdf(m + 0x74);
    for (u32 i = 0; i < n && i < 16; i++) {
        u32 e = rdf(tab + i * 4);
        if (!okp(e, 0x158) || !*(u8 *)e) continue;
        u32 car = rdf(e + 0xC), f = rdf(e + 4), rec = 0;
        if (!okp(car, 0x2200) || !okp(f, 0x140)) continue;
        int md = trf_model_of(m, e, &rec);
        put("CARDUMP slot="); putn(i); put(" model="); putn((u32)md); put(" rec="); putn(rec); put(" car="); putx(car); put(" frame="); putx(f); put(" carframe="); putx(rdf(car + 0x68)); put("\r\n");
        for (u32 o = 0; o < 0x2200; o += 32) { put("C "); putx(o); put(":"); for (u32 k = 0; k < 32; k += 4) { put(" "); putx(rdf(car + o + k)); } put("\r\n"); }
        for (u32 o = 0; o < 0x158; o += 32) { put("E "); putx(o); put(":"); for (u32 k = 0; k < 32 && o + k < 0x158; k += 4) { put(" "); putx(rdf(e + o + k)); } put("\r\n"); }
        u32 cf = rdf(car + 0x68);
        if (okp(cf, 0x140)) for (u32 o = 0; o < 0x140; o += 32) { put("F "); putx(o); put(":"); for (u32 k = 0; k < 32; k += 4) { put(" "); putx(rdf(cf + o + k)); } put("\r\n"); }
        flush();
        break;
    }
}

/* 0.100: the mirrored traffic car's physics body never gets a transform (its sim is not stepped on the client: the
   traffic update is paused), so its collision sits at the world origin: walk-through. CARDUMP of a host car:
   car+0xD58 and +0xE58 = world matrix (frame rows +0x10/+0x20/+0x30, pos), +0xD98 and +0xE98 = its inverse
   (rotation transposed, pos -p.r_j), +0xDD8 = rotation only, +0xE4 = compact 3x3 (r2, r1, r0). Filled from the frame. */
static void trf_sim_mats(u32 car, u32 f) {
    float *r0 = (float *)(f + 0x10), *r1 = (float *)(f + 0x20), *r2 = (float *)(f + 0x30), *p = (float *)(f + 0x40);
    float *R[3] = { r0, r1, r2 };
    u32 wm[2] = { 0xD58, 0xE58 }, im[2] = { 0xD98, 0xE98 };
    for (int q = 0; q < 2; q++) {
        float *w = (float *)(car + wm[q]), *v = (float *)(car + im[q]);
        for (int a = 0; a < 3; a++) { for (int b = 0; b < 3; b++) { w[a * 4 + b] = R[a][b]; v[a * 4 + b] = R[b][a]; } w[a * 4 + 3] = 0; v[a * 4 + 3] = 0; }
        for (int b = 0; b < 3; b++) { w[12 + b] = p[b]; v[12 + b] = -(p[0] * R[b][0] + p[1] * R[b][1] + p[2] * R[b][2]); }
        w[15] = 1.0f; v[15] = 1.0f;
    }
    float *o = (float *)(car + 0xDD8);
    for (int a = 0; a < 3; a++) { for (int b = 0; b < 3; b++) o[a * 4 + b] = R[a][b]; o[a * 4 + 3] = 0; }
    o[12] = o[13] = o[14] = 0; o[15] = 1.0f;
    float *c3 = (float *)(car + 0xE4);
    for (int b = 0; b < 3; b++) { c3[b] = r2[b]; c3[3 + b] = r1[b]; c3[6 + b] = r0[b]; }
}

/* 0.101: a traffic car's identity on both sides is its record (model, record index), not its frame name (every one is
   "traffic_element"): 0x7F000000 | model << 12 | rec. The car streams (MCV1/MCV2) use it, so a stolen traffic car is
   found on the other side (0.100: the client's stolen car was unknown to the host, it saw him "drive the air"). */
static u32 trf_rec_of_car(u32 car) {
    u32 m = g_trf_m; if (!m || !okp(m, 0x240)) return 0;
    u32 nm = rdf(m + 0x238), arr = rdf(m + 0x7C), cnt = rdf(m + 0x80);
    if (nm > 64 || !okp(arr, nm * 4) || !okp(cnt, nm * 4)) return 0;
    for (u32 k = 0; k < nm; k++) {
        u32 b = rdf(arr + k * 4), c = rdf(cnt + k * 4);
        if (!b || c > 512) continue;
        for (u32 r = 0; r < c; r++) if (rdf(b + r * 0x158 + 0xC) == car) return 0x7F000000u | (k << 12) | r;
    }
    return 0;
}
static u32 trf_host_id_of(u32 e, u32 own) {
    u32 m = g_trf_m, n = m ? rdf(m + 0x220) : 0, tab = m ? rdf(m + 0x74) : 0;
    if (n > TRF_MAX || !okp(tab, n * 4)) return own;
    for (u32 i = 0; i < n; i++) if (rdf(tab + i * 4) == e && g_trs[i].on) return 0x7F000000u | (g_trs[i].model << 12) | g_trs[i].rec;
    for (u32 i = 0; i < TRF_MAX; i++) if (g_trs[i].lastrec == e && g_trs[i].on) return 0x7F000000u | (g_trs[i].model << 12) | g_trs[i].rec;
    return own;
}
static u32 trf_rec_ptr(u32 id) {
    u32 m = g_trf_m; if ((id & 0xFF000000u) != 0x7F000000u || !m || !okp(m, 0x240)) return 0;
    u32 k = (id >> 12) & 0xFFF, r = id & 0xFFF, nm = rdf(m + 0x238), arr = rdf(m + 0x7C), cnt = rdf(m + 0x80);
    if (k >= nm || nm > 64 || !okp(arr, nm * 4) || !okp(cnt, nm * 4) || r >= rdf(cnt + k * 4)) return 0;
    u32 e = rdf(arr + k * 4) + r * 0x158;
    return okp(e, 0x158) ? e : 0;
}
static u32 trf_rec_car(u32 id) { u32 e = trf_rec_ptr(id); u32 car = e ? rdf(e + 0xC) : 0; return okp(car, 0x2200) && rdf(car) == 0x00623618u ? car : 0; }

/* 0.102: taking a traffic car does not keep it: the get-in code (0x582180 -> 0x5822C0) and a script op (0x530E3C)
   call 0x4BA300(car), which builds a new real car "Corle auto%d" (counter 0x63D878, separate on each side) at the
   record's place and hands the record back to the traffic. So 0.101 mirrored the record again (the duplicate), and
   the names did not match between the sides. Now: the conversion is caught at both call sites; the record id goes to
   the peer, which converts its own copy of that record; both new cars carry the id (0x7E000000 | model << 12 | rec)
   in the car streams. */
typedef struct { u32 id, car, t; } cnv_ent;
static cnv_ent g_cnv[32]; static u32 g_cnv_n;
typedef struct { u32 magic, seq, epoch, id; } pkt_cnv;
static void cnv_add(u32 id, u32 car) {
    u32 k = g_cnv_n % 32;
    for (u32 j = 0; j < 32; j++) if (g_cnv[j].id == id) { k = j; g_cnv_n--; break; }
    g_cnv[k].id = id; g_cnv[k].car = car; g_cnv[k].t = GetTickCount(); g_cnv_n++;
}
static u32 cnv_car(u32 id) {
    for (u32 j = 0; j < 32; j++) if (g_cnv[j].id == id && g_cnv[j].car && okp(g_cnv[j].car, 0x2200) && rdf(g_cnv[j].car) == 0x00623618u) return g_cnv[j].car;
    return 0;
}
static u32 cnv_id_of(u32 car) { for (u32 j = 0; j < 32; j++) if (g_cnv[j].car == car && g_cnv[j].id) return g_cnv[j].id; return 0; }
static int cnv_recent(u32 id, u32 now) { for (u32 j = 0; j < 32; j++) if (g_cnv[j].id == id && now - g_cnv[j].t < 3000) return 1; return 0; }
static u32 THISCALL cnv_wrap(u32 car) {
    u32 id = trf_rec_of_car(car);
    u32 nc = ((u32(THISCALL *)(u32))0x004BA300u)(car);
    if (id && nc && nc != car) {
        cnv_add(id, nc);
        pkt_cnv pk = { CNV_MAGIC, GetTickCount(), g_role == 0 ? g_epoch : g_host_epoch, id };
        if (g_sock != 0xFFFFFFFFu) for (int r = 0; r < 3; r++) sendto(g_sock, &pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        put("CNV: traffic record "); putx(id); put(" -> car \""); putsafe(frame_name(rdf(nc + 0x68)), 24); put("\" (mine), told the peer\r\n");
    }
    return nc;
}
static void cnv_recv(void *buf, int len) {
    pkt_cnv *pk = (pkt_cnv *)buf;
    static u32 lastseq, lastid;
    if (len != (int)sizeof(pkt_cnv)) return;
    if (pk->epoch != (g_role == 0 ? g_epoch : g_host_epoch)) return;
    if (pk->id == lastid && pk->seq == lastseq) return;   /* the 3 copies */
    lastid = pk->id; lastseq = pk->seq;
    if (cnv_car(pk->id) && cnv_recent(pk->id, GetTickCount())) return;
    u32 e = trf_rec_ptr(pk->id), car = trf_rec_car(pk->id);
    if (!e || !car || !*(u8 *)e) { put("CNV: peer took traffic record "); putx(pk->id); put(", I do not have it out\r\n"); return; }
    u32 nc = ((u32(THISCALL *)(u32))0x004BA300u)(car);
    if (nc && nc != car) { cnv_add(pk->id, nc); put("CNV: peer took traffic record "); putx(pk->id); put(" -> my copy \""); putsafe(frame_name(rdf(nc + 0x68)), 24); put("\"\r\n"); }
    else { put("CNV: converting record "); putx(pk->id); put(" failed\r\n"); }
}
static void install_cnv_hook(void) {
    static const u32 sites[2] = { 0x005822C0u, 0x00530E3Cu };
    for (int i = 0; i < 2; i++) {
        u8 *p = (u8 *)sites[i];
        if (p[0] != 0xE8 || sites[i] + 5 + *(int *)(p + 1) != 0x004BA300u) { put("CNV: call site "); putx(sites[i]); put(" unexpected, not hooked\r\n"); continue; }
        call_site(sites[i], 5, (void *)cnv_wrap);
    }
    put("CNV: traffic take-over hooked\r\n");
}

/* 0.115: traffic drivers. A traffic car's driver is only a model (record+0x20, else +0x1C). Pulling him out
   (human code 0x58823F -> 0x4B8480(car): model off, record+0x14D = 1, seat 0 cleared) builds a real human from it:
   new frame (factory *0x647ED8 vtbl+0x50(9)), the driver model as its child (vtbl+0x3C), shown, filed in the scene,
   new human 0x128C bytes (ctor 0x5071A0), vtbl+0x48(frame), added to the mission 0x5A77C0 (call 0x58843C), then
   seated / pulled by 0x57E020. Host: both calls are wrapped; the new human's frame is named "trfdrv_<record id>"
   and the client is told; it builds the same human from its own copy of that record (same model) and names it the
   same, so the NPC stream (by frame name) moves it from then on. */
static u32 g_hj_id, g_hj_which, g_hj_t, g_drv_made, g_drv_rx;
/* 0.122: "trfdrv_" = pulled out on the host (the host's NPC stream moves both), "trfdrc_" = pulled out on the client
   (the client streams that one to the host) */
static int is_trfdrv(u32 f) { const char *n = frame_name(f); return (n[0] == 't' && n[1] == 'r' && n[2] == 'f' && n[3] == 'd' && n[4] == 'r' && (n[5] == 'v' || n[5] == 'c') && n[6] == '_') ||
    (n[0] == 'r' && n[1] == 'b' && n[2] == 'c' && n[3] == 'o' && n[4] == 'p' && n[5] == '_'); }   /* 0.135: + roadblock cops */
static int name_trfdrc(const char *n) { return n[0] == 't' && n[1] == 'r' && n[2] == 'f' && n[3] == 'd' && n[4] == 'r' && n[5] == 'c' && n[6] == '_'; }
static int is_trfdrc(u32 f) { return name_trfdrc(frame_name(f)); }
static void drv_name(char *out, u32 id) {
    const char *pre = g_role == 1 ? "trfdrc_" : "trfdrv_"; int k = 0; for (; pre[k]; k++) out[k] = pre[k];
    for (int q = 7; q >= 0; q--) { u32 d = (id >> (q * 4)) & 0xF; out[k++] = (char)(d < 10 ? '0' + d : 'a' + d - 10); }
    out[k] = 0;
}
typedef struct { u32 magic, epoch, id, which; float pos[3]; float rot[4]; } pkt_drv;
static u32 g_drv_pend_h, g_drv_pend_id, g_drv_pend_which, g_drv_pend_t;
static u32 trf_host_id_of(u32 e, u32 own);
static u32 THISCALL hijack_wrap(u32 car) {
    u32 id = trf_rec_of_car(car), e = id ? trf_rec_ptr(id) : 0;
    if (g_role == 1 && e) id = trf_host_id_of(e, id);   /* 0.122: the host's record this one mirrors */
    g_hj_id = id; g_hj_which = e && rdf(e + 0x20) ? 1 : 0; g_hj_t = GetTickCount();
    return ((u32(THISCALL *)(u32))0x004B8480u)(car);
}
static void THISCALL addactor_wrap(u32 mission, u32 human) {
    ((void(THISCALL *)(u32, u32))0x005A77C0u)(mission, human);
    if (!g_hj_id || GetTickCount() - g_hj_t > 2000 || !okp(human, 0x700)) return;
    u32 id = g_hj_id; g_hj_id = 0;
    u32 f = rdf(human + 0x68);
    if (!okp(f, 0x130)) return;
    char nm[24]; drv_name(nm, id);
    ((void(WINAPI *)(u32, const char *))vfn(f, 0x28))(f, nm);
    /* 0.116: not sent here: at this point the frame is still at (0,0,0); 0x57E020 seats / places him right after.
       Sent from the tick ~150 ms later with his real place (0.115: the client built him at the origin: gone) */
    g_drv_pend_h = human; g_drv_pend_id = id; g_drv_pend_which = g_hj_which; g_drv_pend_t = GetTickCount();
    put("DRV: pulled traffic driver of record "); putx(id); put(" -> human "); putx(human); put(" type "); putn(rdf(human + 0x10)); put(" named "); put(nm); put("\r\n");
}
static void rbcop_hide_tick(u32 now) {
    /* 0.136: client: a police pool cop the host does not stream (not shown / not near there) is hidden here, so my own
       police logic cannot leave cops of its own around */
    static u32 last; if (g_role != 1 || now - last < 500) return; last = now;
    for (int i = 0; i < DRVN; i++) {
        u32 h = g_drv_act[i]; if (!h || IsBadReadPtr((void *)h, 0x700) || rdf(h) != g_drv_vt[i]) continue;
        u32 f = rdf(h + 0x68); const char *n = frame_name(f);
        if (!(n[0] == 'r' && n[1] == 'b' && n[2] == 'c' && n[3] == 'o' && n[4] == 'p' && n[5] == '_') && !name_rbl(n)) continue;
        npc_slot *c = npc_cache_find_actor(h);
        int fresh = c && c->last_rx && now - c->last_rx < 2000;
        if (!fresh && (rdf(f + 0xAC) & 1)) { ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, 0); static u32 nl; if (nl++ < 20) { put("RB: hid my own "); put(n); put("\r\n"); } }
    }
}
/* 0.437 (user): police seats. 0.436 log: cops sitting in the host's police cars (st 9 in road_bl_C_14 / corepoli_0001)
   stood with no car on the client (st 1), inside the car. Host: every 500 ms each pool cop seated in a police car: its
   name, the car's name, seat ("PSE1"). Client: that cop (npc cache) into the same seat of the car the host's car maps to
   (rbc mapping, else the same name), with 0x57E020. Out again: the npc stream's in-car bit already does it (0.225). */
typedef struct { u32 coph, carh, seat, carid; } pse_ent;   /* 0.438: + carid (host car id, as in pkt_rbc) */
typedef struct { u32 magic, epoch, n; pse_ent e[16]; } pkt_pse;
static int name_rbcop(const char *n) { return n[0] == 'r' && n[1] == 'b' && n[2] == 'c' && n[3] == 'o' && n[4] == 'p' && n[5] == '_'; }
static void pse_send(u32 now) {
    static u32 last; if (g_role != 0 || g_sock == 0xFFFFFFFFu || now - last < 500) return; last = now;
    pkt_pse pk; pk.magic = PSE_MAGIC; pk.epoch = g_epoch; pk.n = 0;
    for (int i = 0; i < DRVN && pk.n < 16; i++) {
        u32 h = g_drv_act[i]; if (!h || IsBadReadPtr((void *)h, 0x700) || rdf(h) != g_drv_vt[i] || rdf(h + 0x10) != 27) continue;
        u32 f = rdf(h + 0x68); if (!okp(f, 0x130)) continue;
        const char *n = frame_name(f); if (!name_rbcop(n) || !(rdf(f + 0xAC) & 1) || *(float *)(h + 0x644) <= 0.0f) continue;
        u32 car = rdf(h + 0x98); if (!car || rdf(h + 0x40C) != 9 || !okp(car, 0x2200) || rdf(car) != 0x00623618u) continue;
        u32 cf = rdf(car + 0x68); if (!okp(cf, 0x130)) continue;
        const char *cn = frame_name(cf); if (!name_rbc(cn)) continue;
        pk.e[pk.n].coph = str_hash(drv_orig_name(h, n)); pk.e[pk.n].carh = str_hash(cn); pk.e[pk.n].seat = rdf(h + 0xAC); pk.e[pk.n].carid = car; pk.n++;
    }
    sendto(g_sock, (const char *)&pk, (int)(12 + pk.n * sizeof(pse_ent)), 0, &g_peer, sizeof(g_peer));
}
static void pse_recv(void *buf, int len) {
    pkt_pse *pk = (pkt_pse *)buf;
    if (g_role != 1 || len < 12 || pk->epoch != g_host_epoch || pk->n > 16 || len != (int)(12 + pk->n * sizeof(pse_ent))) return;
    u32 now = GetTickCount();
    if (g_dark || g_reload_t || g_restart_pending || !g_scene_t || now - g_scene_t < 10000) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0; if (!me) return;
    static u32 tryh[32], tryt[32];
    u32 cb = rdf(0x0063D2BCu), ce = rdf(0x0063D2C0u);
    if (!cb || ce < cb || (ce - cb) / 4 > 4096) return;
    for (u32 k = 0; k < pk->n; k++) {
        pse_ent *e = &pk->e[k];
        npc_slot *c = 0; for (u32 i = 0; i < g_nc_n; i++) if (g_nc[i].namehash == e->coph) { c = &g_nc[i]; break; }
        if (!c || c->dead || !c->last_rx || now - c->last_rx > 1000) continue;
        u32 h = c->actor; if (!okp(h, 0x700) || rdf(h + 0x10) != 27 || rdf(h + 0x68) != c->frame) continue;
        if (rdf(h + 0x98) || *(float *)(h + 0x644) <= 0.0f) continue;
        u32 st = rdf(h + 0x40C); if (st != 1 && st != 2) continue;
        int ti = -1, fr = -1; for (int i = 0; i < 32; i++) { if (tryh[i] == e->coph) { ti = i; break; } if (fr < 0 && (!tryh[i] || now - tryt[i] > 60000)) fr = i; }
        if (ti >= 0 && now - tryt[ti] < 2000) continue;
        if (ti < 0) ti = fr; if (ti < 0) ti = 0;
        tryh[ti] = e->coph; tryt[ti] = now;
        u32 car = 0;
        for (int i = 0; i < 24; i++) if (g_rbm_h[i] == e->carid) { car = g_rbm_car[i]; break; }
        if (car) { int ok = 0; for (u32 a = cb; a < ce; a += 4) if (rdf(a) == car) { ok = 1; break; } if (!ok) car = 0; }
        if (!car) for (u32 a = cb; a < ce; a += 4) { u32 cc = rdf(a); if (!okp(cc, 0x2200) || rdf(cc) != 0x00623618u) continue; u32 cf = rdf(cc + 0x68); if (okp(cf, 0x130) && str_hash(frame_name(cf)) == e->carh) { car = cc; break; } }
        if (!car || !okp(car, 0x2200) || rdf(car) != 0x00623618u || car == rdf(me + 0x98)) continue;
        u32 cf = rdf(car + 0x68); if (!okp(cf, 0x130) || !(rdf(cf + 0xAC) & 1)) continue;
        u32 sb = rdf(car + 0x21CC), se = rdf(car + 0x21D0), ns = sb && se > sb ? (se - sb) / 0xA0 : 0;
        if (e->seat >= ns || ns > 8 || rdf(sb + e->seat * 0xA0 + 0x10)) continue;
        ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(h, car, e->seat);
        static u32 nl; if (nl++ < 40) { put("PSE: cop \""); putsafe(frame_name(c->frame), 20); put("\" into \""); putsafe(frame_name(cf), 20); put("\" seat "); putn(e->seat); put(rdf(h + 0x98) == car ? " (ok)\r\n" : " (FAILED)\r\n"); }
    }
}
/* 0.437 (user): a police car shown here that the host does not stream (0.436: the client's road_bl_C_9 stood shown and
   still, the host had none there) is hidden, as rbcop_hide_tick does for cops: while the host's police car packets come,
   unmapped for two checks in a row (1 s), nobody in it */
static void rbc_orphan_tick(u32 now) {
    static u32 last, prev[16], np; if (g_role != 1 || now - last < 500) return; last = now;
    if (!g_rbc_rx || now - g_rbc_rx > 1500 || g_dark || g_reload_t || g_restart_pending || !g_scene_t || now - g_scene_t < 10000) { np = 0; return; }
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0; if (!me) return;
    u32 cb = rdf(0x0063D2BCu), ce = rdf(0x0063D2C0u);
    if (!cb || ce < cb || (ce - cb) / 4 > 4096) return;
    for (int i = 0; i < 24; i++) {   /* 0.438: a host car that is no longer sent (2.5 s): its car here hidden, mapping freed */
        if (!g_rbm_h[i] || !g_rbm_t[i] || now - g_rbm_t[i] < 2500) continue;
        u32 car = g_rbm_car[i]; g_rbm_h[i] = 0;
        int ok = 0; for (u32 a = cb; a < ce; a += 4) if (rdf(a) == car) { ok = 1; break; }
        if (!ok || !okp(car, 0x2200) || rdf(car) != 0x00623618u || car == rdf(me + 0x98)) continue;
        u32 f = rdf(car + 0x68); if (!okp(f, 0x130) || !(rdf(f + 0xAC) & 1)) continue;
        ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, 0);
        static u32 nl; if (nl++ < 20) { put("RBC: the host no longer sends the car mapped to my "); putsafe(frame_name(f), 20); put(": hidden\r\n"); }
    }
    u32 cur[16], nc = 0;
    for (u32 a = cb; a < ce; a += 4) {
        u32 car = rdf(a); if (!okp(car, 0x2200) || rdf(car) != 0x00623618u || car == rdf(me + 0x98)) continue;
        u32 f = rdf(car + 0x68); if (!okp(f, 0x130) || !(rdf(f + 0xAC) & 1)) continue;
        const char *nm = frame_name(f); if (!name_rbc(nm) || rbc_mapped(car)) continue;
        u32 sb = rdf(car + 0x21CC), se = rdf(car + 0x21D0), ns = sb && se > sb ? (se - sb) / 0xA0 : 0, occ = 0;
        for (u32 q = 0; q < ns && q < 8; q++) if (rdf(sb + q * 0xA0 + 0x10)) occ = 1;
        if (occ) continue;
        int was = 0; for (u32 q = 0; q < np; q++) if (prev[q] == car) was = 1;
        if (was) {
            ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, 0);
            static u32 nl; if (nl++ < 20) { put("RBC: hid my own "); putsafe(nm, 20); put(" (the host does not stream it)\r\n"); }
        } else if (nc < 16) cur[nc++] = car;
    }
    for (u32 q = 0; q < nc; q++) prev[q] = cur[q]; np = nc;
}
/* 0.152: 0.151 log, client mission 2 (after a Retry): its npc cache held 7 humans instead of 43: the tracked list was
   dropped on the mission change (npc_list clears it when mission != g_drv_mis), so none of its rbcop_ were streamed to
   and the host's cops / car vanished. Re-track the police pool's rbcop_ humans every second (both sides). */
static void pool_retrack(u32 now) {
    static u32 last, lm, logged;
    if (now - last < 1000) return;
    last = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (m != lm) { lm = m; logged = 0; }
    u32 pm = m + 0x2DA0, b = rdf(pm + 0x70), e = rdf(pm + 0x74), added = 0;
    if (!b || e <= b || (e - b) / 8 > 64) return;
    for (u32 a = b; a < e; a += 8) {
        u32 h = rdf(a); if (!okp(h, 0x700) || rdf(h + 0x10) != 27 || !okp(rdf(h + 0x68), 0x130)) continue;
        const char *n = frame_name(rdf(h + 0x68));
        if (!(n[0] == 'r' && n[1] == 'b' && n[2] == 'c' && n[3] == 'o' && n[4] == 'p' && n[5] == '_')) continue;
        int k = 0; for (; k < DRVN && g_drv_act[k] != h; k++) ;
        if (k < DRVN && rdf(h) == g_drv_vt[k]) continue;
        drv_track(h); added++;
    }
    if (added && logged++ < 5) { put("RB: re-tracked "); putn(added); put(" pool cops\r\n"); g_nc_built = 0; }
}
static void drv_tick(u32 now) {
    rbcop_hide_tick(now);
    pse_send(now);   /* 0.437 */
    rbc_orphan_tick(now);   /* 0.437 */
    pool_retrack(now);
    rb_replay_tick(now);
    rb_host_resend(now);   /* 0.372 */
    if (!g_drv_pend_h || now - g_drv_pend_t < 150) return;
    u32 h = g_drv_pend_h; g_drv_pend_h = 0;
    u32 f = okp(h, 0x700) ? rdf(h + 0x68) : 0;
    if (!okp(f, 0x130)) return;
    pkt_drv pk = { g_role == 1 ? DRV2_MAGIC : DRV_MAGIC, g_role == 1 ? g_host_epoch : g_epoch, g_drv_pend_id, g_drv_pend_which, { 0, 0, 0 }, { 0, 0, 0, 1 } };
    float *w = (float *)(f + 0x40), *q = (float *)(f + 0x9C);
    for (int k = 0; k < 3; k++) pk.pos[k] = w[k];
    for (int k = 0; k < 4; k++) pk.rot[k] = q[k];
    if (g_sock != 0xFFFFFFFFu) for (int r = 0; r < 3; r++) sendto(g_sock, &pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    {   u32 acts[512], n = npc_list_game(0, acts, 512), in = 0, bl[MAX_BONES], nb = 0;
        for (u32 i = 0; i < n; i++) if (acts[i] == h) in = 1;
        collect_bones(f, bl, &nb, 0);
        put("DRV: in game list "); putn(in); put(", frame type "); putn(rdf(f + 0x110)); put(", bones "); putn(nb); put("\r\n"); }
    drv_track(h);
    put("DRV: told the peer, driver at "); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put("\r\n");
}
static void dm_forget(u32 f, u32 e, u32 which);
static void drv_recv(void *buf, int len) {
    pkt_drv *pk = (pkt_drv *)buf;
    static u32 lastid, lastt;
    if (len != (int)sizeof(pkt_drv)) return;
    if (g_role == 1 ? (pk->magic != DRV_MAGIC || pk->epoch != g_host_epoch) : (pk->magic != DRV2_MAGIC || pk->epoch != g_epoch)) return;
    u32 now = GetTickCount();
    if (pk->id == lastid && now - lastt < 3000) return;
    lastid = pk->id; lastt = now; g_drv_rx++;
    u32 e = trf_rec_ptr(pk->id);
    u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, sc = g ? rdf(g + 0x10) : 0;
    if (!e || !mm || !sc) { put("DRV: no record / mission for "); putx(pk->id); put("\r\n"); return; }
    u32 drv = pk->which ? rdf(e + 0x20) : rdf(e + 0x1C);
    if (!drv) drv = rdf(e + 0x20) ? rdf(e + 0x20) : rdf(e + 0x1C);
    if (g_role == 0) {   /* 0.122: host: take it out of my traffic the game's way first (as a hijack: off the active
                            list, model off, +0x14D, seat cleared); it hands back the model it took */
        u32 car = rdf(e + 0xC);
        if (*(u8 *)e && !*(u8 *)(e + 0x14D) && okp(car, 0x2200) && rdf(car) == 0x00623618u) {
            u32 d2 = ((u32(THISCALL *)(u32))0x004B8480u)(car);
            if (okp(d2, 0x130)) drv = d2;
        }
    }
    if (!okp(drv, 0x130)) { put("DRV: record "); putx(pk->id); put(" has no driver model here\r\n"); return; }
    if (pk->which) *(u32 *)(e + 0x20) = 0;
    dm_forget(drv, e, pk->which);   /* 0.118: my swapped-in model goes with him: the record gets the game's own one back */
    ((void(WINAPI *)(u32, u32))vfn(drv, 0x24))(drv, 0);
    ((frame_update_t)vfn(drv, 0x18))(drv);
    *(u8 *)(e + 0x14D) = 1;
    {   u32 car = rdf(e + 0xC); if (okp(car, 0x2200) && rdf(car) == 0x00623618u) { ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, 0, 0);
        *(u8 *)(car + 0x20F6) = 0; }   /* 0.116: pulling him out opened it on the host: no picklock here */ }
    u32 fac = rdf(0x00647ED8u);
    if (!okp(fac, 0x60)) return;
    u32 f = ((u32(WINAPI *)(u32, u32))vfn(fac, 0x50))(fac, 9);
    if (!okp(f, 0x130)) { put("DRV: frame not made\r\n"); return; }
    ((void(WINAPI *)(u32, u32))vfn(f, 0x3C))(f, drv);
    if (!(*(u8 *)(f + 0xAC) & 0x80)) { for (int k = 0; k < 3; k++) ((float *)(f + 0x80))[k] = pk->pos[k]; *(u32 *)(f + 0xAC) = (rdf(f + 0xAC) & 0xFFFFFEDFu) | 0x40000000u; }
    float dir[3] = { 0, 0, 1.0f };
    ((void(WINAPI *)(u32, const float *, u32))vfn(f, 0xC))(f, dir, 0);
    ((frame_set_rot_t)FN_SET_ROT)(f, pk->rot);
    ((frame_set_pos_t)FN_SET_POS)(f, pk->pos);
    ((frame_update_t)vfn(f, 0x18))(f);
    ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, 1);
    if (!(*(u8 *)(f + 0xAC) & 0x20)) ((void(THISCALL *)(u32))0x0060FC30u)(f);
    ((void(WINAPI *)(u32, u32, float *))vfn(sc, 0xBC))(sc, f, (float *)(f + 0x40));
    u32 h = ((u32(__cdecl *)(u32))0x006106FCu)(0x128C);
    if (!h) return;
    ((void(THISCALL *)(u32))0x005071A0u)(h);   /* ctor (keeps h) */
    *(float *)(h + 0x620) = 0.25f;
    if (!((u8(THISCALL *)(u32, u32))vfn(h, 0x48))(h, f)) { put("DRV: human init failed\r\n"); return; }
    *(u32 *)(h + 0x680) = 0x1D; *(u32 *)(h + 0x5FC) = 0x80;
    ((void(THISCALL *)(u32, u32))0x005A77C0u)(mm, h);
    char nm[24]; drv_name(nm, pk->id);
    nm[5] = pk->magic == DRV2_MAGIC ? 'c' : 'v';   /* the sender's name */
    ((void(WINAPI *)(u32, const char *))vfn(f, 0x28))(f, nm);
    drv_track(h);
    {   u32 bl[MAX_BONES], nb = 0; collect_bones(f, bl, &nb, 0); put("DRV: my frame type "); putn(rdf(f + 0x110)); put(", bones "); putn(nb); put("\r\n"); }
    g_nc_built = 0;   /* the NPC cache picks him up now */
    g_drv_made++;
    put(g_role == 1 ? "DRV: host pulled the driver of record " : "DRV: client pulled the driver of record "); putx(pk->id); put(" -> my human "); putx(h); put(" type "); putn(rdf(h + 0x10)); put(" "); put(nm); put("\r\n");
}
static void install_drv_hooks(void) {
    u8 *a = (u8 *)0x0058823Fu, *b = (u8 *)0x0058843Cu;
    if (a[0] == 0xE8 && 0x0058823Fu + 5 + *(int *)(a + 1) == 0x004B8480u) call_site(0x0058823Fu, 5, (void *)hijack_wrap); else put("DRV: hijack site unexpected\r\n");
    if (b[0] == 0xE8 && 0x0058843Cu + 5 + *(int *)(b + 1) == 0x005A77C0u) call_site(0x0058843Cu, 5, (void *)addactor_wrap); else put("DRV: add-actor site unexpected\r\n");
}
static u32 car_hash(u32 car) {
    { u32 cid = cnv_id_of(car); if (cid) return 0x7E000000u | (cid & 0xFFFFFFu); }
    u32 f = rdf(car + 0x68);
    const char *nm = frame_name(f);
    if (nm && lstrcmpiA(nm, "traffic_element") == 0) { u32 id = trf_rec_of_car(car); if (id) return id; }
    return str_hash(nm);
}
static int peer_drives(u32 car, u32 now) {
    for (int k = 0; k < 4; k++) if (g_rc[k].actor == car && g_rc[k].last_rx && now - g_rc[k].last_rx < 1500) return 1;
    return 0;
}

/* 0.104: the client's own traffic update (0x4AFC40) runs again: it does what makes a traffic car solid for people
   (0.103: cars hit the mirrored cars now, people still walk through). It must not spawn (0x63D808 = 1) nor despawn:
   its three despawn calls (0x4AFF96 / 0x4B2DCF / 0x4B307C -> 0x4AB140) go to this no-op (0.93 died in its
   despawn / respawn loop). */
static u32 g_trf_nodesp_n;
static void THISCALL trf_nodespawn(u32 m, u32 slot, u32 flag) { (void)m; (void)slot; (void)flag; g_trf_nodesp_n++; }
static void trf_native_patch(int on) {
    static const u32 sites[3] = { 0x004AFF96u, 0x004B2DCFu, 0x004B307Cu };
    static u8 saved[3][5]; static int done;
    if (on && !done) {
        for (int i = 0; i < 3; i++) {
            u8 *p = (u8 *)sites[i];
            if (p[0] != 0xE8 || sites[i] + 5 + *(int *)(p + 1) != 0x004AB140u) { put("TRF: despawn site "); putx(sites[i]); put(" unexpected\r\n"); return; }
        }
        for (int i = 0; i < 3; i++) { for (int k = 0; k < 5; k++) saved[i][k] = ((u8 *)sites[i])[k]; call_site(sites[i], 5, (void *)trf_nodespawn); }
        done = 1; put("TRF: own traffic update on, its despawns off\r\n");
    } else if (!on && done) {
        for (int i = 0; i < 3; i++) { u32 old; VirtualProtect((void *)sites[i], 5, 0x40, &old); for (int k = 0; k < 5; k++) ((u8 *)sites[i])[k] = saved[i][k]; VirtualProtect((void *)sites[i], 5, old, &old); }
        FlushInstructionCache(GetCurrentProcess(), 0, 0);
        done = 0; put("TRF: own traffic update despawns back\r\n");
    }
}
static void trf_tick(u32 mission, u32 now) {
    if (!g_trf_on) return;
    {   /* 0.100: a retry rebuilds the traffic: forget the manager on an epoch change / reload, and re-check it each second */
        static u32 lep, lchk; u32 ep = g_role == 0 ? g_epoch : g_host_epoch;
        if (ep != lep || g_reload_t) { lep = ep; g_trf_m = 0; g_trf_mission = 0; }
        if (g_trf_m && now - lchk > 1000) { lchk = now; if (trf_find_mgr(mission) != g_trf_m) { put("TRF: traffic manager gone\r\n"); g_trf_m = 0; g_trf_mission = 0; } }
        if (g_reload_t) return;
    }
    if (mission != g_trf_mission) {
        g_trf_mission = mission; g_trf_m = 0;
        for (int q = 0; q < TRF_MAX; q++) { g_trsb[q].len = 0; g_trsb[q].seq = 0; g_trsb[q].loaded_seq = 0; g_trsb[q].loads = 0; g_trf_cars[q] = 0; }
        for (int i = 0; i < TRF_MAX; i++) { g_trs[i].on = 0; g_trs[i].rx = 0; g_dsw[i][0].rec = g_dsw[i][1].rec = 0; }
    }
    if (!g_trf_m || !okp(g_trf_m, 0x240) || rdf(g_trf_m) != 0x00624C98u) {
        static u32 lastf; if (now - lastf < 1000) return; lastf = now;
        g_trf_m = trf_find_mgr(mission);
        if (!g_trf_m) return;
        put("TRF: traffic manager "); putx(g_trf_m); put(" slots="); putn(rdf(g_trf_m + 0x220)); put(" models="); putn(rdf(g_trf_m + 0x238)); put("\r\n");
    }
    u32 m = g_trf_m;
    trf_cardump(m, now);
    pol_dump(now);
    crime_tick(now);
    {   /* 0.131 diagnostic: police records (+0x150): any change of on / taken / driver models / slot */
        static u32 pv[64][6]; static u32 nlog; static u32 lt;
        if (now - lt >= 50 && nlog < 800) {
            lt = now;
            u32 nm = rdf(m + 0x238), arr = rdf(m + 0x7C), cnt = rdf(m + 0x80), n = rdf(m + 0x220), tab = rdf(m + 0x74), k = 0;
            if (nm <= 64 && okp(arr, nm * 4) && okp(cnt, nm * 4) && n <= 16 && okp(tab, n * 4))
            for (u32 md = 0; md < nm; md++) { u32 b = rdf(arr + md * 4), c = rdf(cnt + md * 4); if (!okp(b, 0x158) || c > 64) continue;
                for (u32 r = 0; r < c && k < 64; r++) { u32 e = b + r * 0x158; if (!*(u8 *)(e + 0x150)) continue;
                    u32 slot = 0xFF; for (u32 j = 0; j < n; j++) if (rdf(tab + j * 4) == e) slot = j;
                    u32 car = rdf(e + 0xC);
                    u32 v[6] = { *(u8 *)e, *(u8 *)(e + 0x14D), rdf(e + 0x1C), rdf(e + 0x20), slot, okp(car, 0x2200) ? rdf(car + 0x1C) : 0 };
                    {   /* 0.132: every 500 ms while its car is near me: where the car and its two cop models are */
                        static u32 lp[64]; float *me = player_pos();
                        u32 cf = okp(car, 0x2200) ? rdf(car + 0x68) : 0;
                        if (me && okp(cf, 0x50) && now - lp[k] >= 500 && nlog < 800) {
                            float *cw = (float *)(cf + 0x40), dx = cw[0] - me[0], dz = cw[2] - me[2];
                            if (dx * dx + dz * dz < 3600.0f) {
                                lp[k] = now; nlog++;
                                put("POLPOS "); putx(0x7F000000u | (md << 12) | r); put(" car "); putf(cw[0]); put(" "); putf(cw[2]); put(" vis "); putn(rdf(cf + 0xAC) & 1);
                                for (int w = 0; w < 2; w++) { u32 d = rdf(e + 0x1C + w * 4); put(w ? " | d20 " : " | d1c ");
                                    if (okp(d, 0x130)) { float *dw = (float *)(d + 0x40); putf(dw[0]); put(" "); putf(dw[1]); put(" "); putf(dw[2]);
                                        put(" vis "); putn(rdf(d + 0xAC) & 1); put(" par \""); putsafe(frame_name(rdf(d + 0x120)), 20); put("\""); } else put("-"); }
                                put(" t="); putn(now - g_t0); put("\r\n");
                            }
                        }
                    }
                    int ch = 0; for (int q = 0; q < 6; q++) if (v[q] != pv[k][q]) ch = 1;
                    {   /* 0.134 diagnostic: when a police record goes off (cops get out), list the model frames within
                           10 m of its car under the car's sector, 0.3 / 2 / 5 s later: what the walking cops are */
                        static u32 dt[64], dk[64]; static float dp[64][3];
                        u32 cf = okp(car, 0x2200) ? rdf(car + 0x68) : 0;
                        if (pv[k][0] == 1 && v[0] == 0 && okp(cf, 0x130)) { dt[k] = now; dk[k] = 0; for (int q = 0; q < 3; q++) dp[k][q] = ((float *)(cf + 0x40))[q]; }
                        static const u32 at[3] = { 300, 2000, 5000 };
                        if (dt[k] && dk[k] < 3 && now - dt[k] >= at[dk[k]] && okp(cf, 0x130)) {
                            dk[k]++;
                            u32 sec = rdf(cf + 0x120), budget = 30000, shown = 0;
                            put("POLNEAR "); putx(0x7F000000u | (md << 12) | r); put(" +"); putn(now - dt[k]); put(" ms, sector \""); putsafe(frame_name(sec), 20); put("\"\r\n");
                            u32 stack[64], sp = 0; if (okp(sec, 0x130)) stack[sp++] = rdf(sec + 0x124);
                            while (sp && budget && shown < 40) {
                                u32 c = stack[--sp];
                                for (; c && budget; c = rd(c + 0x12C)) {
                                    budget--;
                                    if (IsBadReadPtr((void *)c, 0x158)) break;
                                    float *w = (float *)(c + 0x40), dx = w[0] - dp[k][0], dz = w[2] - dp[k][2];
                                    u32 ty = rdf(c + 0x110);
                                    if (ty == 9 && dx * dx + dz * dz < 100.0f) {
                                        const char *mdl = (const char *)rd(c + 0x154);
                                        put("  frame "); putx(c); put(" \""); putsafe(frame_name(c), 24); put("\" model \""); if (mdl && !IsBadReadPtr(mdl, 1)) putsafe(mdl, 30);
                                        put("\" at "); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put(" vis "); putn(rdf(c + 0xAC) & 1); put("\r\n"); shown++;
                                    }
                                    u32 ch2 = rd(c + 0x124);
                                    if (ch2 && sp < 64 && ty != 9) stack[sp++] = ch2;   /* not into model skeletons */
                                }
                            }
                        }
                    }
                    if (ch) { nlog++; put("POLREC "); putx(0x7F000000u | (md << 12) | r); put(" on "); putn(v[0]); put(" taken "); putn(v[1]);
                        put(" drv1c "); putx(v[2]); put(" drv20 "); putx(v[3]); put(" slot "); putn(v[4]); put(" car "); putx(car); put(" car+1c "); putn(v[5]);
                        if (okp(car, 0x2200)) { u32 f = rdf(car + 0x68); put(" \""); putsafe(frame_name(f), 20); put("\""); }
                        put(" t="); putn(now - g_t0); put("\r\n");
                        for (int q = 0; q < 6; q++) pv[k][q] = v[q]; }
                    k++; } }
        }
    }
    if (g_role == 0) { trf_send(m, now); return; }
    int fresh = g_trf_rx && now - g_trf_rx < 2000;
    {   static int state = -1;
        if (fresh != state) {
            state = fresh;
            /* 0.94: the whole traffic update off (0x63D809, as the game's pause 0x4AAA00 sets it): no spawning, no AI, no
               despawning of its own. 0.93 left the update on: it kept despawning the mirrored cars (respawned 2-3x in a
               few seconds) and the client died with "video memory overflow". */
            *(u8 *)0x0063D808u = fresh ? 1 : 0;
            *(u8 *)0x0063D809u = (fresh && !g_trf_native) ? 1 : 0;
            if (g_trf_native) trf_native_patch(fresh);
            put(fresh ? "TRF: mirroring the host's traffic\r\n" : "TRF: no host traffic, own traffic back on\r\n");
        }
    }
    if (!fresh) return;
    *(u8 *)0x0063D808u = 1; *(u8 *)0x0063D809u = g_trf_native ? 0 : 1;
    u32 n = rdf(m + 0x220), tab = rdf(m + 0x74);
    if (n > TRF_MAX || !okp(tab, n * 4)) return;
    u32 mycar = 0;
    {   u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, me = mm ? rdf(mm + 0xE4) : 0; mycar = me ? rdf(me + 0x98) : 0; }
    for (u32 i = 0; i < n; i++) {
        trf_rc *c = &g_trs[i];
        u32 e = rdf(tab + i * 4);
        int on = okp(e, 0x158) && *(u8 *)e;
        /* 0.101: a traffic car I sit in, or one the peer drives (its car stream names this record), leaves the mirror:
           out of my slot table (not despawned, the record stays out); the peer's: driver out as the game does
           (0x4B8480). 0.100: the mirror re-spawned the stolen car in the same place: endless duplicates. */
        if (on) {
            c->lastrec = e;
            u32 car0 = rdf(e + 0xC);
            int pd = peer_drives(car0, now);
            if (car0 && (car0 == mycar || pd)) {
                if (pd && !*(u8 *)(e + 0x14D)) ((u32(THISCALL *)(u32))0x004B8480u)(car0);
                *(u32 *)(tab + i * 4) = 0;
                if (rdf(m + 0x218)) *(u32 *)(m + 0x218) -= 1;
                if (i < 16) g_trf_cars[i] = 0;
                put("TRF: slot "); putn(i); put(pd ? " car taken by the peer, out of the mirror\r\n" : " car taken by me, out of the mirror\r\n");
                continue;
            }
        }
        int md = on ? trf_model_of(m, e, 0) : -1;
        int want = c->on && c->rx && now - c->rx < 1000;
        if (on && (!want || md != (int)c->model)) {
            if (now - c->act_t < 150) continue;
            c->act_t = now;
            if (g_trf_despawn < 10) { put("TRF: slot "); putn(i); put(want ? " model changed " : " host emptied "); putn(md); put("->"); putn(c->model); put("\r\n"); }
            dm_restore(i);
            ((void(THISCALL *)(u32, u32, u32))0x004AB140u)(m, i, 0);
            g_trf_despawn++;
            continue;
        }
        if (!on && want) {
            if (cnv_recent(0x7F000000u | (c->model << 12) | c->rec, now)) continue;   /* just taken by one of us */
            {   /* the host's record for this slot is out (stolen: mine or the peer's): no copy of it */
                u32 e0 = trf_rec_ptr(0x7F000000u | (c->model << 12) | c->rec);
                if (e0 && *(u8 *)e0) { int ins = 0; for (u32 j = 0; j < n; j++) if (rdf(tab + j * 4) == e0) ins = 1; if (!ins) continue; }
                /* ... nor of the record this slot showed last, if that one is out now (taken while getting in) */
                u32 l = c->lastrec;
                if (l && okp(l, 0x158) && *(u8 *)l && (rdf(l + 0xC) == mycar || *(u8 *)(l + 0x14D))) { int ins = 0; for (u32 j = 0; j < n; j++) if (rdf(tab + j * 4) == l) ins = 1; if (!ins) continue; }
            }
            if (now - c->act_t < 1000) continue;
            c->act_t = now;
            u32 nm = rdf(m + 0x238), arr = rdf(m + 0x7C), cnt = rdf(m + 0x80);
            if (c->model >= nm || !okp(arr, nm * 4) || !okp(cnt, nm * 4)) continue;
            u32 b = rdf(arr + c->model * 4), cn = rdf(cnt + c->model * 4), pick = 0;
            if (!okp(b, 0x158) || cn > 512) continue;
            /* 0.95: the host's own record first (same record = same paint), else any idle one. 0.94 also required
               rec+0x153 == 0, a "used lately" mark that only the (now paused) traffic update clears: after ~20 spawns
               no record was left and the client's traffic stayed empty. */
            for (u32 pass = 0; pass < 2 && !pick; pass++)
            for (u32 k = 0; k < cn && !pick; k++) {
                u32 kk = pass == 0 ? c->rec : k;
                if (kk >= cn) continue;
                u32 r = b + kk * 0x158;
                if (*(u8 *)r || !rdf(r + 4)) { if (pass == 0) break; continue; }
                int used = 0; for (u32 j = 0; j < n; j++) if (rdf(tab + j * 4) == r) used = 1;
                if (!used) pick = r;
                if (pass == 0) break;
            }
            if (!pick) { static u32 nl; if (nl++ < 10) { put("TRF: slot "); putn(i); put(" no idle record of model "); putn(c->model); put(" (of "); putn(cn); put(")\r\n"); } }
            if (!pick) continue;
            /* 0.93: with a slot index 0x4AB910 re-places the record's car on the road nearest to where the car is (car+0x24,
               heading car+0x30) and skips the spawn checks; it does not count it (M+0x218) nor add its frame to the scene
               (it expects a car that is already out). 0.92 called it on never-placed records: all failed. */
            u32 pc = rdf(pick + 0xC), pf = rdf(pick + 4);
            if (!okp(pc, 0x2200) || rdf(pc) != 0x00623618u || !okp(pf, 0x110)) continue;
            for (int k = 0; k < 3; k++) { ((float *)(pc + 0x24))[k] = c->b[k]; ((float *)(pc + 0x30))[k] = c->dir[k]; }
            *(u32 *)(tab + i * 4) = pick;
            /* 0.98: the re-place mode also skips the new-car set-up (0x4AEE6A jge: the sim's set-up 0x4CDA20/0x4CB4D0,
               the active-record list 0x63D844 the get-in code looks a traffic car up in (0x4B8480), 0x5B07E0, 0x5AD2A0,
               car+0x518 flags), the engine/speed start (0x4AEC6D) and record flags (0x4AED0C). CARDUMP: the client's
               cars had a zero physics frame (+0xD78.., +0xE58..), +0x21C0/+0x518/+0x201C = 0. Those three jumps are
               NOPed only for this call. */
            static const u32 k_site[3] = { 0x004AEC6Du, 0x004AED0Cu, 0x004AEE6Au };
            static const u8 k_len[3] = { 2, 2, 6 };
            u8 saved[3][6];
            /* 0.213: 0x4AB910 first leaves (returning 1, doing nothing) when M+0x218 >= M+0x220 (0x4AB949) or when no slot
               of M+0x74 is empty (0x4AB96F). We put the record into slot i before the call, so for the last free slot the
               table looked full: that slot never spawned on the client (host_on=6 mine_on=5, slot 5 failing for ever; 9 in
               10-slot missions) and its car appeared only when close. With a slot index those checks do not matter: both
               jumps are NOPed for this call only. */
            static const u32 k_esite[2] = { 0x004AB949u, 0x004AB96Fu };
            u8 esaved[2][6]; int eok = 1;
            for (int q = 0; q < 2; q++) if (((u8 *)k_esite[q])[0] != 0x0F) eok = 0;
            if (eok) for (int q = 0; q < 2; q++) {
                u32 old; VirtualProtect((void *)k_esite[q], 6, 0x40, &old);
                for (int b2 = 0; b2 < 6; b2++) { esaved[q][b2] = ((u8 *)k_esite[q])[b2]; ((u8 *)k_esite[q])[b2] = 0x90; }
                VirtualProtect((void *)k_esite[q], 6, old, &old);
            }
            if (eok) FlushInstructionCache(GetCurrentProcess(), (void *)0x004AB949u, 0x30);
            if (g_trf_init) for (int q = 0; q < 3; q++) {
                u32 old; VirtualProtect((void *)k_site[q], k_len[q], 0x40, &old);
                for (int b2 = 0; b2 < k_len[q]; b2++) { saved[q][b2] = ((u8 *)k_site[q])[b2]; ((u8 *)k_site[q])[b2] = 0x90; }
                VirtualProtect((void *)k_site[q], k_len[q], old, &old);
            }
            if (g_trf_init) FlushInstructionCache(GetCurrentProcess(), (void *)0x004AEC6Du, 0x210);
            {   /* 0.398: our own spawn of a host traffic car NEAR me: its road snap must not be refused by path_wrap's "far" rule
                   (the record's driver still stands where it was last: spawn_ok=0, spawn_fail=2266 at the restaurant, no
                   traffic here). A host car more than 300 m from me stays refused (that was the warehouse crash). */
                extern volatile u32 g_path_bypass; float *mp = player_pos();
                float dx = mp ? c->b[0] - mp[0] : 1e4f, dz = mp ? c->b[2] - mp[2] : 0.0f;
                g_path_bypass = dx * dx + dz * dz < 300.0f * 300.0f; }
            u8 ok = ((u8(THISCALL *)(u32, u32, int))0x004AB910u)(m, 0, (int)i);
            { extern volatile u32 g_path_bypass; g_path_bypass = 0; }
            if (g_trf_init) for (int q = 0; q < 3; q++) {
                u32 old; VirtualProtect((void *)k_site[q], k_len[q], 0x40, &old);
                for (int b2 = 0; b2 < k_len[q]; b2++) ((u8 *)k_site[q])[b2] = saved[q][b2];
                VirtualProtect((void *)k_site[q], k_len[q], old, &old);
            }
            if (g_trf_init) FlushInstructionCache(GetCurrentProcess(), (void *)0x004AEC6Du, 0x210);
            if (eok) { for (int q = 0; q < 2; q++) {
                u32 old; VirtualProtect((void *)k_esite[q], 6, 0x40, &old);
                for (int b2 = 0; b2 < 6; b2++) ((u8 *)k_esite[q])[b2] = esaved[q][b2];
                VirtualProtect((void *)k_esite[q], 6, old, &old);
              } FlushInstructionCache(GetCurrentProcess(), (void *)0x004AB949u, 0x30); }
            if (ok && rdf(tab + i * 4) == pick && *(u8 *)pick) {
                g_trf_spawn_ok++;
                *(u32 *)(m + 0x218) += 1;
                u32 g = rdf(0x0063788Cu), sc = g ? rdf(g + 0x10) : 0;
                ((frame_set_rot_t)FN_SET_ROT)(pf, c->b + 3);
                ((frame_set_pos_t)FN_SET_POS)(pf, c->b);
                ((frame_update_t)vfn(pf, 0x18))(pf);
                if (sc && rdf(sc)) ((void(__attribute__((stdcall)) *)(u32, u32, float *))vfn(sc, 0xBC))(sc, pf, (float *)(pf + 0x40));
                ((frame_update_t)vfn(pf, 0x18))(pf);
                car_sim_follow(pc);
                if (g_trf_spawn_ok <= 20) { put("TRF: slot "); putn(i); put(" model "); putn(c->model); put(" spawned at "); putf(c->b[0]); put(" "); putf(c->b[2]); put("\r\n"); }
            } else {
                g_trf_spawn_fail++;
                if (rdf(tab + i * 4) == pick && !*(u8 *)pick) *(u32 *)(tab + i * 4) = 0;
                if (g_trf_spawn_fail <= 5) { put("TRF: slot "); putn(i); put(" spawn failed ok="); putn(ok); put(" tab="); putx(rdf(tab + i * 4)); put(" act="); putn(*(u8 *)pick); put("\r\n"); }
            }
            continue;
        }
        if (on && want) {
            u32 car = rdf(e + 0xC), f = okp(car, 0x2200) && rdf(car) == 0x00623618u ? rdf(car + 0x68) : 0;
            if (!okp(f, 0x110)) continue;
            /* 0.96: the paused traffic update no longer runs the car (no collision: the client walked through them, could
               not get in). If the game did not run its Update in the last 100 ms, run it here (then re-place, as for a
               streamed car) */
            if (i < 16) g_trf_cars[i] = car;
            cid_map(c->hcid, car);
            /* dm_tick(i, e, c->model, c->rec);  0.121: off */
            trs_load(i, car, c->model);
            if (g_trf_upd && (i >= 16 || now - g_trf_cars_upd[i] > 100) && now - c->upd_t >= 15) {
                c->upd_t = now;
                /* 0.103: vtbl+0x34 (0x41F780) is the car's physics tick: it runs the sim step 0x4DF9A0, which builds the
                   body's matrices (0xCE8 -> 0xDE8, 0xD28 -> 0xE28 in the sim: the fields that stayed zero) and so its
                   collision. 0.96-0.102 only ran +0x38 (the logic Update). arg = ms (capped at 0x53 by the game). */
                if (g_trf_phys) ((void(THISCALL *)(u32, u32))vfn(car, 0x34))(car, g_car_dt ? g_car_dt : 16);   /* (only when the game's own update did not run it)*/
                ((void(THISCALL *)(u32, u32))g_car_upd_orig)(car, g_car_dt);
                g_trf_own_upd++;
            }
            if (now - c->scene_t > 500) {   /* re-file the moved frame in the scene (sector / visibility), 2x a second */
                c->scene_t = now;
                u32 g = rdf(0x0063788Cu), sc = g ? rdf(g + 0x10) : 0;
                if (g_trf_scene && sc && rdf(sc)) ((void(__attribute__((stdcall)) *)(u32, u32, float *))vfn(sc, 0xBC))(sc, f, (float *)(f + 0x40));
            }
            float t = 1.0f;
            if (c->tb > c->ta) { t = (float)(now - c->rx) / (float)(c->tb - c->ta); if (t > 1.0f) t = 1.0f; }
            float v[7]; lerp7(c->a, c->b, t, v);
            ((frame_set_rot_t)FN_SET_ROT)(f, v + 3);
            ((frame_set_pos_t)FN_SET_POS)(f, v);
            ((frame_update_t)vfn(f, 0x18))(f);
            car_sim_follow(car);
            if (g_trf_mats) trf_sim_mats(car, f);
        }
    }
    {   static u32 lastlog; if (now - lastlog > 10000) { lastlog = now;
        u32 act = 0; for (u32 i = 0; i < n; i++) { u32 e = rdf(tab + i * 4); if (okp(e, 0x158) && *(u8 *)e) act++; }
        u32 hw = 0; for (u32 i = 0; i < n; i++) if (g_trs[i].on) hw++;
        put("TRF t="); putn(now - g_t0); put(" host_on="); putn(hw); put(" mine_on="); putn(act); put(" spawn_ok="); putn(g_trf_spawn_ok);
        put(" spawn_fail="); putn(g_trf_spawn_fail); put(" despawn="); putn(g_trf_despawn); put(" native_upd="); putn(g_trf_native_upd); put(" own_upd="); putn(g_trf_own_upd); put(" dt="); putn(g_car_dt); put(" nodesp="); putn(g_trf_nodesp_n); put(" trs_rx="); putn(g_trs_rx); put(" trs_loads="); putn(g_trs_loads); put("\r\n"); } }
}

/* 0.108: pedestrians. The 4 managers (type 18, vt 0x623FA0) save and load their whole crowd themselves:
   Save 0x44DE20 = base + per out pedestrian 0xBC bytes (slot index, kind, pos +0x10, dir +0x1C, path points
   +0x28/+0x34/+0x64/+0x80.., AI state +0x15C..+0x1A5, target actor id); Load 0x44E120 puts every out one back
   (0x4587C0) and re-spawns the saved ones in place (0x456FA0, 0x456EA0). The host sends each manager's save when its
   set of out slots changes and at least every 1.5 s; the client loads it when its own set differs (max ~1.4/s) or
   every 3 s, and spawns none of its own (M+0xA8 = 0: Update's "out < max" test). In between its pedestrians walk on
   along the same paths with their own animation. */

/* 0.111: every slot frame is called "p_traff_elem": the skin is the model under it (slots get a shuffled model list at
   load, 0x44E500). Identity = hash over the names in the frame's subtree (children +0x124, siblings +0x12C). */
static void ped_tree_hash(u32 f, u32 *h, u32 *budget, int depth) {
    for (u32 c = f; c && *budget && okp(c, 0x130); c = rdf(c + 0x12C)) {
        (*budget)--;
        *h = *h * 131 + str_hash(frame_name(c)) + (u32)depth;
        u32 ch = rdf(c + 0x124);
        if (ch && depth < 6) ped_tree_hash(ch, h, budget, depth + 1);
        if (depth == 0) break;   /* the slot frame itself: not its siblings */
    }
}
static u32 ped_model_id(u32 fr) {
    if (!okp(fr, 0x130)) return 0;
    u32 h = 7, b = 80; ped_tree_hash(fr, &h, &b, 0);
    return h ? h : 1;
}
static void ped_model_names(u32 fr) {   /* first names under the slot frame, for the log */
    u32 ch = okp(fr, 0x130) ? rdf(fr + 0x124) : 0; int k = 0;
    for (u32 c = ch; c && k < 3 && okp(c, 0x130); c = rdf(c + 0x12C), k++) { put(k ? "," : "("); putsafe(frame_name(c), 14); }
    put(k ? ")" : "()");
}

/* 0.112: the slot's model file is only known while the manager builds its slots: 0x456A40(slot, file, mgr), called
   from 0x44E6B1 with M+0x98[type]; the frame is then renamed "p_traff_elem" (0.110/0.111 matched nothing real, so
   the mapping broke on every update: skins flipped every few seconds). The call is wrapped and slot -> file name
   hash kept: that is the skin. */
static u32 g_pm_slot[512], g_pm_hash[512], g_pm_n;
static u8 THISCALL pedmodel_wrap(u32 slot, const char *file, u32 mgr) {
    u8 r = ((u8(THISCALL *)(u32, const char *, u32))0x00456A40u)(slot, file, mgr);
    u32 h = file && okp((u32)file, 4) ? str_hash(file) : 0;
    u32 k = 0; for (; k < g_pm_n && g_pm_slot[k] != slot; k++) ;
    if (k == g_pm_n && g_pm_n < 512) g_pm_n++;
    if (k < 512) { g_pm_slot[k] = slot; g_pm_hash[k] = h ? h : 1; }
    return r;
}
static u32 ped_skin(u32 slot) { for (u32 k = 0; k < g_pm_n; k++) if (g_pm_slot[k] == slot) return g_pm_hash[k]; return 0; }
static void install_pedmodel_hook(void) {
    u8 *p = (u8 *)0x0044E6B1u;
    if (p[0] != 0xE8 || 0x0044E6B1u + 5 + *(int *)(p + 1) != 0x00456A40u) { put("PED: model call site unexpected, not hooked\r\n"); return; }
    call_site(0x0044E6B1u, 5, (void *)pedmodel_wrap);
}
#define PEDSL 64   /* 0.331: slots per manager (mise07 "manhatan people" has more than 32: the client skipped it -> no pedestrians) */
typedef struct { u32 magic, seq, epoch, hash, mask, len, model[PEDSL]; u8 d[6144]; } pkt_ped;   /* model: name hash of each slot's frame (+0x40) */
typedef struct { u32 hash, mask, len, seq, rx, loaded_seq, last_load, mgr, maxsave, loads, model[PEDSL]; u8 d[6144]; } ped_buf;
#define PEDMGR 8   /* 0.329: mise07 has 5 pedestrian managers (dummy2/3/4, manhatan people, china); 4 were mirrored */
static ped_buf g_pedb[PEDMGR];
static u32 g_ped_on = 1, g_ped_tx, g_ped_rx, g_ped_loads, g_ped_bad;
static u32 ped_mask(u32 m) {
    u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C), mk = 0;
    if (cnt > PEDSL || !okp(tab, cnt * 0x200)) return 0xFFFFFFFFu;
    for (u32 i = 0; i < cnt; i++) if (*(u8 *)(tab + i * 0x200 + 0xC)) mk = mk * 33u + i + 1;
    return mk;
}
static int ped_mgrs(u32 mission, u32 *out, int maxn) {
    static u32 acts[2048]; u32 n = npc_list(mission, acts, 2048); int k = 0;
    for (u32 a = 0; a < n && k < maxn; a++) if (rdf(acts[a] + 0x10) == 18 && rdf(acts[a]) == 0x00623FA0u && okp(acts[a], 0x100)) out[k++] = acts[a];
    return k;
}

/* 0.109: no whole-manager Load any more (0.108 re-spawned every pedestrian of a manager on each load: walk animations
   restarted every 3 s, a death played twice or froze mid-air). The host's save is read here and applied per slot,
   with the game's own per-pedestrian steps of Load 0x44E120: gone on the host -> 0x4587C0 (put back); new on the host
   -> placed and spawned (0x456FA0, fields, 0x456EA0); its state changed (dying, fleeing...) or drifted > 3 m -> put
   back and spawned again with the host's state (max once per 1.5 s per slot); otherwise left to walk on. */
static u32 g_ped_spawn, g_ped_despawn, g_ped_resync, g_ped_hold, g_ped_notgt;
static u32 g_ped_slot_t[PEDMGR][PEDSL];
static void ped_spawn_slot(u32 m, u32 slot, const u8 *e) {
    u32 fr = rdf(slot + 0x40);
    if (!okp(fr, 0xB0)) return;
    if (!(*(u8 *)(fr + 0xAC) & 0x80)) {
        for (int k = 0; k < 3; k++) ((float *)(fr + 0x80))[k] = ((const float *)(e + 3))[k];
        *(u32 *)(fr + 0xAC) = (rdf(fr + 0xAC) & 0xFFFFFEDFu) | 0x40000000u;
    }
    ((void(WINAPI *)(u32, const void *, u32))vfn(fr, 0xC))(fr, e + 0xF, 0);   /* LS3D frame methods: stdcall, frame pushed */
    ((frame_update_t)vfn(fr, 0x18))(fr);
    *(u16 *)(slot + 0x1F4) = 1;
    ((void(THISCALL *)(u32, u32, u32))0x00456FA0u)(slot, 0, 0);
    u8 *sl = (u8 *)slot;
#define CP(dst, src, n) for (int k = 0; k < (n); k++) sl[(dst) + k] = e[(src) + k]
    sl[0] = e[2];
    CP(0x10, 0x03, 12); CP(0x1C, 0x0F, 12); CP(0x28, 0x1B, 12); CP(0x34, 0x27, 12);
    sl[0x50] = e[0x33]; CP(0x54, 0x34, 4); CP(0x58, 0x38, 4); CP(0x60, 0x3C, 4); CP(0x64, 0x40, 12);
    CP(0x70, 0x4C, 4); CP(0x7C, 0x50, 4); CP(0x80, 0x54, 48); CP(0xB0, 0x84, 4);
    *(float *)(slot + 0xBC) = 1.0f; CP(0xC0, 0x8C, 4); CP(0x15C, 0x90, 4); *(u32 *)(slot + 0x160) = 0;
    CP(0x164, 0x94, 4); CP(0x168, 0x98, 4); sl[0x16C] = e[0x9C]; sl[0x16D] = e[0x9D]; CP(0x170, 0x9E, 4);
    CP(0x180, 0xA2, 4); CP(0x190, 0xA6, 4); sl[0x194] = e[0xAA]; CP(0x198, 0xAB, 4); sl[0x19C] = e[0xAF];
    sl[0x19D] = e[0xB0]; sl[0x19E] = e[0xB1]; CP(0x1A0, 0xB2, 4); sl[0x1A4] = e[0xB6]; sl[0x1A5] = e[0xB7];
#undef CP
    {   u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, a = 0, id = *(const u32 *)(e + 0xB8);
        if (mm && id != 0xFFFFFFFFu) { a = ((u32(THISCALL *)(u32, u32))0x005B4790u)(mm, id); if (a && rdf(a + 0x10) != 4) a = 0; }
        *(u32 *)(slot + 0x1A8) = a; }
    ((void(THISCALL *)(u32, float))0x00456EA0u)(slot, 1.0f);
    (void)m;
}
/* 0.110: (1) the skin of a slot is picked at random when the map loads, so slot N wears another model on each side:
   a host pedestrian goes to a client slot with the same model (frame name hash), kept as long as it stays out.
   (2) a re-spawn only when the HOST's state of that pedestrian changed since we last applied it (or > 3 m off):
   0.109 compared with the client's own state, its AI started to get up, it was put down again, round and round. */
static u32 g_ped_map[PEDMGR][PEDSL];      /* host slot -> client slot + 1 */
static u32 g_ped_hsig[PEDMGR][PEDSL];     /* host state last applied */
static u32 g_ped_hold_off[PEDMGR][PEDSL]; /* 0.113: entry offset in the buffer (+1) of a pedestrian held in the host's state */
static u32 g_ped_walk[4];         /* most common host state = walking */
static float g_ped_hpos[PEDMGR][PEDSL][3];  /* 0.117: host position of each host slot, last save */
static u32 g_ped_csig[PEDMGR][PEDSL], g_ped_ctgt[PEDMGR][PEDSL];   /* its state signature and target id (+0xB8, -1 = none) in that save */
static u32 g_ped_sup[PEDMGR][PEDSL];       /* removed as stale while the host was in this state (sig): not re-made until it changes */
static float g_ped_lp[PEDMGR][PEDSL][3]; static u32 g_ped_lt[PEDMGR][PEDSL], g_ped_stale;
static float g_ped_hhp[PEDMGR][PEDSL];   /* 0.128: the host's health (+0x15C <- entry +0x90) of each host slot, last save */
static u32 g_ped_hitpend[PEDMGR][PEDSL];  /* when I told the host I hurt this one (its next saves are not applied for 2 s) */
static float g_ped_hitsent[PEDMGR][PEDSL];
static u32 g_ped_hmgr[PEDMGR], g_ped_hn, g_phd_tx, g_phd_rx;
typedef struct { u32 magic, epoch, hash, slot; float hp; u8 ai[0x4C]; } pkt_phd;
static u32 ped_esig(const u8 *e) { return *(const u32 *)(e + 0x94) * 31 + *(const u32 *)(e + 0x90) * 7 + e[0xB6] * 3 + (e[0xB7] << 8) + 1; }
static void ped_apply(u32 m, ped_buf *pb, u32 now) {
    u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
    if (cnt > PEDSL || !okp(tab, cnt * 0x200)) return;
    u32 base = ((u32(THISCALL *)(u32))0x00406770u)(m);
    if (base + 10 > pb->len) return;
    const u8 *h = pb->d + base;
    if (h[0] != 1) return;
    u32 out = *(const u32 *)(h + 2);
    if (out > PEDSL || base + 10 + out * 0xBC > pb->len) { if (g_ped_bad++ < 5) put("PED: save layout not as expected\r\n"); return; }
    int bi = (int)(pb - g_pedb);
    u32 mymodel[PEDSL];
    for (u32 q = 0; q < cnt; q++) mymodel[q] = ped_skin(tab + q * 0x200);
    u64 used = 0, hostout = 0;
    const u8 *ent[PEDSL]; for (u32 z = 0; z < PEDSL; z++) ((volatile u32 *)ent)[z] = 0;   /* 0.331: no memset (freestanding) */
    for (u32 k = 0; k < out; k++) { const u8 *e = h + 10 + k * 0xBC; u32 si = *(const u16 *)e; if (si < PEDSL) { ent[si] = e; hostout |= 1ull << si; } }
    /* keep the mappings still valid */
    for (u32 si = 0; si < PEDSL; si++) {
        if (!(hostout >> si & 1)) { g_ped_map[bi][si] = 0; g_ped_hsig[bi][si] = 0; g_ped_sup[bi][si] = 0; g_ped_lt[bi][si] = 0; continue; }
        u32 cs = g_ped_map[bi][si];
        if (cs && (cs - 1 >= cnt || (used >> (cs - 1) & 1))) { g_ped_map[bi][si] = 0; cs = 0; }   /* kept while out (a model change does not move it) */
        if (cs) used |= 1ull << (cs - 1);
    }
    /* new ones: a free client slot with the same model, else (no such model here) any free slot */
    for (int pass = 0; pass < 2; pass++)
    for (u32 si = 0; si < PEDSL; si++) {
        if (!(hostout >> si & 1) || g_ped_map[bi][si]) continue;
        u32 pick = 0;
        for (u32 q = 0; q < cnt && !pick; q++) if (!(used >> q & 1) && (pass == 1 || (pb->model[si] && mymodel[q] == pb->model[si]))) pick = q + 1;
        if (pick) { g_ped_map[bi][si] = pick; used |= 1ull << (pick - 1); g_ped_hsig[bi][si] = 0; }
    }
    /* client slots out that no host pedestrian maps to: put back */
    for (u32 q = 0; q < cnt; q++) {
        u32 slot = tab + q * 0x200;
        if (*(u8 *)(slot + 0xC) && !(used >> q & 1)) { ((void(THISCALL *)(u32))0x004587C0u)(slot); g_ped_despawn++; }
    }
    {   u32 best = 0, bc = 0;
        for (u32 a = 0; a < PEDSL; a++) { if (!ent[a]) continue; u32 v = *(const u32 *)(ent[a] + 0x94), c = 0;
            for (u32 b2 = 0; b2 < PEDSL; b2++) if (ent[b2] && *(const u32 *)(ent[b2] + 0x94) == v) c++;
            if (c > bc) { bc = c; best = v; } }
        if (bc >= 2) g_ped_walk[bi] = best; }
    for (u32 si = 0; si < PEDSL; si++) g_ped_hold_off[bi][si] = 0;
    for (u32 si = 0; si < PEDSL; si++) {
        u32 cs = g_ped_map[bi][si]; if (!cs) continue;
        const u8 *e = ent[si]; u32 slot = tab + (cs - 1) * 0x200;
        u32 sg = ped_esig(e);
        for (int k = 0; k < 3; k++) g_ped_hpos[bi][si][k] = ((const float *)(e + 3))[k];
        g_ped_csig[bi][si] = sg; g_ped_ctgt[bi][si] = *(const u32 *)(e + 0xB8);
        g_ped_hhp[bi][si] = *(const float *)(e + 0x90);
        if (g_ped_hitpend[bi][si] && now - g_ped_hitpend[bi][si] < 2000 && *(u8 *)(slot + 0xC) &&
            *(float *)(slot + 0x15C) < g_ped_hhp[bi][si] - 0.5f) continue;   /* hurt here: wait for the host's answer */
        if (g_ped_sup[bi][si]) {
            if (g_ped_sup[bi][si] == sg) { if (*(u8 *)(slot + 0xC)) { ((void(THISCALL *)(u32))0x004587C0u)(slot); g_ped_despawn++; } continue; }
            g_ped_sup[bi][si] = 0; g_ped_lt[bi][si] = 0;   /* the host's one changed state: back to normal */
        }
        {   /* 0.114: its state names a target (a car it gets into) I do not have: no pedestrian rather than a frozen one */
            u32 id = *(const u32 *)(e + 0xB8), g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0, a = 0;
            if (id != 0xFFFFFFFFu) {   /* 0.133: the host's car id -> my copy of that car */
                u32 lid = cid_local(id);
                if (lid != id) { *(u32 *)(e + 0xB8) = lid; static u32 nl; if (nl++ < 20) { put("PED: target car "); putx(id); put(" -> my "); putx(lid); put("\r\n"); } id = lid; }
            }
            if (id != 0xFFFFFFFFu && mm) a = ((u32(THISCALL *)(u32, u32))0x005B4790u)(mm, id);   /* any actor with that id (only cars are kept by the game) */
            if (id != 0xFFFFFFFFu && !a) { if (*(u8 *)(slot + 0xC)) { ((void(THISCALL *)(u32))0x004587C0u)(slot); g_ped_despawn++; } g_ped_notgt++; continue; }
        }
        if (!*(u8 *)(slot + 0xC)) { ped_spawn_slot(m, slot, e); g_ped_spawn++; g_ped_slot_t[bi][si] = now; g_ped_hsig[bi][si] = sg; continue; }
        int diff = sg != g_ped_hsig[bi][si];
        int same_state = rdf(slot + 0x164) == *(const u32 *)(e + 0x94) && rdf(slot + 0x15C) == *(const u32 *)(e + 0x90);
        g_ped_hold_off[bi][si] = 0;
        if (!diff && *(const u32 *)(e + 0x94) != g_ped_walk[bi]) g_ped_hold_off[bi][si] = (u32)(e - pb->d) + 1;   /* held every frame */
        if (!diff && !same_state) {
            /* 0.111: the host's state did not change but mine did (its AI got up while the host's still crouches):
               hold it in the host's state (AI fields only, no re-spawn). 0.110 re-spawned it on the 3 m drift that
               followed: crouch, get up, walk, crouch again. */
            u8 *sl = (u8 *)slot;
            for (int k = 0; k < 4; k++) { sl[0x15C + k] = e[0x90 + k]; sl[0x164 + k] = e[0x94 + k]; sl[0x168 + k] = e[0x98 + k]; sl[0x170 + k] = e[0x9E + k]; sl[0x180 + k] = e[0xA2 + k]; sl[0x190 + k] = e[0xA6 + k]; sl[0x198 + k] = e[0xAB + k]; sl[0x1A0 + k] = e[0xB2 + k]; }
            sl[0x16C] = e[0x9C]; sl[0x16D] = e[0x9D]; sl[0x194] = e[0xAA]; sl[0x19C] = e[0xAF]; sl[0x19D] = e[0xB0]; sl[0x19E] = e[0xB1]; sl[0x1A4] = e[0xB6]; sl[0x1A5] = e[0xB7];
            g_ped_hold++;
            continue;
        }
        if (!diff) {
            u32 fr = rdf(slot + 0x40);
            if (okp(fr, 0x50)) { float *w0 = (float *)(fr + 0x40); const float *hp = (const float *)(e + 3);
                float dx = w0[0] - hp[0], dz = w0[2] - hp[2]; if (dx * dx + dz * dz > 9.0f) diff = 2; }
        }
        if (diff && now - g_ped_slot_t[bi][si] > 1500) {
            ((void(THISCALL *)(u32))0x004587C0u)(slot);
            ped_spawn_slot(m, slot, e);
            g_ped_slot_t[bi][si] = now; g_ped_hsig[bi][si] = sg; g_ped_resync++;
        }   /* too soon: stays pending, applied once the 1.5 s are over */
    }
}

/* 0.113: a pedestrian the host holds in a non-walking state (crouched, lying, ...) is held here every frame, not once a
   second: its AI fields from the host, and its time-in-state (+0x160, zeroed by the game's Load too) kept at 0, so its
   own AI never decides to get up between two updates (0.112: crouch, then it kept trying to stand up). */
/* 0.117: a pedestrian on the client that has not moved for 2.5 s while the host's one is more than 1 m away (e.g. the
   copy left frozen at a parked car's door after the host's one got in and drove off) is put back, and not re-made until
   the host's one changes state. One standing still on both sides (waiting, talking, dead) matches the host: kept.
   Only pedestrian-manager slots: drivers in cars are not pedestrians, so they are never touched. */
static void ped_stale_tick(u32 now) {
    for (int b = 0; b < PEDMGR; b++) {
        ped_buf *pb = &g_pedb[b]; u32 m = pb->mgr;
        if (!m || !pb->len || !okp(m, 0x100) || rdf(m) != 0x00623FA0u) continue;
        u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
        if (cnt > PEDSL || !okp(tab, cnt * 0x200)) continue;
        for (u32 si = 0; si < PEDSL; si++) {
            u32 cs = g_ped_map[b][si];
            if (!cs || cs - 1 >= cnt || g_ped_sup[b][si]) continue;
            if (g_ped_hitpend[b][si] && now - g_ped_hitpend[b][si] < 4000) continue;
            u32 slot = tab + (cs - 1) * 0x200, fr = rdf(slot + 0x40);
            if (!*(u8 *)(slot + 0xC) || !okp(fr, 0x50)) { g_ped_lt[b][si] = 0; continue; }
            float *w = (float *)(fr + 0x40), *lp = g_ped_lp[b][si];
            float dx = w[0] - lp[0], dy = w[1] - lp[1], dz = w[2] - lp[2];
            if (!g_ped_lt[b][si] || dx * dx + dy * dy + dz * dz > 0.01f) { for (int k = 0; k < 3; k++) lp[k] = w[k]; g_ped_lt[b][si] = now; continue; }
            if (now - g_ped_lt[b][si] < 2500) continue;
            float *hp = g_ped_hpos[b][si]; dx = w[0] - hp[0]; dz = w[2] - hp[2];
            if (dx * dx + dz * dz < 1.0f) { g_ped_lt[b][si] = now; continue; }
            ((void(THISCALL *)(u32))0x004587C0u)(slot); g_ped_despawn++; g_ped_stale++;
            /* busy with a car on the host (target set): keep it away until that changes; otherwise only re-made at
               the host's place by the next save (a walker stuck on something here) */
            if (g_ped_ctgt[b][si] != 0xFFFFFFFFu) g_ped_sup[b][si] = g_ped_csig[b][si] ? g_ped_csig[b][si] : 1;
            g_ped_lt[b][si] = 0; g_ped_hsig[b][si] = 0;
            put("PED: stale copy removed (still 2.5 s, host's one "); putf(x87_sqrt(dx * dx + dz * dz)); put(" m away) at ");
            putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put("\r\n");
        }
    }
}
/* 0.128: street pedestrians are not actors: a shot one only loses health (slot+0x15C, float ~60-80) and changes state
   (0x8C / 0x8F dying with 0 health, 0xEF / 0xF0 hurt). The host's save then put it back (it got up again). Now: a mirrored
   one with less health here than the host's gets its AI block (+0x15C..+0x1A7) sent to the host, which takes it over. */
static void ped_hit_tick(u32 now) {
    for (int b = 0; b < PEDMGR; b++) {
        ped_buf *pb = &g_pedb[b]; u32 m = pb->mgr;
        if (!m || !pb->len || !okp(m, 0x100) || rdf(m) != 0x00623FA0u) continue;
        u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
        if (cnt > PEDSL || !okp(tab, cnt * 0x200)) continue;
        for (u32 si = 0; si < PEDSL; si++) {
            u32 cs = g_ped_map[b][si]; if (!cs || cs - 1 >= cnt) continue;
            u32 sl = tab + (cs - 1) * 0x200;
            if (!*(u8 *)(sl + 0xC)) continue;
            float hp = *(float *)(sl + 0x15C), hh = g_ped_hhp[b][si];
            if (!(hp < hh - 0.5f)) continue;
            if (g_ped_hitpend[b][si] && now - g_ped_hitpend[b][si] < 2000 && !(hp < g_ped_hitsent[b][si] - 0.5f)) continue;
            pkt_phd pk; pk.magic = PHD_MAGIC; pk.epoch = g_host_epoch; pk.hash = pb->hash; pk.slot = si; pk.hp = hp;
            for (int k = 0; k < 0x4C; k++) pk.ai[k] = *(u8 *)(sl + 0x15C + k);
            for (int r = 0; r < 2; r++) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
            g_ped_hitpend[b][si] = now ? now : 1; g_ped_hitsent[b][si] = hp; g_phd_tx++;
            put("PEDHIT: hurt host slot "); putn(si); put(" of manager "); putx(pb->hash); put(" health "); putf(hh); put(" -> "); putf(hp);
            put(" state "); putx(rdf(sl + 0x164)); put("\r\n");
        }
    }
}
/* 0.193 diagnostic (0.192's name filter found no cop near either player during a gunfight): every 3 s, every type-27
   human within 30 m of my player (name, state, energy, behaviour, car, hit spheres, NPC-stream slot on the client) and
   every street pedestrian within 30 m (manager slot: model frame, health +0x15C, state +0x164). */
static void copdiag_tick(u32 mission, u32 me, u32 now) {
    static u32 last, nlog; if (now - last < 3000 || nlog > 600) return; last = now;
    u32 mf = rdf(me + 0x68); if (!okp(mf, 0x50)) return;
    float *mp = (float *)(mf + 0x40);
    static u32 acts[1024]; u32 n = npc_list(mission, acts, 1024), shown = 0;
    for (u32 i = 0; i < n && shown < 10; i++) {
        u32 a = acts[i]; if (!okp(a, 0x700) || a == me) continue;
        if (rdf(a) == 0x00623FA0u) {   /* a street pedestrian manager */
            u32 cnt = rdf(a + 0x84), tab = rdf(a + 0x7C);
            if (cnt > PEDSL || !okp(tab, cnt * 0x200)) continue;
            for (u32 k = 0; k < cnt && shown < 10; k++) {
                u32 sl = tab + k * 0x200, fr = rdf(sl + 0x40);
                if (!*(u8 *)(sl + 0xC) || !okp(fr, 0x110)) continue;
                float *w = (float *)(fr + 0x40), dx = w[0] - mp[0], dz = w[2] - mp[2];
                if (dx * dx + dz * dz > 900.0f) continue;
                shown++; nlog++;
                put("COPDIAG ped mgr "); putx(a); put(" slot "); putn(k); put(" \""); putsafe(frame_name(fr), 20); put("\" at "); putf(w[0]); put(" "); putf(w[2]);
                put(" hp="); putf(*(float *)(sl + 0x15C)); put(" st="); putx(rdf(sl + 0x164)); put("\r\n");
            }
            continue;
        }
        if (rdf(a + 0x10) != 27) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x110)) continue;
        float *w = (float *)(f + 0x40), dx = w[0] - mp[0], dz = w[2] - mp[2];
        if (dx * dx + dz * dz > 900.0f) continue;
        shown++; nlog++;
        u32 sb = rdf(a + 0x688), sn = rdf(a + 0x690);
        float *sp = (sb && sn && sn < 64 && okp(sb, 4) && okp(rdf(sb), 0x20)) ? (float *)(rdf(sb) + 0x10) : 0;
        put("COPDIAG \""); putsafe(frame_name(f), 20); put("\" vt="); putx(rdf(a)); put(" at "); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]);
        put(" st="); putx(rdf(a + 0x40C)); put(" en="); putf(*(float *)(a + 0x644)); put(" car="); putx(rdf(a + 0x98));
        put(" beh="); putx(rdf(a + 0x5FC)); put(" sph="); putn(sn); put(" live="); putn(*(u8 *)(a + 0x694)); if (sp) { put(" s0="); putf(sp[0]); put(" "); putf(sp[1]); put(" "); putf(sp[2]); }
        if (g_role == 1) { npc_slot *c = npc_cache_find_actor(a); if (c) { put(" slot rx_age="); putn(c->last_rx ? now - c->last_rx : 0xFFFFFFFFu); put(" dead="); putn(c->dead); } else put(" NOT in npc cache"); }
        put("\r\n");
    }
}
static void phd_recv(void *buf, int len) {
    pkt_phd *pk = (pkt_phd *)buf;
    if (g_role != 0 || len != (int)sizeof(pkt_phd) || pk->epoch != g_epoch) return;
    g_phd_rx++;
    for (u32 i = 0; i < g_ped_hn; i++) {
        u32 m = g_ped_hmgr[i];
        if (!okp(m, 0x100) || rdf(m) != 0x00623FA0u || str_hash(frame_name(rdf(m + 0x68))) != pk->hash) continue;
        u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
        if (pk->slot >= cnt || !okp(tab, cnt * 0x200)) return;
        u32 sl = tab + pk->slot * 0x200;
        if (!*(u8 *)(sl + 0xC)) return;
        float before = *(float *)(sl + 0x15C);
        if (!(pk->hp < before)) return;   /* already as hurt (or more) here */
        {   /* 0.129: only the fields the game's own save carries (the ones ped_apply holds); 0.128 copied the whole block,
               with the client's pointers in it -> host crash ~20 s later */
            static const u16 f4[] = { 0x15C, 0x160, 0x164, 0x168, 0x170, 0x180, 0x190, 0x198, 0x1A0 };
            static const u16 f1[] = { 0x16C, 0x16D, 0x194, 0x19C, 0x19D, 0x19E, 0x1A4, 0x1A5 };
            for (u32 j = 0; j < sizeof(f4) / 2; j++) *(u32 *)(sl + f4[j]) = *(u32 *)(pk->ai + (f4[j] - 0x15C));
            for (u32 j = 0; j < sizeof(f1) / 2; j++) *(u8 *)(sl + f1[j]) = pk->ai[f1[j] - 0x15C];
        }
        put("PEDHIT: the client hurt my slot "); putn(pk->slot); put(" health "); putf(before); put(" -> "); putf(pk->hp); put(" state "); putx(rdf(sl + 0x164)); put("\r\n");
        return;
    }
}
static void ped_hold_tick(void) {
    ped_hit_tick(GetTickCount());
    ped_stale_tick(GetTickCount());
    for (int b = 0; b < PEDMGR; b++) {
        ped_buf *pb = &g_pedb[b]; u32 m = pb->mgr;
        if (!m || !pb->len || pb->seq != pb->loaded_seq || !okp(m, 0x100) || rdf(m) != 0x00623FA0u) continue;   /* offsets belong to the applied save */
        u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
        if (cnt > PEDSL || !okp(tab, cnt * 0x200)) continue;
        for (u32 si = 0; si < PEDSL; si++) {
            u32 off = g_ped_hold_off[b][si], cs = g_ped_map[b][si];
            if (!off || !cs || cs - 1 >= cnt || off - 1 + 0xBC > pb->len) continue;
            const u8 *e = pb->d + off - 1; u8 *sl = (u8 *)(tab + (cs - 1) * 0x200);
            if (!sl[0xC]) continue;
            if (g_ped_hitpend[b][si] && GetTickCount() - g_ped_hitpend[b][si] < 2000) continue;
            /* 0.114: only when it has left the host's state (its AI getting it up); one in the same state as the host
               (dying, getting into a car) is left alone: 0.113 kept every non-walking one at time 0 and froze those
               animations on their first frame (arms out, mid-air) */
            if (*(u32 *)(sl + 0x164) == *(const u32 *)(e + 0x94) && *(u32 *)(sl + 0x15C) == *(const u32 *)(e + 0x90)) continue;
            for (int k = 0; k < 4; k++) { sl[0x15C + k] = e[0x90 + k]; sl[0x164 + k] = e[0x94 + k]; sl[0x168 + k] = e[0x98 + k]; sl[0x170 + k] = e[0x9E + k]; sl[0x180 + k] = e[0xA2 + k]; sl[0x190 + k] = e[0xA6 + k]; sl[0x198 + k] = e[0xAB + k]; sl[0x1A0 + k] = e[0xB2 + k]; }
            sl[0x16C] = e[0x9C]; sl[0x16D] = e[0x9D]; sl[0x194] = e[0xAA]; sl[0x19C] = e[0xAF]; sl[0x19D] = e[0xB0]; sl[0x19E] = e[0xB1]; sl[0x1A4] = e[0xB6]; sl[0x1A5] = e[0xB7];
            *(u32 *)(sl + 0x160) = 0;
        }
    }
}
/* 0.127 diagnostic: every change of a pedestrian slot's state (+0x15C activity, +0x164 state) within 25 m of me, both
   sides, to learn what a shot / dying pedestrian looks like (the client cannot kill street pedestrians yet) */
static void ped_state_log(u32 mission, u32 now) {
    static u32 last, mg[4], nmg, lastfind, prev[PEDMGR][PEDSL], prev2[PEDMGR][PEDSL], nlog;
    if (now - last < 50 || nlog > 1500) return;
    last = now;
    if (now - lastfind > 3000) { lastfind = now; nmg = (u32)ped_mgrs(mission, mg, 4); }
    float *me = player_pos(); if (!me) return;
    for (u32 b = 0; b < nmg; b++) {
        u32 m = mg[b]; if (!okp(m, 0x100) || rdf(m) != 0x00623FA0u) continue;
        u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
        if (cnt > PEDSL || !okp(tab, cnt * 0x200)) continue;
        for (u32 q = 0; q < cnt; q++) {
            u32 sl = tab + q * 0x200, fr = rdf(sl + 0x40);
            u32 st = *(u8 *)(sl + 0xC) ? rdf(sl + 0x164) : 0xFFFFFFFFu, ac = rdf(sl + 0x15C);
            if (st == prev[b][q] && ac == prev2[b][q]) continue;
            u32 ps = prev[b][q]; prev[b][q] = st; prev2[b][q] = ac;
            if (!okp(fr, 0x50)) continue;
            float *w = (float *)(fr + 0x40), dx = w[0] - me[0], dz = w[2] - me[2];
            if (dx * dx + dz * dz > 625.0f) continue;
            nlog++;
            put("PEDST m"); putn(b); put(" #"); putn(q); put(" state "); putx(ps); put(" -> "); putx(st); put(" act "); putx(ac);
            put(" 160="); putx(rdf(sl + 0x160)); put(" 168="); putx(rdf(sl + 0x168)); put(" 170="); putx(rdf(sl + 0x170)); put(" 1a4="); putx(*(u16 *)(sl + 0x1A4));
            put(" t="); putn(now - g_t0); put("\r\n");
        }
    }
}
static void ped_tick(u32 mission, u32 now) {
    if (!g_ped_on || g_sock == 0xFFFFFFFFu) return;
    static u32 mgrs[PEDMGR], nm, lastfind, lastmission, last_tx[PEDMGR], last_mask[PEDMGR], seq;
    static u32 lgen; if (mission != lastmission || lgen != g_scene_gen || now - lastfind > 5000) { lastmission = mission; lgen = g_scene_gen; lastfind = now; nm = (u32)ped_mgrs(mission, mgrs, PEDMGR);
        for (u32 k = 0; k < PEDMGR; k++) g_ped_hmgr[k] = k < nm ? mgrs[k] : 0; g_ped_hn = nm; }
    if (g_role == 0) {
        static u32 lastt; if (now - lastt < 100) return; lastt = now;
        for (u32 i = 0; i < nm; i++) {
            u32 m = mgrs[i]; if (!okp(m, 0x100) || rdf(m) != 0x00623FA0u) continue;
            u32 mk = ped_mask(m), sig = mk;
            {   u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
                if (cnt <= PEDSL && okp(tab, cnt * 0x200)) for (u32 q = 0; q < cnt; q++) { u32 sl = tab + q * 0x200; if (*(u8 *)(sl + 0xC)) sig = sig * 31 + rdf(sl + 0x164) * 7 + rdf(sl + 0x15C) * 3 + *(u8 *)(sl + 0x1A4) + (*(u8 *)(sl + 0x1A5) << 8); } }
            {   u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);   /* 0.133: cars my pedestrians target (cops' police car) */
                if (cnt <= PEDSL && okp(tab, cnt * 0x200)) for (u32 q = 0; q < cnt; q++) { u32 sl = tab + q * 0x200;
                    if (!*(u8 *)(sl + 0xC)) continue;
                    u32 tg = rdf(sl + 0x1A8);   /* the car it is busy with (spawn sets it from entry +0xB8) */
                    if (okp(tg, 0x2200) && rdf(tg) == 0x00623618u) pcar_send(rdf(tg + 0x18), now); } }
            if (sig == last_mask[i] && now - last_tx[i] < 1000) continue;
            mk = ped_mask(m);
            static pkt_ped pk;
            u32 sz = ((u32(THISCALL *)(u32))vfn(m, 0x58))(m);
            if (!sz || sz > sizeof(pk.d)) { if (g_ped_bad++ < 5) { put("PED: save size "); putn(sz); put("\r\n"); } continue; }
            u8 *p = pk.d;
            if (!((u8(THISCALL *)(u32, u8 **))vfn(m, 0x5C))(m, &p)) continue;
            {   u32 cnt = rdf(m + 0x84), tab = rdf(m + 0x7C);
                for (u32 q = 0; q < PEDSL; q++) { u32 fr = (q < cnt && okp(tab, cnt * 0x200)) ? rdf(tab + q * 0x200 + 0x40) : 0; pk.model[q] = (q < cnt && okp(tab, cnt * 0x200)) ? ped_skin(tab + q * 0x200) : 0; (void)fr; }
                static u32 named[PEDMGR]; if (!named[i]) { named[i] = 1; put("PED: \""); putsafe(frame_name(rdf(m + 0x68)), 20); put("\" models:");
                    for (u32 q = 0; q < cnt && q < PEDSL; q++) { u32 fr = rdf(tab + q * 0x200 + 0x40); put(" "); putx(ped_skin(tab + q * 0x200)); (void)fr; } put("\r\n"); } }
            pk.magic = PED_MAGIC; pk.seq = ++seq; pk.epoch = g_epoch; pk.hash = str_hash(frame_name(rdf(m + 0x68))); pk.mask = mk; pk.len = (u32)(p - pk.d);
            sendto(g_sock, (const char *)&pk, (int)(24 + 4 * PEDSL + pk.len), 0, &g_peer, sizeof(g_peer));
            last_mask[i] = sig; last_tx[i] = now; g_ped_tx++;
        }
        static u32 lastlog; if (now - lastlog > 10000) { lastlog = now; put("PED host: managers="); putn(nm); put(" tx="); putn(g_ped_tx); put("\r\n"); }
        return;
    }
    /* 0.332: my hits first: the centre's manager ("manhatan people", 37 slots, busy) sends a new save nearly every 100 ms,
       and applying it put the host's health back before ped_hit_tick (frame hook) saw my hit: most of the client's hits
       there were lost (pedestrians would not die). Hits are now taken before each apply too. */
    ped_hit_tick(now);
    for (int b = 0; b < PEDMGR; b++) {
        ped_buf *pb = &g_pedb[b];
        if (!pb->len || now - pb->rx > 4000) continue;
        if (!pb->mgr || !okp(pb->mgr, 0x100) || rdf(pb->mgr) != 0x00623FA0u || str_hash(frame_name(rdf(pb->mgr + 0x68))) != pb->hash) {
            pb->mgr = 0;
            for (u32 i = 0; i < nm; i++) if (okp(mgrs[i], 0x100) && str_hash(frame_name(rdf(mgrs[i] + 0x68))) == pb->hash) pb->mgr = mgrs[i];
            if (!pb->mgr) continue;
            pb->maxsave = rdf(pb->mgr + 0xA8);
            put("PED: mirroring manager \""); putsafe(frame_name(rdf(pb->mgr + 0x68)), 20); put("\" (own max "); putn(pb->maxsave); put(")\r\n");
            {   u32 cnt = rdf(pb->mgr + 0x84), tab = rdf(pb->mgr + 0x7C); put("PED: "); putn(cnt); put(" slots, my models:");
                if (cnt <= PEDSL && okp(tab, cnt * 0x200)) for (u32 q = 0; q < cnt; q++) { u32 fr = rdf(tab + q * 0x200 + 0x40); put(" "); putx(ped_skin(tab + q * 0x200)); (void)fr; }
                put("\r\n"); }
        }
        u32 m = pb->mgr;
        if (!rdf(m + 0x84)) {
            /* 0.330: "manhatan people" (mise07, the centre) had no slots here yet (they are made by the manager itself as
               it works): with its max at 0 they were never made, and nothing of the host's could be placed (0.329: no
               pedestrians at all there). It keeps its own max until it has slots. */
            *(u32 *)(m + 0xA8) = pb->maxsave;
            static u32 nl; if (nl++ < 10) { put("PED: \""); putsafe(frame_name(rdf(m + 0x68)), 20); put("\" has no slots yet, left to make them\r\n"); }
            continue;
        }
        *(u32 *)(m + 0xA8) = 0;   /* no pedestrians of its own */
        if (pb->loaded_seq == pb->seq) continue;
        pb->loaded_seq = pb->seq;
        ped_apply(m, pb, now);
    }
    ped_hold_tick();
    static u32 lastlog; if (now - lastlog > 10000) { lastlog = now; put("PED client: rx="); putn(g_ped_rx); put(" spawn="); putn(g_ped_spawn); put(" despawn="); putn(g_ped_despawn); put(" resync="); putn(g_ped_resync); put(" hold="); putn(g_ped_hold); put(" notgt="); putn(g_ped_notgt); put("\r\n"); }
}
static void ped_recv(void *buf, int len) {
    pkt_ped *pk = (pkt_ped *)buf;
    if (g_role != 1 || len < 24 + 4 * PEDSL || pk->len > sizeof(pk->d) || len < (int)(24 + 4 * PEDSL + pk->len) || pk->epoch != g_host_epoch) return;
    int b = -1;
    for (int k = 0; k < PEDMGR; k++) if (g_pedb[k].len && g_pedb[k].hash == pk->hash) b = k;
    if (b < 0) for (int k = 0; k < PEDMGR; k++) if (!g_pedb[k].len) { b = k; break; }
    if (b < 0) return;
    ped_buf *pb = &g_pedb[b];
    if (pk->seq <= pb->seq && pb->hash == pk->hash) return;
    pb->hash = pk->hash; pb->mask = pk->mask; pb->len = pk->len; pb->seq = pk->seq; pb->rx = GetTickCount();
    for (int q = 0; q < PEDSL; q++) pb->model[q] = pk->model[q];
    for (u32 k = 0; k < pk->len; k++) pb->d[k] = pk->d[k];
    g_ped_rx++;
}
/* ---- 0.182: the client gets its own car ----
   When a mission script seats the player at the wheel (HUMAN_FORCE_SETTOCAR, op 0x6A -> 0x57E020(human, car, seat) at
   0x470BD5), both sides note it. Once no cutscene runs and the player still sits there, each side builds a car of the same
   model ("coop_car") 3.6 m to the left of that car, the way the game's own cheat car is built (0x47863E): frame type 9
   from the factory *0x647ED8, model loaded by 0x4087E0, car = new 0x221C + ctor 0x41BB80, placed, filed in the scene
   (game+0x10 via 0x47ADF0), Init(frame), vtbl+0x64, +0x220C = 1, mission 0x5A7B70, 0x4CE960(sim, 100), +0x65 = 1.
   The host keeps the mission's car (with the NPCs); the client is moved out of it into its own car (0x57E020 again).
   Both names match, so the car stream (by name hash) carries the client's driving to the host's copy.
   A Retry runs the script again: the old coop car is reused when it still stands at the spot, else frozen (Update
   skipped) and parked 2 km under the map, and a new one is built. */
static u32 g_cc_src, g_cc_req_t, g_cc_done_src, g_cc_built, g_cc_moved;
/* 0.264: Molotov Party (mise03): no car of the client's own. Both start at the wheel of "auto" (Paulie beside); the
   client stays in it and the ride rules move it to a back seat. A second car only gave Paulie somewhere to run to
   (he followed whichever Tommy left, sat in the coop car, vanished and jammed it). Known by a script object of that
   mission in the mission's actor vector (+0xF0..+0xF4): "load mise03-..." / "load z mise03-...". */
static int cc_ride_mission(void) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) return 0;
    u32 b = rdf(m + 0xF0), e = rdf(m + 0xF4);
    if (!b || e < b || (e - b) / 4 > 4096) return 0;
    for (u32 q = b; q < e; q += 4) {
        u32 x = rdf(q); if (!okp(x, 0x70)) continue;
        u32 fr = rdf(x + 0x68); if (!okp(fr, 0x104)) continue;
        const char *nm = frame_name(fr); if (!nm || IsBadReadPtr(nm, 16)) continue;
        const char *t = nm;
        if (t[0] != 'l' || t[1] != 'o' || t[2] != 'a' || t[3] != 'd' || t[4] != ' ') continue;
        t += 5; if (t[0] == 'z' && t[1] == ' ') t += 2;
        if (t[0] == 'm' && t[1] == 'i' && t[2] == 's' && t[3] == 'e' && t[4] == '0' && t[5] == '3' && t[6] == '-') return 1;
        /* 0.347: mise08-mesto (starts at the wheel of "chev" in front of the bar, Tommy alone): no car of the client's
           own either, the client rides beside the host (seat 1). Only that scene has "load mise08-hotel". */
        if (lstrcmpiA(nm, "load mise08-hotel") == 0) return 2;
    }
    {   /* 0.348: 0.347 never matched mise08-mesto through that vector (the client got its own car): every actor of the
           scene by name as well */
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n; i++) {
            u32 a = acts[i], fr = rdf(a + 0x68);
            if (rdf(a + 0x10) != 5 || !okp(fr, 0x104)) continue;
            const char *nm = frame_name(fr); if (!nm || IsBadReadPtr(nm, 18)) continue;
            if (lstrcmpiA(nm, "load mise08-hotel") == 0) return 2;
        }
    }
    return 0;
}
/* 0.426 (user): mise15-mesto also holds the mission's last part ("load posledni cast", after the port, up to the load of
   mise16-saliery): the chase-only rules (F10 in a car at a checkpoint, the x2 zones, the exit without waiting) apply
   only while a player sits in the chase car model "hudcou02.i3d" (the host's hudcou2 or the client's copy), or did
   so in the last 2 minutes. */
static int chase_part(void) {
    static u32 seen_t;
    if (!posledni_on()) return 0;
    u32 now = GetTickCount(), g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    u32 cars[2] = { me ? rdf(me + 0x98) : 0, (g_peer_car && now - g_peer_car_t < 2000) ? g_peer_car : 0 };
    for (int k = 0; k < 2; k++) {
        u32 c = cars[k]; if (!c || !okp(c, 0x2300) || rdf(c) != 0x00623618u) continue;
        u32 f = rdf(c + 0x68); if (!okp(f, 0x160)) continue;
        const char *md = frame_model(f); if (!md || IsBadReadPtr(md, 8)) continue;
        const char *b = md; for (const char *q = md; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
        if (lstrcmpiA(b, "hudcou02.i3d") == 0) { seen_t = now | 1; break; }
    }
    return seen_t && now - seen_t < 120000;
}
/* 0.418: mise15-mesto = the scene with the script "load posledni cast" */
static int posledni_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 20) && lstrcmpiA(nm, "load posledni cast") == 0) on = 1; } }
    }
    return on;
}
static void THISCALL fstc_wrap(u32 human, u32 car, u32 seat) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(human, car, seat);
    if (g_sock == 0xFFFFFFFFu || !human || human != me || seat != 0 || !car || car == g_cc_car || cc_is_old(car)) return;
    if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) return;
    if (cc_ride_mission()) { g_cc_src = car; g_cc_req_t = 0; g_cc_done_src = car;
        put("CC: script seated me at the wheel of \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\": no car of the client's own in this mission, we share it\r\n"); return; }
    /* 0.378 (user): mise12-garage -> mise12-mesto: the client that came in a car of its own keeps it (its game seats it
       there, the host mirrors it as the peer's car): no "coop_car" copy too. On foot: the copy as always. */
    /* 0.418 (user): mise15-mesto, Rainbow Garden: after its cutscene the script seats me at the wheel of "g_car_0" again:
       no "coop_car" copy there (the client rides along). The chase car "hudcou2" keeps its copy. */
    if (posledni_on() && lstrcmpiA(frame_name(rdf(car + 0x68)), "g_car_0") == 0) { g_cc_src = car; g_cc_req_t = 0; g_cc_done_src = car;
        put("CC: script seated me at the wheel of \"g_car_0\" (mise15-mesto): no copy\r\n"); return; }
    if (g_role == 0 && g_carry_garage && g_carry_peer == 2) { g_cc_src = car; g_cc_req_t = 0; g_cc_done_src = car;
        put("CC: script seated me at the wheel of \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\": the client came from the garage in its own car, no copy\r\n"); return; }
    g_cc_src = car; g_cc_req_t = GetTickCount() ? GetTickCount() : 1; g_cc_done_src = 0;
    put("CC: script seated me at the wheel of \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\", my own car will follow\r\n");
}
/* ---- 0.350: the player-fire event (SETPLAYERFIREEVENT, op 0x73: mission+0x2D50 script, +0x2D54 event). The player's
   shot runs 0x5B0680(mission) at 0x59542B, which sends that event. mise08-hotel "supervisor": the first shot sets off
   the guards (zakernak / zakernak2 attack); the client's shots never did it on the host. Client: each shot (at most
   every 300 ms) goes to the host; host: the same call, so its script gets the event as for its own shot. */
static void THISCALL fire_wrap(u32 m) {
    if (g_role == 1 && g_sock != 0xFFFFFFFFu && !g_dark) {
        static u32 last, seq; u32 now = GetTickCount();
        if (now - last > 300) {
            last = now;
            u32 pk[3] = { FIRE_MAGIC, ++seq, g_host_epoch };
            for (int r = 0; r < 2; r++) sendto(g_sock, (const char *)pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        }
    }
    ((void(THISCALL *)(u32))0x005B0680u)(m);
}
static void fire_recv(void *buf, int len) {
    u32 *pk = (u32 *)buf; static u32 last_seq;
    if (g_role != 0 || len != 12 || pk[1] == last_seq || pk[2] != g_epoch) return;
    last_seq = pk[1];
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m || !rdf(m + 0xE4) || g_reload_t) return;
    u32 sc = rdf(m + 0x2D50);
    if (!sc) return;
    put("FIRE: the client fired: the mission's player-fire event "); putn(rdf(m + 0x2D54)); put(" goes off here\r\n");
    ((void(THISCALL *)(u32))0x005B0680u)(m);
}
static void install_fire_hook(void) {
    u8 *p = (u8 *)0x0059542Bu;
    if (p[0] != 0xE8 || 0x0059542Bu + 5 + *(int *)(p + 1) != 0x005B0680u) { put("FIRE: player-fire call site unexpected, not hooked\r\n"); return; }
    call_site(0x0059542Bu, 5, (void *)fire_wrap);
    put("FIRE: player-fire event hooked\r\n");
}
static void install_cc_hook(void) {
    u8 *p = (u8 *)0x00470BD5u;
    if (p[0] != 0xE8 || 0x00470BD5u + 5 + *(int *)(p + 1) != 0x0057E020u) { put("CC: HUMAN_FORCE_SETTOCAR call site unexpected, not hooked\r\n"); return; }
    call_site(0x00470BD5u, 5, (void *)fstc_wrap);
    put("CC: HUMAN_FORCE_SETTOCAR hooked\r\n");
}
static int cc_in_mission(u32 m, u32 car) {   /* pointer compare only: the mission's actor vector (+0x124 .. +0x128) */
    u32 b = rdf(m + 0x124), e = rdf(m + 0x128);
    if (!b || e < b || (e - b) / 4 > 8192) return 0;
    for (u32 q = b; q < e; q += 4) if (rdf(q) == car) return 1;
    return 0;
}
static u32 g_cc_spot_fwd;   /* 0.204: a Retry rebuild goes in front of the car (beside it, it stood in a building) */
static void cc_spot(u32 src, float *pos, float *quat) {
    u32 f = rdf(src + 0x68);
    if (g_cc_spot_fwd) {
        float *w = (float *)(f + 0x40), *z = (float *)(f + 0x30);
        {   /* 0.209: at the city start after the bar's garage (the host's car starts near -1757, 17.5) the second car goes to a
               fixed free spot on the street (where the host parked in the test: -1757.09, 2.10), 1 m up, same heading */
            float dx = w[0] - (-1757.2f), dz = w[2] - 17.5f;
            if (dx * dx + dz * dz < 40.0f * 40.0f) {
                pos[0] = -1757.09f; pos[1] = w[1] + 1.0f; pos[2] = 2.10f;
                for (int k = 0; k < 4; k++) quat[k] = ((float *)(f + 0x9C))[k];
                return;
            }
        }
        float l = z[0] * z[0] + z[1] * z[1] + z[2] * z[2], inv = 1.0f;
        if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
        for (int k = 0; k < 3; k++) pos[k] = w[k] + z[k] * inv * 8.0f;
        pos[1] = w[1] + 1.0f;
        for (int k = 0; k < 4; k++) quat[k] = ((float *)(f + 0x9C))[k];
        return;
    }
    float *w = (float *)(f + 0x40), *x = (float *)(f + 0x10);
    float l = x[0] * x[0] + x[1] * x[1] + x[2] * x[2], inv = 1.0f;
    if (l > 0.0001f) { /* 1/sqrt by Newton, no libm */ float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
    for (int k = 0; k < 3; k++) pos[k] = w[k] - x[k] * inv * 3.6f;
    pos[1] = w[1] + 0.7f;   /* 0.187: a little above the road (0.186: the client's taxi fell through the road at a start) */
    for (int k = 0; k < 4; k++) quat[k] = ((float *)(f + 0x9C))[k];
}
static void cc_forget_ptr(u32 car) {   /* nothing of mine keeps pointing at a car I park */
    for (int i = 0; i < 4; i++) if (g_rc[i].actor == car) { g_rc[i].actor = 0; g_rc[i].last_rx = 0; g_rc[i].st_rx = 0; }
    if (g_send_car == car) g_send_car = 0;
    if (g_peer_car == car) g_peer_car = 0;
    if (g_pup_car == car) g_pup_car = 0;
}
static void cc_park(u32 car) {
    if (!car || cc_is_old(car)) return;
    if (g_cc_nold < 16) g_cc_old[g_cc_nold++] = car;
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
    for (u32 k = 0; k < n && k < 8; k++) if (rdf(b + k * 0xA0 + 0x10)) ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, k, 0);
    u32 f = rdf(car + 0x68);
    if (okp(f, 0x160)) { float v[3] = { 0.0f, -2000.0f, 0.0f }; ((frame_set_pos_t)FN_SET_POS)(f, v); ((frame_update_t)vfn(f, 0x18))(f); car_sim_follow(car); }
    cc_forget_ptr(car);
    put("CC: old coop car "); putx(car); put(" frozen and parked under the map\r\n");
}
/* 0.183: built the way ACTOR_DUPLICATE (op 0xDB, 0x474A91) copies an actor; 0.182 used the cheat car's path and the host
   died somewhere in it (no log: the buffered lines were lost). Every step is logged and flushed. */
static u32 cc_build(u32 src, const float *pos, const float *quat, const char *want_model) {
    {   /* 0.421 (user): a save made after a copy was built has its own "coop_car" (mise15-mesto, slot 375): with a new one
           there were two of that name, the car stream followed the old one (the host saw the client drive its old car,
           the new copy stood empty). Every other "coop_car" of the mission goes under the map first. */
        u32 g0 = rdf(0x0063788Cu), m0 = g0 ? rdf(g0 + 0x24) : 0;
        static u32 acts0[2048]; u32 n0 = m0 ? npc_list(m0, acts0, 2048) : 0;
        for (u32 i = 0; i < n0; i++) {
            u32 c = acts0[i]; if (!okp(c, 0x2300) || rdf(c) != 0x00623618u || rdf(c + 0x10) != 4 || cc_is_old(c)) continue;
            const char *cn = frame_name(rdf(c + 0x68)); if (!cn || lstrcmpiA(cn, "coop_car") != 0) continue;
            u32 b = rdf(c + 0x21CC), e = rdf(c + 0x21D0), ns = b && e > b ? (e - b) / 0xA0 : 0, occ = 0;
            u32 me0 = m0 ? rdf(m0 + 0xE4) : 0;
            for (u32 q = 0; q < ns && q < 8; q++) { u32 h = rdf(b + q * 0xA0 + 0x10); if (h && h != me0) occ = 1; }
            if (occ) continue;
            if (c == g_cc_car) g_cc_car = 0;
            put("CC: an older \"coop_car\" of this mission (from the save) parked first\r\n");
            cc_park(c);
        }
    }
    (void)quat;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, sf = rdf(src + 0x68);
    if (!g || !m || !okp(sf, 0x160)) return 0;
    put("CC: build: source frame "); putx(sf); put(" type "); putn(rdf(sf + 0x110)); put(" parent "); putx(rdf(sf + 0x120)); put("\r\n"); flush();
    if (rdf(sf + 0x110) != 9) { put("CC: the source frame is not a model frame, no copy\r\n"); return 0; }
    const char *path = (const char *)rdf(sf + 0x154);
    if (!path || IsBadReadPtr(path, 4)) { put("CC: no model file\r\n"); return 0; }
    const char *base = path; for (const char *q = path; *q && q - path < 200; q++) if (*q == '\\') base = q + 1;
    char model[64]; int k = 0; for (; k < 63 && base[k]; k++) model[k] = base[k]; model[k] = 0;
    if (want_model && want_model[0]) {   /* 0.197: the client's own car choice from before the scene change */
        put("CC: build: the client chose \""); putsafe(want_model, 39); put("\" (the mission's car is \""); putsafe(model, 39); put("\")\r\n");
        for (k = 0; k < 63 && want_model[k]; k++) model[k] = want_model[k]; model[k] = 0;
    }
    put("CC: build: model \""); putsafe(model, 60); put("\"\r\n"); flush();
    u32 fac = rdf(0x00647ED8u); if (!fac) return 0;
    u32 f = ((u32(WINAPI *)(u32, u32))vfn(fac, 0x50))(fac, 9);
    if (!f) { put("CC: frame factory returned 0\r\n"); return 0; }
    if (((u32(THISCALL *)(u32, u32, const char *, u32, u32, u32, u32))0x004087E0u)(0x00647DD0u, f, model, 0, 0, 0, 0) != 0) {
        put("CC: model did not load\r\n"); flush();
        ((void(WINAPI *)(u32))vfn(f, 0))(f); return 0;
    }
    put("CC: build: model loaded into frame "); putx(f); put("\r\n"); flush();
    ((void(WINAPI *)(u32, const char *))vfn(f, 0x28))(f, "coop_car");
    ((void(WINAPI *)(u32, u32, u32))vfn(f, 0x2C))(f, rdf(sf + 0x120), 0);   /* under the same parent */
    {   /* local position = the source's local position + the wanted world shift (parent: an unrotated sector) */
        float *sw = (float *)(sf + 0x40), *sl = (float *)(sf + 0x80), lp[3];
        for (int j = 0; j < 3; j++) lp[j] = sl[j] + (pos[j] - sw[j]);
        ((void(THISCALL *)(u32, const float *))0x00460980u)(f, lp);
        float q[4]; for (int j = 0; j < 4; j++) q[j] = ((float *)(sf + 0x9C))[j];
        ((void(THISCALL *)(u32, const float *))0x0043BCE0u)(f, q);
    }
    ((frame_update_t)vfn(f, 0x18))(f);
    put("CC: build: frame placed\r\n"); flush();
    u32 car = ((u32(THISCALL *)(u32, u32))0x0053F7D0u)(g, rdf(src + 0x10));
    if (!car) { put("CC: actor factory returned 0\r\n"); ((void(WINAPI *)(u32))vfn(f, 0))(f); return 0; }
    if (!((u8(THISCALL *)(u32, u32))vfn(car, 0x48))(car, f)) {
        put("CC: car Init failed\r\n"); flush();
        ((void(THISCALL *)(u32))vfn(car, 0x44))(car); return 0;
    }
    put("CC: build: car "); putx(car); put(" initialised\r\n"); flush();
    ((void(THISCALL *)(u32, u32))0x0047AFE0u)(car, 1);
    ((void(THISCALL *)(u32, u32))0x005A77C0u)(m, car);
    g_cc_built++;
    put("CC: built coop car "); putx(car); put(" model \""); putsafe(model, 40); put("\" at "); putf(pos[0]); put(" "); putf(pos[1]); put(" "); putf(pos[2]);
    put(" (parent \""); putsafe(frame_name(rdf(sf + 0x120)), 24); put("\")\r\n"); flush();
    return car;
}
static void cc_seats_off(u32 car) {   /* 0.191 host: Paulie/Sam left my car for the client's (Molotov Party): its seats are not usable here */
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
    /* 0.259: this also kept ME out: the host could see "Get in back" on the client's car but the entry was cut off (every
       500 ms the seat flag +0xC went back to 0; 0.258 log "usable 0x0 of 4" each time). While I stand within 6 m of the
       car on foot, or sit in it, its free seats are usable (the 0.192 step still moves Paulie / Sam back to my car). */
    {
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, f = rdf(car + 0x68);
        float *mp = player_pos();
        int in_it = me && rdf(me + 0x98) == car;
        int near = 0;
        if (me && !rdf(me + 0x98) && mp && okp(f, 0x50)) { float dx = *(float *)(f + 0x40) - mp[0], dz = *(float *)(f + 0x48) - mp[2]; near = dx * dx + dz * dz < 36.0f; }
        if (in_it || near) {
            static u32 lastlog;
            for (u32 k = 0; k < n && k < 8; k++) if (!rdf(b + k * 0xA0 + 0x10)) *(u8 *)(b + k * 0xA0 + 0xC) = 1;
            if (GetTickCount() - lastlog > 10000) { lastlog = GetTickCount(); put("CC: I am at the client's car: its seats are open for me\r\n"); }
            return;
        }
    }
    for (u32 k = 0; k < n && k < 8; k++) {
        u32 h = rdf(b + k * 0xA0 + 0x10);
        if (*(u8 *)(b + k * 0xA0 + 0xC) && !h) { *(u8 *)(b + k * 0xA0 + 0xC) = 0; }
    }
}
static int npc_in_peer_car(const float *p) {   /* 0.261: p within 1.5 m (xz) of the centre of a car the peer drives here */
    if (!p) return 0;
    u32 now = GetTickCount();
    for (int i = 0; i < 4; i++) {
        u32 a = g_rc[i].actor;
        if (!a || !g_rc[i].last_rx || now - g_rc[i].last_rx > 600 || a == g_send_car || !okp(a, 0x70)) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x50)) continue;
        float dx = p[0] - *(float *)(f + 0x40), dz = p[2] - *(float *)(f + 0x48);
        if (dx * dx + dz * dz < 2.25f) return 1;   /* inside the cabin only, not someone beside a door */
    }
    return 0;
}
/* 0.261 diagnostics: my state changes on foot next to a car the peer drives (the "get in" that goes nowhere) */
static void entry_diag(u32 me, u32 now) {
    static u32 lastst = 0xFFFFFFFFu, nlog;
    u32 st = rdf(me + 0x40C);
    if (st == lastst) return;
    lastst = st;
    if (rdf(me + 0x98) || nlog >= 60) return;
    float *mp = player_pos(); if (!mp) return;
    for (int i = 0; i < 4; i++) {
        u32 a = g_rc[i].actor;
        if (!a || !g_rc[i].last_rx || now - g_rc[i].last_rx > 600 || a == g_send_car || !okp(a, 0x2200)) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x50)) continue;
        float cx = *(float *)(f + 0x40), cz = *(float *)(f + 0x48), dx = mp[0] - cx, dz = mp[2] - cz;
        if (dx * dx + dz * dz > 64.0f) continue;
        nlog++;
        u32 b = rdf(a + 0x21CC), e = rdf(a + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
        put("ENTRY st="); putn(st); put(" car \""); putsafe(frame_name(f), 24); put("\" mask="); putx(rdf(a + 0x21C0));
        put(" allow="); putx(rdf(a + 0x21C4)); put(" lock="); putn(*(u8 *)(a + 0x20F6)); put(" f4="); putn(*(u8 *)(a + 0x20F4));
        put(" pdoors="); putn(g_rc[i].pdoors); put(" seats:");
        for (u32 k = 0; k < n && k < 6; k++) { put(" "); putn(*(u8 *)(b + k * 0xA0 + 0xC)); put("/"); putx(rdf(b + k * 0xA0 + 0x10)); }
        put(" humans near:");
        for (u32 j = 0; j < g_nc_n; j++) {
            npc_slot *c = &g_nc[j]; if (!c->frame || !okp(c->frame, 0x50)) continue;
            float hx = *(float *)(c->frame + 0x40) - cx, hz = *(float *)(c->frame + 0x48) - cz;
            if (hx * hx + hz * hz < 9.0f) { put(" \""); putsafe(frame_name(c->frame), 16); put("\" car="); putx(okp(c->actor, 0x100) ? rdf(c->actor + 0x98) : 0); put(" sph="); putn(okp(c->actor, 0x700) ? *(u8 *)(c->actor + 0x694) : 0); }
        }
        put("\r\n");
    }
}
static int car_doors_moving(u32 car) {   /* door sims (car+0xD14, stride 0x24, +0x18 opening): any not shut */
    u32 db = rdf(car + 0xD14), de = rdf(car + 0xD18);
    if (!db || de <= db || (de - db) / 0x24 > 16 || IsBadReadPtr((void *)db, de - db)) return 0;
    for (u32 q = db; q < de; q += 0x24) { float o = *(float *)(q + 0x18); if (o > 0.001f || o < -0.001f) return 1; }
    return 0;
}
static int peer_near_car(u32 car) {
    u32 f = rdf(car + 0x68); if (!okp(f, 0x50) || !g_rx || GetTickCount() - g_tb > 2000) return 0;
    float dx = *(float *)(f + 0x40) - g_rpos[0], dz = *(float *)(f + 0x48) - g_rpos[2];
    return dx * dx + dz * dz < 25.0f;
}
static void cc_tick(u32 mission, u32 me, u32 now) {
    if (g_sock == 0xFFFFFFFFu) return;
    {   /* 0.269: after a save load (SEATFIX put me at the wheel with 0x57E020) I got out and could not get in again: the
           car I left (nobody at the wheel, not driven by the peer) gets its doors allowed and registered again, 1.5 s
           after I got out, while I stand within 12 m. Up to 3 tries per exit. */
        static u32 incar, left, left_t, tries;
        u32 c = rdf(me + 0x98);
        if (c && rdf(me + 0x40C) == 9) { incar = c; left = 0; }
        else if (!c && incar) { left = incar; incar = 0; left_t = now; tries = 0; }
        if (left && now - left_t > 4000 && tries < 3 && !c && okp(left, 0x2300) && rdf(left) == 0x00623618u && rdf(left + 0x10) == 4) {   /* 0.358: 1.5 -> 4 s */
            u32 b = rdf(left + 0x21CC), e = rdf(left + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
            int fed = 0; for (int k = 0; k < 4; k++) if (g_rc[k].actor == left && g_rc[k].last_rx && now - g_rc[k].last_rx < 1000) fed = 1;
            u32 lf = rdf(left + 0x68); float *mp = player_pos();
            float dx = okp(lf, 0x50) && mp ? *(float *)(lf + 0x40) - mp[0] : 99.0f, dz = okp(lf, 0x50) && mp ? *(float *)(lf + 0x48) - mp[2] : 99.0f;
            if (fed || n < 1 || n > 8 || rdf(b + 0x10) || now - left_t > 30000) left = 0;
            else if (dx * dx + dz * dz < 144.0f && !car_doors_moving(left)) {   /* 0.359: the peer-near test is off again (players getting out together never got their doors back) */
                /* 0.358: not while a door still moves or the other player is at the car: the client crashed (0x452CA6,
                   a door read through a null pointer) when it re-registered the doors of "chemaFor" just as both
                   players got out together */
                u32 full = (1u << n) - 1, mk = rdf(left + 0x21C0), al = rdf(left + 0x21C4), us = 0;
                for (u32 k = 0; k < n; k++) if (*(u8 *)(b + k * 0xA0 + 0xC)) us |= 1u << k;
                if (mk != full || (al & full) != full || us != full) {
                    tries++;
                    car_doors_allow(left);
                    ((void(THISCALL *)(u32, u32))0x00429580u)(left, 1);
                    ((void(THISCALL *)(u32, u32))0x00429580u)(left, 0);
                    put("DOORS: the car I got out of (\""); putsafe(frame_name(lf), 24); put("\") had mask "); putx(mk); put(" allowed "); putx(al); put(" usable "); putx(us);
                    put(": doors registered again, mask "); putx(rdf(left + 0x21C0)); put("\r\n");
                } else left = 0;
            }
        }
    }
    spl_tick(me, now);   /* 0.338 */
    {   /* 0.268: a save made while I rode in the back: the load put me in seat 3 of a car with nobody at the wheel (the
           client too, in its copy): nobody could drive, and after getting out nobody could get in again. Host, once per
           scene: in a car, not at the wheel, the wheel free -> moved to the wheel. */
        static u32 done_scene;
        if (g_role == 0 && g_scene_t && done_scene != g_scene_t && now - g_scene_t > 1500 && now - g_scene_t < 20000 && !cs_playing() && !g_dark && !g_reload_t) {
            u32 car = rdf(me + 0x98);
            if (car && okp(car, 0x2300) && rdf(car) == 0x00623618u && rdf(car + 0x10) == 4 && rdf(me + 0x40C) == 9) {
                u32 seat = rdf(me + 0xAC), b = rdf(car + 0x21CC);
                done_scene = g_scene_t;
                /* 0.286: not when the client drives: garage -> city with the client at the wheel and me beside it, the
                   load left my copy's wheel empty (the client's driver is streamed, not seated) and this took the car */
                int pdrv = (g_peer_mode_t && now - g_peer_mode_t < 3000 && g_peer_mode == 2)
                           || (g_carry_t && now - g_carry_t < 60000 && g_carry_peer == 2);
                for (int k = 0; k < 4; k++) if (g_rc[k].actor == car && g_rc[k].last_rx && now - g_rc[k].last_rx < 2000) pdrv = 1;
                if (g_spl_driver == 1) pdrv = 1;   /* 0.338: the seat plan says the client drives (also after a Retry, when the 60 s carry window is long gone) */
                if (seat != 0 && okp(b, 0xA0) && !rdf(b + 0x10) && pdrv) put("SEATFIX: wheel empty here but the client drives: left as it is\r\n");
                else if (seat != 0 && okp(b, 0xA0) && !rdf(b + 0x10)) {
                    ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, seat, 0);
                    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
                    put("SEATFIX: the load put me in seat "); putn(seat); put(" of \""); putsafe(frame_name(rdf(car + 0x68)), 24);
                    put("\" with nobody at the wheel: moved to the wheel"); put(rdf(me + 0x98) == car && rdf(me + 0xAC) == 0 ? " (ok)\r\n" : " (FAILED)\r\n");
                }
            }
        }
    }
    {   /* 0.290: a one-seat car (the race car "alfa2", bugatti00.i3d: one door entry): a save made in it loads both players
           at its wheel; the client could not get out. While the other player drives it, nobody else stays in it: put out
           with the game's own instant exit 0x57E500(human, frame) (the HUMAN_FROMCAR path), then 2.5 m to the car's left. */
        static u32 last_kick;
        u32 car = rdf(me + 0x98);
        if (car && now - last_kick > 3000 && rdf(me + 0x40C) == 9 && okp(car, 0x2300) && rdf(car) == 0x00623618u && rdf(car + 0x10) == 4
            && car != g_send_car && !cs_playing() && !g_dark && !g_reload_t) {
            u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
            int fed = 0; for (int k = 0; k < 4; k++) if (g_rc[k].actor == car && g_rc[k].last_rx && now - g_rc[k].last_rx < 1000) fed = 1;
            int pdrv = g_peer_mode_t && now - g_peer_mode_t < 3000 && g_peer_mode == 2;
            u32 cf = rdf(car + 0x68);
            if (n == 1 && fed && pdrv && okp(cf, 0x130)) {
                last_kick = now;
                float *cw = (float *)(cf + 0x10);
                float tgt[3] = { cw[12] - cw[0] * 2.5f, cw[13] + 0.3f, cw[14] - cw[2] * 2.5f };
                ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
                int out = rdf(me + 0x98) == 0;
                put("ONESEAT: \""); putsafe(frame_name(cf), 24); put("\" has one seat and the other player drives it: I am put out");
                put(out ? " (ok)\r\n" : " (FAILED)\r\n");
                if (out) tp_me(me, tgt, "ONESEAT");
            }
        }
    }
    {   /* 0.291: "I try to get into an empty car, Tommy keeps pulling somebody out and never gets in" (client, race save).
           While I try to enter (state 2/4, on foot): the nearest car within 6 m, its seats and who sits there. A seat whose
           occupant is gone or sits in another car (stale) is freed with the game's seat call (as SEATFIX). */
        static u32 lastst, nlog, fixed_t;
        u32 st = rdf(me + 0x40C);
        if (st != lastst && !rdf(me + 0x98) && (st == 2 || st == 4) && nlog < 40) {
            float *mp = player_pos();
            static u32 acts[1024]; u32 na = mp ? npc_list(mission, acts, 1024) : 0, best = 0; float bd = 36.0f;
            for (u32 i = 0; i < na; i++) {
                u32 a = acts[i]; if (rdf(a + 0x10) != 4 || rdf(a) != 0x00623618u) continue;
                u32 f = rdf(a + 0x68); if (!okp(f, 0x50)) continue;
                float dx = *(float *)(f + 0x40) - mp[0], dz = *(float *)(f + 0x48) - mp[2], d = dx * dx + dz * dz;
                if (d < bd) { bd = d; best = a; }
            }
            if (best && okp(best, 0x2300)) {
                u32 b = rdf(best + 0x21CC), e = rdf(best + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
                nlog++;
                put("ENTRY2 st="); putn(st); put(" car \""); putsafe(frame_name(rdf(best + 0x68)), 24); put("\" seats="); putn(n);
                put(" mask="); putx(rdf(best + 0x21C0)); put(" allow="); putx(rdf(best + 0x21C4)); put(" lock="); putn(*(u8 *)(best + 0x20F6));
                int stale = -1;
                for (u32 k = 0; k < n && k < 6; k++) {
                    u32 h = rdf(b + k * 0xA0 + 0x10);
                    put(" | "); putn(k); put(":"); putx(h);
                    if (h) {
                        int ok = okp(h, 0x700);
                        put(" \""); putsafe(ok ? frame_name(rdf(h + 0x68)) : "?", 20); put("\"");
                        if (ok) { put(" type "); putn(rdf(h + 0x10)); put(" car "); putx(rdf(h + 0x98)); put(" st "); putn(rdf(h + 0x40C)); put(" hp "); putf(*(float *)(h + 0x644)); }
                        if (h == me) put(" (me)");
                        if (h == g_proxy) put(" (proxy)");
                        else if (h != me && (!ok || rdf(h + 0x98) != best)) stale = (int)k;   /* never the other player's proxy (passenger logic); 0.292: nor me (state 4 = getting in: the game seats me first) */
                    }
                }
                put("\r\n");
                if (stale >= 0 && now - fixed_t > 2000) {
                    fixed_t = now;
                    ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(best, 0, (u32)stale, 0);
                    put("ENTRY2: seat "); putn((u32)stale); put(" held somebody who is not in this car: freed -> "); putx(rdf(b + stale * 0xA0 + 0x10)); put("\r\n");
                }
            }
        }
        lastst = st;
    }
    {   /* 0.294: race car delivery (host waits at "detector_formula"'s checkpoint, -3991 / -972, guard Bob): once the
           wait shows here, my car goes 25 m back along the way the host came in (the asphalt it drove over), then I get
           out and stand 1.5 m from the host. Once per wait, only within 40 m of that spot. */
        static u32 done_t, step_t, step;
        int fr = g_rx && now - g_tb < 2000;
        int near_bob = fr && (g_rpos[0] + 3991.0f) * (g_rpos[0] + 3991.0f) + (g_rpos[2] + 971.6f) * (g_rpos[2] + 971.6f) < 1600.0f;
        /* 0.299: after the race (mise06-oslava): the host waits at -1775 / 27.6, the client is 2.2 km away: the same, on
           foot, the car stays where it is */
        int near_osl = fr && (g_rpos[0] + 1775.1f) * (g_rpos[0] + 1775.1f) + (g_rpos[2] - 27.6f) * (g_rpos[2] - 27.6f) < 1600.0f;
        /* 0.300: only once my own scene changed after the CHANGE_MISSION (0.299: moved at once, still in the old scene:
           fell into the void), 1.5 s after it; again every 2.5 s while still more than 20 m off (at most 3 times) */
        static u32 osl_n, osl_scene;
        if (near_osl) {
            if (!(g_scene_new_t && g_cm_seen_t && g_scene_new_t > g_cm_seen_t && now - g_scene_new_t > 1500)) near_osl = 0;
            else { if (osl_scene != g_scene_new_t) { osl_scene = g_scene_new_t; osl_n = 0; } if (osl_n >= 3) near_osl = 0; }
        }
        float *mpp = player_pos(); int far_ = mpp && (mpp[0] - g_rpos[0]) * (mpp[0] - g_rpos[0]) + (mpp[2] - g_rpos[2]) * (mpp[2] - g_rpos[2]) > 400.0f;
        if (g_role == 1 && (near_bob || (near_osl && far_)) && checkpoint_wait(now) && !step && (!done_t || now - done_t > (near_osl ? 2500u : 60000u)) && !cs_playing() && !g_dark) {
            done_t = now; step = 1; step_t = now; if (near_osl) osl_n++;
            u32 car = rdf(me + 0x98);
            if (car && rdf(me + 0xAC) == 0 && near_bob) {
                float bx = g_hdir_ok ? -g_hdir[0] : 1.0f, bz = g_hdir_ok ? -g_hdir[1] : 0.0f;
                float ct[3] = { g_rpos[0] + bx * 25.0f, g_rpos[1] + 1.0f, g_rpos[2] + bz * 25.0f };
                tp_me(me, ct, "BOBTP: my car to the asphalt behind the host");
            }
        }
        if (step == 1 && now - step_t > 400) {
            step = 0;
            u32 car = rdf(me + 0x98), cf = car ? rdf(car + 0x68) : 0;
            if (car && okp(cf, 0x130)) { ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf); put(rdf(me + 0x98) ? "BOBTP: getting out FAILED\r\n" : "BOBTP: out of my car\r\n"); }
            if (!rdf(me + 0x98)) {
                float bx = g_hdir_ok ? -g_hdir[0] : 1.0f, bz = g_hdir_ok ? -g_hdir[1] : 0.0f;
                float t[3] = { g_rpos[0] + bx * 1.5f, g_rpos[1] + 1.0f, g_rpos[2] + bz * 1.5f };
                tp_me(me, t, "BOBTP: next to the host");
            }
        }
    }
    entry_diag(me, now);
    if (g_role == 0 && g_cc_car && cc_in_mission(mission, g_cc_car)) {
        static u32 last, moved; if (now - last > 500) { last = now; cc_seats_off(g_cc_car);
            /* 0.192: seat flags did not stop Paulie (Molotov Party: he follows the client's Tommy into its car on the host,
               while on the client that car stays empty). A game character in the host's copy of the client's car is moved
               into a free passenger seat of the car I sit in. */
            u32 b = rdf(g_cc_car + 0x21CC), e = rdf(g_cc_car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
            u32 hc = rdf(me + 0x98);
            int hc_ok = hc && hc != g_cc_car && okp(hc, 0x2200) && rdf(hc) == 0x00623618u && rdf(me + 0x40C) == 9;
            /* 0.263: on foot, or riding in the client's car myself: Paulie followed me in (0.262 log: seat 1 of coop_car
               beside me) and the client's car froze. He goes back to the mission's car ("auto") instead. */
            if (!hc_ok) { hc = g_cc_src; hc_ok = hc && hc != g_cc_car && okp(hc, 0x2200) && rdf(hc) == 0x00623618u && rdf(hc + 0x10) == 4; }
            for (u32 k = 0; k < n && k < 8; k++) {
                u32 h = rdf(b + k * 0xA0 + 0x10);
                if (!h || h == me || h == g_proxy || !okp(h, 0x700) || rdf(h + 0x10) != 27) continue;
                if (!hc_ok) { static u32 nl; if (nl++ < 10) { put("CC: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" sits in the client's car here, I am not in a car to move it to\r\n"); } continue; }
                u32 hb = rdf(hc + 0x21CC), he = rdf(hc + 0x21D0), hn = hb && he > hb ? (he - hb) / 0xA0 : 0, free = 0;
                for (u32 j = 1; j < hn && j < 8; j++) if (*(u8 *)(hb + j * 0xA0 + 0xC) && !rdf(hb + j * 0xA0 + 0x10)) { free = j; break; }
                for (u32 j = 1; !free && j < hn && j < 8; j++) if (!rdf(hb + j * 0xA0 + 0x10)) { free = j; break; }
                if (!free) continue;
                ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(g_cc_car, 0, k, 0);
                ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(h, hc, free);
                if (moved++ < 20) { put("CC: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" got into the client's car here: moved into \""); putsafe(frame_name(rdf(hc + 0x68)), 24); put("\", seat "); putn(free); put("\r\n"); }
            }
        }
    }
    /* 0.260 client: the mirror of the host's 0.192 step. Molotov Party: my own Paulie (the host's, copied here) follows MY
       Tommy and climbs out of the host's "auto" into my coop_car (client log: seat 1 of coop_car = Paulie), "vanishes"
       there and can jam the car. On the host he stays in the host's car. A game character in a seat of my coop car is
       moved back into a free passenger seat of the car my coop car was made from (the host's car here). */
    if (g_role == 1 && g_cc_car && me && cc_in_mission(mission, g_cc_car)) {
        static u32 last, moved;
        if (now - last > 500) { last = now;
            u32 b = rdf(g_cc_car + 0x21CC), e = rdf(g_cc_car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
            u32 hc = g_cc_src;
            /* 0.261: cc_in_mission(auto) was false here (the script's cars are not in that vector): never moved */
            int hc_ok = hc && hc != g_cc_car && okp(hc, 0x2200) && rdf(hc) == 0x00623618u && rdf(hc + 0x10) == 4;
            for (u32 k = 0; k < n && k < 8; k++) {
                u32 h = rdf(b + k * 0xA0 + 0x10);
                if (!h || h == me || !okp(h, 0x700) || rdf(h + 0x10) != 27) continue;
                if (!hc_ok) { static u32 nl; if (nl++ < 10) { put("CC: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" sits in my car, the host's car is not here to move it to (src "); putx(hc); put(")\r\n"); } continue; }
                u32 hb = rdf(hc + 0x21CC), he = rdf(hc + 0x21D0), hn = hb && he > hb ? (he - hb) / 0xA0 : 0, free = 0;
                /* seat 1 first (where the host has him), then any free passenger seat; the usable flag is ignored here */
                if (hn > 1 && !rdf(hb + 0xA0 + 0x10)) free = 1;
                for (u32 j = 2; !free && j < hn && j < 8; j++) if (!rdf(hb + j * 0xA0 + 0x10)) { free = j; break; }
                if (!free) { static u32 nf; if (nf++ < 5) put("CC: no free seat in the host's car for him\r\n"); continue; }
                ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(g_cc_car, 0, k, 0);
                ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(h, hc, free);
                if (moved++ < 20) { put("CC: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" got into my car: moved back into the host's car, seat "); putn(free); put("\r\n"); }
            }
        }
    }
    {   /* forget parked cars the game no longer has (a real scene change frees them; the address may come back) */
        u32 w = 0;
        for (u32 i = 0; i < g_cc_nold; i++) if (cc_in_mission(mission, g_cc_old[i])) g_cc_old[w++] = g_cc_old[i];
        g_cc_nold = w;
        if (g_cc_car && !cc_in_mission(mission, g_cc_car)) { put("CC: my coop car left the mission (scene change), forgotten\r\n"); cc_forget_ptr(g_cc_car); g_cc_car = 0; }   /* 0.191: also out of the car streams (host crash: a state load into the freed car after a Retry) */
    }
    if (!g_cc_req_t || g_cc_done_src == g_cc_src) return;
    if ((int)(now - g_cc_req_t) > 120000) { g_cc_req_t = 0; put("CC: request dropped (2 minutes)\r\n"); return; }   /* 0.385: signed (a request set later in the same tick read as 49 days old: dropped at once after a menu load) */
    u32 src = g_cc_src;
    if (!cc_in_mission(mission, src) && !okp(src, 0x2200)) { g_cc_req_t = 0; put("CC: request dropped (the car is gone)\r\n"); return; }
    { static u32 lreq; if (lreq != g_cc_req_t) { lreq = g_cc_req_t; put("CC: request seen for \""); putsafe(frame_name(rdf(src + 0x68)), 30); put("\"\r\n"); } }   /* 0.210 */
    {   /* 0.204: why a pending request waits (the client's second Retry never built) */
        const char *why = cs_playing() ? "cutscene" : g_dark ? "dark" : g_restart_pending ? "restart pending" : g_reload_t ? "reload" : (int)(now - g_cc_req_t) < 350 ? 0 :
                          rdf(me + 0x98) != src ? "not in that car" : rdf(me + 0x40C) != 9 ? "not seated" : (g_role == 0 && rdf(me + 0xAC) != 0) ? "host not at the wheel" : 0;
        if (cs_playing() || g_dark || g_restart_pending || g_reload_t || (int)(now - g_cc_req_t) < 350 || why) {   /* 0.385: 700 -> 350 ms */
            static u32 lt; if (why && now - lt > 3000) { lt = now; put("CC: request waits: "); put(why); put("\r\n"); }
            return;
        }
    }   /* wait until I sit there (0.183: client in any seat, the ride code may have moved it to the back) */
    g_cc_done_src = src;
    /* 0.197: right after a CHANGE_MISSION (garage -> city): what the client did before it */
    const char *cmodel = 0;
    if (g_carry_t && now - g_carry_t < 90000) {
        u32 cm = g_role == 1 ? g_carry_my : g_carry_peer;
        cmodel = g_role == 1 ? g_carry_my_model : g_carry_peer_model;
        g_carry_t = 0;
        if (cm == 1) { put("CC: the client rode with the host before the load: no car of its own, it rides along\r\n"); return; }
        if (cm != 2) cmodel = 0;   /* on foot: a car next to the host's, as at a mission start */
    }
    float pos[3], quat[4]; cc_spot(src, pos, quat); g_cc_spot_fwd = 0;
    u32 car = 0;
    if (g_cc_car && okp(g_cc_car, 0x2200) && rdf(g_cc_car) == 0x00623618u) {
        u32 cf = rdf(g_cc_car + 0x68); float *cw = cf ? (float *)(cf + 0x40) : 0;
        float dx = cw ? cw[0] - pos[0] : 99, dz = cw ? cw[2] - pos[2] : 99;
        u32 occ = 0, b = rdf(g_cc_car + 0x21CC), e = rdf(g_cc_car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
        for (u32 k = 0; k < n && k < 8; k++) { u32 h = rdf(b + k * 0xA0 + 0x10); if (h && h != me) occ = 1; }
        if (dx * dx + dz * dz < 4.0f && !occ) { car = g_cc_car; put("CC: my coop car still stands at the spot, reused\r\n"); }
        else { cc_park(g_cc_car); g_cc_car = 0; }
    }
    put("CC: building my car now\r\n"); flush();
    if (!car) {
        car = cc_build(src, pos, quat, cmodel);
        if (!car && cmodel && cmodel[0]) { put("CC: the client's model failed, the mission's model instead\r\n"); car = cc_build(src, pos, quat, 0); }
    }
    if (!car) return;
    g_cc_car = car;
    if (okp(car, 0x221C) && okp(src, 0x221C)) { car_diff_log("source taxi/my coop car", (const u8 *)src, (const u8 *)car, 0x221C); flush(); }
    if (g_role == 1) {
        /* out of the mission's car (its seat 0 is the host's), in at the wheel of mine */
        ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(src, 0, rdf(me + 0xAC), 0);
        put("CC: out of the mission's car, now into mine\r\n"); flush();
        ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
        g_cc_moved++;
        put("CC: moved into my own car, seat "); putn(rdf(me + 0xAC)); put(" state "); putn(rdf(me + 0x40C)); put(rdf(me + 0x98) == car ? " (ok)\r\n" : " (NOT in it)\r\n");
    } else put("CC: the client's car is ready next to mine\r\n");
}
/* ---- 0.198: a copy of the peer's car that my game does not have ----
   After the garage -> city load the game re-creates the car the player drove out ("forVro" -> "forVro_") on that player's
   side only: the client, on foot, had none, and saw the host's Tommy driving through the air. When the peer's car stream
   names a car I lack and the peer's MCZ1 report gives that car's frame name and model, build it here (same name, so the
   name-hash car stream follows it), at the streamed position, under the same parent as the other cars. */
static void pc_tick(u32 mission, u32 me, u32 now) {
    if (g_sock == 0xFFFFFFFFu || !g_miss_t || now - g_miss_t > 1000) return;
    if (g_pc_car && cc_in_mission(mission, g_pc_car) && g_pc_hash == g_miss_hash) return;   /* built, the stream will find it */
    if (now - g_pc_try_t < 5000) return;
    if (!g_scene_t || now - g_scene_t < 3000) return;   /* 0.204: a stale packet right after a reload built a car at the old spot */
    if (cs_playing() || g_dark || g_reload_t || !g_peer_mode_t || now - g_peer_mode_t > 2000 || g_peer_mode != 2 || !g_peer_model[0] || !g_peer_cname[0]) return;
    if (str_hash(g_peer_cname) != g_miss_hash) { static u32 nl; if (nl++ < 5) { put("PC: the missing car is not the one the peer reports (\""); putsafe(g_peer_cname, 31); put("\")\r\n"); } return; }
    g_pc_try_t = now;
    /* reference frame: my own car, else any car of the mission (cars hang under the same parent) */
    u32 ref = 0, mc = rdf(me + 0x98);
    if (mc && rdf(mc + 0x10) == 4 && okp(rdf(mc + 0x68), 0x160)) ref = rdf(mc + 0x68);
    if (!ref) { static u32 acts[1024]; u32 n = npc_list(mission, acts, 1024);
        for (u32 i = 0; i < n && !ref; i++) if (rdf(acts[i] + 0x10) == 4 && rdf(acts[i]) == 0x00623618u) { u32 f = rdf(acts[i] + 0x68); if (okp(f, 0x160) && rdf(f + 0x110) == 9) ref = f; } }
    if (!ref) { put("PC: no car to take the parent from\r\n"); return; }
    u32 g = rdf(0x0063788Cu), fac = rdf(0x00647ED8u);
    if (!g || !fac) return;
    /* 0.209: a garage car keeps its name "g_car_N" on the peer's side; built here under that name the game took it for MY
       garage car: after a Retry the host was put into the client's car (the city autosave). Such a copy is "coopc_N";
       the stream still finds it by the peer's hash (g_pc_hash). A copy already in the mission (from a save) is reused. */
    static char name[32];
    if (g_peer_cname[0] == 'g' && g_peer_cname[1] == '_' && g_peer_cname[2] == 'c' && g_peer_cname[3] == 'a' && g_peer_cname[4] == 'r' && g_peer_cname[5] == '_') {
        const char *pre = "coopc_"; int k = 0; for (; pre[k]; k++) name[k] = pre[k];
        for (int j = 6; g_peer_cname[j] && k < 31; j++) name[k++] = g_peer_cname[j];
        name[k] = 0;
    } else for (int k = 0; k < 32; k++) name[k] = g_peer_cname[k];
    {   u32 vb = rdf(mission + 0x124), ve = rdf(mission + 0x128);
        for (u32 a = vb; vb && ve > vb && a < ve && (ve - vb) / 4 < 8192; a += 4) {
            u32 c = rdf(a);
            if (c && okp(c, 0x221C) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4 && lstrcmpiA(frame_name(rdf(c + 0x68)), name) == 0) {
                g_pc_car = c; g_pc_hash = g_miss_hash;
                put("PC: the peer's car is already here as \""); putsafe(name, 31); put("\" (from a save), following it\r\n");
                return;
            }
        }
    }
    put("PC: building the peer's \""); putsafe(name, 31); put("\" model \""); putsafe(g_peer_model, 39); put("\" at "); putf(g_miss_pos[0]); put(" "); putf(g_miss_pos[1]); put(" "); putf(g_miss_pos[2]); put("\r\n"); flush();
    u32 f = ((u32(WINAPI *)(u32, u32))vfn(fac, 0x50))(fac, 9);
    if (!f) { put("PC: frame factory returned 0\r\n"); return; }
    if (((u32(THISCALL *)(u32, u32, const char *, u32, u32, u32, u32))0x004087E0u)(0x00647DD0u, f, g_peer_model, 0, 0, 0, 0) != 0) {
        put("PC: model did not load\r\n"); ((void(WINAPI *)(u32))vfn(f, 0))(f); return;
    }
    ((void(WINAPI *)(u32, const char *))vfn(f, 0x28))(f, name);
    ((void(WINAPI *)(u32, u32, u32))vfn(f, 0x2C))(f, rdf(ref + 0x120), 0);
    {   float *sw = (float *)(ref + 0x40), *sl = (float *)(ref + 0x80), lp[3];
        for (int j = 0; j < 3; j++) lp[j] = sl[j] + (g_miss_pos[j] + (j == 1 ? 0.3f : 0.0f) - sw[j]);
        ((void(THISCALL *)(u32, const float *))0x00460980u)(f, lp);
        ((void(THISCALL *)(u32, const float *))0x0043BCE0u)(f, g_miss_rot);
    }
    ((frame_update_t)vfn(f, 0x18))(f);
    u32 car = ((u32(THISCALL *)(u32, u32))0x0053F7D0u)(g, 4);
    if (!car) { put("PC: actor factory returned 0\r\n"); ((void(WINAPI *)(u32))vfn(f, 0))(f); return; }
    if (!((u8(THISCALL *)(u32, u32))vfn(car, 0x48))(car, f)) { put("PC: car Init failed\r\n"); ((void(THISCALL *)(u32))vfn(car, 0x44))(car); return; }
    ((void(THISCALL *)(u32, u32))0x0047AFE0u)(car, 1);
    ((void(THISCALL *)(u32, u32))0x005A77C0u)(mission, car);
    g_pc_car = car; g_pc_hash = g_miss_hash;
    put("PC: built "); putx(car); put(" as \""); putsafe(name, 31); put("\""); put(car_hash(car) == g_miss_hash ? " (name matches the stream)\r\n" : " (followed by the peer's hash)\r\n"); flush();
}
/* 0.201: after the garage -> city load the client's game seats its Tommy at the wheel of the carried car facing the door
   (the host's is fine; getting out and in again fixes it). Once, 1.5 s after the new scene's player appeared: when I sit
   alone at the wheel of my own car (not the host's), out of seat 0 and back in with HUMAN_FORCE_SETTOCAR's call. */
static void reseat_tick(u32 me, u32 now) {
    if (!g_reseat_t) return;
    if (now - g_reseat_t > 40000) { put("RESEAT: no car to fix after the load\r\n"); g_reseat_t = 0; return; }
    if (!g_scene_t || (int)(g_scene_t - g_reseat_t) < 0 || now - g_scene_t < 1500) return;   /* the new scene, settled */
    if (cs_playing() || g_dark) return;
    u32 car = rdf(me + 0x98);
    if (!car || rdf(car) != 0x00623618u || rdf(car + 0x10) != 4 || rdf(me + 0x40C) != 9) return;
    {   /* 0.448 (user): a passenger seat of the host's car after the load (mise16-krajina -> city: the host saw the client's
           Tommy standing in the middle of its car; the load seated it without the sitting pose): seated again in the same
           seat, as the wheel is below */
        u32 st = rdf(me + 0xAC);
        if (st != 0) {
            if (!(g_peer_car == car && now - g_peer_car_t < 2000)) return;   /* wait for the host's car report (40 s at most) */
            g_reseat_t = 0;
            if (st >= 8) return;
            ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, st, 0);
            ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, st);
            put("RESEAT: seated again in seat "); putn(st); put(" of the host's car \""); putsafe(frame_name(rdf(car + 0x68)), 24); put(rdf(me + 0x98) == car && rdf(me + 0xAC) == st ? "\" (ok)\r\n" : "\" (NOT in it)\r\n");
            return;
        }
    }
    g_reseat_t = 0;
    if (g_peer_car == car && now - g_peer_car_t < 2000) { put("RESEAT: in the host's car, left alone\r\n"); return; }
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
    for (u32 k = 1; k < n && k < 8; k++) { u32 h = rdf(b + k * 0xA0 + 0x10); if (h && h != me) { put("RESEAT: someone else in my car, left alone\r\n"); return; } }
    u32 tf = rdf(me + 0x68), cf = rdf(car + 0x68);
    if (tf && cf) { float *tq = (float *)(tf + 0x9C), *cq = (float *)(cf + 0x9C);
        put("RESEAT: before: tommy rot "); putf(tq[0]); put(" "); putf(tq[1]); put(" "); putf(tq[2]); put(" "); putf(tq[3]);
        put(" car rot "); putf(cq[0]); put(" "); putf(cq[1]); put(" "); putf(cq[2]); put(" "); putf(cq[3]); put("\r\n"); }
    ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, 0, 0);
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
    put("RESEAT: put back at the wheel of \""); putsafe(frame_name(cf), 30); put("\": seat "); putn(rdf(me + 0xAC)); put(" state "); putn(rdf(me + 0x40C));
    put(rdf(me + 0x98) == car ? " (ok)\r\n" : " (NOT in it)\r\n");
}
/* 0.439 (user): the car the client was taken out of at a checkpoint (0.402) is made again: once the next scene has settled
   (no cutscene, 2 s), the client on foot and alive: a copy of that model ("coop_car") next to the host's car (else the
   nearest car within 40 m), the client at its wheel. Also after a Retry / restart of that mission and a menu load of its
   save (.cc mode 3). Given up after 90 s, or when the client is in a car by then. */
static u32 g_ej_pend_t, g_ej_pend_sc, g_ej_calm;
static void car_place_at(u32 car, const float *tgt, const float *quat);
static void ej_arm(u32 sc, const char *why) {
    if (g_role != 1 || !g_ej_model[0]) return;
    g_ej_pend_t = GetTickCount() | 1; g_ej_pend_sc = sc; g_ej_calm = 0;   /* 0.441: the calm timer too (0.440: left from the last load, gave up at once) */
    put("EJCAR: \""); putsafe(g_ej_model, 39); put("\" will be made again ("); put(why); put(")\r\n");
}
static int ej_model_is(u32 f, const char *md) {
    if (!md || !md[0]) return 0;
    const char *fm = frame_model(f); return fm && !IsBadReadPtr(fm, 4) && lstrcmpiA(fm, md) == 0;
}
static void ej_tick(u32 me, u32 now) {
    static u32 outt;
#define calm g_ej_calm
    if (!g_ej_pend_t || g_role != 1) return;
    if (!g_ej_model[0]) { g_ej_pend_t = 0; return; }
    if ((int)(now - g_ej_pend_t) > 90000) { g_ej_pend_t = 0; put("EJCAR: given up (90 s)\r\n"); return; }   /* 0.443: signed (armed later in the same tick: "negative", gave up at once) */
    /* 0.440 (user: "a bit late"): 2 s + 1 s calm -> 750 ms + 250 ms */
    if (!g_scene_t || g_scene_t == g_ej_pend_sc || g_dark || g_reload_t || g_restart_pending || cs_playing() || now - g_scene_t < 750) { calm = 0; return; }
    if (!calm) { calm = now | 1; return; }
    if (now - calm < 250) return;
    if (*(float *)(me + 0x644) <= 0.0f) return;
    if (cc_ride_mission() || posledni_on()) { g_ej_pend_t = 0; put("EJCAR: a mission where I ride with the host, no car of my own\r\n"); return; }
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    u32 mc = rdf(me + 0x98);
    if (mc) {
        /* 0.440: a menu load of that save puts me into the host's car (0.439 log: "riding", nothing made): out of it, a seat
           other than the wheel or the car the host is in; at the wheel of a car of my own: nothing to do */
        int hosts = g_peer_car == mc && now - g_peer_car_t < 2000;
        if (rdf(me + 0xAC) == 0 && !hosts) { g_ej_pend_t = 0; put("EJCAR: at the wheel of a car already, nothing made\r\n"); return; }
        if (outt && now - outt < 1500) return;
        if (outt) { g_ej_pend_t = 0; outt = 0; put("EJCAR: could not get out of the host's car, nothing made\r\n"); return; }
        u32 cf = okp(mc, 0x2200) ? rdf(mc + 0x68) : 0;
        if (okp(cf, 0x130)) ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
        outt = now | 1; put("EJCAR: the load put me into the host's car: out of it first\r\n");
        return;
    }
    if (outt && now - outt < 1200) return;   /* the get-out animation */
    outt = 0;
    float *mp = player_pos(); if (!mp) return;
    /* 0.441 (user): no looking for the host's car any more: when the host (puppet) is within 20 m, my car goes 5 m right
       behind the host (6.5 m when the host sits in a car), facing the host's way, and I take its wheel. Any shown car
       only lends the scene parent for the build. Host not within 20 m in 10 s: next to the nearest car as before. */
    int hfresh = g_rx && now - g_tb < 2000 && g_puppet && !IsBadReadPtr((void *)g_puppet, 0xA0);
    float hdx = hfresh ? g_rpos[0] - mp[0] : 999.0f, hdz = hfresh ? g_rpos[2] - mp[2] : 999.0f;
    int near = hdx * hdx + hdz * hdz < 20.0f * 20.0f;
    if (!near && now - calm < 10000) return;
    u32 src = 0;
    {   static u32 acts[4096]; u32 n = npc_list_game(0, acts, 4096); float ba = 1e12f;
        for (u32 i = 0; i < n; i++) {
            u32 c = acts[i]; if (!okp(c, 0x2200) || rdf(c) != 0x00623618u || rdf(c + 0x10) != 4 || c == g_cc_car) continue;
            u32 f = rdf(c + 0x68); if (!okp(f, 0x160) || rdf(f + 0x110) != 9 || !(rdf(f + 0xAC) & 1)) continue;
            float *w = (float *)(f + 0x40), dx = w[0] - mp[0], dz = w[2] - mp[2], d = dx * dx + dz * dz;
            if (!near && d > 40.0f * 40.0f) continue;
            if (d < ba) { ba = d; src = c; }
        }
    }
    if (!src) { if (now - calm > 12000) { g_ej_pend_t = 0; put("EJCAR: no car in the scene to build from, nothing made\r\n"); } return; }
    g_ej_pend_t = 0;
    float pos[3], quat[4];
    if (near) {
        /* 0.442 (user): the heading is mine (the way I come out of the load), not the host's */
        u32 mf = rdf(me + 0x68); if (!okp(mf, 0xB0)) mf = g_puppet;
        float *pz = (float *)(mf + 0x30), fx = pz[0], fz = pz[2], l = fx * fx + fz * fz, inv = 1.0f;
        if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; } else { fx = 0; fz = 1; }
        float back = g_peer_incar ? 6.5f : 5.0f;
        pos[0] = g_rpos[0] - fx * inv * back; pos[1] = g_rpos[1] + 0.5f; pos[2] = g_rpos[2] - fz * inv * back;
        for (int k = 0; k < 4; k++) quat[k] = ((float *)(mf + 0x9C))[k];
    } else {
        u32 sf = rdf(src + 0x68); float *w = (float *)(sf + 0x40), *z = (float *)(sf + 0x30);
        float l = z[0] * z[0] + z[1] * z[1] + z[2] * z[2], inv = 1.0f;
        if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
        for (int k = 0; k < 3; k++) pos[k] = w[k] - z[k] * inv * 6.0f;
        pos[1] = w[1] + 0.5f;
        for (int k = 0; k < 4; k++) quat[k] = ((float *)(sf + 0x9C))[k];
    }
    if (g_cc_car && okp(g_cc_car, 0x2200) && rdf(g_cc_car) == 0x00623618u) { cc_park(g_cc_car); g_cc_car = 0; }
    u32 car = cc_build(src, pos, quat, g_ej_model);
    if (!car) { put("EJCAR: build failed\r\n"); return; }
    if (near) car_place_at(car, pos, quat);
    g_cc_car = car;
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
    put("EJCAR: \""); putsafe(g_ej_model, 39); put("\" made, parent from \""); putsafe(frame_name(rdf(src + 0x68)), 24); put(near ? "\" (5 m behind the host)" : "\" (no host within 20 m)"); put(rdf(me + 0x98) == car ? ", I am at its wheel (ok)\r\n" : ", NOT in it\r\n");
#undef calm
}
/* 0.202: a Retry after the garage -> city load reloads the city's autosave, which has only the host's car: both players
   were put into it. When the client had left the garage at the wheel of its own car, its car is made again next to the
   host's, as at a mission start (cc_tick: "the script seated me" request on the car I sit in, with the client's model). */
static void retry_cc_tick(u32 me, u32 now) {
    if (g_role == 1 && g_cck_idx && g_scene_t && g_scene_t != g_cck_scene && now - g_scene_t > 250) {   /* 0.382: a menu load */
        u32 idx = g_cck_idx - 1; g_cck_idx = 0;
        static u8 cc[80]; char path[72]; sv_name(path, g_svr_prof, idx, ".cc");
        u32 n = sv_read_file(path, cc, 80);
        if (n == 80 && *(u32 *)cc == 0x314B4343u && *(u32 *)(cc + 4) == 3 && cc[8]) {   /* 0.402: name only, nothing built */
            for (int k = 0; k < 39; k++) g_ej_model[k] = (char)cc[8 + k]; g_ej_model[39] = 0;
            for (int k = 0; k < 31; k++) g_ej_cname[k] = (char)cc[48 + k]; g_ej_cname[31] = 0;
            put("CLCAR: this save keeps the car I was taken out of: \""); putsafe(g_ej_model, 39); put("\"\r\n");
            ej_arm(0xFFFFFFFFu, "menu load");   /* 0.439 */
        } else { g_ej_model[0] = 0; g_ej_cname[0] = 0; }   /* 0.439: a save without one */
        if (n == 80 && *(u32 *)cc == 0x314B4343u && *(u32 *)(cc + 4) == 2 && cc[8]) {
            g_keep_mode = 2;
            for (int k = 0; k < 39; k++) g_keep_model[k] = (char)cc[8 + k]; g_keep_model[39] = 0;
            for (int k = 0; k < 31; k++) g_keep_cname[k] = (char)cc[48 + k]; g_keep_cname[31] = 0;
            g_retry_wheel[0] = 0;
            g_retry_cc_t = now | 1;
            put("CLCAR: this save was made after I left in my own car \""); putsafe(g_keep_model, 39); put("\": it is made again\r\n");
        } else { put("CLCAR: "); put(path); put(n == 0xFFFFFFFFu ? " not there" : ": no car of my own"); put("\r\n"); }
    }
    if (!g_retry_cc_t) return;
    if ((int)(now - g_retry_cc_t) > 60000) { put("RETRYCC: nobody in a car after the Retry, given up\r\n"); g_retry_cc_t = 0; return; }   /* 0.212: signed (set later in the same tick = "negative") */
    if (!g_scene_t || (int)(g_scene_t + 2000 - g_retry_cc_t) < 0 || now - g_scene_t < 750 || cs_playing() || g_dark || g_reload_t) return;   /* 0.385: 1500 -> 750 ms (user: the car came a bit late) */
    u32 car = rdf(me + 0x98);
    if (!car || rdf(car) != 0x00623618u || rdf(car + 0x10) != 4 || rdf(me + 0x40C) != 9 || car == g_cc_car) return;
    if (cc_ride_mission()) { g_retry_cc_t = 0; put("RETRYCC: Molotov Party, no car of the client's own\r\n"); return; }   /* 0.264 */
    if (g_role == 0) {   /* 0.211: the city autosave put the host into the client's garage car ("g_car_2"): back into my own */
        g_retry_cc_t = 0;
        const char *cn = frame_name(rdf(car + 0x68));
        if (!g_retry_wheel[0] || lstrcmpiA(cn, g_retry_wheel) == 0) { put("RETRYCC: host: in my own car, nothing to do\r\n"); return; }
        u32 own = 0; static u32 acts[1024]; u32 m0 = rdf(0x0063788Cu) ? rdf(rdf(0x0063788Cu) + 0x24) : 0, n = m0 ? npc_list(m0, acts, 1024) : 0;
        for (u32 i = 0; i < n && !own; i++) { u32 c = acts[i]; if (c && c != car && okp(c, 0x221C) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4 && lstrcmpiA(frame_name(rdf(c + 0x68)), g_retry_wheel) == 0) own = c; }
        if (!own) { put("RETRYCC: host: my car \""); putsafe(g_retry_wheel, 31); put("\" is not here, staying in \""); putsafe(cn, 31); put("\"\r\n"); return; }
        ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, rdf(me + 0xAC), 0);
        ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, own, 0);
        put("RETRYCC: host: the save put me into \""); putsafe(cn, 31); put("\", moved back into my own \""); putsafe(g_retry_wheel, 31); put(rdf(me + 0x98) == own ? "\" (ok)\r\n" : "\" (NOT in it)\r\n");
        return;
    }
    /* 0.211: the client is in its own car but was sent to the back because the host sat in a car of the same name: wait for
       the host to move back into his own car, then take the wheel again */
    if (lstrcmpiA(frame_name(rdf(car + 0x68)), g_keep_cname) == 0) {
        if (g_peer_car == car && now - g_peer_car_t < 1500) return;   /* the host still streams this name: wait (60 s at most) */
        if (now - g_scene_t < 4000) return;
        if (rdf(me + 0xAC) == 0) { g_retry_cc_t = 0; put("RETRYCC: at the wheel of my own car\r\n"); return; }
        g_retry_cc_t = 0;
        ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, rdf(me + 0xAC), 0);
        ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
        put("RETRYCC: back at the wheel of my own \""); putsafe(g_keep_cname, 31); put(rdf(me + 0xAC) == 0 ? "\" (ok)\r\n" : "\" (NOT at the wheel)\r\n");
        return;
    }
    g_retry_cc_t = 0;
    if (rdf(me + 0xAC) == 0 && lstrcmpiA(frame_name(rdf(car + 0x68)), "coop_car") == 0
        && !(g_peer_car == car && now - g_peer_car_t < 2000)) { put("RETRYCC: I am already at the wheel of my own car\r\n"); return; }
    {   /* 0.204: a later autosave may hold the client's car already ("coop_car"): use it */
        u32 vb = rdf(rdf(0x0063788Cu) ? rdf(rdf(0x0063788Cu) + 0x24) + 0x124 : 0), ve = rdf(rdf(0x0063788Cu) ? rdf(rdf(0x0063788Cu) + 0x24) + 0x128 : 0), found = 0;
        for (u32 a = vb; vb && ve > vb && a < ve && (ve - vb) / 4 < 8192; a += 4) {
            u32 c = rdf(a);
            if (c && c != car && okp(c, 0x221C) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4 &&
                (lstrcmpiA(frame_name(rdf(c + 0x68)), "coop_car") == 0 || (g_keep_cname[0] && lstrcmpiA(frame_name(rdf(c + 0x68)), g_keep_cname) == 0))) { found = c; break; }
        }
        if (!found) {   /* 0.210: a car from the save is in the actor list (npc_list), not in that vector (0.209: not found) */
            static u32 acts[1024]; u32 m0 = rdf(0x0063788Cu) ? rdf(rdf(0x0063788Cu) + 0x24) : 0, n = m0 ? npc_list(m0, acts, 1024) : 0;
            for (u32 i = 0; i < n && !found; i++) {
                u32 c = acts[i];
                if (c && c != car && okp(c, 0x221C) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4 &&
                    (lstrcmpiA(frame_name(rdf(c + 0x68)), "coop_car") == 0 || (g_keep_cname[0] && lstrcmpiA(frame_name(rdf(c + 0x68)), g_keep_cname) == 0))) found = c;
            }
        }
        if (found) {
            g_cc_car = found;
            put("RETRYCC: the save already has the client's car "); putx(found);
            if (g_role == 1 && car != found) {
                ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, rdf(me + 0xAC), 0);
                ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, found, 0);
                put(rdf(me + 0x98) == found ? ", moved into it\r\n" : ", could NOT get in\r\n");
            } else put("\r\n");
            return;
        }
    }
    g_cc_spot_fwd = 1;
    g_carry_t = now | 1; g_carry_my = g_role == 1 ? g_keep_mode : 0; g_carry_peer = g_role == 0 ? g_keep_mode : 0;
    for (int k = 0; k < 40; k++) { g_carry_my_model[k] = g_role == 1 ? g_keep_model[k] : 0; g_carry_peer_model[k] = g_role == 0 ? g_keep_model[k] : 0; }
    g_cc_src = car; g_cc_req_t = now | 1; g_cc_done_src = 0;
    put("RETRYCC: after the Retry, the client's \""); putsafe(g_keep_model, 39); put("\" will be made next to \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\"\r\n");
}

/* 0.394 / 0.395 (user): mise13-mesto (Salieri to the restaurant; the scene has "load mise13-restaurace"): both start on
   foot, the host gets in at the wheel of "cad_phaeton" (Salieri beside him) by hand. Client, once per scene, after 3 s of
   play outside a cutscene: a copy of that car (same model) 7 m in front of it, same heading, empty - the client gets in
   by himself (0.394 seated him: not wanted). The host builds its mirror from my car stream (PC) once I drive it. */
static void m13_cc_tick(u32 me, u32 now) {
    static u32 lm, lchk, on, done_sc, since;
    if (g_role != 1 || g_dark || g_reload_t || g_restart_pending) return;
    if (cs_playing()) { since = 0; return; }
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m || !me) return;
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 24) && lstrcmpiA(nm, "load mise13-restaurace") == 0) on = 1; } }
    }
    if (!on || done_sc == g_scene_t || !g_scene_t) return;
    if (rdf(me + 0x98) || *(float *)(me + 0x644) <= 0.0f) { since = 0; return; }
    if (g_cc_car && okp(g_cc_car, 0x2200) && rdf(g_cc_car) == 0x00623618u && cc_in_mission(m, g_cc_car)) { done_sc = g_scene_t; return; }
    if (!since) { since = now | 1; return; }
    if (now - since < 3000) return;
    {   /* 0.396: after the scene's (start) cutscene: 0.395 built it 3 s in, before record13a began. A cutscene end after the
           scene / restart began, 3 s ago; or 40 s without one */
        extern u32 g_cs_end_t_pub; u32 base = g_scene_t; if (g_reload_done_t && (int)(g_reload_done_t - base) > 0) base = g_reload_done_t;
        int cs_done = g_cs_end_t_pub && (int)(g_cs_end_t_pub - base) >= 0 && now - g_cs_end_t_pub >= 3000;
        if (!cs_done && now - base < 40000) return;
    }
    u32 car = 0;
    { u32 acts[512], n = npc_list(m, acts, 512);
      for (u32 i = 0; i < n && !car; i++) { u32 c = acts[i]; if (okp(c, 0x2300) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4) { const char *cn = frame_name(rdf(c + 0x68)); if (cn && lstrcmpiA(cn, "cad_phaeton") == 0) car = c; } } }
    done_sc = g_scene_t;
    if (!car) { put("M13CC: no \"cad_phaeton\" here\r\n"); return; }
    u32 f = rdf(car + 0x68); float *w = (float *)(f + 0x40), *z = (float *)(f + 0x30);
    float l = z[0] * z[0] + z[2] * z[2], inv = 1.0f;
    if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
    float pos[3] = { w[0] + z[0] * inv * 7.0f, w[1] + 0.5f, w[2] + z[2] * inv * 7.0f }, quat[4];
    for (int k = 0; k < 4; k++) quat[k] = ((float *)(f + 0x9C))[k];
    put("M13CC: a copy of \"cad_phaeton\" 7 m in front of it, for me to get in\r\n"); flush();
    u32 nc = cc_build(car, pos, quat, 0);
    if (!nc) { put("M13CC: build failed\r\n"); return; }
    g_cc_car = nc;
}
/* 0.397 (user): after a restart the client's HUD showed Salieri's health as 1 (he had died on the host before the restart;
   his energy after the reload was 200): the wingman bar follows a hit only. Client, 3 s after a scene start / restart load:
   every seated friend (behaviour 0x2, state 9, alive) gets the same 0.01 touch through its own Hit (vtbl +0x7C) as my
   Tommy's 0.370 refresh, energy put back. Seated, so no reaction. */
static void friend_hud_tick(u32 now) {
    static u32 done_base;
    if (g_role != 1 || g_dark || g_reload_t || cs_playing()) return;
    u32 base = g_scene_t; if (g_reload_done_t && (int)(g_reload_done_t - base) > 0) base = g_reload_done_t;
    if (!base || done_base == base || now - base < 3000) return;
    done_base = base;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    u32 acts[512], n = npc_list(m, acts, 512), cnt = 0;
    for (u32 i = 0; i < n; i++) {
        u32 h = acts[i];
        if (!okp(h, 0x700) || rdf(h + 0x10) != 27 || rdf(h) != 0x00625090u) continue;
        if (!(rdf(h + 0x5FC) & 0x2) || rdf(h + 0x40C) != 9 || !rdf(h + 0x98)) continue;
        float before = *(float *)(h + 0x644); if (before <= 1.0f) continue;
        float *pp = (float *)(h + 0x24);
        float at[3] = { pp[0], pp[1] + 1.0f, pp[2] }, from[3] = { pp[0], pp[1] + 1.0f, pp[2] + 1.0f }, dir[3] = { 0.0f, 0.0f, -1.0f }, dmg = 0.01f;
        /* the game's own Hit (our hook skips hits on NPCs the host drives) */
        u32 fn = g_hit_orig ? g_hit_orig : vfn(h, 0x7C);
        ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))fn)(h, 0, (u32)at, (u32)from, 0, *(u32 *)&dmg, h, 6, (u32)dir);
        *(float *)(h + 0x644) = before;
        cnt++;
        put("FRIENDHUD: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" health bar refreshed ("); putf(before); put(")\r\n");
    }
    (void)cnt;
}
/* 0.398 (user): mise13-restaurace: the client came in its own car ("coop_car", carried by the mission change); the scene
   put it (and the client in it) inside the restaurant, where the shoot-out happens; the host's car is put outside
   ("cad_phaeton2"). Both sides, once per scene, outside a cutscene, within 2 minutes of the scene start: a "coop_car" more
   than 8 m from "cad_phaeton2" -> the client gets out of it, and it goes 3.2 m to the side of "cad_phaeton2", same heading
   (the host moves its mirror of it the same way). */
static void car_place_at(u32 car, const float *tgt, const float *quat) {
    u32 gg = rdf(0x0063788Cu), f = rdf(car + 0x68);
    u32 par = rdf(f + 0x120); float pw[3] = { 0, 0, 0 };
    if (okp(par, 0x50)) { pw[0] = *(float *)(par + 0x40); pw[1] = *(float *)(par + 0x44); pw[2] = *(float *)(par + 0x48); }
    float loc[3] = { tgt[0] - pw[0], tgt[1] - pw[1], tgt[2] - pw[2] };
    { float *ap = (float *)(car + 0x24); ap[0] = tgt[0]; ap[1] = tgt[1]; ap[2] = tgt[2]; }
    if (quat) ((frame_set_rot_t)FN_SET_ROT)(f, quat);
    ((frame_set_pos_t)FN_SET_POS)(f, loc);
    ((frame_update_t)vfn(f, 0x18))(f);
    { u32 sc = gg ? rdf(gg + 0x10) : 0; if (sc && rdf(sc)) ((void(THISCALL *)(u32, u32))0x0047ADF0u)(sc, f); }
    ((void(THISCALL *)(u32, u32))0x004C31E0u)(car + 0x70, 0);
    ((void(THISCALL *)(u32))0x00422EE0u)(car);
}
/* 0.403 (user): mise13-zradce (script "po vniknuti"): the host starts in the flat, the client came out of the load on foot
   in the street. Once per scene (each Retry too), 2 s after the start and outside a cutscene, within 60 s: the client
   on foot more than 5 m from the host goes to the host's position (1 m beside it). */
/* 0.407: 0.7 s after a HUMAN_CHANGEMODEL of the player (prevlek): the other player's puppet is made again from my new model
   (it is a copy of my own Tommy's model: it kept the old suit) */
static void costume_tick(u32 now) {
    if (!g_costume_t || now - g_costume_t < 700) return;
    g_costume_t = 0;
    coop_hide_old("costume changed");
}
/* 0.408: the guard's search lock (see the EFX "Guard2" rule): applied from the tick (after the replayed op, which may be
   the guard's own PLAYER_LOCKCONTROLS 0), released at the new scene / a Retry / 90 s */
static void guard_lock_tick(u32 me, u32 now) {
    if (!g_guard_lock_t) return;
    if (g_scene_t != g_guard_lock_sc || g_restart_pending || g_reload_t) {
        /* the load makes a new player; the same pointer kept (as some reloads do) gets its controls back */
        if (me == g_guard_me && !g_reload_t && !cs_playing()) { lock_controls(me, 0); put("GUARD: same player after the load: unlocked\r\n"); }
        else if (me != g_guard_me) { g_guard_lock_t = 0; g_guard_relock = 0; put("GUARD: new scene: my search lock is over\r\n"); return; }
        else return;   /* reload still running / cutscene: later */
        g_guard_lock_t = 0; g_guard_relock = 0; return;
    }
    if (now - g_guard_lock_t > 90000) { g_guard_lock_t = 0; g_guard_relock = 0; lock_controls(me, 0); put("GUARD: 90 s and no load: my controls free again\r\n"); return; }
    if (g_guard_relock) { g_guard_relock = 0; g_guard_me = me; lock_controls(me, 1); }
}
/* 0.411: GARAGE_CARMANAGER (0x60D490, this 0x6D4628) removes each chosen car with 0x60DA80(this, item), item = { slot
   value, car, garage index (this+0xA0 + index*8: value, car), -1 = not a garage car }, called at 0x60DA1C. Host: the
   call goes through grg_stub, the index and value go to the client. Client: the same call on its own slot. */
typedef struct { u32 magic, seq, idx, val; } pkt_grg;
static volatile u32 g_grg_q[8], g_grg_v[8], g_grg_n;
static u32 g_gfm_pend[8], g_gfm_np;   /* 0.479: values the host removed in its garage-full menu that my garage did not hold */
static void __attribute__((cdecl, used)) grg_note(u32 *item) {
    if (g_role != 0 || IsBadReadPtr(item, 12) || item[2] >= 25) return;
    static u32 seq; pkt_grg pk; pk.magic = GRG_MAGIC; pk.seq = ++seq; pk.idx = item[2]; pk.val = item[0];
    for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    put("GARAGE: I removed garage slot "); putn(item[2]); put(" (value "); putx(item[0]); put("): sent to the client\r\n");
}
__attribute__((naked)) static void grg_stub(void) {
    __asm__ volatile("pushl %ecx\n\t" "pushl 8(%esp)\n\t" "call _grg_note\n\t" "addl $4, %esp\n\t" "popl %ecx\n\t" "pushl $0x0060DA80\n\t" "ret\n\t");
}
/* 0.435 (user): the 0.434 sweep (every 30 ms) came too late: client crash 0x57AF9F again (roadblock cop
   "rbcop_003_33", in-car state, no car, right after my own roadblock car was hidden). The in-car update at 0x57AF99
   (mov ebp,[esi+0x98]; flds [ebp+0x60C]) now goes through incar_stub: no car -> the human stands (state 1, no seat)
   and the update leaves at 0x57B60C (the function's own exit, same frame as 0x57B022). */
volatile u32 g_incar_fixed;
__attribute__((naked)) static void incar_stub(void) {
    __asm__ volatile(
        "movl 0x98(%esi), %ebp\n\t"
        "testl %ebp, %ebp\n\t"
        "jz 1f\n\t"
        "pushl $0x0057AF9F\n\t"
        "ret\n\t"
        "1:\n\t"
        "movl $1, 0x40c(%esi)\n\t"
        "movl $0xFFFFFFFF, 0xac(%esi)\n\t"
        "incl _g_incar_fixed\n\t"
        "pushl $0x0057B60C\n\t"
        "ret\n\t");
}
static void install_incar_hook(void) {
    const u8 *a = (const u8 *)0x0057AF99u;
    if (a[0] == 0x8B && a[1] == 0xAE && a[2] == 0x98 && a[3] == 0 && a[4] == 0 && a[5] == 0) { detour(0x0057AF99u, 6, (void *)incar_stub); put("incar hook: in-car update guarded (no car -> on foot)\r\n"); }
    else put("incar hook: bytes differ, not installed\r\n");
}
static void install_grg_hook(void) {
    u8 *p = (u8 *)0x0060DA1Cu;
    if (p[0] != 0xE8 || *(u32 *)(p + 1) != 0x0060DA80u - 0x0060DA21u) { put("garage hook: bytes differ\r\n"); return; }
    u32 old; if (!VirtualProtect(p, 5, 0x40, &old)) return;
    *(u32 *)(p + 1) = (u32)grg_stub - 0x0060DA21u;
    VirtualProtect(p, 5, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 5);
    put("garage hook: GARAGE_CARMANAGER removals hooked\r\n");
}
static void grg_recv(void *buf, int len) {
    pkt_grg *pk = (pkt_grg *)buf;
    if (g_role != 1 || len != (int)sizeof(pkt_grg) || (pk->idx >= 25 && pk->idx != 0xFF)) return;   /* 0.479: 0xFF = the garage-full menu (by value) */
    static u32 last; if (pk->seq == last) return; last = pk->seq;
    if (g_grg_n < 8) { g_grg_q[g_grg_n] = pk->idx; g_grg_v[g_grg_n] = pk->val; g_grg_n++; }
}
static void grg_tick(void) {   /* client, game thread */
    while (g_grg_n) {
        u32 i = --g_grg_n, idx = g_grg_q[i], val = g_grg_v[i];
        if (idx == 0xFF) {   /* 0.479: the host's garage-full menu removed a car of this value: the same one here */
            u32 k = 0; for (; k < 25 && rdf(0x006D4628u + 0xA0 + k * 8) != val; k++) ;
            if (k == 25) {
                if (g_gfm_np < 8) g_gfm_pend[g_gfm_np++] = val;
                put("GARAGE: the host's garage-full menu removed value "); putx(val); put(": none here, kept for my own garage-full pick\r\n");
                continue;
            }
            idx = k;
        }
        u32 base = 0x006D4628u + 0xA0 + idx * 8, sv = rdf(base), car = rdf(base + 4);
        if (sv != val) { put("GARAGE: the host removed slot "); putn(idx); put(" but mine holds another value ("); putx(sv); put(" / host "); putx(val); put("): left alone\r\n"); continue; }
        if (car && (!okp(car, 0x2200) || rdf(car) != 0x00623618u || !okp(rdf(car + 0x68), 0x130))) car = 0;
        u32 item[3] = { sv, car, idx };
        ((void(THISCALL *)(u32, u32))0x0060DA80u)(0x006D4628u, (u32)item);
        put("GARAGE: slot "); putn(idx); put(" removed here too"); put(car ? " (with its car)\r\n" : "\r\n");
    }
}
/* 0.479 (user): the garage-full menu. At a scene load in Salieri's garage 0x60C640 (this 0x6D4628) lays the cars out
   and, while the list (12-byte entries {slot value, car, spot}, vector at menu+0x30) holds more than 16 + the chosen
   (vector of list indices at menu+0x34), opens the "take a car out" menu (vtable 0x627A0C) with 0x5EBA40 at 0x60CE42
   (ret 4). The client's garage is its own, so it got the menu at its own loads. Now that call goes through gfm_stub:
   client: no menu, one index picked here (a value the host removed, else the oldest car that is not the new one) and
   added with 0x448CC0(vec, end, 1, &idx) as the menu does. Host: the real menu, then each chosen value goes to the
   client (GRG1 idx 0xFF), which removes a car of that value from its garage too (grg_tick). */
static u32 g_gfm_before;
static int gfm_rd(u32 p, u32 n) { return p >= 0x10000u && p < 0x7FFE0000u && !IsBadReadPtr((void *)p, n); }   /* 0.496: the list / vector live on the stack (below 0x01000000: okp refused them, 0.479 never picked) */
static int gfm_galery(void) { const char *n = (const char *)0x00647BA0u; return !IsBadReadPtr(n, 14) && lstrcmpiA(n, "mise20-galery") == 0; }
static u32 __attribute__((cdecl, used)) gfm_pre(u32 obj) {
    if (!okp(obj, 0x3C)) return 0;
    u32 lst = rdf(obj + 0x30), vec = rdf(obj + 0x34);
    if (!gfm_rd(lst, 12) || !gfm_rd(vec, 16)) return 0;
    u32 lb = rdf(lst + 4), le = rdf(lst + 8), vb = rdf(vec + 4), ve = rdf(vec + 8);
    u32 nl = lb && le > lb ? (le - lb) / 12 : 0, nv = vb && ve > vb ? (ve - vb) / 4 : 0;
    /* 0.496 (user): loading the last mission's gallery (mise20-galery, no way back): no garage menu on the host either */
    if (g_role != 1 && !gfm_galery()) { g_gfm_before = nv; return 0; }
    if (!nl || nl > 64 || !okp(lb, nl * 12)) return 0;
    u32 newcar = rdf(0x006D4628u + 0x1E8), pick = 0xFFFFFFFFu, why = 0;
    for (int pass = 0; pass < 3 && pick == 0xFFFFFFFFu; pass++)
    for (u32 i = 0; i < nl && pick == 0xFFFFFFFFu; i++) {
        int used = 0; for (u32 q = 0; q < nv; q++) if (rdf(vb + q * 4) == i) used = 1;
        if (used) continue;
        u32 v = rdf(lb + i * 12), c = rdf(lb + i * 12 + 4);
        if (pass == 0) { for (u32 q = 0; q < g_gfm_np; q++) if (g_gfm_pend[q] == v) { pick = i; why = 1; g_gfm_pend[q] = g_gfm_pend[--g_gfm_np]; break; } }
        else if (pass == 1) { if (!newcar || c != newcar) { pick = i; why = 2; } }
        else { pick = i; why = 3; }
    }
    if (pick == 0xFFFFFFFFu) return 0;   /* nothing to pick: the game's own menu */
    u32 idx = pick;
    ((void(THISCALL *)(u32, u32, u32, u32 *))0x00448CC0u)(vec, rdf(vec + 8), 1, &idx);
    put(g_role == 1 ? "GARAGE: client: garage-full menu not shown, car " : "GARAGE: host (mise20-galery): garage-full menu not shown, car "); putn(pick); put(" (value "); putx(rdf(lb + pick * 12)); put(") taken out");
    put(why == 1 ? " (the one the host took out)\r\n" : why == 2 ? " (the oldest)\r\n" : " (the only one left)\r\n");
    return 1;
}
static void __attribute__((cdecl, used)) gfm_post(u32 obj) {
    if (g_role != 0 || !okp(obj, 0x3C)) return;
    u32 lst = rdf(obj + 0x30), vec = rdf(obj + 0x34);
    if (!gfm_rd(lst, 12) || !gfm_rd(vec, 16)) return;
    u32 lb = rdf(lst + 4), le = rdf(lst + 8), vb = rdf(vec + 4), ve = rdf(vec + 8);
    u32 nl = lb && le > lb ? (le - lb) / 12 : 0, nv = vb && ve > vb ? (ve - vb) / 4 : 0;
    for (u32 q = g_gfm_before; q < nv && q < 64; q++) {
        u32 i = rdf(vb + q * 4); if (i >= nl) continue;
        u32 v = rdf(lb + i * 12);
        static u32 seq; pkt_grg pk; pk.magic = GRG_MAGIC; pk.seq = 0x40000000u + ++seq; pk.idx = 0xFF; pk.val = v;
        if (g_sock != 0xFFFFFFFFu) for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        put("GARAGE: I took car "); putn(i); put(" (value "); putx(v); put(") out in the garage-full menu: sent to the client\r\n");
    }
}
__attribute__((naked)) static void gfm_stub(void) {
    __asm__ volatile(
        "pushl %ecx\n\t"
        "pushl %ecx\n\t"
        "call _gfm_pre\n\t"
        "addl $4, %esp\n\t"
        "popl %ecx\n\t"
        "testl %eax, %eax\n\t"
        "jnz 1f\n\t"
        "pushl %ecx\n\t"
        "pushl 8(%esp)\n\t"
        "xorl %edx, %edx\n\t"
        "movl $0x005EBA40, %eax\n\t"
        "call *%eax\n\t"
        "popl %ecx\n\t"
        "pushl %ecx\n\t"
        "call _gfm_post\n\t"
        "addl $4, %esp\n\t"
        "1:\n\t"
        "ret $4\n\t");
}
static void install_gfm_hook(void) {
    u8 *p = (u8 *)0x0060CE42u;
    if (p[0] != 0xE8 || *(u32 *)(p + 1) != 0x005EBA40u - 0x0060CE47u) { put("garage-full hook: bytes differ\r\n"); return; }
    u32 old; if (!VirtualProtect(p, 5, 0x40, &old)) return;
    *(u32 *)(p + 1) = (u32)gfm_stub - 0x0060CE47u;
    VirtualProtect(p, 5, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 5);
    put("garage-full hook: the garage-full menu goes through gfm_stub\r\n");
}
/* 0.479 (user): mise18-saliery, Salieri's bar: "Friend" drives the hearse "nesahat_hearseCa" away (host); on the client it
   stayed at the door. The client hides it 10 s after the host began to stream it (Friend at its wheel), and takes no
   more of its packets in this scene. */
static u32 g_hrs_car, g_hrs_t, g_hrs_hash, g_hrs_done;
static void hrs_tick(u32 now) {
    { static u32 sc; if (sc != g_scene_t) { sc = g_scene_t; g_hrs_t = 0; g_hrs_done = 0; g_hrs_car = 0; } }   /* new scene / Retry */
    if (g_role != 1 || !g_hrs_t || g_hrs_done || (int)(now - g_hrs_t) < 10000) return;
    g_hrs_done = 1;
    u32 car = g_hrs_car;
    if (!okp(car, 0x2200) || rdf(car) != 0x00623618u) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (me && rdf(me + 0x98) == car) { put("HEARSE: I sit in it: left\r\n"); return; }
    u32 f = rdf(car + 0x68); if (!okp(f, 0x130)) return;
    ((void(WINAPI *)(u32, u32))vfn(f, 0x24))(f, 0);
    put("HEARSE: \"nesahat_hearseCa\" hidden here 10 s after Friend took it\r\n");
}
/* 0.480 (user): mise18-mesto, the truck at the harbour: its 12 crates ("bednakl*", fuckingbox group 0 on the
   "TruckB.destNN" dests) are unloaded by hand. Each side's take / put / drop was its own. Now my Tommy's crate
   (human +0x6F8) is watched: taken -> BOX1 op 1, then on release op 2 with the dest it now sits on (same parent and local
   position as one of the dests, mission +0x2E84 list) or op 3 (dropped: a physics object). The other side does the same
   with the human that stands for me (host: the proxy; client: the puppet's human), with the game's own calls, the ones
   ENEMY_BOX_TAKE / the put action / the drop use: take = m.0x5B36B0(box), h.0x589140(box), m.0x5B2EE0(box),
   m.0x5B2FC0(); put = m.0x5B3C80(box, dest), h.0x589140(0); drop = 0x58B690(h). The held-crate mirror (ATT) is off. */
typedef struct { u32 magic, seq; u32 op; char box[24]; char dest[24]; } pkt_box;
static volatile u32 g_box_n; static pkt_box g_box_q[16];
static void box_recv(void *buf, int len) {
    if (len != (int)sizeof(pkt_box)) return;
    pkt_box *pk = (pkt_box *)buf;
    static u32 last[8]; for (int i = 0; i < 8; i++) if (last[i] == pk->seq) return;
    static u32 li; last[li++ & 7] = pk->seq;
    if (g_box_n < 16) { g_box_q[g_box_n] = *pk; g_box_q[g_box_n].box[23] = 0; g_box_q[g_box_n].dest[23] = 0; g_box_n++; }
}
static void box_send(u32 op, const char *box, const char *dest) {
    static u32 seq; pkt_box pk; pk.magic = BOX_MAGIC; pk.seq = (g_role == 0 ? 0x10000000u : 0x20000000u) + ++seq; pk.op = op;
    int k = 0; for (; k < 23 && box && box[k]; k++) pk.box[k] = box[k]; pk.box[k] = 0;
    k = 0; for (; k < 23 && dest && dest[k]; k++) pk.dest[k] = dest[k]; pk.dest[k] = 0;
    if (g_sock != 0xFFFFFFFFu) for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    put("BOX: I "); put(op == 1 ? "took \"" : op == 2 ? "put \"" : "dropped \""); putsafe(box, 23);
    if (op == 2) { put("\" on \""); putsafe(dest, 23); } put("\": sent\r\n");
}
static u32 box_vec_find(u32 m, u32 off, const char *nm, u32 frame) {   /* the frame of a crate (+0x2E84) / free dest (+0x2E94) entry */
    u32 b = rdf(m + off), e = rdf(m + off + 4);
    if (!b || e <= b || (e - b) / 4 > 256 || !okp(b, e - b)) return 0;
    for (u32 p = b; p < e; p += 4) {
        u32 ent = rdf(p); if (!okp(ent, 8)) continue;
        u32 f = rdf(ent); if (!okp(f, 0x158)) continue;
        if (frame) { if (f == frame) return f; continue; }
        const char *fn = frame_name(f); if (fn && !IsBadReadPtr(fn, 1) && lstrcmpiA(fn, nm) == 0) return f;
    }
    return 0;
}
static int box_name(const char *n) {   /* a fuckingbox crate of this mission: "bednakl*" */
    const char *w = "bedna"; if (!n || IsBadReadPtr(n, 6)) return 0;   /* 0.486: "bedna*" too (mise18-pristav) */
    for (int k = 0; w[k]; k++) if ((n[k] | 0x20) != w[k]) return 0;
    return 1;
}
static u32 box_find(u32 m, const char *nm) {   /* on the truck / a dest list, else a crate actor (type 5, or 37 dropped) */
    u32 f = box_vec_find(m, 0x2E84, nm, 0); if (f) return f;
    static u32 acts[2048]; u32 n = npc_list_game(m, acts, 2048), best = 0;
    for (u32 i = 0; i < n; i++) {
        u32 t = rdf(acts[i] + 0x10); if (t != 5 && t != 37) continue;
        u32 fr = rdf(acts[i] + 0x68); if (!okp(fr, 0x158)) continue;
        const char *fn = frame_name(fr); if (fn && !IsBadReadPtr(fn, 1) && lstrcmpiA(fn, nm) == 0) { best = fr; if (t == 37) break; }
    }
    return best;
}
static u32 box_rep(u32 m) {   /* the human that stands for the other player here */
    if (g_role == 0) return g_proxy && okp(g_proxy, 0x700) ? g_proxy : 0;
    /* 0.483: client: the human on a "coop_puppet" frame nearest to the puppet (its frame is not g_puppet itself) */
    static u32 ca, ct;
    u32 now = GetTickCount();
    if (ca && okp(ca, 0x700) && (int)(now - ct) < 3000) return ca;
    ct = now; ca = 0;
    if (!g_puppet || !okp(g_puppet, 0x50)) return 0;
    float *pp = (float *)(g_puppet + 0x40), bd = 1e9f;
    u32 me = rdf(m + 0xE4);
    static u32 acts[2048]; u32 n = npc_list_game(m, acts, 2048);
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i]; if (a == me || rdf(a + 0x10) != 27 || !okp(a, 0x700)) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x158)) continue;
        if (f != g_puppet) { const char *fn = frame_name(f); if (!fn || IsBadReadPtr(fn, 1) || lstrcmpiA(fn, "coop_puppet") != 0) continue; }
        float *w = (float *)(f + 0x40), dx = w[0] - pp[0], dy = w[1] - pp[1], dz = w[2] - pp[2], d = dx * dx + dy * dy + dz * dz;
        if (d < bd) { bd = d; ca = a; }
    }
    { static u32 lg; if (!ca && now - lg > 5000) { lg = now; put("BOX: no human for the host's puppet here\r\n"); } }
    return ca;
}
static u32 box_dest_of(u32 f, const char **dn) {   /* the "...dest.." sibling frame the crate sits on, else 0 */
    *dn = 0;
    if (!okp(f, 0x158)) return 0;
    u32 par = rd(f + 0x120);
    for (u32 c = par && okp(par, 0x130) ? rd(par + 0x124) : 0, gd = 0; c && gd < 256; c = rd(c + 0x12C), gd++) {
        if (!okp(c, 0x158) || c == f) continue;
        const char *cn = frame_name(c); if (!cn || IsBadReadPtr(cn, 1)) continue;
        if (box_name(cn)) continue;   /* 0.486: any non-crate sibling at its local position (mise18-pristav dests are "dummyN") */
        float *a = (float *)(f + 0x80), *b = (float *)(c + 0x80);
        float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
        if (dx * dx + dy * dy + dz * dz < 0.0025f) { *dn = cn; return c; }
    }
    return 0;
}
/* 0.483: the other player's human takes a crate as ENEMY_BOX_TAKE does, and keeps the crate's group in +0x6FC like the
   player's take (the drop / put code reads it: 0 there crashed the host at 0x589930 when a crate went back in the truck) */
static int box_rep_take(u32 m, u32 h, u32 box) {
    u32 grp = 0;
    { u32 b = rdf(m + 0x2E84), e = rdf(m + 0x2E88);
      if (b && e > b && (e - b) / 4 <= 256 && okp(b, e - b)) for (u32 p = b; p < e; p += 4) { u32 ent = rdf(p); if (okp(ent, 0x94) && rdf(ent) == box) { grp = rdf(ent + 0x90); break; } } }
    ((void(WINAPI *)(u32, u32))vfn(box, 0x24))(box, 1);
    ((void(THISCALL *)(u32, u32))0x005B36B0u)(m, box);
    u8 ok = ((u8(THISCALL *)(u32, u32))0x00589140u)(h, box);
    if (!ok) return 0;
    ((void(THISCALL *)(u32, u32))0x005B2EE0u)(m, box); ((void(THISCALL *)(u32))0x005B2FC0u)(m);
    *(u32 *)(h + 0x6FC) = grp;
    return 1;
}
static void box_rep_drop(u32 m, u32 h) {   /* drop; when the drop code would find no free dest for the group, release and hide */
    u32 box = rdf(h + 0x6F8); if (!box) return;
    u32 d = ((u32(THISCALL *)(u32, u32, u32))0x005B4010u)(m, h, rdf(h + 0x6FC));
    if (!d) { *(u32 *)(h + 0x6FC) = 0; d = ((u32(THISCALL *)(u32, u32, u32))0x005B4010u)(m, h, 0); }
    if (d) { ((void(__fastcall *)(u32))0x0058B690u)(h); return; }
    ((u8(THISCALL *)(u32, u32))0x00589140u)(h, 0);
    ((void(WINAPI *)(u32, u32))vfn(box, 0x24))(box, 0);
    put(" (no free dest of its group: released and hidden)");
}
/* 0.483 (user): every 4 s the host sends where each of the 12 crates is: on which truck dest, or not on the truck. The
   client puts a crate it has elsewhere on that dest, and hides one it still has on the truck that the host has not. */
#define BXS_MAGIC 0x31535842u /* "BXS1" */
typedef struct { u32 magic, seq, n; char box[64][16]; char dest[64][16]; } pkt_bxs;   /* 0.486: any crates of the scene */
static volatile u32 g_bxs_have; static pkt_bxs g_bxs;
static void bxs_recv(void *buf, int len) {
    if (g_role != 1 || len != 12 + 64 * 16 * 2) return;
    const u8 *src = (const u8 *)buf; u8 *dst = (u8 *)&g_bxs; for (u32 k = 0; k < (u32)len; k++) dst[k] = src[k];
    g_bxs_have = 1;
}
/* 0.487 (user): the client has no human for the host (the puppet is a frame tree, not an actor): the host's crate
   moves are done here on the crate frames alone, with the game's own crate-list calls: take = m.0x5B36B0 (remembers
   its place), m.0x5B2EE0 (off the crate list), m.0x5B2FC0, hidden (the ATT mirror shows it in the puppet's hand);
   put = shown, m.0x5B3C80(box, dest); drop = shown, under the scene root at the puppet's feet, m.0x5B2A00(box, group),
   m.0x5B2FC0 (a crate on the ground again). A dest is found by name with the scene's FindFrame (FINDFRAME: vfn 0x58
   of 0x5D92D0(g), mask 0x4FFFF). */
static u32 g_cbx_f[64], g_cbx_g[64];
static u32 crate_grp(u32 m, u32 box) {
    u32 b = rdf(m + 0x2E84), e = rdf(m + 0x2E88);
    if (b && e > b && (e - b) / 4 <= 256 && okp(b, e - b)) for (u32 p = b; p < e; p += 4) { u32 ent = rdf(p); if (okp(ent, 0x94) && rdf(ent) == box) return rdf(ent + 0x90); }
    for (int i = 0; i < 64; i++) if (g_cbx_f[i] == box) return g_cbx_g[i];
    return 0;
}
static u32 find_frame_named(const char *nm) {
    u32 g = rdf(0x0063788Cu); if (!g || !nm || !nm[0]) return 0;
    u32 sc = ((u32(THISCALL *)(u32))0x005D92D0u)(g); if (!okp(sc, 0x60)) return 0;
    return ((u32(WINAPI *)(u32, const char *, u32))vfn(sc, 0x58))(sc, nm, 0x4FFFF);
}
static void cl_box_take(u32 m, u32 box) {
    u32 grp = crate_grp(m, box);
    { int k = -1; for (int i = 0; i < 64; i++) { if (g_cbx_f[i] == box) { k = i; break; } if (k < 0 && !g_cbx_f[i]) k = i; } if (k >= 0) { g_cbx_f[k] = box; g_cbx_g[k] = grp; } }
    ((void(THISCALL *)(u32, u32))0x005B36B0u)(m, box);
    ((void(THISCALL *)(u32, u32))0x005B2EE0u)(m, box); ((void(THISCALL *)(u32))0x005B2FC0u)(m);
    ((void(WINAPI *)(u32, u32))vfn(box, 0x24))(box, 0);
}
static int cl_box_put(u32 m, u32 box, const char *dest) {
    u32 d = box_vec_find(m, 0x2E94, dest, 0); if (!d) d = find_frame_named(dest);
    if (!okp(d, 0x158)) return 0;
    ((void(WINAPI *)(u32, u32))vfn(box, 0x24))(box, 1);
    ((void(THISCALL *)(u32, u32, u32))0x005B3C80u)(m, box, d);
    return 1;
}
static void cl_box_drop(u32 m, u32 box) {
    u32 g = rdf(0x0063788Cu), scn = g ? rdf(g + 0x10) : 0, root = scn ? rdf(scn + 0x210) : 0;
    ((void(WINAPI *)(u32, u32))vfn(box, 0x24))(box, 1);
    if (okp(root, 0x130)) ((void(WINAPI *)(u32, u32, u32))vfn(box, 0x2C))(box, root, 1);
    if (g_puppet && okp(g_puppet, 0x50)) { float p[3] = { ((float *)(g_puppet + 0x40))[0] + 0.6f, ((float *)(g_puppet + 0x40))[1] + 0.3f, ((float *)(g_puppet + 0x40))[2] }; ((frame_set_pos_t)FN_SET_POS)(box, p); ((frame_update_t)vfn(box, 0x18))(box); }
    ((void(THISCALL *)(u32, u32, u32))0x005B2A00u)(m, box, crate_grp(m, box)); ((void(THISCALL *)(u32))0x005B2FC0u)(m);
}
static void box_tick(u32 now) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    static u32 lm, prev, rel, rel_t;
    static char reln[24];
    if (!m || !me || !okp(me, 0x700)) { lm = 0; prev = 0; rel = 0; g_box_n = 0; return; }
    if (m != lm) { lm = m; prev = 0; rel = 0; }
    /* my own crate (0.481: the take takes it off the crate list, so it is known by its name) */
    u32 held = rdf(me + 0x6F8);
    if (held != prev) {
        if (prev && okp(prev, 0x158) && box_name(frame_name(prev))) { rel = prev; rel_t = now; const char *n = frame_name(prev); int k = 0; for (; k < 23 && n[k]; k++) reln[k] = n[k]; reln[k] = 0; }
        if (held && okp(held, 0x158) && box_name(frame_name(held))) box_send(1, frame_name(held), 0);
        prev = held;
    }
    if (rel && (int)(now - rel_t) >= 150) {
        u32 f = rel; rel = 0;
        const char *dn = 0; box_dest_of(f, &dn);
        box_send(dn ? 2 : 3, reln, dn);
    }
    /* 0.483: the host's crate list (0.486: every crate on the crate list + the ones in a hand, every 1 s) */
    if (g_role == 0 && g_sock != 0xFFFFFFFFu) {
        static u32 lt;
        u32 cb = rdf(m + 0x2E84), ce = rdf(m + 0x2E88);
        if ((int)(now - lt) >= 1000 && cb && ce > cb && (ce - cb) / 4 <= 256 && okp(cb, ce - cb)) {
            lt = now; static u32 seq; static pkt_bxs pk; pk.magic = BXS_MAGIC; pk.seq = ++seq; pk.n = 0;
            u32 hands[2] = { held, g_proxy && okp(g_proxy, 0x700) ? rdf(g_proxy + 0x6F8) : 0 };
            for (int k = 0; k < 2; k++) if (hands[k] && okp(hands[k], 0x158) && pk.n < 64) {
                const char *bn = frame_name(hands[k]); if (!box_name(bn)) continue;
                int j = 0; for (; j < 15 && bn[j]; j++) pk.box[pk.n][j] = bn[j]; pk.box[pk.n][j] = 0;
                pk.dest[pk.n][0] = '*'; pk.dest[pk.n][1] = 0; pk.n++;
            }
            for (u32 p = cb; p < ce && pk.n < 64; p += 4) {
                u32 ent = rdf(p); if (!okp(ent, 8)) continue;
                u32 f = rdf(ent); if (!okp(f, 0x158) || f == hands[0] || f == hands[1]) continue;
                const char *bn = frame_name(f); if (!bn || IsBadReadPtr(bn, 1)) continue;
                int j = 0; for (; j < 15 && bn[j]; j++) pk.box[pk.n][j] = bn[j]; pk.box[pk.n][j] = 0;
                const char *dn = 0; box_dest_of(f, &dn);
                j = 0; if (dn) for (; j < 15 && dn[j]; j++) pk.dest[pk.n][j] = dn[j]; pk.dest[pk.n][j] = 0;
                pk.n++;
            }
            sendto(g_sock, (const char *)&pk, 12 + 64 * 16 * 2, 0, &g_peer, sizeof(g_peer));
        }
    }
    if (g_role == 1 && g_bxs_have) {   /* 0.487: on the crate frames (no human for the host here) */
        g_bxs_have = 0;
        int fixed = 0;
        for (u32 i = 0; i < g_bxs.n && i < 64 && fixed < 2; i++) {
            g_bxs.box[i][15] = 0; g_bxs.dest[i][15] = 0;
            const char *want = g_bxs.dest[i], *bn = g_bxs.box[i];
            u32 f = box_find(m, bn), onlist = f ? 1 : 0;
            if (!f) for (int k = 0; k < 64 && !f; k++) if (g_cbx_f[k] && okp(g_cbx_f[k], 0x158) && lstrcmpiA(frame_name(g_cbx_f[k]), bn) == 0) f = g_cbx_f[k];
            if (!f || f == held) continue;
            const char *dn = 0; box_dest_of(f, &dn);
            if (want[0] == '*') {   /* in a hand on the host: off my crate list, hidden */
                if (onlist && box_vec_find(m, 0x2E84, 0, f)) { cl_box_take(m, f); put("BOXSYNC: \""); putsafe(bn, 15); put("\" is in a hand on the host: taken off here\r\n"); fixed++; }
                continue;
            }
            if (!want[0]) continue;   /* on the ground on the host: where it lies here does not matter */
            if (dn && lstrcmpiA(dn, want) == 0) continue;
            put("BOXSYNC: \""); putsafe(bn, 15); put("\" is on \""); putsafe(want, 15); put("\" on the host");
            if (onlist) cl_box_take(m, f);
            if (cl_box_put(m, f, want)) put(": put there here too\r\n"); else { cl_box_drop(m, f); put(": no such dest here, left on the ground\r\n"); }
            fixed++;
        }
    }
    /* the other player's */
    while (g_box_n) {
        pkt_box q = g_box_q[0];
        for (u32 i = 1; i < g_box_n; i++) g_box_q[i - 1] = g_box_q[i];
        g_box_n--;
        if (g_role == 1) {   /* 0.487: no human for the host here: on the crate frame */
            u32 box = box_find(m, q.box); if (!box) { static u32 cf[64]; (void)cf; }
            if (!box) for (int i = 0; i < 64 && !box; i++) if (g_cbx_f[i] && okp(g_cbx_f[i], 0x158) && lstrcmpiA(frame_name(g_cbx_f[i]), q.box) == 0) box = g_cbx_f[i];
            put("BOX: the host "); put(q.op == 1 ? "took \"" : q.op == 2 ? "put \"" : "dropped \""); putsafe(q.box, 23); put("\"");
            if (!box) { put(": no such crate here\r\n"); continue; }
            if (box == held) { put(": I hold it: left\r\n"); continue; }
            if (q.op == 1) { cl_box_take(m, box); put(": taken off here (hidden; in the puppet's hand by the mirror)\r\n"); continue; }
            if (q.op == 2 && cl_box_put(m, box, q.dest)) { put(": put on \""); putsafe(q.dest, 23); put("\" here\r\n"); continue; }
            cl_box_drop(m, box); put(": on the ground here, at the host\r\n"); continue;
        }
        u32 h = box_rep(m), hh = h ? rdf(h + 0x6F8) : 0;
        u32 box = (hh && lstrcmpiA(frame_name(hh), q.box) == 0) ? hh : box_find(m, q.box);
        put("BOX: the other player "); put(q.op == 1 ? "took \"" : q.op == 2 ? "put \"" : "dropped \""); putsafe(q.box, 23); put("\"");
        if (!h || !box) { put(!h ? ": no human for them here\r\n" : ": no such crate here\r\n"); continue; }
        if (box == held) { put(": I hold it: left\r\n"); continue; }
        if (q.op == 1 || hh != box) {
            if (hh && hh != box) { put(": they hold another one here: dropped first"); box_rep_drop(m, h); hh = 0; }
            if (!box_rep_take(m, h, box)) { put(": their human could not take it (hidden)\r\n"); ((void(WINAPI *)(u32, u32))vfn(box, 0x24))(box, 0); continue; }
            put(": taken by their human here");
            if (q.op == 1) { put("\r\n"); continue; }
        }
        if (q.op == 2) {
            u32 d = box_vec_find(m, 0x2E94, q.dest, 0);
            if (d) { ((void(THISCALL *)(u32, u32, u32))0x005B3C80u)(m, box, d); ((u8(THISCALL *)(u32, u32))0x00589140u)(h, 0); put(": put on \""); putsafe(q.dest, 23); put("\" here\r\n"); continue; }
            put(": no such free dest here, dropped");
        }
        box_rep_drop(m, h);
        put(": dropped here\r\n");
    }
}
static void gun_tick(u32 now) {
    if (g_role == 0) {
        if (!g_gun_pk.magic) return;
        if (!g_gun_send_t && g_gun_menu_t && (int)(now - g_gun_menu_t) > 60000) g_gun_send_t = (now + 10000) | 1;   /* no pop came */
        if (!g_gun_send_t || (int)(now - g_gun_send_t) < 0) return;
        static u32 seq; g_gun_pk.seq = ++seq;
        if (g_sock != 0xFFFFFFFFu) for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&g_gun_pk, sizeof(pkt_gun), 0, &g_peer, sizeof(g_peer));
        put("GUNSHOP: my gunshop weapons sent to the client\r\n");
        g_gun_pk.magic = 0; g_gun_menu_t = 0; g_gun_send_t = 0;
        return;
    }
    if (!g_gun_rx || g_dark || g_reload_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!okp(me, 0x650)) return;
    g_gun_rx = 0;
    inv_log_me("client, before the host's gunshop weapons");
    for (u32 j = 0; j < g_gun_q.n && j < 7; j++) {
        u32 item[4]; for (int q = 0; q < 4; q++) item[q] = ((u32 *)g_gun_q.it[j])[q];
        item[3] = 0;
        if (!(item[0] & 0xFFFF)) continue;
        ((void(THISCALL *)(u32, u32, u32))0x006092B0u)(me + 0x480, (u32)item, 0);
    }
    ((void(THISCALL *)(u32))0x0057EC20u)(me);
    inv_log_me("client, after the host's gunshop weapons");
    put("GUNSHOP: the host's gunshop weapons given to me\r\n");
}
static void gun_recv(void *buf, int len) {
    if (g_role != 1 || len != (int)sizeof(pkt_gun)) return;
    static u32 last; pkt_gun *p = (pkt_gun *)buf; if (p->seq == last) return; last = p->seq;
    const u8 *src = (const u8 *)buf; u8 *dst = (u8 *)&g_gun_q; for (u32 k = 0; k < sizeof(pkt_gun); k++) dst[k] = src[k];
    g_gun_rx = 1;
}
/* 0.497 (user): the drawbridges (actor type 20, vtable 0x625588: "sklapx01", "LLsklap01") run on each side's own clock
   and drifted apart (open on the host, closed on the client). Their own save (vfn 0x5C, 0x56A790) is +0x144 and
   +0x150; +0x148 / +0x14C (floats) go with them. Host: every 500 ms, +0x144..+0x153 by name; client: written when it
   differs. */
typedef struct { u32 magic, seq, n; struct { u32 hash; u32 v[4]; } b[8]; } pkt_brg;
static volatile u32 g_brg_rx; static pkt_brg g_brg_q;
static void brg_recv(void *buf, int len) {
    if (g_role != 1 || len != (int)sizeof(pkt_brg)) return;
    const u8 *src = (const u8 *)buf; u8 *dst = (u8 *)&g_brg_q; for (u32 k = 0; k < sizeof(pkt_brg); k++) dst[k] = src[k];
    g_brg_rx = 1;
}
static void brg_tick(u32 now) {
    static u32 last, acts[2048];
    if (g_role == 0) {
        if (g_sock == 0xFFFFFFFFu || (int)(now - last) < 500) return;
        last = now;
        u32 n = npc_list_game(0, acts, 2048); static pkt_brg pk; pk.magic = BRG_MAGIC; pk.seq++; pk.n = 0;
        for (u32 i = 0; i < n && pk.n < 8; i++) {
            u32 a = acts[i]; if (!okp(a, 0x194) || rdf(a) != 0x00625588u || rdf(a + 0x10) != 20) continue;
            pk.b[pk.n].hash = str_hash(frame_name(rdf(a + 0x68)));
            for (int k = 0; k < 4; k++) pk.b[pk.n].v[k] = rdf(a + 0x144 + k * 4);
            pk.n++;
        }
        if (pk.n) sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
        { static u32 nl; if (pk.n && nl++ < 2) { put("BRIDGE: streaming "); putn(pk.n); put(" drawbridge(s)\r\n"); } }
        return;
    }
    if (!g_brg_rx || g_dark || g_reload_t || g_cm_hold_t) return;
    g_brg_rx = 0;
    u32 n = npc_list_game(0, acts, 2048);
    for (u32 j = 0; j < g_brg_q.n && j < 8; j++)
        for (u32 i = 0; i < n; i++) {
            u32 a = acts[i]; if (!okp(a, 0x194) || rdf(a) != 0x00625588u || rdf(a + 0x10) != 20) continue;
            if (str_hash(frame_name(rdf(a + 0x68))) != g_brg_q.b[j].hash) continue;
            u32 st0 = rdf(a + 0x144);
            if (st0 != g_brg_q.b[j].v[0]) { static u32 nl; if (nl++ < 20) { put("BRIDGE: \""); putsafe(frame_name(rdf(a + 0x68)), 16); put("\" state "); putx(st0); put(" -> the host's "); putx(g_brg_q.b[j].v[0]); put("\r\n"); } }
            for (int k = 0; k < 4; k++) *(u32 *)(a + 0x144 + k * 4) = g_brg_q.b[j].v[k];
            break;
        }
}
/* 0.503 (user): mise20-galery is hard: both players get their revolver (weapon 6) full, 6 loaded + 36 spare (0.504; 0.503: 48), 5 s after
   the game starts there (after its first cutscene; each load / Retry). Each side does it to its own Tommy. */
static void galery_ammo_tick(u32 now) {
    static u32 done_sc;
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || cs_playing()) return;
    if ((int)(now - g_scene_t) < 5000 || (g_cs_end_t && (int)(now - g_cs_end_t) < 5000 && (int)(g_cs_end_t - g_scene_t) >= 0)) return;
    static u32 lchk; if ((int)(now - lchk) < 1000) return; lchk = now;
    if (!galery_on()) { if ((int)(now - g_scene_t) > 60000) done_sc = g_scene_t; return; }
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!okp(me, 0x650) || !(*(float *)(me + 0x644) > 0.0f)) return;
    done_sc = g_scene_t;
    int found = 0;
    for (int j = 0; j < 7; j++) { u8 *sl = (u8 *)(me + 0x4A0 + j * 16); if (*(u16 *)sl == 6) { *(u32 *)(sl + 4) = 6; *(u32 *)(sl + 8) = 36; found = 1; } }
    if (!found) { u32 item[4] = { 6, 6, 36, 0 }; ((void(THISCALL *)(u32, u32, u32))0x006092B0u)(me + 0x480, (u32)item, 0); }
    ((void(THISCALL *)(u32))0x0057EC20u)(me);
    inv_log_me(g_role == 1 ? "client, galery revolver filled" : "host, galery revolver filled");
}
/* 0.415: client: frames named "2bomb" / "fmv 2bomb" with the 2bomb.i3d model, not in anyone's hand, hidden */
static u32 g_bmb_budget, g_bmb_hid;
static void bmb_walk(u32 f, int depth) {
    for (u32 c = f; c && g_bmb_budget; c = rdf(c + 0x12C)) {
        g_bmb_budget--;
        if (!okp(c, 0x160)) break;
        if (rdf(c + 0x110) == 9) {
            const char *nm = frame_name(c), *mdl = (const char *)rdf(c + 0x154);
            if (nm && !IsBadReadPtr(nm, 10) && mdl && !IsBadReadPtr(mdl, 8) && (lstrcmpiA(nm, "fmv 2bomb") == 0 || lstrcmpiA(nm, "2bomb") == 0)) {
                const char *b = mdl; for (const char *q = mdl; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
                if (lstrcmpiA(b, "2bomb.i3d") == 0 && (rdf(c + 0xAC) & 1)) { ((void(WINAPI *)(u32, u32))vfn(c, 0x24))(c, 0); g_bmb_hid++; put("BOMB: \""); putsafe(nm, 20); put("\" hidden here\r\n"); }
            }
        }
        u32 ch = rdf(c + 0x124);
        if (ch && depth < 24) bmb_walk(ch, depth + 1);
    }
}
static void bmb_send(void) { if (g_sock == 0xFFFFFFFFu) return; u32 bm[2] = { BMB_MAGIC, GetTickCount() }; for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)bm, 8, 0, &g_peer, sizeof(g_peer)); }
static void bmb_tick(void) {
    if (g_role != 1 || !g_bmb_rx) return;
    g_bmb_rx = 0;
    u32 g = rdf(0x0063788Cu), scene = g ? rdf(g + 0x10) : 0, root = scene ? rdf(scene + 0x210) : 0;
    if (!root) return;
    g_bmb_budget = 200000; g_bmb_hid = 0;
    bmb_walk(rdf(root + 0x124), 0);
    if (!g_bmb_hid) put("BOMB: the host took the bomb, no visible bomb here\r\n");
}
/* 0.417 (user): mise15-mesto (script "load posledni cast"): after a Retry the host starts at the wheel in front of the bar
   (Paulie aboard) but the client was loaded where the mission's autosave was made (Rainbow Garden): the mission got
   confused and failed. Client, in the first 30 s of a scene, outside a cutscene: on foot, more than 15 m from the host
   who sits at the wheel of a car -> next to that car, then into a free back seat (3, else 2). No copy of the car. */
static void posledni_seat_tick(u32 me, u32 now) {
    static u32 done_sc, lm, lchk, step_t, tries; static int on;
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || g_restart_pending || cs_playing()) return;
    if (now - g_scene_t > 30000) { done_sc = g_scene_t; return; }
    if (now - g_scene_t < 3000) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 20) && lstrcmpiA(nm, "load posledni cast") == 0) on = 1; } }
    }
    if (!on) { done_sc = g_scene_t; return; }
    if (rdf(me + 0x98) || *(float *)(me + 0x644) <= 0.0f) { done_sc = g_scene_t; return; }   /* already in a car: nothing to do */
    u32 car = g_peer_car;
    if (!car || now - g_peer_car_t > 1000 || g_peer_seat != 0 || !okp(car, 0x2300) || rdf(car) != 0x00623618u) return;
    u32 cf = rdf(car + 0x68); if (!okp(cf, 0x130)) return;
    float *cw = (float *)(cf + 0x40), *mw = (float *)(me + 0x24), dx = mw[0] - cw[0], dz = mw[2] - cw[2];
    if (now - step_t < 600) return;
    step_t = now;
    if (dx * dx + dz * dz > 15.0f * 15.0f) {
        float *ax = (float *)(cf + 0x10);
        float tgt[3] = { cw[0] - ax[0] * 2.5f, cw[1] + 0.3f, cw[2] - ax[2] * 2.5f };
        tp_me(me, tgt, "POSLEDNI: the client started away from the host's car: next to it");
        return;
    }
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), ns = b && e > b ? (e - b) / 0xA0 : 0;
    int seat = -1;
    if (ns > 3 && !rdf(b + 3 * 0xA0 + 0x10)) seat = 3; else if (ns > 2 && !rdf(b + 2 * 0xA0 + 0x10)) seat = 2;
    if (seat < 0) { done_sc = g_scene_t; put("POSLEDNI: no free back seat in the host's car\r\n"); return; }
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, (u32)seat);
    put("POSLEDNI: into the host's car, seat "); putn((u32)seat); put(rdf(me + 0x98) == car ? " (ok)\r\n" : " (not yet)\r\n");
    if (rdf(me + 0x98) == car || ++tries >= 5) { done_sc = g_scene_t; tries = 0; }
}
/* 0.446 (user, measurement): the host saw police cars go into its car instead of hitting it. Every 200 ms, each car
   (game car list) within 8 m of the car I sit in: name, model, police or not, centre distance, its speed from the last
   sample, shown flag, in the mission's actor list. Once per car (first time near): 0x200 bytes from car+0x70 (its
   simulation object) and the dword at +0x10..+0x6C, to compare a police car with a traffic car. */
static void carnear_tick(u32 now) {
    static u32 last, nlines, ndumps, dumped[48], nd, sc; static u32 pc[32]; static float pp[32][3]; static u32 pt[32], np;
    if (now - last < 200 || nlines > 1500) return; last = now;
    if (g_dark || g_reload_t || !g_scene_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, my = me ? rdf(me + 0x98) : 0;
    if (sc != g_scene_t) { sc = g_scene_t; nd = 0; np = 0; }
    if (!my || !okp(my, 0x2300) || rdf(my) != 0x00623618u) return;
    u32 mf = rdf(my + 0x68); if (!okp(mf, 0x130)) return;
    float *mw = (float *)(mf + 0x40);
    u32 cb = rdf(0x0063D2BCu), ce = rdf(0x0063D2C0u);
    if (!cb || ce < cb || (ce - cb) / 4 > 4096) return;
    for (u32 a = cb; a < ce; a += 4) {
        u32 c = rdf(a); if (c == my || !okp(c, 0x2300) || rdf(c) != 0x00623618u) continue;
        u32 f = rdf(c + 0x68); if (!okp(f, 0x160) || !(rdf(f + 0xAC) & 1)) continue;
        float *w = (float *)(f + 0x40), dx = w[0] - mw[0], dy = w[1] - mw[1], dz = w[2] - mw[2], d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 64.0f) continue;
        const char *nm = frame_name(f), *md = frame_model(f);
        int pol = name_rbc(nm) || is_polcar_model(md);
        float sp = -1.0f; int k = 0; for (; k < (int)np && pc[k] != c; k++) ;
        if (k < (int)np && now - pt[k] < 1000) { float ex = w[0] - pp[k][0], ez = w[2] - pp[k][2]; sp = x87_sqrt(ex * ex + ez * ez) * 1000.0f / (float)(now - pt[k] ? now - pt[k] : 1); }
        if (k == (int)np && np < 32) np++;
        if (k < 32) { pc[k] = c; pt[k] = now; pp[k][0] = w[0]; pp[k][1] = w[1]; pp[k][2] = w[2]; }
        float mv = -1.0f; {   /* my own speed, same way, kept in slot 31 */ }
        put("CARNEAR "); put(g_role == 1 ? "client" : "host"); put(": \""); putsafe(nm, 20); put("\" "); putsafe(md, 20); put(pol ? " POLICE" : " other");
        put(" d "); putf(x87_sqrt(d2)); put(" dy "); putf(dy); put(" speed "); putf(sp); put(" m/s, in mission "); putn(cc_in_mission(m, c));
        put(", seat0 "); { u32 b = rdf(c + 0x21CC); u32 h = b ? rdf(b + 0x10) : 0; if (h && okp(h, 0x70)) { put("\""); putsafe(frame_name(rdf(h + 0x68)), 16); put("\""); } else put("-"); }
        put(d2 < 2.5f * 2.5f ? "  OVERLAP\r\n" : "\r\n"); nlines++; (void)mv;
        int was = 0; for (u32 q = 0; q < nd; q++) if (dumped[q] == c) was = 1;
        if (!was && ndumps < 40 && nd < 48) {
            dumped[nd++] = c; ndumps++;
            put("CARDUMP \""); putsafe(nm, 20); put("\" "); putsafe(md, 20); put(pol ? " POLICE" : " other"); put(" car "); putx(c); put("\r\n  hdr:");
            for (u32 o = 0x10; o < 0x70; o += 4) { put(" "); putx(rdf(c + o)); }
            for (u32 o = 0; o < 0x200; o += 0x40) { put("\r\n  +"); putx(0x70 + o); put(":"); for (u32 q = 0; q < 0x40; q += 4) { put(" "); putx(rdf(c + 0x70 + o + q)); } }
            put("\r\n");
        }
    }
    (void)ndumps;
}
static void god_hold(u32 now) {   /* 0.458: both sides */
    if (!g_god_t) return;
    if ((int)(now - g_god_t) > (int)GOD_MS) { g_god_t = 0; put("GOD: 15 s over\r\n"); return; }   /* 0.459: signed */
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!me) return;
    float e = *(float *)(me + 0x644);
    if (e < g_god_e && e > -1000.0f) {
        static u32 nl; if (nl++ < 20) { put("GOD: my energy "); putf(e); put(" -> back to "); putf(g_god_e); put(" state "); putn(rdf(me + 0x40C)); put("\r\n"); }
        *(float *)(me + 0x644) = g_god_e;
    }
}
static void m16_bridge_hold(u32 now) {
    if (!g_bridge_t || g_role != 1) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!me || now - g_bridge_t > 120000) { g_bridge_t = 0; put("BRIDGE: hold over (time)\r\n"); return; }
    if (cs_playing() || g_dark) g_bridge_end = 0; else if (!g_bridge_end) g_bridge_end = now | 1;
    if (g_bridge_end && now - g_bridge_end > 3000) { g_bridge_t = 0; put("BRIDGE: the cutscene is over, hold off\r\n"); return; }
    float e = *(float *)(me + 0x644);
    if (e < g_bridge_e && e > -1000.0f) {
        static u32 nl; if (nl++ < 20) { put("BRIDGE: my energy "); putf(e); put(" -> back to "); putf(g_bridge_e); put(rdf(me + 0x40C) ? "" : ""); put(" state "); putn(rdf(me + 0x40C)); put("\r\n"); }
        *(float *)(me + 0x644) = g_bridge_e;
    }
}
/* 0.450 (user): mise16-letiste, Morello's plane: both games show its damage bar (AIRPLANESHOWDAMAGE), each counted its
   own hits. Airplane actors are type 22 (0x16): engine healths at +0x1C8 / +0x1CC (AIRPLANE_ISDESTROYED: both <= 0),
   the bar shown flag +0x16A, 0x40DDD0(plane, show) recomputes the bar. Host: every 200 ms each plane (name hash, both
   healths); client: the plane of that name gets the host's values, its bar redrawn when shown. */
/* 0.451 (user): both ways, and 4x the health. Each side sends its engines as fractions of the max (+0xA8), each takes the
   lower of its own and the peer's (damage only goes down), so both players' hits count and the bars match. Every plane,
   once per scene on each side: max and both engines x4 (its fraction unchanged, so the two sides need not do it at the
   same moment). */
typedef struct { u32 magic, epoch, hash; float f1, f2; u32 shown; } pkt_apd;
#define APD_MULT 2.0f
static u32 apd_find(u32 hash, u32 *planes, u32 *np) {
    static u32 acts[4096]; u32 n = npc_list_game(0, acts, 4096), k = 0, hit = 0;
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i]; if (!okp(a, 0x1D0) || rdf(a + 0x10) != 22) continue;
        if (IsBadReadPtr((void *)a, 0x1D0)) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x130) || IsBadReadPtr((void *)f, 0x130)) continue;
        if (planes && k < 8) planes[k++] = a;
        if (hash && str_hash(frame_name(f)) == hash) hit = a;
    }
    if (np) *np = k;
    return hit;
}
static void apd_scale(u32 a) {
    static u32 done[16], dsc[16]; int fr = -1;
    for (int i = 0; i < 16; i++) { if (done[i] == a && dsc[i] == g_scene_t) return; if (fr < 0 && (!done[i] || dsc[i] != g_scene_t)) fr = i; }
    if (fr < 0) fr = 0;
    float *mx = (float *)(a + 0xA8), *h = (float *)(a + 0x1C8);
    if (!(*mx > 0.0f) || !*(u8 *)(a + 0x16A)) return;   /* only a plane whose damage bar is on (the one to shoot down) */
    done[fr] = a; dsc[fr] = g_scene_t;
    put("APD: plane \""); putsafe(frame_name(rdf(a + 0x68)), 20); put("\" max "); putf(*mx); put(" engines "); putf(h[0]); put(" "); putf(h[1]); put(" -> x2\r\n");
    *mx *= APD_MULT; h[0] *= APD_MULT; h[1] *= APD_MULT;
    if (*(u8 *)(a + 0x16A)) ((void(THISCALL *)(u32, u32))0x0040DDD0u)(a, 1);
}
static void apd_send(u32 now) {
    /* 0.453: host crash going to the main menu (0x725c477a: a plane kept from the last scan, its frame already freed):
       the game's actor list is read again on every send (no kept pointers), only while a mission and its player exist */
    static u32 last; u32 planes[8], np = 0;
    if (g_role < 0 || g_sock == 0xFFFFFFFFu || now - last < 200 || g_dark || g_reload_t || !g_scene_t) return;
    last = now;
    { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return; }
    apd_find(0, planes, &np);
    for (u32 i = 0; i < np; i++) {
        u32 a = planes[i];
        apd_scale(a);
        float mx = *(float *)(a + 0xA8); if (!(mx > 0.0f)) continue;
        pkt_apd pk; pk.magic = APD_MAGIC; pk.epoch = g_role == 0 ? g_epoch : g_host_epoch; pk.hash = str_hash(frame_name(rdf(a + 0x68)));
        pk.f1 = *(float *)(a + 0x1C8) / mx; pk.f2 = *(float *)(a + 0x1CC) / mx; pk.shown = *(u8 *)(a + 0x16A);
        sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    }
}
static void apd_recv(void *buf, int len) {
    pkt_apd *pk = (pkt_apd *)buf;
    if (g_role < 0 || len != (int)sizeof(pkt_apd) || pk->epoch != (g_role == 0 ? g_epoch : g_host_epoch) || g_dark || g_reload_t || !g_scene_t) return;
    { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return; }
    u32 a = apd_find(pk->hash, 0, 0);   /* 0.453: no kept pointer */
    if (!a) return;
    apd_scale(a);
    float mx = *(float *)(a + 0xA8); if (!(mx > 0.0f)) return;
    float *h = (float *)(a + 0x1C8), n1 = pk->f1 * mx, n2 = pk->f2 * mx; int ch = 0;
    if (n1 < h[0] - 0.01f) { h[0] = n1; ch = 1; }
    if (n2 < h[1] - 0.01f) { h[1] = n2; ch = 1; }
    if (!ch) return;
    if (*(u8 *)(a + 0x16A)) ((void(THISCALL *)(u32, u32))0x0040DDD0u)(a, 1);
    static u32 nl; if (nl++ < 60) { put("APD: plane \""); putsafe(frame_name(rdf(a + 0x68)), 20); put("\" engines now "); putf(h[0]); put(" "); putf(h[1]); put(" of "); putf(mx); put(" (the other player's hits)\r\n"); }
}
/* 0.460 (user): enemies hear the client's shots. The game's shot code (0x584620 -> 0x5A84A0) leaves a noise for the AI
   at every shot: 0x55FA50(this = mission+0x2B3C, &pos, radius 50.0, 1.0, type 2, shooter): a 16-entry list the
   enemies read (sitting ones leave their idle on it). The client's shots only did that in the client's game. Client:
   the loaded ammo of the gun in hand (+0x4A0 id, +0x4A4) went down -> "SHT1" with my position. Host: the same noise
   with the client's proxy as the shooter. Not in mise11-vila ("det trezor"). */
typedef struct { u32 magic, epoch; float p[3]; u32 wid; } pkt_sht;
static int vila_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 12) && lstrcmpiA(nm, "det trezor") == 0) on = 1; } }
    }
    return on;
}
/* 0.488 (user): mise18-pristav (the harbour) keeps its guards' own values like the villa: no AITUNE there
   (found by its detector "detector_buzer") */
/* 0.496: the last mission's scenes, by a script object of each: mise20-pauli "load animace 20.2", mise20-mesto
   "load mise20-galery", mise20-galery "aktivace druhe casti" */
static int mise20_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 21) && (lstrcmpiA(nm, "load animace 20.2") == 0 || lstrcmpiA(nm, "load mise20-galery") == 0 || lstrcmpiA(nm, "aktivace druhe casti") == 0)) on = 1; } }
    }
    return on;
}
/* 0.502: mise20-galery (its script object "aktivace druhe casti") */
static int galery_on(void) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return 0;
    static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
    for (u32 i = 0; i < n; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 21) && lstrcmpiA(nm, "aktivace druhe casti") == 0) return 1; } }
    return 0;
}
static int pristav18_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 15) && lstrcmpiA(nm, "detector_buzer") == 0) on = 1; } }
    }
    return on;
}
static void sht_tick(u32 now) {
    static u32 lid, lammo, lme, lsent;
    if (g_role != 1 || g_sock == 0xFFFFFFFFu) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!me || g_dark || g_reload_t) { lme = 0; return; }
    u32 id = *(u16 *)(me + 0x4A0), ammo = rdf(me + 0x4A4);
    int shot = me == lme && id && id == lid && ammo < lammo && lammo - ammo < 20;
    lme = me; lid = id; lammo = ammo;
    if (!shot || now - lsent < 100) return;
    lsent = now;
    u32 f = rdf(me + 0x68); if (!okp(f, 0x50)) return;
    pkt_sht pk; pk.magic = SHT_MAGIC; pk.epoch = g_host_epoch; pk.wid = id;
    for (int k = 0; k < 3; k++) pk.p[k] = ((float *)(f + 0x40))[k];
    pk.p[1] += 1.5f;
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
    static u32 nl; if (nl++ < 10) { put("SHOT: I fired (weapon "); putn(id); put("): told the host\r\n"); }
}
static void sht_recv(void *buf, int len) {
    pkt_sht *pk = (pkt_sht *)buf;
    if (g_role != 0 || len != (int)sizeof(pkt_sht) || pk->epoch != g_epoch || g_dark || g_reload_t || !g_scene_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return;
    if (!g_proxy || !okp(g_proxy, 0x700) || rdf(g_proxy + 0x68) == 0) return;
    if (vila_on()) { static u32 nl; if (nl++ < 3) put("SHOT: the client fired, mise11-vila: no noise\r\n"); return; }
    float pos[3] = { pk->p[0], pk->p[1], pk->p[2] };
    ((void(THISCALL *)(u32, float *, u32, u32, u32, u32))0x0055FA50u)(m + 0x2B3C, pos, 0x42480000u, 0x3F800000u, 2, g_proxy);
    /* 0.461: 0.460 test: the noise from the proxy woke nobody (the enemies' brains (0x55FBA0 -> 0x5057C0 -> 0x5240A0 event 5)
       weigh who made it; the proxy is no player to them), the host's own shot did. The same noise at the client's spot is
       now also left with my Tommy as its maker (another entry: the list keeps one per type and maker). */
    { u32 me = rdf(m + 0xE4); if (me) ((void(THISCALL *)(u32, float *, u32, u32, u32, u32))0x0055FA50u)(m + 0x2B3C, pos, 0x42480000u, 0x3F800000u, 2, me); }
    static u32 nl; if (nl++ < 20) { put("SHOT: the client fired (weapon "); putn(pk->wid); put(") at "); putf(pos[0]); put(" "); putf(pos[2]); put(": noise for my enemies\r\n"); }
}
/* 0.462 (user, test): mise17-vezeni Hoolig / Hoolig2 / Hoolig3 / Homeless: reactions / sight / hearing 1.0 -> the sitting
   ones woke on the client's shots. Their log (beh 8): 0.70 100 20 20 20 20 | 0.70 1.00 0.71 0.79 0.29..0.50 1.00 1.00 0.79
   80 0.50: sight and hearing were 1.0 already, reactions 0.70 was what changed.
   0.463 (user): every scene but mise11-vila, host only: every type-27 human with behaviour 0x10 (enemy) or 0x8 (passive,
   the prison's sitting enemies) gets reactions +0x618, sight +0x62C, hearing +0x630 = 1.0 (human properties +0x600:
   strength, energy, 4 limbs, reactions, speed, aggressivity, intelligence, shooting, sight, hearing, driving, mass,
   morale). Once per actor per scene (new ones every second); logged ("AITUNE"). Shooting / the rest unchanged. */
static void aitune_tick(u32 now) {
    static u32 last, lsc, done[512], nd, nlog, lchk; static int kost;
    static u32 ew[64], nw; static float el[64];
    if (g_role != 0 || !g_scene_t || g_dark || g_reload_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return;
    if (kost && now - last < 1000) {   /* 0.468 (user, test): mise08-kostel energy watch, every tick: each change logged */
        static u32 lw; if (now - lw >= 100) { lw = now;
        for (u32 k = 0; k < nw; k++) { u32 a = ew[k]; if (!okp(a, 0x700) || rdf(a + 0x10) != 27) continue; float e = *(float *)(a + 0x644);
            if (e != el[k]) { static u32 nl2; if (nl2++ < 300) { put("ENERGY: \""); putsafe(frame_name(rdf(a + 0x68)), 16); put("\" "); putf(el[k]); put(" -> "); putf(e); put(" (max "); putf(*(float *)(a + 0x604)); put(")\r\n"); } el[k] = e; } } }
    }
    if (now - last < 1000) return;
    last = now;
    if (vila_on()) return;
    if (pristav18_on()) { static u32 nl5; if (nl5++ < 1) put("AITUNE: mise18-pristav: the harbour's own values (user)\r\n"); return; }   /* 0.488 */
    static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
    if (lsc != g_scene_t || now - lchk > 10000) {
        if (lsc != g_scene_t) { nd = 0; nw = 0; }
        lsc = g_scene_t; lchk = now; int was = kost; kost = 0;
        for (u32 i = 0; i < n && !kost; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 16) && lstrcmpiA(nm, "detector_vez01") == 0) kost = 1; } }
        (void)was;
    }

    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i]; if (!okp(a, 0x700) || rdf(a + 0x10) != 27 || a == g_proxy) continue;
        u32 beh = rdf(a + 0x5FC); if (beh != 0x10 && beh != 0x8) continue;
        if (*(float *)(a + 0x644) <= 0.0f) continue;
        int was = 0; for (u32 q = 0; q < nd; q++) if (done[q] == a) { was = 1; break; }
        if (was) continue;
        if (nd < 512) done[nd++] = a; else continue;
        float *pr = (float *)(a + 0x600);
        if (!(pr[6] >= 0.0f && pr[6] <= 2.0f && pr[11] >= 0.0f && pr[11] <= 2.0f && pr[12] >= 0.0f && pr[12] <= 2.0f)) continue;   /* not the layout we know */
        if (nlog < 60) { nlog++; u32 f = rdf(a + 0x68); put("AITUNE: \""); putsafe(okp(f, 0x130) ? frame_name(f) : "?", 16); put("\" beh "); putx(beh); put(" reactions "); putf(pr[6]); put(" sight "); putf(pr[11]); put(" hearing "); putf(pr[12]); put(" shooting "); putf(pr[10]); put(" strength "); putf(pr[0]); put(" -> reactions / sight / hearing / shooting 1.0\r\n"); }
        pr[6] = 1.0f; pr[11] = 1.0f; pr[12] = 1.0f;
        /* 0.467 (user): strength back to the game's (1.0 / 5.0 / 50 in mise07b-chuligani changed no melee damage); shooting
           +0x628 = 1.0 for all of them now */
        if (pr[10] >= 0.0f && pr[10] <= 2.0f) pr[10] = 1.0f;
        /* 0.468 (user, test): mise08-kostel: energy x1.5: the property (+0x604, limbs +0x608..+0x614) and the live values
           (+0x644, limbs +0x648..+0x654); then watched (ENERGY lines) to see whether hits take it from the new value */
        {   /* 0.469 (user): every scene but the villa, enemies and passive ones: energy x2.5 (0.471; 0.470 x2.75, 0.469 x4): the property
               (+0x604, limbs +0x608..+0x614) and the live values (+0x644, limbs +0x648..+0x654). 0.468 (mise08-kostel x1.5)
               showed hits take it from the new value. */
            float *live = (float *)(a + 0x644);
            /* a save made after the x4 holds the raised value: after its load / a Retry it would be x16. Above 250 (game
               values seen: 50..200) it is taken as raised already and left alone */
            if (vezi_on() && lstrcmpiA(frame_name(rdf(a + 0x68)), "Politik") == 0) { static u32 nl4; if (nl4++ < 3) { put("AITUNE: \"Politik\" energy "); putf(live[0]); put(": the prison target keeps the game's energy\r\n"); } continue; }   /* 0.475 (user) */
            /* 0.498 (user: mise20-galery after F3, the client's kill did not kill on the host): a Retry loads the autosave
               made after the raise (max and energy already raised), and below the 250 guard it was raised again on every
               load (SalMan02K 122 -> 160 -> 262). Now each actor's first max seen in this mission (by name) is its own
               value; the target is that x mul, and an actor already at it is left alone (the same on every load). */
            float mul = mise20_on() ? 1.4f : 2.0f;   /* 0.496 (user): the last mission x1.4, else x2 (0.475) */
            static u32 th[512], tn, tcarry, tm; static float to[512];
            { u32 gq = rdf(0x0063788Cu), mq = gq ? rdf(gq + 0x24) : 0; if (mq != tm || g_carry_t != tcarry) { tm = mq; tcarry = g_carry_t; tn = 0; } }
            u32 hh = str_hash(frame_name(rdf(a + 0x68)));
            int ti = -1; for (u32 q = 0; q < tn; q++) if (th[q] == hh) { ti = (int)q; break; }
            if (ti < 0 && tn < 512) {
                int raised = pr[1] > 250.0f || live[0] > 250.0f || live[0] > pr[1] + 0.5f;   /* a save from before 0.498 */
                th[tn] = hh; to[tn] = raised ? pr[1] / mul : pr[1]; ti = (int)tn++;
            }
            if (ti < 0) continue;
            float target = to[ti] * mul, d = pr[1] - target;
            if (d < 0.5f && d > -0.5f) { static u32 nl3; if (nl3++ < 30) { put("AITUNE: \""); putsafe(frame_name(rdf(a + 0x68)), 16); put("\" max "); putf(pr[1]); put(" is raised already: left\r\n"); } continue; }
            if (!(pr[1] > 0.0f)) continue;
            float f = target / pr[1];
            if (nlog < 120) { nlog++; put("AITUNE: \""); putsafe(frame_name(rdf(a + 0x68)), 16); put("\" energy "); putf(live[0]); put(" (max "); putf(pr[1]); put(", own "); putf(to[ti]); put(") -> max "); putf(target); put("\r\n"); }
            for (int k = 1; k <= 5; k++) pr[k] *= f;
            for (int k = 0; k <= 4; k++) { live[k] *= f; if (live[k] > pr[k + 1] && pr[k + 1] > 0.0f) live[k] = pr[k + 1]; }
            if (kost && nw < 64) { ew[nw] = a; el[nw] = live[0]; nw++; }
        }
    }
}
static void energy_carry_tick(u32 now) {
    if (g_role != 1 || !g_spe_t) return;
    /* 0.473: 0.472 log: "set my energy 400 -> 400, back to 88.53" and right after 248 (the host's 62 %): this ran before
       the op itself (the gate's tick runs inside the op hook). Now 300 ms after the op was seen. */
    if ((int)(now - g_spe_t) < 300) return;
    g_spe_t = 0;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0; if (!me) return;
    float e = *(float *)(me + 0x644);
    if (g_cm_e <= 0.0f || e <= 0.0f || e == g_cm_e) { g_cm_e_t = 0; return; }
    put("ENCARRY: a script set my energy "); putf(g_spe_e0); put(" -> "); putf(e); put(", back to mine from the change: "); putf(g_cm_e); put("\r\n");
    *(float *)(me + 0x644) = g_cm_e;
    g_cm_e_t = 0;
    {   /* the HUD bar follows a hit only: a touch, as CLSAVE's take-over does */
        float *pp = (float *)(me + 0x24);
        float at[3] = { pp[0], pp[1] + 1.0f, pp[2] }, from[3] = { pp[0], pp[1] + 1.0f, pp[2] + 1.0f }, dir[3] = { 0.0f, 0.0f, -1.0f }, dmg = 0.01f;
        float before = *(float *)(me + 0x644);
        ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))vfn(me, 0x7C))(me, 0, (u32)at, (u32)from, 0, *(u32 *)&dmg, me, 6, (u32)dir);
        if (*(float *)(me + 0x644) < before - 1.0f) *(float *)(me + 0x644) = before;
    }
}
/* 0.445 (user): mise16-krajina, every start of the scene (the load from the city, a Retry / F3 of its autosave): the
   chase is on, the cars move. The client, not in a car (it fell through the world on foot), goes straight into a free
   seat of the host's car (not the wheel), from the first moment, every 300 ms for 20 s. */
static void krajina_seat_tick(u32 me, u32 now) {
    static u32 done_sc, lm, lchk, step_t; static int on;
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || g_restart_pending) return;
    if (now - g_scene_t > 20000) { done_sc = g_scene_t; return; }
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (m != lm || now - lchk > 5000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 26) && lstrcmpiA(nm, "rozhodnuti cesty morella") == 0) on = 1; } }
    }
    if (!on) { done_sc = g_scene_t; return; }
    if (*(float *)(me + 0x644) <= 0.0f) return;
    if (rdf(me + 0x98)) { done_sc = g_scene_t; return; }
    if (now - step_t < 300) return;
    step_t = now;
    u32 car = g_peer_car;
    if (!car || now - g_peer_car_t > 1500 || !okp(car, 0x2300) || rdf(car) != 0x00623618u) return;
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), ns = b && e > b ? (e - b) / 0xA0 : 0; int seat = -1;
    for (u32 k = 1; k < ns && k < 8 && seat < 0; k++) if (!rdf(b + k * 0xA0 + 0x10)) seat = (int)k;
    if (seat < 0) { done_sc = g_scene_t; put("M16K: no free seat in the host's car\r\n"); return; }
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, (u32)seat);
    put("M16K: scene start: into the host's car, seat "); putn((u32)seat); put(rdf(me + 0x98) == car ? " (ok)\r\n" : " (not yet)\r\n");
    if (rdf(me + 0x98) == car) done_sc = g_scene_t;
}
/* 0.418 (user): mise15-mesto, the chase of Sergio: the host's script puts it at the wheel of "hudcou2" far away; the
   client's own scripts never do it (it stayed at the bar). Client: the host at the wheel of "hudcou2", me not in a
   "coop_car" -> out of any car, a "coop_car" copy of hudcou2 beside the host's (cc_spot, as the host's mirror), to it,
   at its wheel. Each in its own car. */
static void chase_car_tick(u32 me, u32 now) {
    static u32 done_sc, step_t, tries, car;
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || g_restart_pending || cs_playing()) return;
    if (now - step_t < 700) return;
    u32 pc = g_peer_car;
    if (!pc || now - g_peer_car_t > 1000 || g_peer_seat != 0 || !okp(pc, 0x2300) || rdf(pc) != 0x00623618u) return;
    u32 pf = rdf(pc + 0x68); if (!okp(pf, 0x160)) return;
    const char *pn = frame_name(pf); if (!pn || lstrcmpiA(pn, "hudcou2") != 0) return;
    if (!posledni_on()) return;
    step_t = now;
    if (*(float *)(me + 0x644) <= 0.0f) return;
    u32 mc = rdf(me + 0x98);
    if (mc && mc == car && rdf(me + 0xAC) == 0) { done_sc = g_scene_t; put("CHASE: at the wheel of my own car\r\n"); return; }
    /* 0.419 (user): a save loaded at the chase: my own script seats me in "hudcou2" too and the usual "coop_car" request
       (cc_tick) gives me my car; 0.418 pulled me out of it first, in the air: I fell and died. Only when I am not
       in hudcou2, no car request is pending, and I am more than 50 m from the host (the bar case). */
    {   const char *mn = mc ? frame_name(rdf(mc + 0x68)) : 0;
        if (mc && mn && (lstrcmpiA(mn, "hudcou2") == 0 || lstrcmpiA(mn, "coop_car") == 0)) { done_sc = g_scene_t; put("CHASE: already in the chase car / my copy: left to the usual car request\r\n"); return; }
        if (g_cc_req_t && g_cc_done_src != g_cc_src) return;
        if (!car) { float *pw = (float *)(pf + 0x40), *mw0 = (float *)(me + 0x24), ex = mw0[0] - pw[0], ez = mw0[2] - pw[2];
            if (ex * ex + ez * ez < 50.0f * 50.0f) { done_sc = g_scene_t; put("CHASE: near the host already: nothing to do\r\n"); return; } } }
    if (mc && mc != car) {
        u32 mf = rdf(mc + 0x68);
        if (okp(mf, 0x130)) ((void(THISCALL *)(u32, u32))0x0057E500u)(me, mf);
        put("CHASE: out of the car I sat in\r\n"); return;
    }
    if (!car || !okp(car, 0x2300) || rdf(car) != 0x00623618u || !cc_in_mission(rdf(0x0063788Cu) ? rdf(rdf(0x0063788Cu) + 0x24) : 0, car)) {
        float pos[3], quat[4]; cc_spot(pc, pos, quat);
        car = cc_build(pc, pos, quat, 0);
        if (!car) { put("CHASE: copy of hudcou2 FAILED\r\n"); if (++tries >= 3) done_sc = g_scene_t; return; }
        g_cc_car = car; put("CHASE: a copy of \"hudcou2\" made beside the host's\r\n"); return;
    }
    u32 cf = rdf(car + 0x68); if (!okp(cf, 0x130)) return;
    float *cw = (float *)(cf + 0x40), *mw = (float *)(me + 0x24), dx = mw[0] - cw[0], dz = mw[2] - cw[2];
    if (dx * dx + dz * dz > 6.0f * 6.0f) {
        float *ax = (float *)(cf + 0x10);
        float tgt[3] = { cw[0] - ax[0] * 2.2f, cw[1] + 0.3f, cw[2] - ax[2] * 2.2f };
        tp_me(me, tgt, "CHASE: to my car"); return;
    }
    ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
    put("CHASE: at the wheel of my copy"); put(rdf(me + 0x98) == car ? " (ok)\r\n" : " (not yet)\r\n");
    if (rdf(me + 0x98) == car || ++tries >= 8) { done_sc = g_scene_t; tries = 0; }
}
/* 0.423 (user): mise15-pristav (script "detekce healtu sergia"): the client came out of the load away from the host.
   Once per scene, 2 s after the start and 1 s outside a cutscene, within 60 s: more than 8 m from the host -> out of
   any car, next to the host (3 m to the left of the host's car if it drives). */
static void pristav_tp_tick(u32 me, u32 now) {
    static u32 done_sc, calm, lm, lchk; static int on;
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || g_restart_pending) return;
    if (now - g_scene_t > 60000) { done_sc = g_scene_t; return; }
    if (now - g_scene_t < 2000) return;
    if (cs_playing()) { calm = 0; return; }
    if (!calm) { calm = now | 1; return; }
    if (now - calm < 1000) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 22) && lstrcmpiA(nm, "detekce healtu sergia") == 0) on = 1; } }
    }
    if (!on) { done_sc = g_scene_t; return; }
    if (!g_rx || now - g_tb > 2000 || *(float *)(me + 0x644) <= 0.0f) return;
    u32 mc = rdf(me + 0x98);
    if (mc) { u32 mf = rdf(mc + 0x68); if (okp(mf, 0x130)) ((void(THISCALL *)(u32, u32))0x0057E500u)(me, mf); put("PRISTAV: out of my car first\r\n"); return; }
    u32 mf = rdf(me + 0x68); if (!okp(mf, 0x50)) return;
    float *mw = (float *)(mf + 0x40), tgt[3] = { g_rpos[0] + 1.0f, g_rpos[1] + 0.3f, g_rpos[2] };
    u32 pc = g_peer_car;
    if (pc && now - g_peer_car_t < 1000 && okp(pc, 0x2300) && rdf(pc) == 0x00623618u && okp(rdf(pc + 0x68), 0x130)) {
        u32 cf = rdf(pc + 0x68); float *cw = (float *)(cf + 0x40), *ax = (float *)(cf + 0x10);
        tgt[0] = cw[0] - ax[0] * 3.0f; tgt[1] = cw[1] + 0.3f; tgt[2] = cw[2] - ax[2] * 3.0f;
    }
    float dx = mw[0] - tgt[0], dz = mw[2] - tgt[2];
    done_sc = g_scene_t;
    if (dx * dx + dz * dz < 8.0f * 8.0f) { put("PRISTAV: already by the host\r\n"); return; }
    tp_me(me, tgt, "PRISTAV: to the host");
}
/* 0.425: mise15-pristav = the scene with the script "detekce healtu sergia" */
static int pristav_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 22) && lstrcmpiA(nm, "detekce healtu sergia") == 0) on = 1; } }
    }
    return on;
}
/* 0.424 (user): mise15-pristav -> mise15-mesto: the load put the truck we left the port in ("nesahat_TruckBpristav") with
   its bed still inside the port gate: it could not move. Whoever sits at its wheel, once per scene in the first 60 s,
   outside a cutscene: the truck 5 m forward (its own heading). */
static void pristav_truck_tick(u32 me, u32 now) {
    static u32 done_sc, since;
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || g_restart_pending) return;
    if (now - g_scene_t > 60000) { done_sc = g_scene_t; g_from_pristav = 0; return; }
    if (cs_playing()) { since = 0; return; }
    u32 car = rdf(me + 0x98);
    if (!car || rdf(me + 0xAC) != 0 || !okp(car, 0x2300) || rdf(car) != 0x00623618u) { since = 0; return; }
    u32 cf = rdf(car + 0x68); if (!okp(cf, 0x160)) return;
    /* 0.425 (user): any car I sit at the wheel of, when the last mission change left mise15-pristav (each side moves the
       car it drives itself; two cars, each its own) */
    if (!g_from_pristav || !posledni_on()) { done_sc = g_scene_t; return; }
    const char *cn = frame_name(cf); if (!cn) return;
    if (!since) { since = now | 1; return; }
    if (now - since < 1000) return;
    done_sc = g_scene_t;
    float *w = (float *)(cf + 0x40), *z = (float *)(cf + 0x30);
    float l = z[0] * z[0] + z[2] * z[2], inv = 1.0f;
    if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
    float tgt[3] = { w[0] + z[0] * inv * 5.0f, w[1] + 0.3f, w[2] + z[2] * inv * 5.0f };
    car_place_at(car, tgt, (float *)(cf + 0x9C));
    g_from_pristav = 0;
    put("PRISTAV: \""); putsafe(cn, 30); put("\" out of the port gate, 5 m forward to "); putf(tgt[0]); put(" "); putf(tgt[2]); put("\r\n");
}
static void mnr_send(int n) { if (g_sock == 0xFFFFFFFFu) return; int pk[3] = { (int)MNR_MAGIC, (int)GetTickCount(), n }; for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)pk, 12, 0, &g_peer, sizeof(g_peer)); }
static void mnr_tick(void) {   /* client, game thread */
    if (g_role != 1 || g_mnr_rx < 0) return;
    int n = g_mnr_rx; g_mnr_rx = -1;
    u32 g = rdf(0x0063788Cu); if (!g) return;
    ((void(THISCALL *)(u32, int))0x0047AE70u)(g, n);
    put("MISSNUM: the host set the mission number "); putn((u32)n); put(": set here too\r\n");
}
/* 0.434 (user): client crash 0x57AF9F (reading [0 + 0x60C]): a human in the in-car state (+0x40C = 9, seat 0) with no car
   (+0x98 = 0): mise08-mesto, "rbcop_001_19", a roadblock cop the client's own police sent (as 0.364's "acivil"). Each
   frame (client): every type-27 human in state 9 without a car is put back on its feet (state 1, no seat). */
static void incar_nocar_sweep(u32 now) {
    { static u32 lf; if (g_incar_fixed != lf) { lf = g_incar_fixed; static u32 nl; if (nl++ < 20) { put("INCAR: the in-car update met a human with no car: put on his feet (total "); putn(lf); put(")\r\n"); } } }
    static u32 last; if (g_role != 1 || now - last < 30) return; last = now;
    static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
    for (u32 i = 0; i < n; i++) {
        u32 h = acts[i]; if (!okp(h, 0x700) || rdf(h + 0x10) != 27 || rdf(h) != 0x00625090u) continue;
        if (rdf(h + 0x40C) != 9 || rdf(h + 0x98)) continue;
        *(u32 *)(h + 0x40C) = 1; *(u32 *)(h + 0xAC) = 0xFFFFFFFFu;
        static u32 nl; if (nl++ < 20) { put("INCAR: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" was in a car with no car: put on its feet\r\n"); }
    }
}
/* 0.436 (user): police measurement, both sides, every 3 s while police is around (within 150 m of me):
   POLSTAT totals (rbcop_ humans: all / visible / in a car / pools by number, police model cars), then per car
   (model poli*, or road_bl_C_*) within 150 m: name, model, visible, position, seats; per rbcop within 150 m:
   name, visible, state, car, position, and on the client whether the host streams it. At most 30 lines a dump. */
static int is_polcar_model(const char *b) { return b && (b[0] == 'p' || b[0] == 'P') && (b[1] == 'o' || b[1] == 'O') && (b[2] == 'l' || b[2] == 'L') && (b[3] == 'i' || b[3] == 'I'); }
static void pol_stat_tick(u32 now) {
    static u32 last; if (now - last < 3000) return; last = now;
    if (g_dark || g_reload_t || !g_scene_t) return;
    float *mp = player_pos(); if (!mp) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    static u32 acts[3072]; u32 n = npc_list(m, acts, 2048);
    {   /* + every car of the game's car list (traffic police cars are not all actors of the mission) */
        u32 cb = rdf(0x0063D2BCu), ce = rdf(0x0063D2C0u);
        if (cb && ce > cb && (ce - cb) / 4 < 4096)
            for (u32 q = cb; q < ce && n < 3072; q += 4) { u32 c = rdf(q); if (!c) continue; u32 k = 0; for (; k < n && acts[k] != c; k++) ; if (k == n) acts[n++] = c; }
    }
    u32 cops = 0, vis = 0, incar = 0, near = 0, pcars = 0, pcnear = 0, pools[8] = {0}; u32 poolid[8] = {0}, npool = 0;
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i]; if (!okp(a, 0x700)) continue;
        u32 t = rdf(a + 0x10), f = rdf(a + 0x68); if (!okp(f, 0x160)) continue;
        const char *nm = frame_name(f); if (!nm || IsBadReadPtr(nm, 8)) continue;
        float *w = (float *)(f + 0x40), dx = w[0] - mp[0], dz = w[2] - mp[2], d2 = dx * dx + dz * dz;
        if (t == 27 && nm[0] == 'r' && nm[1] == 'b' && nm[2] == 'c' && nm[3] == 'o' && nm[4] == 'p' && nm[5] == '_') {
            cops++; if (rdf(f + 0xAC) & 1) vis++; if (rdf(a + 0x40C) == 9) incar++; if (d2 < 150.0f * 150.0f && (rdf(f + 0xAC) & 1)) near++;
            u32 pid = (u32)(nm[6] - '0') * 100 + (u32)(nm[7] - '0') * 10 + (u32)(nm[8] - '0'), k = 0;
            for (; k < npool && poolid[k] != pid; k++) ;
            if (k == npool && npool < 8) { poolid[npool] = pid; pools[npool] = 0; npool++; }
            if (k < 8) pools[k]++;
        } else if (t == 4 && rdf(a) == 0x00623618u && (is_polcar_model(frame_model(f)) || name_rbc(nm))) {
            pcars++; if (d2 < 150.0f * 150.0f) pcnear++;
        }
    }
    if (!near && !pcnear) return;
    put("POLSTAT "); put(g_role == 1 ? "client" : "host"); put(": rbcops "); putn(cops); put(" (visible "); putn(vis); put(", in a car "); putn(incar); put(", visible within 150 m "); putn(near); put(") pools:");
    for (u32 k = 0; k < npool; k++) { put(" #"); putn(poolid[k]); put("x"); putn(pools[k]); }
    put(" | police cars "); putn(pcars); put(" (within 150 m "); putn(pcnear); put(")\r\n");
    u32 lines = 0;
    for (u32 i = 0; i < n && lines < 30; i++) {
        u32 a = acts[i]; if (!okp(a, 0x700)) continue;
        u32 t = rdf(a + 0x10), f = rdf(a + 0x68); if (!okp(f, 0x160)) continue;
        const char *nm = frame_name(f); if (!nm || IsBadReadPtr(nm, 8)) continue;
        float *w = (float *)(f + 0x40), dx = w[0] - mp[0], dz = w[2] - mp[2], d2 = dx * dx + dz * dz;
        if (d2 > 150.0f * 150.0f) continue;
        if (t == 4 && rdf(a) == 0x00623618u && (is_polcar_model(frame_model(f)) || name_rbc(nm))) {
            put("  PCAR \""); putsafe(nm, 24); put("\" "); putsafe(frame_model(f), 20); put(rdf(f + 0xAC) & 1 ? " shown" : " hidden"); put(" at "); putf(w[0]); put(" "); putf(w[2]); put(" seats:");
            u32 b = rdf(a + 0x21CC), e = rdf(a + 0x21D0), ns = b && e > b ? (e - b) / 0xA0 : 0;
            for (u32 q = 0; q < ns && q < 6; q++) { u32 h = rdf(b + q * 0xA0 + 0x10); put(" "); if (h && okp(h, 0x70)) { put("\""); putsafe(frame_name(rdf(h + 0x68)), 16); put("\""); } else put("-"); }
            put("\r\n"); lines++;
        } else if (t == 27 && nm[0] == 'r' && nm[1] == 'b' && nm[2] == 'c' && nm[3] == 'o' && nm[4] == 'p' && nm[5] == '_' && (rdf(f + 0xAC) & 1)) {
            u32 car = rdf(a + 0x98);
            put("  COP \""); putsafe(nm, 16); put("\" st "); putn(rdf(a + 0x40C)); put(" en "); putf(*(float *)(a + 0x644)); put(" car ");
            if (car && okp(car, 0x70)) { put("\""); putsafe(frame_name(rdf(car + 0x68)), 20); put("\" seat "); putn(rdf(a + 0xAC)); } else put("-");
            put(" at "); putf(w[0]); put(" "); putf(w[2]);
            if (g_role == 1) { npc_slot *c = npc_cache_find_actor(a); put(c && c->last_rx && now - c->last_rx < 2000 ? " streamed" : " NOT streamed"); }
            put("\r\n"); lines++;
        }
    }
}
static void zradce_tp_tick(u32 me, u32 now) {
    static u32 done_sc, calm, lm, lchk; static int on;
    if (g_skok_end_t && now - g_skok_end_t > 400) {
        /* 0.405: 0.4 s after the host's jump ended: always to the host's spot (it stands outside the window now),
           0.6 m sideways (across the way the host went out). 0.404 skipped this when within 3 m: through the wall. */
        g_skok_end_t = 0;
        if (!rdf(me + 0x98) && *(float *)(me + 0x644) > 0.0f && g_rx && now - g_tb < 2000) {
            float sx = g_hdir_ok ? -g_hdir[1] : 1.0f, sz = g_hdir_ok ? g_hdir[0] : 0.0f;
            float tgt[3] = { g_rpos[0] + sx * 0.6f, g_rpos[1] + 0.3f, g_rpos[2] + sz * 0.6f };
            tp_me(me, tgt, "ZRADCE: the host is out of the window: to the host");
        } else put("ZRADCE: the host is out of the window, but no tp (in a car / dead / no fresh host position)\r\n");
    }
    if (!g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t || g_restart_pending) return;
    if (now - g_scene_t > 60000) { done_sc = g_scene_t; return; }
    if (now - g_scene_t < 1000) return;   /* 0.404: 2 -> 1 s */
    if (cs_playing()) { calm = 0; return; }
    if (!calm) { calm = now | 1; return; }
    if (now - calm < 1000) return;   /* 0.404: 2 -> 1 s */
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) { u32 fr = rdf(acts[i] + 0x68); if (rdf(acts[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 12) && lstrcmpiA(nm, "po vniknuti") == 0) on = 1; } }
    }
    if (!on) { done_sc = g_scene_t; return; }
    if (!g_rx || now - g_tb > 2000) return;                     /* no fresh host position yet */
    if (rdf(me + 0x98) || *(float *)(me + 0x644) <= 0.0f) return;   /* in a car / dead */
    u32 mf = rdf(me + 0x68); if (!okp(mf, 0x50)) return;
    float *mw = (float *)(mf + 0x40), dx = mw[0] - g_rpos[0], dz = mw[2] - g_rpos[2];
    done_sc = g_scene_t;
    if (dx * dx + dz * dz < 5.0f * 5.0f) { put("ZRADCE: already by the host\r\n"); return; }
    float tgt[3] = { g_rpos[0] + 1.0f, g_rpos[1] + 0.3f, g_rpos[2] };
    tp_me(me, tgt, "ZRADCE: the client started outside: to the host's start position");
}
static void restaurace_car_tick(u32 me, u32 now) {
    /* 0.401 (user): no copy in mise13-restaurace any more (it showed in the arrival cutscene). The copy is made after the
       fight, in the city scene that follows (mise13-mesto2: script "load mise mise13-zradce", car "cad_phaeton"), on the
       LEFT side of the host's car (the right side is a wall). A car carried into the restaurant is still moved out of it,
       to the left side of "cad_phaeton2". */
    static u32 done_sc;
    if (g_role < 0 || !g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t) return;
    if (now - g_scene_t > 120000) { done_sc = g_scene_t; return; }
    if (now - g_scene_t < 2000) return;
    { static u32 calm; if (cs_playing()) { calm = 0; return; } if (!calm) { calm = now | 1; return; } if (now - calm < 2000) return; }
    static u32 lchk; if (now - lchk < 500) return; lchk = now;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    u32 acts[512], n = npc_list(m, acts, 512), ph = 0, ph1 = 0, cc = 0;
    for (u32 i = 0; i < n; i++) {
        u32 c = acts[i]; if (!okp(c, 0x2300) || rdf(c) != 0x00623618u || rdf(c + 0x10) != 4) continue;
        const char *cn = frame_name(rdf(c + 0x68)); if (!cn) continue;
        if (!ph && lstrcmpiA(cn, "cad_phaeton2") == 0) ph = c;
        else if (!ph1 && lstrcmpiA(cn, "cad_phaeton") == 0) ph1 = c;
        else if (!cc && lstrcmpiA(cn, "coop_car") == 0) cc = c;
    }
    int city = 0;
    if (!ph && ph1) {
        static u32 acts2[2048]; u32 n2 = npc_list_game(0, acts2, 2048);
        for (u32 i = 0; i < n2 && !city; i++) { u32 fr = rdf(acts2[i] + 0x68); if (rdf(acts2[i] + 0x10) == 5 && okp(fr, 0x104)) { const char *nm = frame_name(fr); if (nm && !IsBadReadPtr(nm, 24) && lstrcmpiA(nm, "load mise mise13-zradce") == 0) city = 1; } }
        if (city) ph = ph1;
    }
    if (!ph) { done_sc = g_scene_t; return; }   /* not one of those scenes */
    if (!city && !cc) { done_sc = g_scene_t; return; }   /* restaurant, no carried car: nothing to do */
    if (!cc && g_role == 0) return;             /* host: its mirror comes with the client's car stream */
    u32 pf = rdf(ph + 0x68);
    float *pw = (float *)(pf + 0x40), *px = (float *)(pf + 0x10);
    float l = px[0] * px[0] + px[2] * px[2], inv = 1.0f;
    if (l > 0.0001f) { float r = 1.0f; for (int k = 0; k < 12; k++) r = r * (1.5f - 0.5f * l * r * r); inv = r; }
    float tgt[3] = { pw[0] - px[0] * inv * 3.5f, pw[1] + 0.3f, pw[2] - px[2] * inv * 3.5f };   /* left side */
    if (!cc) {
        done_sc = g_scene_t;
        u32 nc = cc_build(ph, tgt, (float *)(pf + 0x9C), 0);
        if (nc) { g_cc_car = nc; put("RESTCAR: city after the restaurant: a copy of \"cad_phaeton\" made on its left\r\n"); }
        else put("RESTCAR: build failed\r\n");
        return;
    }
    u32 cf = rdf(cc + 0x68); float *cw = (float *)(cf + 0x40), dx = cw[0] - pw[0], dz = cw[2] - pw[2];
    done_sc = g_scene_t;
    if (city) return;                           /* a car of mine already here: leave it */
    if (dx * dx + dz * dz < 8.0f * 8.0f) return;
    if (g_role == 1 && me && rdf(me + 0x98) == cc) { ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf); put("RESTCAR: out of my car (inside the restaurant)\r\n"); }
    { u32 b2 = rdf(cc + 0x21CC), e2 = rdf(cc + 0x21D0), ns = b2 && e2 > b2 ? (e2 - b2) / 0xA0 : 0;
      for (u32 k = 0; k < ns && k < 8; k++) if (rdf(b2 + k * 0xA0 + 0x10)) { done_sc = 0; put("RESTCAR: someone still sits in it, later\r\n"); return; } }
    car_place_at(cc, tgt, (float *)(pf + 0x9C));
    put("RESTCAR: the client's car moved out of the restaurant, left of \"cad_phaeton2\" at "); putf(tgt[0]); put(" "); putf(tgt[1]); put(" "); putf(tgt[2]); put("\r\n");
}
/* 0.399 (user): a mission change where the host goes on foot (the next scene starts on foot) and the client drove a car:
   the client's game carried it in and put the client at its wheel somewhere (mise13: up in the air). Client, 3 s into
   the new scene: out of the car, the car 6 m behind the host (his last heading, else +x) on the host's height + 0.5, and
   me 1.5 m beside the host on foot: as on the host. The car stays there for later. */
static void carry_onfoot_tick(u32 me, u32 now) {
    static u32 done_sc;
    if (g_role != 1 || !g_scene_t || done_sc == g_scene_t || g_dark || g_reload_t) return;
    if (!g_carry_mark_t || (int)(g_scene_t - g_carry_mark_t) < 0 || now - g_carry_mark_t > 120000) return;
    if (g_carry_my != 2 || g_carry_peer != 0) { done_sc = g_scene_t; return; }
    if (now - g_scene_t < 3000) return;   /* the host's stream from the new scene first */
    if (now - g_scene_t > 25000) { done_sc = g_scene_t; return; }
    u32 car = rdf(me + 0x98);
    if (!g_rx || now - g_tb > 3000) return;   /* the host's place is needed */
    if (!car || rdf(me + 0x40C) != 9 || !okp(car, 0x2300)) {
        /* 0.400: the load had put ME on foot by the host already (mise13-zradce: in the flat), but the carried car went to
           the street with the camera on it (HUD in car mode, the car's frame and actor apart): the car parked behind the
           host, the camera back on me */
        done_sc = g_scene_t; g_reseat_t = 0;
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, cc = 0;
        if (m && g_keep_cname[0]) { u32 acts[512], n = npc_list(m, acts, 512);
            for (u32 i = 0; i < n && !cc; i++) { u32 c = acts[i]; if (okp(c, 0x2300) && rdf(c) == 0x00623618u && rdf(c + 0x10) == 4) { const char *cn = frame_name(rdf(c + 0x68)); if (cn && lstrcmpiA(cn, g_keep_cname) == 0) cc = c; } } }
        float bx = g_hdir_ok ? -g_hdir[0] : 1.0f, bz = g_hdir_ok ? -g_hdir[1] : 0.0f;
        if (cc) { float ct[3] = { g_rpos[0] + bx * 6.0f, g_rpos[1] + 0.5f, g_rpos[2] + bz * 6.0f }; car_place_at(cc, ct, 0); put("CARRYFOOT: my carried car \""); putsafe(g_keep_cname, 24); put("\" parked behind the host\r\n"); }
        if (m) { ((void(THISCALL *)(u32, u32))0x005F3FD0u)(m + 0x4C, 0); ((void(THISCALL *)(u32))0x005B5D40u)(m); }
        put("CARRYFOOT: on foot already: camera back on me\r\n");
        return;
    }
    done_sc = g_scene_t; g_reseat_t = 0;
    u32 cf = rdf(car + 0x68);
    ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
    float bx = g_hdir_ok ? -g_hdir[0] : 1.0f, bz = g_hdir_ok ? -g_hdir[1] : 0.0f;
    float ct[3] = { g_rpos[0] + bx * 6.0f, g_rpos[1] + 0.5f, g_rpos[2] + bz * 6.0f };
    if (!rdf(me + 0x98)) car_place_at(car, ct, 0);
    float mt[3] = { g_rpos[0] - bz * 1.5f, g_rpos[1] + 0.2f, g_rpos[2] + bx * 1.5f };
    tp_me(me, mt, "CARRYFOOT: the host starts on foot: me out of my car, beside him");
    { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (m) { ((void(THISCALL *)(u32, u32))0x005F3FD0u)(m + 0x4C, 0); ((void(THISCALL *)(u32))0x005B5D40u)(m); } }   /* 0.400: camera on me */
    put("CARRYFOOT: my car parked 6 m behind the host at "); putf(ct[0]); put(" "); putf(ct[1]); put(" "); putf(ct[2]); put(rdf(me + 0x98) ? " (still IN it)\r\n" : "\r\n");
}
/* ---- 0.338: seat plan (user's design) ----
   Most missions start in the bar's garage and one player drives out into the loading. At that CHANGE_MISSION the host
   notes who drives (carry_freeze: host / client / nobody), keeps it (and in savecoop\coopseat.txt) and sends it to the
   client (every 2 s). After the new scene's load and after every Retry of it (menu or F3: both are a new scene here),
   2.5 - 20 s in, if both players sit in a car, each side puts its own player where the plan says, once: the planned
   driver to seat 0 (a stale or co-op stand-in occupant there is cleared, a real NPC is left), the other out of seat 0 to
   a free seat. Saves that start in a car without a garage exit (the host drives) are left alone: no plan then. */
typedef struct { u32 magic; int driver; u32 pad[2]; } pkt_spl;   /* 0.359: 16 bytes (8 were dropped as too short: the plan never reached the client) */
static void spl_recv(void *buf, int len) {
    if (g_role != 1 || len != (int)sizeof(pkt_spl)) return;
    int d = ((pkt_spl *)buf)->driver;
    if (d < -1 || d > 1) return;
    if (d != g_spl_driver) { g_spl_driver = d; put("SEATPLAN: the host's plan: "); put(d == 0 ? "the host drives" : d == 1 ? "I (the client) drive" : "none"); put("\r\n"); }
}
static int spl_standin(u32 occ, u32 me) {   /* an occupant that is not a real person here */
    if (!occ || occ == me) return 0;
    if (occ == g_proxy || occ == g_puppet) return 1;
    if (!okp(occ, 0x700)) return 1;
    u32 f = rdf(occ + 0x68); const char *nm = okp(f, 0x110) ? frame_name(f) : 0;
    if (nm && lstrcmpiA(nm, "coop_puppet") == 0) return 1;
    return 0;
}
static u32 g_spl_st_seen, g_spl_st_in;   /* 0.371 */
static void spl_tick(u32 me, u32 now) {
    static u32 sent_t, done_scene, done_ep, loaded;
    if (g_role == 0 && !loaded) {   /* the plan of a co-op game continued from the menu */
        loaded = 1;
        static u8 b[4]; u32 n = sv_read_file("savecoop\\coopseat.txt", b, 4);
        if (n != 0xFFFFFFFFu && n >= 1 && (b[0] == '0' || b[0] == '1')) { g_spl_driver = b[0] - '0'; put("SEATPLAN: plan from the file: "); put(g_spl_driver ? "the client drives" : "the host drives"); put("\r\n"); }
    }
    if (g_role == 0 && g_sock != 0xFFFFFFFFu && now - sent_t > 2000) { sent_t = now; pkt_spl pk = { SPL_MAGIC, g_spl_driver, {0, 0} }; sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer)); }
    u32 ep = g_role == 0 ? g_epoch : g_host_epoch;
    if (g_scene_t) {   /* 0.371: was I in a car in the scene's first 3 s (seated by the load)? Getting in by hand took 5.5 s here */
        static u32 st_scene, st_ep;
        if (st_scene != g_scene_t || st_ep != ep) { st_scene = g_scene_t; st_ep = ep; g_spl_st_seen = 0; g_spl_st_in = 0; }
        if ((int)(now - g_scene_t) < 1500) { g_spl_st_seen = 1; if (rdf(me + 0x98) && rdf(me + 0x40C) == 9) g_spl_st_in = 1; }
    }
    if (g_spl_driver < 0 || !g_scene_t) return;
    if (done_scene == g_scene_t && done_ep == ep) return;
    int age = (int)(now - g_scene_t);
    /* 0.371: the plan is for seats the load itself gave (the scene began with me in a car). Lucas 2 from the menu: the
       save began on foot, the host got in at the wheel itself, the client beside it; the old plan ("the client drives",
       from the last mission change) moved the host off the wheel and the client onto it, the client's ride rule then
       moved it to the back (both at the wheel there): nobody drove. */
    { if (age >= 1750 && (!g_spl_st_seen || !g_spl_st_in)) {   /* 0.510 (user): 3.5 s -> 1.75 s (seated window 3 s -> 1.5 s) */
          done_scene = g_scene_t; done_ep = ep;
          put("SEATPLAN: the scene began with me on foot: seats left to the players\r\n");
          return;
      } }
    if (age < 1750) return;
    if (age > 20000) { done_scene = g_scene_t; done_ep = ep; return; }
    if (cs_playing() || g_dark || g_reload_t || g_restart_pending) return;
    u32 car = rdf(me + 0x98);
    if (!car || !okp(car, 0x2300) || rdf(car) != 0x00623618u || rdf(car + 0x10) != 4 || rdf(me + 0x40C) != 9) return;
    if (!(g_peer_mode_t && (int)(now - g_peer_mode_t) < 3000 && g_peer_mode != 0)) return;   /* the other player in a car too */
    done_scene = g_scene_t; done_ep = ep;
    {   /* the same car: not the client's own co-op car, and a driving peer names this car */
        const char *mn = frame_name(rdf(car + 0x68));
        if (car == g_cc_car || (mn && (mn[0] | 0x20) == 'c' && (mn[1] | 0x20) == 'o' && (mn[2] | 0x20) == 'o' && (mn[3] | 0x20) == 'p')) { put("SEATPLAN: I sit in a co-op car of my own: left\r\n"); return; }
        if (g_peer_mode == 2 && g_peer_cname[0] && mn && lstrcmpiA(mn, g_peer_cname) != 0) { put("SEATPLAN: the other player drives another car: left\r\n"); return; }
    }
    u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
    if (n < 2 || n > 8 || !okp(b, n * 0xA0)) return;
    u32 seat = rdf(me + 0xAC); int want = g_spl_driver == (g_role == 0 ? 0 : 1);
    const char *cn = frame_name(rdf(car + 0x68));
    if (want && seat != 0) {
        u32 occ = rdf(b + 0x10);
        if (occ && !spl_standin(occ, me) && okp(occ, 0x100) && rdf(occ + 0x98) == car) { put("SEATPLAN: I should drive \""); putsafe(cn, 24); put("\" but someone real sits at the wheel: left\r\n"); return; }
        if (occ) ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, 0, 0);
        ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, seat, 0);
        ((void(THISCALL *)(u32, u32, u32))0x0057E020u)(me, car, 0);
        put("SEATPLAN: moved to the wheel of \""); putsafe(cn, 24); put("\" from seat "); putn(seat); put(rdf(me + 0x98) == car && rdf(me + 0xAC) == 0 ? " (ok)\r\n" : " (FAILED)\r\n");
    } else if (!want && seat == 0) {
        u32 k = 1; for (; k < n; k++) { u32 o = rdf(b + k * 0xA0 + 0x10); if (!o || spl_standin(o, me)) break; }
        if (k >= n) { put("SEATPLAN: the other player should drive but no free seat here: left\r\n"); return; }
        if (rdf(b + k * 0xA0 + 0x10)) ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, k, 0);
        ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, 0, 0);
        ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, me, k, 0);
        *(u32 *)(me + 0xAC) = k;
        put("SEATPLAN: the other player drives \""); putsafe(cn, 24); put("\": moved from the wheel to seat "); putn(k); put("\r\n");
    } else { put("SEATPLAN: seats already as planned in \""); putsafe(cn, 24); put("\"\r\n"); }
}
static void car_tick(u32 mission, u32 me) {
    static u32 last, seq, lastcar, lastmode, lastm, laste;
    u32 now = GetTickCount();
    if (g_sock == 0xFFFFFFFFu) return;
    if (g_cm_hold_t) {   /* 0.252 */
        /* 0.254: Molotov Party: the host ran CHANGE_MISSION three times (the chain of loads), the last one after the new
           scene was already seen, so its streams stayed off for 60 s into the mission, and the 60 s release dropped every
           car again - with it the client's car copy the host had just built (g_cc_car): the players saw no cars of each
           other. Now: a new mission epoch also ends the pause, and no release drops the cars (the scene / epoch change
           has done that already). */
        u32 ep = g_role == 0 ? g_epoch : g_host_epoch;
        if (ep != g_cm_hold_ep) { g_cm_hold_t = 0; put("CAR: new mission epoch after CHANGE_MISSION, car streams on again\r\n"); }
        else if (now - g_cm_hold_t < 30000) return;
        else { g_cm_hold_t = 0; put("CAR: 30 s after CHANGE_MISSION, car streams on again\r\n"); }
    }
    {   /* a retry/reload rebuilds the cars (pointers may be reused): forget every remote car (0.66 kept writing into them) */
        u32 ep = g_role == 0 ? g_epoch : g_host_epoch;
        if (mission != lastm || ep != laste || g_reload_t) {
            if (lastm) put("CAR: mission/epoch changed, remote cars forgotten\r\n");
            lastm = mission; laste = ep;
            for (int i = 0; i < 4; i++) { g_rc[i].actor = 0; g_rc[i].last_rx = 0; }
            g_pup_car = 0; g_send_car = 0; lastcar = 0; lastmode = 0;
            if (g_reload_t) { lastm = 0; return; }
        }
    }
    u32 car = rdf(me + 0x98);
    if (car && rdf(car + 0x10) != 4) car = 0;
    if (g_role == 1 && car && race_listed(car)) {
        /* 0.317: the client never races: a load (Retry) puts it at the wheel of the race car "racing_car6", the host's car;
           its car stream made the host follow its own car (after F3 the host's car hardly moved). No stream from it, and
           out of it at once (the ONESEAT exit) */
        static u32 last_out;
        if (rdf(me + 0x40C) == 9 && !cs_playing() && !g_dark && !g_reload_t && now - last_out > 1500) {
            u32 cf = rdf(car + 0x68);
            if (okp(cf, 0x130)) {
                last_out = now;
                float *cw = (float *)(cf + 0x10);
                float tgt[3] = { cw[12] - cw[0] * 2.5f, cw[13] + 0.3f, cw[14] - cw[2] * 2.5f };
                ((void(THISCALL *)(u32, u32))0x0057E500u)(me, cf);
                int out = rdf(me + 0x98) == 0;
                put("RACECAR: the load put me in \""); putsafe(frame_name(cf), 24); put("\" (the host's race car): put out"); put(out ? " (ok)\r\n" : " (FAILED)\r\n");
                if (out) tp_me(me, tgt, "RACECAR");
            }
        }
        car = 0;
    }
    car_snap_tick(mission, me, car);
    world_census(mission);
    if (g_ped_dump) peds_dump(mission, now);
    ped_tick(mission, now);
    ped_state_log(mission, now);
    drv_tick(now);
    trf_tick(mission, now);
    /* who drives: the one who was in first. The peer is already streaming this car -> I ride along (no car stream from me,
       my game's Update for it stays off, the car follows the peer). Both at once: the host keeps it, the client rides. */
    /* 0.78: who drives = who has been in the car longer (the peer reports its time in every packet, riding or not);
       within 300 ms the host. 0.77 decided by "is the peer's stream fresh", which raced when both got in close together
       (the host in the driver's seat could end up riding: "two in, the car does not move"). */
    static u32 in_car, in_since;
    if (car != in_car || (g_scene_t && (int)(in_since - g_scene_t) < 0)) { in_car = car; in_since = now; }   /* 0.178: also after a reload (same car pointer again) */
    u32 my_in = car ? now - in_since : 0;
    int ride = 0, br = 0;
    if (car && g_peer_car == car && now - g_peer_car_t < 600) { br = 1;
        /* 0.84: seats first — a peer in a passenger seat never drives; only when both claim seat 0 the time decides
           (0.83: a host passenger who got in first "drove", so the client at the wheel was made to ride and even moved
           out of seat 0: both on the same seat, getting out by odd doors, the car not moving) */
        u32 pin = g_peer_incar + (now - g_peer_car_t), myseat = rdf(me + 0xAC);
        if (g_peer_seat != 0) ride = myseat != 0;
        else if (myseat != 0) ride = 1;
        /* 0.175: both at the wheel because the mission put us there (I got in within 15 s of my scene start): the host
           drives. 0.174: the client loaded faster, "longer in the car" made the host ride */
        else if (g_scene_t && in_since - g_scene_t < 15000) { ride = g_role == 1; br = 2; }
        /* 0.181: both got in within 20 s of each other (mission start, Retry: the cutscene before the car can be long, so
           "15 s after the scene start" missed it and the faster loader drove) -> the host drives */
        else if ((pin > my_in ? pin - my_in : my_in - pin) < 20000) { ride = g_role == 1; br = 3; }
        else { ride = pin > my_in + 300 ? 1 : (my_in > pin + 300 ? 0 : g_role == 1); br = 4; }
    } else if (car && rc_fresh(car, now) && g_send_car != car) {
        /* 0.181: the host just got in and the peer's car report has not named this car yet: wait 3 s before giving the
           wheel away (else the first tick seated the host in the back for good) */
        if (g_role == 0 && rdf(me + 0xAC) == 0 && my_in < 3000) { ride = 0; br = 5; } else { ride = 1; br = 6; }
    }
    /* 0.81: a passenger (seat != 0) never takes over the car's stream, even when the driver gets out: the car is just parked
       on both sides then (0.80: the passenger "drove" from the back and sent door 0 as occupied -> hijack an empty seat) */
    if (car && rdf(me + 0xAC) != 0) ride = 1;
    {   /* 0.181 diagnostic: why I drive / ride, on each change */
        static u32 lc, lr, lb;
        if (car && (car != lc || (u32)ride != lr || (u32)br != lb)) {
            lc = car; lr = (u32)ride; lb = (u32)br;
            put("RIDEDEC ride="); putn((u32)ride); put(" br="); putn((u32)br); put(" myseat="); putn(rdf(me + 0xAC));
            put(" peerseat="); putn(g_peer_seat); put(" my_in="); putn(my_in); put(" peer_in="); putn(g_peer_car == car ? g_peer_incar + (now - g_peer_car_t) : 0);
            put(" since_scene="); putn(g_scene_t ? in_since - g_scene_t : 0); put(" peercar="); put(g_peer_car == car ? "same" : "other"); put("\r\n");
        }
    }
    if (!car) g_send_car = 0;
    else if (ride) g_send_car = 0;
    else g_send_car = car;
    {   /* the same stale scan on the driver's side, for comparison (what legitimately keeps the start position) */
        static u32 mc, done; static float mp[3];
        if (car != mc) { mc = car; done = 0; if (car && rdf(car + 0x68)) for (int k = 0; k < 3; k++) mp[k] = ((float *)(rdf(car + 0x68) + 0x40))[k]; }
        if (car && !ride && !done && rdf(car + 0x68)) {
            float *w = (float *)(rdf(car + 0x68) + 0x40), dx = w[0] - mp[0], dz = w[2] - mp[2];
            if (dx * dx + dz * dz > 36.0f) { done = 1; put("(driver side) "); stale_scan(car, mp); }
        }
    }
    /* riding: the game slid me into the empty seat 0 (it does not know the peer is at the wheel). Move me to a free seat:
       empty seat 0, seat me in seat k (0x41D810(car, human, seat, 0)), human+0xAC = k. Else my game thinks I drive:
       my keys fight the driver, and I can only get out once the driver stops the engine. */
    {
        static u32 reseated_car;
        if (!car) reseated_car = 0;
        /* 0.256: not while my own car is about to be built for this car (the script seated me at its wheel: CC moves me into
           coop_car within a second). Molotov Party start: I was first slid into seat 3 of the host's "auto" (Sam's side);
           the host showed my stand-in climbing out of its car into my car and vanishing. */
        int cc_pending = g_role == 1 && g_cc_req_t && g_cc_src == car && !g_cc_done_src && now - g_cc_req_t < 15000;
        if (g_passenger && car && ride && car != reseated_car && rdf(me + 0xAC) == 0 && !cc_pending) {
            u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
            if (n > 1 && rdf(b + 0x10) == me) {
                /* 0.172: rear right (3) first, then rear left, then the front passenger seat (taxi mission start);
                   0.347: mise08-mesto: the front passenger seat (1) first */
                int front = cc_ride_mission() == 2;
                for (u32 kk = n - 1; kk >= 1; kk--) { u32 k = front ? (kk == n - 1 ? 1 : kk + 1) : kk; if (!(*(u8 *)(b + k * 0xA0 + 0xC) && !rdf(b + k * 0xA0 + 0x10))) continue;
                    ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, 0, 0, 0);
                    ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, me, k, 0);
                    *(u32 *)(me + 0xAC) = k;
                    put("CAR: riding, moved from seat 0 to seat "); putn(k); put("\r\n");
                    break;
                }
                reseated_car = car;
            }
        }
    }
    /* host: the client rides in a car I drive -> seat its stand-in (proxy) in the client's seat, so my game counts it as a
       passenger (not a body in the way, not a free seat) */
    {
        static u32 pcar, pseat;
        /* 0.84 test: off. The host's car locks the moment the client is fully seated (it can still be driven if it was
           already moving) — the proxy seating (0x41D810 + state 9) happens exactly then. */
        u32 want = (0 && g_role == 0 && g_passenger && g_proxy && car && car == g_send_car && g_pup_car == car && now - g_pup_car_t < 600 && g_pup_ride) ? car : 0;
        if (pcar && (want != pcar || g_pup_seat != pseat)) {
            u32 b = rdf(pcar + 0x21CC);
            if (b && !IsBadReadPtr((void *)pcar, 0x2300) && rdf(b + pseat * 0xA0 + 0x10) == g_proxy) ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(pcar, 0, pseat, 0);
            if (g_proxy) { *(u32 *)(g_proxy + 0x40C) = g_pxs_state; *(u32 *)(g_proxy + 0x98) = g_pxs_car; *(u32 *)(g_proxy + 0xAC) = g_pxs_seat; }
            put("CAR: proxy off seat "); putn(pseat); put("\r\n");
            pcar = 0;
        }
        if (want && !pcar && g_pup_seat > 0) {
            u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
            if (g_pup_seat < n && *(u8 *)(b + g_pup_seat * 0xA0 + 0xC) && !rdf(b + g_pup_seat * 0xA0 + 0x10)) {
                ((void(THISCALL *)(u32, u32, u32, u32))0x0041D810u)(car, g_proxy, g_pup_seat, 0);
                pcar = car; pseat = g_pup_seat;
                /* 0.81 RIDERDIFF: with the client aboard the host's car spins its wheels in place (+0x2214.. set) — the proxy's
                   body sits inside the car. Make it a real occupant: state 9 (in a car, as the passenger's own Tommy
                   shows), +0x98 = the car, +0xAC = the seat; restored when it gets out. */
                g_pxs_state = rdf(g_proxy + 0x40C); g_pxs_car = rdf(g_proxy + 0x98); g_pxs_seat = rdf(g_proxy + 0xAC);
                *(u32 *)(g_proxy + 0x40C) = 9; *(u32 *)(g_proxy + 0x98) = car; *(u32 *)(g_proxy + 0xAC) = pseat;
                put("CAR: proxy seated in seat "); putn(pseat); put("\r\n");
            }
        }
    }
    {   /* driver side: what changes in my car when the peer gets in as a passenger? (0.80: host cannot drive then) */
        static u8 snap[0x2300]; static u32 snap_car, snap_t, rider_t, done_car;
        int rider = car && !ride && g_pup_car == car && g_pup_ride && now - g_pup_car_t < 600;
        if (car && !ride && !rider && now - snap_t > 500 && !IsBadReadPtr((void *)car, 0x2300)) {
            for (u32 k = 0; k < 0x2300; k++) snap[k] = ((u8 *)car)[k];
            snap_car = car; snap_t = now; rider_t = 0;
        }
        if (rider && !rider_t) rider_t = now;
        if (rider && rider_t && now - rider_t > 2500 && snap_car == car && done_car != car) {
            done_car = car; u32 lines = 0;
            put("RIDERDIFF (my car, before the passenger vs 2.5 s after)\r\n");
            for (u32 k = 0; k < 0x2300 / 4 && lines < 150; k++) {
                u32 a = ((u32 *)snap)[k], b = ((u32 *)car)[k];
                if (a == b) continue;
                if (k * 4 >= 0x70 && k * 4 < 0x70 + 0x1F00) {
                    float fa = *(float *)&a, fb = *(float *)&b;
                    if ((a & 0x7F800000u) && (b & 0x7F800000u) && fa > -1e6f && fa < 1e6f && fb > -1e6f && fb < 1e6f) continue;
                }
                lines++; put("  +"); putx(k * 4); put(" "); putx(a); put(" -> "); putx(b); put("\r\n");
            }
            u32 b0 = rdf(car + 0x21CC), e0 = rdf(car + 0x21D0), db = rdf(car + 0xD14), de = rdf(car + 0xD18);
            put("  seats:"); for (u32 k = 0; b0 && k < (e0 - b0) / 0xA0 && k < 6; k++) { put(" "); putx(rdf(b0 + k * 0xA0 + 0x10)); }
            put(" doors:"); for (u32 k = 0; db && k < (de - db) / 0x24 && k < 6; k++) { put(" "); putf(*(float *)(db + k * 0x24 + 0x18)); }
            put("\r\n");
        }
    }
    if (car && ride) {   /* passenger diagnostics, once a second */
        static u32 dl;
        if (now - dl > 1000) {
            dl = now;
            u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), db = rdf(car + 0xD14), de = rdf(car + 0xD18);
            put("RIDE: seat="); putn(rdf(me + 0xAC)); put(" st="); putn(rdf(me + 0x40C)); put(" occ:");
            for (u32 k = 0; b && k < (e - b) / 0xA0 && k < 6; k++) { put(" "); putx(rdf(b + k * 0xA0 + 0x10)); }
            put(" doors:");
            for (u32 k = 0; db && k < (de - db) / 0x24 && k < 6; k++) { put(" "); putf(*(float *)(db + k * 0x24 + 0x18)); }
            int fi = -1; for (int k = 0; k < 4; k++) if (g_rc[k].actor == car) fi = k;
            put(" rx="); putn(fi >= 0 ? now - g_rc[fi].last_rx : 99999); put(" st_rx="); putn(fi >= 0 ? now - g_rc[fi].st_rx : 99999);
            put("\r\n");
        }
    }
    if (car && (u32)(ride + 1) != lastmode) { lastmode = (u32)(ride + 1); put(ride ? "CAR: riding with the peer\r\n" : "CAR: I drive\r\n"); }
    if (!car) lastmode = 0;
    if (car && now - last >= 33) {
        last = now;
        u32 f = rdf(car + 0x68), tf = rdf(me + 0x68);
        if (f) {
            pkt_car c; c.magic = CAR_MAGIC; c.seq = ++seq; c.epoch = g_role == 0 ? g_epoch : g_host_epoch; c.hash = car_hash(car);
            for (int k = 0; k < 3; k++) c.pos[k] = ((float *)(f + 0x40))[k];
            for (int k = 0; k < 4; k++) c.rot[k] = ((float *)(f + 0x9C))[k];
            c.t = now; c.flags = ride ? 1 : 0; c.cflags = rdf(car + 0x18C); c.incar = my_in; c.seat = rdf(me + 0xAC);
            for (int k = 0; k < 8; k++) c.use[k] = rdf(car + k_use_off[k]);
            c.loc[0] = c.loc[1] = c.loc[2] = 0;
            if (tf) {   /* my Tommy relative to the car, in the car's own axes (world matrix rows at +0x10/+0x20/+0x30) */
                float *cw = (float *)(f + 0x10), *tw = (float *)(tf + 0x40), d[3];
                for (int k = 0; k < 3; k++) d[k] = tw[k] - cw[12 + k];
                for (int r = 0; r < 3; r++) {
                    float *ax = cw + r * 4, l2 = ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2];
                    c.loc[r] = l2 > 0.0001f ? (d[0] * ax[0] + d[1] * ax[1] + d[2] * ax[2]) / l2 : 0;
                }
            }
            sendto(g_sock, &c, sizeof(c), 0, &g_peer, sizeof(g_peer));
            if (!ride && now - g_st_last >= 33) { g_st_last = now; car_state_send(car, c.hash, c.epoch); }
            g_st_car = car; g_st_hash = c.hash; g_st_out = 0;
            if (car != lastcar) { lastcar = car; put("CAR: in \""); putsafe(frame_name(f), 30); put("\"\r\n"); }
            g_car_tx++;
        }
    } else if (!car) lastcar = 0;
    /* 0.73: after I get out, the car's state keeps going for 2.5 s: the peer's copy gets the empty seat and closed doors
       (0.72 stopped with me still at the wheel: the peer's copy kept a "driver" and offered to drag him out) */
    if (!car && g_st_car) {
        if (!g_st_out) g_st_out = now;
        if (now - g_st_out > 2500 || IsBadReadPtr((void *)g_st_car, 0x2300)) g_st_car = 0;
        else if (now - g_st_last >= 33) { g_st_last = now; car_state_send(g_st_car, g_st_hash, g_role == 0 ? g_epoch : g_host_epoch); }
    }
    /* apply: cars the peer drives, interpolated toward the newest sample (also the one I ride in); the Update hook does
       it too, around the game's own Update */
    for (int i = 0; i < 4; i++) {
        if (!g_rc[i].actor || now - g_rc[i].last_rx > 600) continue;
        if (g_rc[i].actor == g_send_car) continue;   /* I drive it: mine */
        if (g_rc[i].st_rx && now - g_rc[i].st_rx < 400) continue;   /* full state: loaded below */
        rc_apply(i, now);
        if (!g_rc[i].scanned) {
            float *w = (float *)(rdf(g_rc[i].actor + 0x68) + 0x40), dx = w[0] - g_rc[i].park[0], dz = w[2] - g_rc[i].park[2];
            if (dx * dx + dz * dz > 36.0f) { g_rc[i].scanned = 1; stale_scan(g_rc[i].actor, g_rc[i].park); }
        }
    }
    for (int i = 0; i < 4; i++) {   /* full state: load the newest; the game's Update moves the car in between */
        /* 0.413 (user): a state the peer sent long ago (mise15-mesto: the client sat at the wheel for a moment after the
           save load, at the garage; the host then drove 450 m; when it got out, that state put the car back at the
           garage, and the parked-car sync took the client's copy there too): dropped while I drive the car, and only a
           state younger than 1 s is loaded */
        if (g_rc[i].actor && g_rc[i].st_new && g_rc[i].actor == g_send_car) { g_rc[i].st_new = 0; static u32 nl; if (nl++ < 10) put("CARS: the peer's old state of the car I drive dropped\r\n"); }
        if (g_rc[i].actor && g_rc[i].st_new && g_rc[i].actor != g_send_car && GetTickCount() - g_rc[i].st_rx > 1000) { g_rc[i].st_new = 0; static u32 nl2; if (nl2++ < 10) { put("CARS: the peer's state of \""); putsafe(frame_name(rdf(g_rc[i].actor + 0x68)), 24); put("\" is "); putn(GetTickCount() - g_rc[i].st_rx); put(" ms old: not loaded\r\n"); } }
        if (g_rc[i].actor && g_rc[i].st_new && g_rc[i].actor != g_send_car) { g_rc[i].st_new = 0; car_state_load(i); }
    }
    for (int i = 0; i < 4; i++) {   /* the peer got out (stream stopped): put the car's simulation where the frame is and
                                       re-register its doors, once, as ACTOR_SETPOS (op 0x6D) does */
        if (g_rc[i].actor && g_rc[i].last_rx && now - g_rc[i].last_rx > 600 && !g_rc[i].final && (!g_rc[i].st_rx || now - g_rc[i].st_rx > 400)) {
            g_rc[i].final = 1;
            {   /* the lock / must-steal state (car+0x18C bits 0x08, 0x02, 0x100000, set by CAR_MUSTSTEAL): take the driver's, so
                   a car the peer already broke into is open here too */
                /* logs of 0.59: the car the player broke into has bit 0x1000 (0x0FF08808 untouched, 0x0FF09808 after),
                   0x10000000 = someone at the wheel */
                u32 *cf = (u32 *)(g_rc[i].actor + 0x18C), was = *cf;
                (void)cf;   /* 0.60 ORed in bit 0x1000: not the lock (still had to pick it), and the car became unenterable */
                /* 0.63 copied the driver's "used" fields here (+0x1C, +0x5F, sim flags...): the picklock stayed and the
                   car would not drive. The lock is car+0x20F6 (0x594C94: the player's "get in" goes to the picklock
                   0x5955F0 while it is non-zero); see car_unlock(). */
                car_unlock(g_rc[i].actor);
                put("CAR: flags mine="); putx(was); put(" peer="); putx(g_rc[i].cflags); put(" now="); putx(*cf); put("\r\n");
            }
            /* 0x422EE0 added the door points again on every call (piled up after a few hand-backs, 0.65). 0x429580(car, on)
               is the game's own: 1 takes every registered point off the usable list (mask car+0x21C0), 0 registers them
               again at the car's current place. */
            {
                u32 a = g_rc[i].actor, m0 = rdf(a + 0x21C0);
                *(u8 *)(a + 0x20F4) = 0; g_rc[i].st_rx = 0;
                if (g_rc[i].pdoors) { *(u32 *)(a + 0x21C0) &= ~1u; g_rc[i].pdoors = 0; }   /* door 0 really is off the list */
                if (!g_rc[i].st_loads) ((void(THISCALL *)(u32, u32))0x004C31E0u)(a + 0x70, 0);
                car_doors_allow(a);   /* 0.258 */
                ((void(THISCALL *)(u32, u32))0x00429580u)(a, 1);
                u32 m1 = rdf(a + 0x21C0);
                ((void(THISCALL *)(u32, u32))0x00429580u)(a, 0);
                put("CAR: points re-registered mask "); putx(m0); put(" -> "); putx(m1); put(" -> "); putx(rdf(a + 0x21C0)); put("\r\n");
            }
            put("CAR: peer left \""); putsafe(frame_name(rdf(g_rc[i].actor + 0x68)), 30); put("\", handed back to the game\r\n");
        }
    }
    /* 0.262: a car the peer drives lost its door points here while the stream went on (0.261 ENTRY on the client: "auto"
       mask 0x0 for the whole drive, after my own ride in it at the mission start and the move into my coop car). The
       "get in" then went nowhere until the driver left. While the peer drives it and I am not in it, put the doors back
       the way stream start does: all registered, the driver's taken off the usable list. */
    {
        static u32 lastchk; static u32 nre;
        u32 me = 0; { u32 g = rdf(0x0063788Cu), mm = g ? rdf(g + 0x24) : 0; me = mm ? rdf(mm + 0xE4) : 0; }
        if (me && now - lastchk > 500) { lastchk = now;
            u32 mm = rdf(rdf(0x0063788Cu) + 0x24);
            for (int i = 0; i < 4; i++) {
                u32 a = g_rc[i].actor;
                if (!a || !g_rc[i].last_rx || now - g_rc[i].last_rx > 600 || g_rc[i].final || a == g_send_car || !okp(a, 0x2200)) continue;
                if (rdf(me + 0x98) == a || !g_passenger) continue;
                u32 b = rdf(a + 0x21CC), e = rdf(a + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
                if (n < 2 || n > 8) continue;
                u32 full = (1u << n) - 1, mk = rdf(a + 0x21C0);
                if (g_rc[i].pdoors && item_present(mm, b + 0xEC)) {   /* 0.288: the second "Front" (see stream start) */
                    ((void(THISCALL *)(u32, u32))0x0055DF10u)(mm + 0x29EC, b + 0xEC);
                    static u32 nfx; if (nfx++ < 20) { put("DOORS: \""); putsafe(frame_name(rdf(a + 0x68)), 24); put("\" slide-to-wheel item taken off (the peer drives)\r\n"); }
                }
                if ((mk | 1u) == full && g_rc[i].pdoors) continue;
                car_doors_allow(a);
                ((void(THISCALL *)(u32, u32))0x00429580u)(a, 0);
                if (rdf(a + 0x21C0) & 1) {
                    if (!(mk & 1u) || !g_rc[i].pdoors) ((void(THISCALL *)(u32, u32))0x0055DF10u)(mm + 0x29EC, b + 0x14);   /* the driver's door: off the usable list */
                    if (item_present(mm, b + 0xEC)) ((void(THISCALL *)(u32, u32))0x0055DF10u)(mm + 0x29EC, b + 0xEC);   /* 0.288 */
                    g_rc[i].pdoors = 1;
                }
                if (nre++ < 20) { put("DOORS: \""); putsafe(frame_name(rdf(a + 0x68)), 24); put("\" lost its doors here while the peer drives (mask "); putx(mk); put("), put back: "); putx(rdf(a + 0x21C0)); put("\r\n"); }
            }
        }
    }
    /* the puppet in its seat: car world matrix * loc, heading of the car */
    if (g_pup_car && now - g_pup_car_t < 600 && g_puppet && !IsBadReadPtr((void *)g_pup_car, 0x70)) {
        /* 0.386: host crash right after an F3 Retry (car_tick, reading the frame 0xEDB): the car the client sat in was freed by
           the reload, the 600 ms window still held it. Only a live car with a real frame. */
        u32 vt0 = rdf(g_pup_car), f = rdf(g_pup_car + 0x68);
        if ((vt0 != 0x00623618u && vt0 != 0x006237D8u) || !okp(f, 0x160)) { g_pup_car = 0; f = 0; }
        if (f) {
            float *cw = (float *)(f + 0x10), w[3];
            for (int k = 0; k < 3; k++) w[k] = cw[12 + k] + g_pup_loc[0] * cw[k] + g_pup_loc[1] * cw[4 + k] + g_pup_loc[2] * cw[8 + k];
            float v[3] = { w[0] - g_sector_off[0], w[1] - g_sector_off[1], w[2] - g_sector_off[2] };
            /* 0.83 test: host, the client rides in the car I drive -> its puppet (the proxy's body) goes 50 m under the
               car too (invisible). If the host can drive then, the body in the seat is what holds the car. */
            if (0 && g_role == 0 && g_proxy && g_pup_ride && g_pup_car == g_send_car && g_send_car) v[1] -= 50.0f;   /* 0.83 test: not it */
            if (g_rotate) ((frame_set_rot_t)FN_SET_ROT)(g_puppet, (float *)(f + 0x9C));
            ((frame_set_pos_t)FN_SET_POS)(g_puppet, v);
            /* the proxy actor (host) is solid: in the seat it blocks the car it sits in (0.59: "both in, the car does not
               move"). While seated keep it 30 m under the car. */
            if (g_proxy) { float *ap = (float *)(g_proxy + 0x24); ap[0] = v[0]; ap[1] = v[1] - 30.0f; ap[2] = v[2]; }
            ((frame_update_t)vfn(g_puppet, 0x18))(g_puppet);
        }
    }
    (void)mission;
}
static void cars_recv(void *buf, int len) {
    pkt_cars *c = (pkt_cars *)buf;
    static u32 last_seq;
    if (len < 20 || c->len > 8192 || len != (int)(20 + c->len) || c->seq <= last_seq) return;
    last_seq = c->seq;
    if (g_reload_t || c->epoch != (g_role == 0 ? g_epoch : g_host_epoch)) return;
    { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return; }   /* 0.186: no scene (menu) */
    for (int i = 0; i < 4; i++) if (g_rc[i].actor && g_rc[i].hash == c->hash) {   /* the MCV1 stream made the slot */
        if (g_rc[i].actor == g_send_car) return;
        for (u32 k = 0; k < c->len; k++) g_rc[i].st[k] = c->d[k];
        g_rc[i].st_len = c->len; g_rc[i].st_new = 1; g_rc[i].st_rx = GetTickCount();
        return;
    }
}
/* ---- 0.184: cars driven by game characters (the gangster car chasing the taxi) ----
   The client's mission scripts are held while the host plays, so its copy of a chase car never got its orders and stood
   still. Host: every car with a non-player human at the wheel (not traffic, not a car a player drives) sends the game's own
   save of it (vtbl+0x5C, as MCV2) 20 times a second, by frame-name hash. Client: finds the car by name and loads it
   (vtbl+0x60) with the seat-emptying loop of the load skipped (its drivers / passengers are NPCs the NPC stream moves).
   The game's Update keeps running between loads. */
typedef struct { u32 car, hash, rx, n, loads, logged; u8 st[8192]; u32 len, fresh, lastlen; } aic_slot;
static aic_slot g_aic[4];
static u32 g_aic_tx, g_aic_rx;
static void cars_forget_all(void) {
    for (int i = 0; i < 4; i++) { g_rc[i].actor = 0; g_rc[i].last_rx = 0; g_rc[i].st_rx = 0; g_rc[i].st_new = 0; g_aic[i].car = 0; }
    g_send_car = 0; g_peer_car = 0; g_pup_car = 0; g_cc_car = 0; g_cc_nold = 0; g_st_car = 0;
    put("scene: car references dropped\r\n");
}
static int aic_fed(u32 car) {
    u32 now = GetTickCount();
    for (int i = 0; i < 4; i++) if (g_aic[i].car == car && g_aic[i].rx && now - g_aic[i].rx < 1000) return 1;
    return 0;
}
static int aic_is_player_like(u32 h, u32 me) { return h == me || (g_proxy && h == g_proxy) || (g_nstale && is_stale(h)); }
/* 0.352: the truck class (vtable 0x6237D8, mise09-krajina "Truck", Paulie at the wheel, the players on its bed) is a car
   with the same save / load (0x42BBF0 / 0x42BDC0): streamed too (it drove its own way on the client) */
static u32 g_aic_pause_t;
static void aic_forget(void) {
    for (int i = 0; i < 4; i++) g_aic[i].car = 0;
    g_aic_pause_t = GetTickCount() | 1;
}
static int aic_vt(u32 vt) { return vt == 0x00623618u || vt == 0x006237D8u; }
static void aic_send(u32 car, u32 hash) {
    static pkt_cars c; static u32 seq;
    u32 sz = ((u32(THISCALL *)(u32))vfn(car, 0x58))(car);
    if (!sz || sz > sizeof(c.d)) return;
    u8 *p = c.d;
    if (!((u8(THISCALL *)(u32, u8 **))vfn(car, 0x5C))(car, &p)) return;
    c.magic = AIC_MAGIC; c.seq = ++seq; c.epoch = g_epoch; c.hash = hash; c.len = (u32)(p - c.d);
    sendto(g_sock, (const char *)&c, (int)(20 + c.len), 0, &g_peer, sizeof(g_peer));
    g_aic_tx++;
}
static void aic_load(aic_slot *a) {
    u32 car = a->car;
    if (!okp(car, 0x221C) || !aic_vt(rdf(car)) || a->len < 0x7B + 8) return;
    if (*(u16 *)(a->st + a->len - 0x7B) != 3) return;
    u8 *ls = (u8 *)0x0042BDC7u; u32 lold; int lp = 0;
    if (ls[0] == 0x8B && ls[1] == 0x83 && VirtualProtect(ls, 6, 0x40, &lold)) {
        ls[0] = 0xE9; *(u32 *)(ls + 1) = 0x0042BDFDu - (0x0042BDC7u + 5); ls[5] = 0x90; lp = 1;
    }
    u8 keep215c = *(u8 *)(car + 0x215C);
    u8 *p = a->st;
    /* 0.346: as for the cars the peer drives (car_state_load): every Load re-broke each broken glass part (mise07b chase:
       the fleeing car's windows burst again and again on the client) and local hits dented it between loads. Glass and
       deform only on the first load and when the host's state grew (new damage there). */
    g_def_allow = a->loads == 0 || a->len > a->lastlen;
    a->lastlen = a->len;
    /* 0.364: the people in it before the load. The host's save can have a seat empty (its driver got out / ran), the load
       then empties ours too (0x41D810) and the human keeps its in-car state with car 0: the in-car update read [0+0x60C]
       (client crash 0x57AF9F, mise10-letiste "acivil" at the wheel of "TruckA"). Such a one is let out properly. */
    u32 occ[8] = {0}, nocc = 0;
    { u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0), n = b && e > b ? (e - b) / 0xA0 : 0;
      for (u32 k = 0; k < n && k < 8; k++) { u32 h = rdf(b + k * 0xA0 + 0x10); if (h && okp(h, 0x700) && rdf(h + 0x98) == car) occ[nocc++] = h; } }
    blob_strip_children(p, a->len);   /* 0.391 */
    u8 ok = ((u8(THISCALL *)(u32, u8 **))vfn(car, 0x60))(car, &p);
    g_def_allow = 0;
    for (u32 k = 0; k < nocc; k++) {
        u32 h = occ[k];
        if (rdf(h + 0x98) == car || rdf(h + 0x40C) != 9) continue;
        u32 cf = rdf(car + 0x68); if (!okp(cf, 0x130)) continue;
        *(u32 *)(h + 0x98) = car;
        ((void(THISCALL *)(u32, u32))0x0057E500u)(h, cf);
        static u32 nl; if (nl++ < 20) { put("AIC: \""); putsafe(frame_name(rdf(h + 0x68)), 24); put("\" lost its seat in the load: let out of \""); putsafe(frame_name(cf), 24); put("\""); put(rdf(h + 0x98) ? " (FAILED)\r\n" : "\r\n"); }
    }
    if (lp) { ls[0] = 0x8B; ls[1] = 0x83; ls[2] = 0xCC; ls[3] = 0x21; ls[4] = 0x00; ls[5] = 0x00; VirtualProtect(ls, 6, lold, &lold); }
    *(u8 *)(car + 0x215C) = keep215c;
    if (a->loads++ == 0) { put("AIC: first load into \""); putsafe(frame_name(rdf(car + 0x68)), 30); put(ok ? "\"\r\n" : "\" FAILED\r\n"); }
}
/* 0.185 diagnostic: the client drives through the chase car. Compare the car's struct between the sides (and the client's
   own car against its source taxi): small-integer fields that differ. */
static void car_diff_log(const char *what, const u8 *a, const u8 *b, u32 len) {
    put("CARDIFF "); put(what); put(":");
    u32 shown = 0;
    for (u32 o = 0x10; o + 4 <= len && shown < 80; o += 4) {
        u32 x = *(const u32 *)(a + o), y = *(const u32 *)(b + o);
        if (x == y) continue;
        if (x < 0x10000u && y < 0x10000u) { put(" +"); putx(o); put("="); putx(x); put("/"); putx(y); shown++; continue; }
        for (int k = 0; k < 4; k++) {   /* bytes inside words where only flag-like bytes differ */
            u8 p = a[o + k], q = b[o + k];
            if (p != q && (p <= 1 || q <= 1) && ((x ^ y) & ~(0xFFu << (8 * k))) == 0) { put(" b+"); putx(o + k); put("="); putx(p); put("/"); putx(q); shown++; }
        }
    }
    put("\r\n");
}
static void aid_send(u32 car, u32 hash) {
    static pkt_cars c; u32 n = 0x221C;
    if (IsBadReadPtr((void *)car, n)) return;
    for (u32 k = 0; k < n; k++) c.d[k] = ((u8 *)car)[k];
    c.magic = AID_MAGIC; c.seq = 0; c.epoch = g_epoch; c.hash = hash; c.len = n;
    sendto(g_sock, (const char *)&c, (int)(20 + n), 0, &g_peer, sizeof(g_peer));
}
static void aid_recv(void *buf, int len) {
    pkt_cars *c = (pkt_cars *)buf;
    if (g_role != 1 || len != (int)(20 + 0x221C) || c->len != 0x221C) return;
    for (int i = 0; i < 4; i++) if (g_aic[i].car && g_aic[i].hash == c->hash && okp(g_aic[i].car, 0x221C)) {
        static u32 nlog; if (nlog++ >= 6) return;
        u32 car = g_aic[i].car;
        put("CARDIFF host vs mine for \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\" specColl(+0x1FAA) host "); putn(c->d[0x1FAA]); put(" mine "); putn(*(u8 *)(car + 0x1FAA));
        put(" +0x220C "); putn(c->d[0x220C]); put("/"); putn(*(u8 *)(car + 0x220C)); put(" +0x221A "); putn(c->d[0x221A]); put("/"); putn(*(u8 *)(car + 0x221A));
        put(" +0x65 "); putn(c->d[0x65]); put("/"); putn(*(u8 *)(car + 0x65)); put(" +0x6C "); putn(c->d[0x6C]); put("/"); putn(*(u8 *)(car + 0x6C)); put("\r\n");
        car_diff_log("host/mine", c->d, (const u8 *)car, 0x221C);
        flush();
        return;
    }
}
static void aic_tick(u32 mission, u32 me, u32 now) {
    if (g_sock == 0xFFFFFFFFu || g_cm_hold_t) return;
    if (cs_playing() || (g_aic_pause_t && now - g_aic_pause_t < 3000)) return;   /* 0.355: not during a cutscene */   /* 0.252: not between CHANGE_MISSION and the new scene */
    if (g_role == 0) {
        static u32 last;
        if (now - last < 33) return;   /* 0.346: 20 -> 30 a second (the chase car shook on the client) */
        last = now;
        static u32 acts[1024]; u32 n = npc_list(mission, acts, 1024), sent = 0;
        u32 mycar = rdf(me + 0x98);
        u32 cand[4]; float cd[4]; u32 nc = 0;   /* the 4 nearest to me within 300 m */
        u32 mf = rdf(me + 0x68); float *mp = okp(mf, 0x50) ? (float *)(mf + 0x40) : 0;
        if (!mp) return;
        for (u32 i = 0; i < n; i++) {
            u32 car = acts[i];
            /* 0.352: my own car only when I am not at its wheel (the players stand on the truck's bed: +0x98 = the
               truck, seat -1, Paulie drives) */
            if ((car == mycar && rdf(me + 0xAC) == 0) || car == g_cc_car || !okp(car, 0x2300) || !aic_vt(rdf(car)) || rdf(car + 0x10) != 4) continue;
            u32 b = rdf(car + 0x21CC), e = rdf(car + 0x21D0);
            if (!b || e <= b || (e - b) / 0xA0 > 16 || !okp(b, 0xA0)) continue;
            u32 drv = rdf(b + 0x10);
            if (!drv || aic_is_player_like(drv, me) || !okp(drv, 0x700) || rdf(drv + 0x10) != 27) continue;
            const char *nm = frame_name(rdf(car + 0x68));
            if (!nm || !*nm || lstrcmpiA(nm, "traffic_element") == 0 || name_trfdrc(nm)) continue;
            for (int k = 0; k < 4; k++) if (g_rc[k].actor == car && g_rc[k].last_rx && now - g_rc[k].last_rx < 1000) { car = 0; break; }
            if (!car) continue;
            u32 cf = rdf(car + 0x68); if (!okp(cf, 0x50)) continue;
            float *cp = (float *)(cf + 0x40), dx = cp[0] - mp[0], dz = cp[2] - mp[2], d = dx * dx + dz * dz;
            if (d > 90000.0f) continue;
            if (nc < 4) { cand[nc] = car; cd[nc] = d; nc++; }
            else { u32 w = 0; for (u32 k = 1; k < 4; k++) if (cd[k] > cd[w]) w = k; if (d < cd[w]) { cand[w] = car; cd[w] = d; } }
        }
        for (u32 j = 0; j < nc; j++) {
            u32 car = cand[j];
            aic_send(car, car_hash(car)); sent++;
            {   static u32 dc[16], dt[16]; u32 k = 0; for (; k < 16 && dc[k] != car && dc[k]; k++) ;
                if (0 && k < 16 && (dc[k] != car || now - dt[k] > 10000)) { dc[k] = car; dt[k] = now; aid_send(car, car_hash(car)); } }   /* 0.186: off */
            {   static u32 lc[16], nl; int seen = 0;
                for (u32 k = 0; k < nl; k++) if (lc[k] == car) seen = 1;
                if (!seen && nl < 16) { u32 b = rdf(car + 0x21CC); lc[nl++] = car; put("AIC: streaming \""); putsafe(frame_name(rdf(car + 0x68)), 30); put("\" (driver \""); putsafe(frame_name(rdf(rdf(b + 0x10) + 0x68)), 24); put("\")\r\n"); }
            }
        }
        return;
    }
    for (int i = 0; i < 4; i++) {
        aic_slot *a = &g_aic[i];
        if (!a->car || !a->fresh) continue;
        a->fresh = 0;
        if (g_dark || g_restart_pending || g_reload_t) continue;
        if ((g_scene_t && (int)(now - g_scene_t) < 2000) || (g_reload_done_t && (int)(now - g_reload_done_t) < 2000)) continue;   /* 0.508; 0.509: 2 s */
        aic_load(a);
    }
}
static void aic_recv(void *buf, int len) {
    pkt_cars *c = (pkt_cars *)buf;
    static u32 last_seq;
    if (g_role != 1 || len < 20 || c->len > 8192 || len != (int)(20 + c->len)) return;
    if (g_cm_hold_t) return;   /* 0.252 */
    if (cs_playing() || (g_aic_pause_t && GetTickCount() - g_aic_pause_t < 3000)) return;   /* 0.355 */
    {   /* 0.508 (user): client crash in LS3DF (0x1002A5DE, mise04-krajina entry): the host's "cad_ford" was loaded into
           mine 0.15 s after it was made (first load: deform / glass on a car not ready yet). No AI car load in the
           first 5 s of a new scene or after a restart reload. */
        u32 n5 = GetTickCount(); static u32 nl;
        if ((g_scene_t && (int)(n5 - g_scene_t) < 2000) || (g_reload_done_t && (int)(n5 - g_reload_done_t) < 2000)) {
            if (nl++ < 20) put("AIC: new scene, the host's AI car state is held back for 2 s\r\n");
            return;
        }
    }
    { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return; }
    if (c->seq <= last_seq && last_seq - c->seq < 100000) return;
    last_seq = c->seq;
    if (g_reload_t || c->epoch != g_host_epoch) return;
    {   static u32 ep; if (ep != c->epoch) { ep = c->epoch; for (int i = 0; i < 4; i++) g_aic[i].car = 0; } }   /* new mission start / Retry */
    u32 now = GetTickCount();
    int slot = -1;
    for (int i = 0; i < 4; i++) if (g_aic[i].car && g_aic[i].hash == c->hash && now - g_aic[i].rx < 5000) { slot = i; break; }
    if (slot >= 0 && (!okp(g_aic[slot].car, 0x2300) || !aic_vt(rdf(g_aic[slot].car)))) { g_aic[slot].car = 0; slot = -1; }
    if (slot < 0) {
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
        static u32 acts[1024]; u32 n = npc_list(m, acts, 1024), found = 0;
        for (u32 i = 0; i < n; i++) { u32 a = acts[i]; if (okp(a, 0x2300) && aic_vt(rdf(a)) && car_hash(a) == c->hash) { found = a; break; } }
        if (!found) { static u32 lastlog; if (now - lastlog > 5000) { lastlog = now; put("AIC: host streams a car I do not have\r\n"); } return; }
        for (int i = 0; i < 4; i++) if (!g_aic[i].car || now - g_aic[i].rx > 5000) { slot = i; break; }
        if (slot < 0) slot = 0;
        if (g_hrs_done && c->hash == g_hrs_hash && found == g_hrs_car) return;   /* 0.479: the hearse, hidden */
        if (!g_hrs_t && lstrcmpiA(frame_name(rdf(found + 0x68)), "nesahat_hearseCa") == 0) { g_hrs_car = found; g_hrs_hash = c->hash; g_hrs_t = now | 1; g_hrs_done = 0; put("HEARSE: Friend took it on the host: hidden here in 10 s\r\n"); }
        g_aic[slot].car = found; g_aic[slot].hash = c->hash; g_aic[slot].loads = 0; g_aic[slot].lastlen = 0;
        put("AIC: following the host's \""); putsafe(frame_name(rdf(found + 0x68)), 30); put("\"\r\n");
    }
    aic_slot *a = &g_aic[slot];
    if (g_hrs_done && a->car == g_hrs_car && c->hash == g_hrs_hash) { a->car = 0; return; }   /* 0.479 */
    for (u32 k = 0; k < c->len; k++) a->st[k] = c->d[k];
    a->len = c->len; a->fresh = 1; a->rx = now; g_aic_rx++;
}

/* ---- 0.351: trams ("salina", "salina2".. : actor type 8 "Railway", vtable 0x624A70) ----
   Each side ran its own trams: the client saw a tram where the host had none. Host: every 250 ms each tram's own save
   (vtbl+0x58 size, +0x5C save: place, direction, speed, route state) goes out by name hash. Client: the newest one is
   loaded (+0x60) when it differs from the last one loaded; the tram moves on by itself in between. */
static void trm_tick(u32 now) {
    static u32 last, seq;
    if (g_role != 0 || g_sock == 0xFFFFFFFFu || g_cm_hold_t || now - last < 250) return;
    last = now;
    static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048), sent = 0;
    static pkt_cars c;
    /* 0.491: mise19-mesto has 31 trams: the cap of 24 left the last 7 of the list to the client's own AI. Now up to 64. */
    for (u32 i = 0; i < n && sent < 64; i++) {
        u32 a = acts[i];
        if (!okp(a, 0x2B0) || rdf(a) != 0x00624A70u || rdf(a + 0x10) != 8) continue;
        u32 sz = ((u32(THISCALL *)(u32))vfn(a, 0x58))(a);
        if (!sz || sz > sizeof(c.d)) continue;
        u8 *p = c.d;
        if (!((u8(THISCALL *)(u32, u8 **))vfn(a, 0x5C))(a, &p)) continue;
        c.magic = TRM_MAGIC; c.seq = ++seq; c.epoch = g_epoch; c.hash = str_hash(frame_name(rdf(a + 0x68))); c.len = (u32)(p - c.d);
        sendto(g_sock, (const char *)&c, (int)(20 + c.len), 0, &g_peer, sizeof(g_peer));
        sent++;
        { static u32 nl; if (nl++ < 3) { put("TRM: streaming tram \""); putsafe(frame_name(rdf(a + 0x68)), 24); put("\" ("); putn(c.len); put(" bytes)\r\n"); } }
    }
    { static u32 lg, ln; if (sent != ln || now - lg > 60000) { lg = now; ln = sent; put("TRM: host streams "); putn(sent); put(" trams\r\n"); } }
}
static void trm_recv(void *buf, int len) {
    pkt_cars *c = (pkt_cars *)buf;
    static u32 last_seq, hsh[64], sig[64], ldt[64];
    if (g_role != 1 || len < 20 || c->len > sizeof(c->d) || len != (int)(20 + c->len)) return;
    if (c->seq <= last_seq && last_seq - c->seq < 100000) return;
    last_seq = c->seq;
    if (g_reload_t || g_dark || g_cm_hold_t || c->epoch != g_host_epoch || cs_playing()) return;   /* 0.355: not in a cutscene */
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return;
    u32 h = 2166136261u; for (u32 k = 0; k < c->len; k++) h = (h ^ c->d[k]) * 16777619u;
    int slot = -1; for (int k = 0; k < 64; k++) if (hsh[k] == c->hash) { slot = k; break; }
    if (slot < 0) for (int k = 0; k < 64; k++) if (!hsh[k]) { slot = k; hsh[k] = c->hash; sig[k] = 0; break; }
    /* 0.457 (user: trams out of sync at one point): a tram standing on the host sends the same state: the client did not
       load it again, its own tram drove on (other traffic in front there). The same state is loaded again once a second. */
    if (slot >= 0 && sig[slot] == h && GetTickCount() - ldt[slot] < 1000) return;
    static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i];
        if (!okp(a, 0x2B0) || rdf(a) != 0x00624A70u || rdf(a + 0x10) != 8) continue;
        if (str_hash(frame_name(rdf(a + 0x68))) != c->hash) continue;
        u8 *p = c->d;
        u32 tf = rdf(a + 0x68); float b4[3] = { 0, 0, 0 };
        if (okp(tf, 0x50)) for (int k = 0; k < 3; k++) b4[k] = ((float *)(tf + 0x40))[k];
        u8 ok = ((u8(THISCALL *)(u32, u8 **))vfn(a, 0x60))(a, &p);
        if (slot >= 0) { sig[slot] = h; ldt[slot] = GetTickCount(); }
        if (ok && okp(tf, 0x50)) {   /* 0.491: how far my tram had drifted from the host's at each load (max per 10 s) */
            ((frame_update_t)vfn(tf, 0x18))(tf);
            float dx = ((float *)(tf + 0x40))[0] - b4[0], dz = ((float *)(tf + 0x40))[2] - b4[2], d = dx * dx + dz * dz;
            static float mx; static u32 lg, cnt; static char mn[24];
            if (d > mx) { mx = d; const char *fn = frame_name(tf); int k = 0; for (; k < 23 && fn && fn[k]; k++) mn[k] = fn[k]; mn[k] = 0; }
            cnt++;
            u32 t2 = GetTickCount();
            if (t2 - lg > 10000) { lg = t2; float r = 0; if (mx > 0) { r = mx; float x = r; for (int it = 0; it < 12; it++) x = 0.5f * (x + r / x); r = x; } put("TRM: "); putn(cnt); put(" tram loads in 10 s, largest correction "); putf(r); put(" m (\""); putsafe(mn, 23); put("\")\r\n"); mx = 0; cnt = 0; }
        }
        { static u32 nl; if (nl++ < 3) { put("TRM: tram \""); putsafe(frame_name(rdf(a + 0x68)), 24); put(ok ? "\" follows the host's\r\n" : "\" load FAILED\r\n"); } }
        return;
    }
}

/* ---- 0.265: parked mission cars (Molotov Party: "enemycar01..03" in Morello's garage, to be wrecked) ----
   Nobody drives them, so no stream carried their damage: each side wrecked its own copy. Now the game's own save of such
   a car (vtbl+0x5C) goes to the other side when it changed and the loading side takes it (vtbl+0x60).
   Host: sends whenever its copy changed (at most 4 times a second). Client: sends only after something hit its copy
   (car Hit, vtable 0x623618 +0x7C = 0x423600, hooked) in the last second, so a burning wreck does not ping-pong.
   After a load the own save is taken as the new baseline (no echo). Only cars named "enemycar*" for now. */
typedef struct { u32 car, hash, base, tx_t, load_t, hit_t, loads, lastlen, trk; } pcd_slot;
static pcd_slot g_pcd[8];
static u32 g_pcd_trk[8];   /* 0.282 */
int g_pcd_block;
static u32 g_carhit_orig;
/* 0.375: mise12-garage only (known by its "detector_TED_ZHEBNES_ZMRDE" script object), cached per mission */
static int garage_on(void) {
    static u32 lm, lchk; static int on;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) { lm = 0; on = 0; return 0; }
    u32 now = GetTickCount();
    if (m != lm || now - lchk > 10000) {
        lm = m; lchk = now; on = 0;
        static u32 acts[2048]; u32 n = npc_list_game(0, acts, 2048);
        for (u32 i = 0; i < n && !on; i++) {
            u32 a = acts[i], fr = rdf(a + 0x68);
            if (rdf(a + 0x10) != 5 || !okp(fr, 0x104)) continue;
            const char *nm = frame_name(fr);
            if (nm && !IsBadReadPtr(nm, 28) && lstrcmpiA(nm, "detector_TED_ZHEBNES_ZMRDE") == 0) on = 1;
        }
    }
    return on;
}
static int pcd_name_ok(const char *nm) {
    if (nm && garage_on()) {   /* 0.375: the garage's barricade cars at the bottom entrance (detector_posledni_grupa puts them
                                  there, the grenades wreck them) and "forVfor4" (detector_Enemy_gr4 puts it upstairs) */
        static const char *gc[] = { "fordtFor2", "chemaFor4", "chev4", "forVfor5", "forVfor4" };
        for (int k = 0; k < 5; k++) if (!IsBadReadPtr(nm, 10) && lstrcmpiA(nm, gc[k]) == 0) return 1;
    }
    return nm && nm[0] == 'e' && nm[1] == 'n' && nm[2] == 'e' && nm[3] == 'm' && nm[4] == 'y' && nm[5] == 'c' && nm[6] == 'a' && nm[7] == 'r';
}
static pcd_slot *pcd_find(u32 car) { for (int i = 0; i < 8; i++) if (g_pcd[i].car == car) return &g_pcd[i]; return 0; }
static u32 THISCALL car_hit_wrap(u32 self, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    pcd_slot *p = pcd_find(self); if (p) p->hit_t = GetTickCount() | 1;
    return ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))g_carhit_orig)(self, a2, a3, a4, a5, a6, a7, a8, a9);
}
static void install_car_hit_hook(void) {
    u32 slot = 0x00623618u + 0x7C, cur = *(u32 *)slot, old;
    if (cur != 0x00423600u) { put("car hit hook: slot holds "); putx(cur); put(", expected 0x423600: not installed\r\n"); return; }
    g_carhit_orig = cur;
    if (!VirtualProtect((void *)slot, 4, 0x04, &old)) return;
    *(u32 *)slot = (u32)car_hit_wrap;
    VirtualProtect((void *)slot, 4, old, &old);
    put("car hit hook: car Hit (vtable 0x623618 +0x7C) hooked\r\n");
}
static u32 pcd_save(u32 car, u8 *buf, u32 max) {
    u32 sz = ((u32(THISCALL *)(u32))vfn(car, 0x58))(car);
    if (!sz || sz > max) return 0;
    u8 *p = buf;
    if (!((u8(THISCALL *)(u32, u8 **))vfn(car, 0x5C))(car, &p)) return 0;
    return (u32)(p - buf);
}
static u32 pcd_fnv(const u8 *b, u32 n) { u32 h = 2166136261u; for (u32 i = 0; i < n; i++) { h ^= b[i]; h *= 16777619u; } return h; }
static void pcd_tick(u32 mission, u32 me, u32 now) {
    static u32 last, ep;
    if (g_sock == 0xFFFFFFFFu || g_cm_hold_t || g_dark || g_restart_pending || g_reload_t) return;
    u32 myep = g_role == 0 ? g_epoch : g_host_epoch;
    if (ep != myep) { ep = myep; for (int i = 0; i < 8; i++) { g_pcd[i].car = 0; g_pcd_trk[i] = 0; } }
    {   /* 0.282: remember the cars driven: host its own, client the host's */
        u32 add[4]; int na = 0;
        if (g_role == 0 && g_send_car) add[na++] = g_send_car;
        if (g_role == 1) for (int k = 0; k < 4; k++) if (g_rc[k].actor && g_rc[k].last_rx && now - g_rc[k].last_rx < 1000 && na < 4) add[na++] = g_rc[k].actor;
        for (int q = 0; q < na; q++) {
            int have = 0; for (int k = 0; k < 8; k++) if (g_pcd_trk[k] == add[q]) have = 1;
            if (!have) { for (int k = 0; k < 8; k++) if (!g_pcd_trk[k] || !okp(g_pcd_trk[k], 0x2300) || rdf(g_pcd_trk[k]) != 0x00623618u) { g_pcd_trk[k] = add[q]; break; } }
        }
    }
    if (g_scene_t && now - g_scene_t < 3000) return;
    if (now - last < 100) return;
    last = now;
    static u32 lastscan;
    if (now - lastscan > 2000) {   /* the cars: re-found every 2 s (a Retry makes new ones) */
        lastscan = now;
        static u32 acts[1024]; u32 n = npc_list(mission, acts, 1024);
        for (int i = 0; i < 8; i++) if (g_pcd[i].car && (!okp(g_pcd[i].car, 0x2300) || rdf(g_pcd[i].car) != 0x00623618u)) g_pcd[i].car = 0;
        for (u32 i = 0; i < n; i++) {
            u32 car = acts[i];
            if (!okp(car, 0x2300) || rdf(car) != 0x00623618u || rdf(car + 0x10) != 4 || pcd_find(car)) continue;
            const char *nm = frame_name(rdf(car + 0x68));
            /* 0.282: also a mission car a player has driven (host: my own; client: the host's): when left parked its place
               goes to the other side too (Clark motel: the host's FordA was put at the pump, the client's copy stayed on
               the road 35 m off until the host drove it again) */
            int trk = 0; for (int k = 0; k < 8; k++) if (g_pcd_trk[k] == car) trk = 1;
            if (car == g_cc_car || (nm && nm[0] == 'c' && nm[1] == 'o' && nm[2] == 'o' && nm[3] == 'p')) trk = 0;
            if (!pcd_name_ok(nm) && !trk) continue;
            for (int k = 0; k < 8; k++) if (!g_pcd[k].car) {
                g_pcd[k].car = car; g_pcd[k].hash = str_hash(nm); g_pcd[k].base = 0; g_pcd[k].tx_t = 0; g_pcd[k].load_t = 0; g_pcd[k].hit_t = 0; g_pcd[k].loads = 0; g_pcd[k].lastlen = 0; g_pcd[k].trk = trk;
                put("PCD: watching \""); putsafe(nm, 24); put(trk ? "\" (a car a player drove)\r\n" : "\"\r\n"); break;
            }
        }
    }
    static pkt_cars c;
    for (int i = 0; i < 8; i++) {
        pcd_slot *p = &g_pcd[i];
        u32 car = p->car;
        if (!car) continue;
        /* someone drives it: the car streams carry it */
        u32 b = rdf(car + 0x21CC);
        if (car == g_send_car || (okp(b, 0xA0) && rdf(b + 0x10))) continue;
        { int fed = 0; for (int k = 0; k < 4; k++) if (g_rc[k].actor == car && g_rc[k].last_rx && now - g_rc[k].last_rx < 1000) fed = 1; if (fed) continue; }
        u32 n = pcd_save(car, c.d, sizeof(c.d));
        if (!n) continue;
        u32 h = pcd_fnv(c.d, n);
        if (!p->base) { p->base = h; if (!(g_role == 0 && p->trk)) continue; }   /* first look: no change yet (a driven car: sent at once) */
        else if (h == p->base && !(g_role == 0 && p->trk && now - p->tx_t > 3000)) continue;   /* 0.282: a driven car parked: again every 3 s */
        if (now - p->tx_t < 250) continue;
        if (g_role == 1 && (!p->hit_t || now - p->hit_t > 1000)) { p->base = h; continue; }   /* client: only its own hits go out */
        if (p->load_t && now - p->load_t < 150) { p->base = h; continue; }
        p->base = h; p->tx_t = now;
        c.magic = PCD_MAGIC; c.seq = now; c.epoch = myep; c.hash = p->hash; c.len = n;
        sendto(g_sock, (const char *)&c, (int)(20 + n), 0, &g_peer, sizeof(g_peer));
        static u32 nl; if (nl++ < 30) { put("PCD: sent \""); putsafe(frame_name(rdf(car + 0x68)), 24); put("\" ("); putn(n); put(" bytes)\r\n"); }
    }
}
static void pcd_recv(void *buf, int len) {
    pkt_cars *c = (pkt_cars *)buf;
    if (len < 20 || c->len > 8192 || len != (int)(20 + c->len) || c->len < 0x7B + 8) return;
    if (g_cm_hold_t || g_dark || g_restart_pending || g_reload_t) return;
    if (c->epoch != (g_role == 0 ? g_epoch : g_host_epoch)) return;
    { u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return; }
    pcd_slot *p = 0;
    for (int i = 0; i < 8; i++) if (g_pcd[i].car && g_pcd[i].hash == c->hash) { p = &g_pcd[i]; break; }
    if (!p && g_role == 1) {   /* 0.282: a car the host drove that I never saw driven: find my copy by its name */
        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
        static u32 acts[1024]; u32 n = m ? npc_list(m, acts, 1024) : 0;
        for (u32 i = 0; i < n && !p; i++) {
            u32 car = acts[i];
            if (!okp(car, 0x2300) || rdf(car) != 0x00623618u || rdf(car + 0x10) != 4 || car == g_cc_car) continue;
            const char *nm = frame_name(rdf(car + 0x68)); if (!nm || str_hash(nm) != c->hash) continue;
            for (int k = 0; k < 8; k++) if (!g_pcd[k].car) {
                p = &g_pcd[k]; p->car = car; p->hash = c->hash; p->base = 0; p->tx_t = 0; p->load_t = 0; p->hit_t = 0; p->loads = 0; p->lastlen = 0; p->trk = 1;
                put("PCD: the host's parked \""); putsafe(nm, 24); put("\" found here\r\n"); break;
            }
        }
    }
    if (!p) return;
    u32 car = p->car;
    if (!okp(car, 0x2300) || rdf(car) != 0x00623618u) { p->car = 0; return; }
    u32 b = rdf(car + 0x21CC); if (car == g_send_car || (okp(b, 0xA0) && rdf(b + 0x10))) return;
    if (g_role == 1) {   /* 0.511 (user): mise16: a stale "parked" state of the host's hudfor came while the host drove it with me
                            in the back: the car jumped 23 m back to its save place. Not loaded while the host sits in this car
                            (or I sit in it and the host is in a car), nor in the first 5 s of a scene / after a reload. */
        u32 nw = GetTickCount(), g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
        int pin = g_peer_mode_t && (int)(nw - g_peer_mode_t) < 3000 && g_peer_mode != 0;
        const char *cn = frame_name(rdf(car + 0x68));
        int young = (g_scene_t && (int)(nw - g_scene_t) < 5000) || (g_reload_done_t && (int)(nw - g_reload_done_t) < 5000);
        if (young || (pin && ((g_peer_cname[0] && cn && lstrcmpiA(cn, g_peer_cname) == 0) || (me && rdf(me + 0x98) == car)))) {
            static u32 nl; if (nl++ < 20) { put("PCD: the host's parked \""); putsafe(cn, 24); put(young ? "\" dropped (new scene)\r\n" : "\" dropped (the host is in a car with it)\r\n"); }
            return;
        }
    }
    u8 *cp = c->d + c->len - 0x7B;
    if (*(u16 *)cp != 3) return;
    cp[3] = *(u8 *)(car + 0x20F4);                 /* my own door registration stays */
    *(u32 *)(cp + 0x23) = rdf(car + 0x21C0);
    cp[0x4C] = *(u8 *)(car + 0x20F6);              /* and my lock */
    u8 *ls = (u8 *)0x0042BDC7u; u32 lold; int lp = 0;
    if (ls[0] == 0x8B && ls[1] == 0x83 && VirtualProtect(ls, 6, 0x40, &lold)) {
        ls[0] = 0xE9; *(u32 *)(ls + 1) = 0x0042BDFDu - (0x0042BDC7u + 5); ls[5] = 0x90; lp = 1;
    }
    u8 keep215c = *(u8 *)(car + 0x215C);
    /* 0.336: mise07b-chuligani's "odstran_auto" puts the player's car back at the bar (actor_setplacement) once he is out
       of it at the hideout; the client still sat in the back: its copy went to the bar with it, seats confused (an
       "invisible driver"). If this load moves the car I sit in by more than 20 m, I get out first and stay here. */
    u32 me_in = 0; float was_car[3] = { 0, 0, 0 }, was_me[3] = { 0, 0, 0 };
    {   u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0, cf = rdf(car + 0x68);
        if (g_role == 1 && me && rdf(me + 0x98) == car && okp(cf, 0x50)) {
            me_in = me; for (int k = 0; k < 3; k++) { was_car[k] = ((float *)(cf + 0x40))[k]; was_me[k] = ((float *)(me + 0x24))[k]; } } }
    { extern int g_pcd_glass; g_pcd_glass = 1; }   /* 0.266: glass stays as it is here (user: "camı görmesekte olur") */
    u8 *q = c->d;
    blob_strip_children(q, c->len);   /* 0.391 */
    u8 ok = ((u8(THISCALL *)(u32, u8 **))vfn(car, 0x60))(car, &q);
    { extern int g_pcd_glass; g_pcd_glass = 0; }
    if (lp) { ls[0] = 0x8B; ls[1] = 0x83; ls[2] = 0xCC; ls[3] = 0x21; ls[4] = 0x00; ls[5] = 0x00; VirtualProtect(ls, 6, lold, &lold); }
    *(u8 *)(car + 0x215C) = keep215c;
    if (me_in) {
        u32 cf = rdf(car + 0x68);
        float *w = okp(cf, 0x50) ? (float *)(cf + 0x40) : 0;
        float dx = w ? w[0] - was_car[0] : 0, dz = w ? w[2] - was_car[2] : 0;
        if (w && dx * dx + dz * dz > 400.0f) {
            ((void(THISCALL *)(u32, u32))0x0057E500u)(me_in, cf);
            int out = rdf(me_in + 0x98) == 0;
            put("PCD: the host's car was moved "); putn((u32)x87_sqrt(dx * dx + dz * dz)); put(" m with me in it: I got out"); put(out ? " and stay here\r\n" : " - FAILED\r\n");
            /* 0.511: was_me (me+0x24) is car-local while seated (mise16: sent to -0.31 0.05 -0.16, fell into the void):
               the car's own place before the load instead */
            (void)was_me;
            if (out) { float tgt[3] = { was_car[0], was_car[1] + 0.3f, was_car[2] }; tp_me(me_in, tgt, "PCDOUT"); }
        }
    }
    p->lastlen = c->len; p->load_t = GetTickCount() | 1;
    { static u8 tmp[8192]; u32 n = pcd_save(car, tmp, sizeof(tmp)); if (n) p->base = pcd_fnv(tmp, n); }
    if (p->loads++ < 3 || !ok) { put("PCD: loaded the "); put(g_role == 0 ? "client's" : "host's"); put(" \""); putsafe(frame_name(rdf(car + 0x68)), 24); put(ok ? "\"\r\n" : "\" FAILED\r\n"); }
}

/* ---- 0.270: dogs (actor type 21, own class: factory 0x53F7D0 case 0x15, size 0x310, ctor 0x434030, vtable 0x623A70;
   Update +0x38 = 0x437070, Hit +0x7C = 0x4352A0 (8 args like the human's, damage = arg 5 float, health float +0xD0,
   then 0x436CC0(state 0xE hurt / 0xF dead, 0)). mise04-krajina "pes" behind the motel ran on its own on each side.
   Host streams each dog near a player (frame pos/rot + bones, health) at ~25 Hz; the client's dog runs no Update while
   fed and shows the host's (interpolated, as the NPCs). A hit on the client's dog goes to the host as damage instead. */
typedef struct { u32 hash, actor, frame, nb, last_rx, ta, tb, snaps; u32 bone[ACT_BONES], bh[ACT_BONES], bmap[ACT_BONES];
                 float a[7], b[7], ba[ACT_BONES][7], bb[ACT_BONES][7]; float hp; } dog_slot;
static dog_slot g_dog[4];
static u32 g_dog_upd_orig, g_dog_hit_orig;
static dog_slot *dog_fed(u32 actor) {
    u32 now = GetTickCount();
    for (int i = 0; i < 4; i++) if (g_dog[i].actor == actor && g_dog[i].last_rx && now - g_dog[i].last_rx < 1000) return &g_dog[i];
    return 0;
}
static void dog_apply_one(dog_slot *d, u32 now);
static void THISCALL dog_update_wrap(u32 self, u32 dt) {
    dog_slot *d = g_role == 1 ? dog_fed(self) : 0;
    if (d) {
        /* 0.271: with no Update the dog's two collision boxes (+0x234 / +0x238, filed in the grid 0x647F48 by Update from the
           frame) stayed where it started: the client's bullets went through it. Now: the host's pose, then the dog's own
           Update with no time passing (dt 0: it files the boxes from that pose), then the host's pose again (anything
           the AI changed in that call is overwritten). */
        u32 now = GetTickCount();
        dog_apply_one(d, now);
        ((void(THISCALL *)(u32, u32))g_dog_upd_orig)(self, 0);
        dog_apply_one(d, now);
        return;
    }
    ((void(THISCALL *)(u32, u32))g_dog_upd_orig)(self, dt);
}
static u32 THISCALL dog_hit_wrap(u32 self, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    dog_slot *d = g_role == 1 ? dog_fed(self) : 0;
    if (d) {
        struct { u32 magic, hash; float dmg; u32 epoch; } h; h.magic = DOGHIT_MAGIC; h.hash = d->hash; h.dmg = *(float *)&a6; h.epoch = g_host_epoch;
        sendto(g_sock, (const char *)&h, sizeof(h), 0, &g_peer, sizeof(g_peer));
        static u32 nl; if (nl++ < 20) { put("DOG: I hit the dog, "); putf(h.dmg); put(" damage sent to the host\r\n"); }
        return 0;
    }
    return ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))g_dog_hit_orig)(self, a2, a3, a4, a5, a6, a7, a8, a9);
}
static void install_dog_hooks(void) {
    u32 su = 0x00623A70u + 0x38, sh = 0x00623A70u + 0x7C, old;
    if (rdf(su) != 0x00437070u || rdf(sh) != 0x004352A0u) { put("dog hooks: unexpected vtable, not installed\r\n"); return; }
    g_dog_upd_orig = rdf(su); g_dog_hit_orig = rdf(sh);
    if (VirtualProtect((void *)su, 0x48, 0x04, &old)) {
        *(u32 *)su = (u32)dog_update_wrap; *(u32 *)sh = (u32)dog_hit_wrap;
        VirtualProtect((void *)su, 0x48, old, &old);
        put("dog hooks: dog Update / Hit (vtable 0x623A70) hooked\r\n");
    }
}
static pkt_act g_dpkt;
static void dog_send(u32 now, u32 mission, u32 player) {
    static u32 last;
    if (g_sock == 0xFFFFFFFFu || now - last < 40) return;
    last = now;
    u32 acts[512], n = npc_list(mission, acts, 512);
    float *me = player_pos();
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i];
        if (!okp(a, 0x310) || rdf(a + 0x10) != 21 || rdf(a) != 0x00623A70u) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x130) || rdf(f + 0x110) != 9) continue;
        float *w = (float *)(f + 0x40), d1 = 1e30f, d2 = 1e30f, dx, dz;
        if (me) { dx = w[0] - me[0]; dz = w[2] - me[2]; d1 = dx * dx + dz * dz; }
        if (g_rx) { dx = w[0] - g_rpos[0]; dz = w[2] - g_rpos[2]; d2 = dx * dx + dz * dz; }
        if ((d1 < d2 ? d1 : d2) > 150.0f * 150.0f) continue;
        u32 bl[MAX_BONES], nb = 0; collect_bones(f, bl, &nb, 0);
        if (nb > ACT_BONES) nb = ACT_BONES;
        const char *nm = frame_name(f);
        g_dpkt.magic = DOG_MAGIC; g_dpkt.seq = now; g_dpkt.namehash = str_hash(nm); g_dpkt.nb = nb;
        for (int k = 0; k < 32; k++) { g_dpkt.sector[k] = 0; g_dpkt.name[k] = 0; }
        for (int k = 0; k < 31 && nm[k]; k++) g_dpkt.name[k] = nm[k];
        float *lp = (float *)(f + 0x80), *lq = (float *)(f + 0x9C);
        for (int k = 0; k < 3; k++) g_dpkt.pos[k] = lp[k];
        for (int k = 0; k < 4; k++) g_dpkt.rot[k] = lq[k];
        g_dpkt.energy = *(float *)(a + 0xD0);
        g_dpkt.vis = g_epoch;
        for (u32 j = 0; j < nb; j++) {
            float *q = (float *)(bl[j] + 0x9C), *bp = (float *)(bl[j] + 0x80);
            g_dpkt.bones[j].h = bone_hash(bl[j]);
            for (int k = 0; k < 4; k++) g_dpkt.bones[j].b[k] = q[k];
            for (int k = 0; k < 3; k++) g_dpkt.bones[j].b[4 + k] = bp[k];
        }
        sendto(g_sock, (const char *)&g_dpkt, (int)(__builtin_offsetof(pkt_act, bones) + nb * sizeof(act_bone)), 0, &g_peer, sizeof(g_peer));
        static u32 nl; if (nl++ < 3) { put("DOG: streaming \""); putsafe(nm, 24); put("\" to the client\r\n"); }
    }
}
static void dog_recv(void *buf, int len) {
    pkt_act *p = (pkt_act *)buf;
    if (g_role != 1 || len < (int)__builtin_offsetof(pkt_act, bones) || p->nb > ACT_BONES ||
        len != (int)(__builtin_offsetof(pkt_act, bones) + p->nb * sizeof(act_bone))) return;
    if (p->vis != g_host_epoch || g_dark || g_reload_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m || !rdf(m + 0xE4)) return;
    u32 now = GetTickCount();
    dog_slot *d = 0;
    for (int i = 0; i < 4; i++) if (g_dog[i].actor && g_dog[i].hash == p->namehash) { d = &g_dog[i]; break; }
    if (d && (!okp(d->actor, 0x310) || rdf(d->actor) != 0x00623A70u || rdf(d->actor + 0x68) != d->frame)) { d->actor = 0; d = 0; }
    if (!d) {   /* find my copy of it */
        u32 acts[512], n = npc_list(m, acts, 512), a = 0;
        for (u32 i = 0; i < n; i++) if (okp(acts[i], 0x310) && rdf(acts[i] + 0x10) == 21 && rdf(acts[i]) == 0x00623A70u && str_hash(frame_name(rdf(acts[i] + 0x68))) == p->namehash) { a = acts[i]; break; }
        if (!a) return;
        for (int i = 0; i < 4; i++) if (!g_dog[i].actor) { d = &g_dog[i]; break; }
        if (!d) return;
        d->hash = p->namehash; d->actor = a; d->frame = rdf(a + 0x68); d->snaps = 0; d->last_rx = 0;
        u32 bl[MAX_BONES], nb = 0; collect_bones(d->frame, bl, &nb, 0);
        d->nb = nb > ACT_BONES ? ACT_BONES : nb;
        for (u32 j = 0; j < d->nb; j++) { d->bone[j] = bl[j]; d->bh[j] = bone_hash(bl[j]); }
        p->name[31] = 0; put("DOG: matched the host's \""); putsafe(p->name, 24); put("\" ("); putn(d->nb); put(" bones)\r\n");
    }
    for (int k = 0; k < 7; k++) d->a[k] = d->b[k];
    for (u32 j = 0; j < d->nb; j++) for (int k = 0; k < 7; k++) d->ba[j][k] = d->bb[j][k];
    d->ta = d->tb; d->tb = now;
    for (int k = 0; k < 3; k++) d->b[k] = p->pos[k];
    for (int k = 0; k < 4; k++) d->b[3 + k] = p->rot[k];
    for (u32 j = 0; j < d->nb; j++) {
        d->bmap[j] = 0xFFFFFFFFu;
        for (u32 q = 0; q < p->nb; q++) if (p->bones[q].h == d->bh[j]) { d->bmap[j] = q; for (int k = 0; k < 7; k++) d->bb[j][k] = p->bones[q].b[k]; break; }
    }
    if (d->snaps == 0) { for (int k = 0; k < 7; k++) d->a[k] = d->b[k]; for (u32 j = 0; j < d->nb; j++) for (int k = 0; k < 7; k++) d->ba[j][k] = d->bb[j][k]; d->ta = now; }
    if (d->snaps < 2) d->snaps++;
    if (d->hp > 0.0f && p->energy <= 0.0f) put("DOG: the host's dog died\r\n");
    d->hp = p->energy; d->last_rx = now;
    *(float *)(d->actor + 0xD0) = p->energy;
}
static void dog_apply(u32 now) {
    static u32 last;
    if (now - last < 16) return;
    last = now;
    for (int i = 0; i < 4; i++) dog_apply_one(&g_dog[i], now);
}
static void dog_apply_one(dog_slot *d, u32 now) {
    {
        if (!d->actor || !d->snaps || now - d->last_rx > 1000) return;
        if (!okp(d->actor, 0x310) || rdf(d->actor + 0x68) != d->frame) { d->actor = 0; return; }
        float t = 1.0f, v[7];
        if (d->snaps > 1 && d->tb > d->ta) { t = (float)(now - d->tb) / (float)(d->tb - d->ta); if (t > 1.0f) t = 1.0f; if (t < 0.0f) t = 0.0f; }
        lerp7(d->a, d->b, t, v);
        ((frame_set_rot_t)FN_SET_ROT)(d->frame, v + 3);
        ((frame_set_pos_t)FN_SET_POS)(d->frame, v);
        { float *ap = (float *)(d->actor + 0x24); ap[0] = v[0]; ap[1] = v[1]; ap[2] = v[2]; }
        for (u32 j = 0; j < d->nb; j++) {
            if (d->bmap[j] == 0xFFFFFFFFu) continue;
            lerp_bone(d->ba[j], d->bb[j], t, v);
            ((frame_set_rot_t)FN_SET_ROT)(d->bone[j], v);
            ((frame_set_pos_t)FN_SET_POS)(d->bone[j], v + 4);
        }
        ((frame_update_t)vfn(d->frame, 0x18))(d->frame);
    }
}
static void doghit_recv(void *buf, int len) {
    struct { u32 magic, hash; float dmg; u32 epoch; } *h = buf;
    if (g_role != 0 || len != 16 || h->epoch != g_epoch || !(h->dmg > 0.0f) || h->dmg > 10000.0f) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0; if (!m) return;
    u32 acts[512], n = npc_list(m, acts, 512);
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i];
        if (!okp(a, 0x310) || rdf(a + 0x10) != 21 || rdf(a) != 0x00623A70u || str_hash(frame_name(rdf(a + 0x68))) != h->hash) continue;
        float *hp = (float *)(a + 0xD0);
        if (*hp <= *(float *)0x00623230u) return;   /* already dead */
        *hp -= h->dmg;
        *(u8 *)(a + 0x30F) = 1;
        int dead = *hp <= *(float *)0x00623230u;
        ((void(THISCALL *)(u32, u32, u32))0x00436CC0u)(a, dead ? 0xF : 0xE, 0);
        put("DOG: the client hit the dog for "); putf(h->dmg); put(dead ? ", it died\r\n" : "\r\n");
        return;
    }
}
/* 0.270 diagnostic: Clark motel: the client saw our FordA standing at the pump, then (escape cutscene) 35 m ahead.
   Every 500 ms, cars within 120 m of me: frame world position vs actor position (+0x24); a jump of more than 5 m in
   either between two looks, or the two apart by more than 5 m, is logged. */
static void car_jump_diag(u32 mission, u32 now) {
    static u32 last; static u32 car[16]; static float fw[16][3], ap[16][3]; static u32 nl;
    if (now - last < 500 || nl > 120) return;
    last = now;
    float *me = player_pos(); if (!me) return;
    u32 acts[512], n = npc_list(mission, acts, 512);
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i];
        if (!okp(a, 0x2300) || rdf(a) != 0x00623618u || rdf(a + 0x10) != 4) continue;
        u32 f = rdf(a + 0x68); if (!okp(f, 0x50)) continue;
        float *w = (float *)(f + 0x40), *p = (float *)(a + 0x24);
        float dx = w[0] - me[0], dz = w[2] - me[2]; if (dx * dx + dz * dz > 120.0f * 120.0f) continue;
        int k = 0; for (; k < 16 && car[k] != a; k++) ;
        if (k == 16) { for (k = 0; k < 16 && car[k]; k++) ; if (k == 16) continue; car[k] = a; for (int q = 0; q < 3; q++) { fw[k][q] = w[q]; ap[k][q] = p[q]; } continue; }
        float jf = (w[0] - fw[k][0]) * (w[0] - fw[k][0]) + (w[2] - fw[k][2]) * (w[2] - fw[k][2]);
        float ja = (p[0] - ap[k][0]) * (p[0] - ap[k][0]) + (p[2] - ap[k][2]) * (p[2] - ap[k][2]);
        float sep = (w[0] - p[0]) * (w[0] - p[0]) + (w[2] - p[2]) * (w[2] - p[2]);
        if (jf > 25.0f || ja > 25.0f || sep > 25.0f) {
            nl++;
            u32 b = rdf(a + 0x21CC);
            put("CARJUMP \""); putsafe(frame_name(f), 24); put("\" frame "); putf(fw[k][0]); put(" "); putf(fw[k][2]); put(" -> "); putf(w[0]); put(" "); putf(w[2]);
            put(" | actor "); putf(ap[k][0]); put(" "); putf(ap[k][2]); put(" -> "); putf(p[0]); put(" "); putf(p[2]);
            put(" drv="); putx(okp(b, 0xA0) ? rdf(b + 0x10) : 0); put(" mine="); putn(a == g_send_car); put(" gate="); putn(g_gating); put(" cs="); putn(g_cs_replay_hold); put("\r\n");
        }
        for (int q = 0; q < 3; q++) { fw[k][q] = w[q]; ap[k][q] = p[q]; }
    }
}
static void car_recv(void *buf, int len) {
    pkt_car *c = (pkt_car *)buf;
    static u32 last_seq;
    if (len != (int)sizeof(pkt_car) || c->seq <= last_seq) return;
    last_seq = c->seq;
    if (g_reload_t || c->epoch != (g_role == 0 ? g_epoch : g_host_epoch)) {   /* from before a retry */
        static u32 lastlog; if (GetTickCount() - lastlog > 5000) { lastlog = GetTickCount(); put("CAR: dropped, epoch "); putn(c->epoch); put(" mine "); putn(g_role == 0 ? g_epoch : g_host_epoch); put(" reload="); putn(g_reload_t ? 1 : 0); put("\r\n"); }
        return;
    }
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m || !rdf(m + 0xE4)) return;   /* 0.186: in the menu (the client quit first: its cars were freed, the host still streamed) */
    if (g_cm_hold_t) return;   /* 0.252: between CHANGE_MISSION and the new scene */
    if (g_role == 0) {   /* 0.317: the client reports "my" race car (a load seated it there): never follow my own race car */
        u32 me0 = rdf(m + 0xE4), mc0 = me0 ? rdf(me0 + 0x98) : 0;
        if (mc0 && car_hash(mc0) == c->hash && race_listed(mc0)) {
            for (int i = 0; i < 4; i++) if (g_rc[i].actor == mc0) { g_rc[i].actor = 0; g_rc[i].last_rx = 0; }
            if (g_pup_car == mc0) g_pup_car = 0;
            static u32 nl; if (nl++ < 5) put("CAR: the client reports my race car: ignored\r\n");
            return;
        }
    }
    int slot = -1;
    for (int i = 0; i < 4; i++) if (g_rc[i].actor && g_rc[i].hash == c->hash) { slot = i; break; }
    {   /* which car the peer sits in, and for how long (decides who drives) — needs the actor: by slot, or my own car */
        u32 me = rdf(m + 0xE4), mc = me ? rdf(me + 0x98) : 0, pc = slot >= 0 ? g_rc[slot].actor : 0;
        if (!pc && mc && car_hash(mc) == c->hash) pc = mc;
        if (pc) { g_peer_car = pc; g_peer_car_t = GetTickCount(); g_peer_incar = c->incar; g_peer_seat = c->seat; }
    }
    g_pup_ride = c->flags & 1; g_pup_seat = c->seat;
    if (slot >= 0 && (c->flags & 1)) {   /* the peer rides in a car I drive: only seat the puppet */
        g_pup_car = g_rc[slot].actor; g_pup_car_t = GetTickCount(); for (int k = 0; k < 3; k++) g_pup_loc[k] = c->loc[k];
        return;
    }
    if (slot < 0) {
        static u32 acts[1024]; u32 n = npc_list(m, acts, 1024), found = 0;
        if ((c->hash & 0xFF000000u) == 0x7E000000u) {   /* 0.102: a taken traffic car, by the record it came from */
            found = cnv_car(0x7F000000u | (c->hash & 0xFFFFFFu));
            static u32 logged; if (logged++ < 10) { put("CAR: peer drives taken traffic car "); putx(c->hash); put(found ? " (have it)\r\n" : " (do not have it)\r\n"); }
        }
        if ((c->hash & 0xFF000000u) == 0x7F000000u) {   /* 0.101: a traffic car, by its record */
            found = trf_rec_car(c->hash);
            if (found) {
                static u32 logged; if (logged++ < 10) { put("CAR: peer drives traffic record "); putx(c->hash); put("\r\n"); }
                u32 e = trf_rec_ptr(c->hash);
                /* still my traffic's (AI driver aboard): take it out of the traffic the way the game does when a player
                   takes one (0x4B8480: off the active list, driver out of seat 0); the client's mirror detaches it itself */
                if (g_role == 0 && e && *(u8 *)e && !*(u8 *)(e + 0x14D)) {
                    u32 drv = ((u32(THISCALL *)(u32))0x004B8480u)(found);
                    put("CAR: host took traffic car out of the traffic for the peer, driver "); putx(drv); put("\r\n");
                }
            }
        }
        for (u32 i = 0; i < n; i++) if (rdf(acts[i] + 0x10) == 4 && car_hash(acts[i]) == c->hash) { found = acts[i]; break; }
        if (!found) {   /* not in the actor list (garage cars g_car_*): find it through its door points on the usable list —
                           every item there that holds a pointer to a car (vtable 0x623618) */
            u32 lb = rdf(m + 0x29F0), le = rdf(m + 0x29F4);
            if (lb && le > lb && (le - lb) / 4 < 8192)
                for (u32 a = lb; a < le && !found; a += 4) {
                    u32 it = rdf(a);
                    if (!it || IsBadReadPtr((void *)it, 0x40)) continue;
                    for (u32 k = 0; k < 16 && !found; k++) {
                        u32 q = rdf(it + k * 4);
                        if (q < 0x01000000u || q > 0x7FFE0000u || (q & 3) || IsBadReadPtr((void *)q, 0x70)) continue;
                        if (rdf(q) == 0x00623618u && rdf(q + 0x10) == 4 && car_hash(q) == c->hash) {
                            found = q;
                            static u32 logged; if (logged++ < 10) { put("CAR: found through the usable list (item +"); putx(k * 4); put(")\r\n"); }
                        }
                    }
                }
        }
        if (!found && g_cc_car && okp(g_cc_car, 0x2200) && rdf(g_cc_car) == 0x00623618u && car_hash(g_cc_car) == c->hash) found = (cc_in_mission(m, g_cc_car) ? g_cc_car : 0);   /* 0.182; 0.191: only while the mission still has it */
        if (!found && g_pc_car && cc_in_mission(m, g_pc_car) && (car_hash(g_pc_car) == c->hash || g_pc_hash == c->hash)) found = g_pc_car;   /* 0.198; 0.209: by the peer's hash */
        if (!found) {   /* not in the actor list (garage cars?): try the car I sit in */
            u32 me = rdf(m + 0xE4), mc = me ? rdf(me + 0x98) : 0;
            if (mc && rdf(mc + 0x10) == 4 && car_hash(mc) == c->hash) found = mc;
        }
        if (!found) {
            static u32 lastlog, lasth; if (c->hash != lasth || GetTickCount() - lastlog > 5000) { lastlog = GetTickCount(); lasth = c->hash; put("CAR: peer drives a car I do not have (list "); putn(n); put(")\r\n"); }
            if (!(c->flags & 1)) {   /* 0.198: pc_tick builds a copy of it (the game carried it over a scene change only on the peer's side) */
                g_miss_hash = c->hash; g_miss_t = GetTickCount() ? GetTickCount() : 1;
                for (int k = 0; k < 3; k++) g_miss_pos[k] = c->pos[k];
                for (int k = 0; k < 4; k++) g_miss_rot[k] = c->rot[k];
            }
            return;
        }
        if (c->flags & 1) { g_pup_car = found; g_pup_car_t = GetTickCount(); for (int k = 0; k < 3; k++) g_pup_loc[k] = c->loc[k]; return; }
        for (int i = 0; i < 4; i++) if (!g_rc[i].actor || GetTickCount() - g_rc[i].last_rx > 5000) { slot = i; break; }
        if (slot < 0) slot = 0;
        g_rc[slot].actor = found; g_rc[slot].hash = c->hash; g_rc[slot].last_rx = 0;
        put("CAR: peer drives \""); putsafe(frame_name(rdf(found + 0x68)), 30); put("\", following it\r\n");
    }
    u32 now = GetTickCount();
    g_pup_car = g_rc[slot].actor; g_pup_car_t = now; for (int k = 0; k < 3; k++) g_pup_loc[k] = c->loc[k];
    if (g_rc[slot].actor == g_send_car) return;   /* I drive it (the peer will see it rides and switch) */
    {   /* 0.348: the car can be gone under a kept slot (F3 Retry in mise08-mesto: host crash reading frame+0x80 of a
           freed car): drop the slot, the next packet finds the car again */
        u32 a = g_rc[slot].actor, f = a ? rdf(a + 0x68) : 0;
        if (!okp(a, 0x2300) || rdf(a) != 0x00623618u || !okp(f, 0x130)) {
            g_rc[slot].actor = 0; g_rc[slot].last_rx = 0; g_rc[slot].st_rx = 0; g_rc[slot].st_new = 0;
            static u32 nl; if (nl++ < 10) put("CAR: a followed car is gone (freed), slot dropped\r\n");
            return;
        }
    }
    float v[7] = {c->pos[0], c->pos[1], c->pos[2], c->rot[0], c->rot[1], c->rot[2], c->rot[3]};
    if (!g_rc[slot].last_rx || now - g_rc[slot].last_rx > 600) { for (int k = 0; k < 7; k++) g_rc[slot].a[k] = v[k]; g_rc[slot].ta = now - 33; }
    else { u32 f = rdf(g_rc[slot].actor + 0x68); float cur[7]; for (int k = 0; k < 3; k++) cur[k] = ((float *)(f + 0x80))[k]; for (int k = 0; k < 4; k++) cur[3 + k] = ((float *)(f + 0x9C))[k]; for (int k = 0; k < 7; k++) g_rc[slot].a[k] = cur[k]; g_rc[slot].ta = g_rc[slot].tb; }
    for (int k = 0; k < 7; k++) g_rc[slot].b[k] = v[k];
    if (!g_rc[slot].last_rx || now - g_rc[slot].last_rx > 600) { car_pts_save(slot); car_unlock(g_rc[slot].actor);
        { u32 pf = rdf(g_rc[slot].actor + 0x68); if (pf) for (int k = 0; k < 3; k++) g_rc[slot].park[k] = ((float *)(pf + 0x40))[k]; g_rc[slot].scanned = 0; }
        car_extras_save(slot);
        g_rc[slot].st_loads = 0; g_rc[slot].st_lastlen = 0;
        {   /* the peer is at the wheel: no "get in" here until it gets out (unless I am already inside) */
            u32 me = rdf(m + 0xE4);
            g_rc[slot].pdoors = 0;
            if (g_rc[slot].actor != g_send_car && (!me || rdf(me + 0x98) != g_rc[slot].actor)) {
                u32 a = g_rc[slot].actor, b = rdf(a + 0x21CC);
                car_doors_allow(a);   /* 0.258 */
                if (g_passenger && b && rdf(a + 0x21D0) - b >= 2 * 0xA0) {
                    /* passenger test: every door registered, then the driver's door (seat 0, item at entry 0 + 0x14) taken
                       off the usable list by hand; its mask bit stays set so the game's 0x429580(car, 0) leaves it off */
                    ((void(THISCALL *)(u32, u32))0x00429580u)(a, 0);
                    if (rdf(a + 0x21C0) & 1) {
                        ((void(THISCALL *)(u32, u32))0x0055DF10u)(m + 0x29EC, b + 0x14);
                        /* 0.288: and the passenger door's "slide to the wheel" item (+0xEC, "Front" a second time), as the
                           game's own seat code 0x41D810 does once seat 0 is taken: the client saw two "Front", the second did nothing */
                        if (item_present(m, b + 0xEC)) ((void(THISCALL *)(u32, u32))0x0055DF10u)(m + 0x29EC, b + 0xEC);
                        g_rc[slot].pdoors = 1;
                    }
                    put("CAR: peer at the wheel, driver's door closed, others open (mask "); putx(rdf(a + 0x21C0)); put(")\r\n");
                } else {
                    ((void(THISCALL *)(u32, u32))0x00429580u)(a, 1);
                    put("CAR: peer at the wheel, doors closed here\r\n");
                }
            }
        } car_pos_scan(g_rc[slot].actor); put("CAR: points="); putn(g_rc[slot].npt); put(" stream start, flags mine="); putx(rdf(g_rc[slot].actor + 0x18C)); put(" peer="); putx(c->cflags); put("\r\n"); }
    g_rc[slot].cflags = c->cflags;
    for (int k = 0; k < 8; k++) g_rc[slot].use[k] = c->use[k];
    g_rc[slot].tb = now; g_rc[slot].last_rx = now; g_rc[slot].final = 0;
    g_car_rx++;
}
/* ---- doors (actor type 6) ----
   state = door+0x70 (DOOR_GETSTATE, 0x47B790): 0 = open, 1 = closed (other values while it moves).
   DOOR_OPEN (op 0x28) calls 0x439610(door, cmd, who, 1, 1): cmd 2 opens (a locked door, +0x125, only plays its sound),
   cmd 3 closes. Each side reports doors it sees start moving or settle in a new state; the peer drives its own copy with
   the same call. Changes we caused ourselves are ignored for 2.5 s. */
static struct { u32 actor, hash, last, quiet_until, sent; } g_doors[256];
static u32 g_ndoors, g_door_mis, g_door_seq, g_door_tx, g_door_rx;
static void door_tick(u32 mission) {
    static u32 last;
    u32 now = GetTickCount();
    if (g_sock == 0xFFFFFFFFu || now - last < 50) return;
    last = now;
    if (mission != g_door_mis) { g_door_mis = mission; g_ndoors = 0; }
    static u32 acts[1024]; u32 n = npc_list(mission, acts, 1024);
    for (u32 i = 0; i < n; i++) {
        u32 a = acts[i];
        if (rdf(a + 0x10) != 6) continue;
        u32 st = rdf(a + 0x70);
        int k = -1; for (u32 j = 0; j < g_ndoors; j++) if (g_doors[j].actor == a) { k = (int)j; break; }
        if (k < 0) {
            if (g_ndoors >= 256) continue;
            k = (int)g_ndoors++;
            g_doors[k].actor = a; g_doors[k].hash = str_hash(frame_name(rdf(a + 0x68))); g_doors[k].last = st; g_doors[k].quiet_until = 0; g_doors[k].sent = st;
            continue;
        }
        u32 prev = g_doors[k].last;
        if (st == prev) continue;
        g_doors[k].last = st;
        u32 target;
        if (st == 0 || st == 1) target = st; else if (prev == 0 || prev == 1) target = 1 - prev; else continue;
        if (target == g_doors[k].sent) continue;                    /* already announced, or what the peer asked for */
        g_doors[k].sent = target;
        pkt_door d = {DOOR_MAGIC, ++g_door_seq, g_role == 0 ? g_epoch : g_host_epoch, g_doors[k].hash, target};
        for (int q = 0; q < 2; q++) sendto(g_sock, &d, sizeof(d), 0, &g_peer, sizeof(g_peer));
        if (g_door_tx++ < 200) { put("DOOR tx \""); putsafe(frame_name(rdf(a + 0x68)), 24); put("\" "); putn(prev); put(" -> "); putn(st); put(target ? " (closing)\r\n" : " (opening)\r\n"); }
    }
}
static void door_recv(void *buf, int len) {
    pkt_door *d = (pkt_door *)buf;
    static u32 last_seq;
    if (len != (int)sizeof(pkt_door) || d->seq <= last_seq) return;
    last_seq = d->seq;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!m || !me) return;
    for (u32 j = 0; j < g_ndoors; j++) if (g_doors[j].hash == d->hash) {
        u32 a = g_doors[j].actor, st = rdf(a + 0x70);
        g_doors[j].sent = d->target;
        if (g_door_rx++ < 200) { put("DOOR rx \""); putsafe(frame_name(rdf(a + 0x68)), 24); put("\" mine="); putn(st); put(" target="); putn(d->target); }
        if (st == d->target) { put(" (already)\r\n"); return; }
        u32 who = (g_role == 0 && g_proxy) ? g_proxy : me;
        int unl = 0;
        /* 0.344: a door the peer opened that is still locked here (mise07b-chuligani "vrata02": the host kicked it in,
           DOOR_LOCK 0 ran only in the host's script) only played its sound: unlock it first, then keep it unusable as
           the kick script does (DOOR_ENABLEUS 0) */
        if (d->target == 0 && !IsBadReadPtr((void *)(a + 0x125), 1) && *(u8 *)(a + 0x125)) { *(u8 *)(a + 0x125) = 0; unl = 1; put(" (unlocked)"); }
        ((void(THISCALL *)(u32, u32, u32, u32, u32))0x00439610u)(a, d->target == 0 ? 2 : 3, who, 1, 1);
        if (unl) ((void(THISCALL *)(u32, u32))0x0043ADD0u)(a, 0);
        put(" -> driven\r\n");
        return;
    }
}
/* ---- 0.51: event-driven ground weapons ----
   The list hooks (0x55DD60 add / 0x55DF10 remove) give exact events; the caller tells what happened:
     add 0x443942 = a weapon is thrown (falling item)      remove 0x44374F + add 0x44381B = it lands (new item, same place)
     remove 0x594948 = the player picks it up             remove 0x4436EA = picked up (seen while falling / by the host's Tommy)
     add 0x4700E6 = CREATEWEAPONFROMFRAME (mission weapon: per-player, left alone)
     callers outside Game.exe = us.
   Events are only queued inside the hooks; everything is done from tick(). Falling items are never freed by us (the landing
   code frees them itself); we ghost them and free their landed successor. */
#define EV_MAX 64
static struct { u32 add, item, caller; char model[40]; float pos[3]; } g_ev[EV_MAX];
static volatile u32 g_ev_n;
static void ev_push(u32 add, u32 it, u32 caller) {
    if (g_ev_n >= EV_MAX) return;
    u32 i = g_ev_n;
    const char *b = item_model(it);
    g_ev[i].add = add; g_ev[i].item = it; g_ev[i].caller = caller;
    int k = 0; if (b) for (; k < 39 && b[k]; k++) g_ev[i].model[k] = b[k]; g_ev[i].model[k] = 0;
    float *w = (float *)(rdf(it + 0x18) + 0x40); for (k = 0; k < 3; k++) g_ev[i].pos[k] = w[k];
    g_ev_n = i + 1;
}
static struct { u32 id, item, doomed, landed; } g_tr[MAX_SHARED];   /* host: tracked shared weapons */
static u32 g_ntr;
static u32 g_kill[32], g_nkill;          /* items to free from tick (landed successors of things that must go) */
static u32 g_doom_from[32], g_ndoom;     /* falling items whose successor must be freed */
static u32 g_last_land_from;
static struct { char model[40]; float pos[3]; u32 t; } g_ptake;   /* client: a take waiting for the mirror */
static int tr_find_item(u32 it) { for (u32 i = 0; i < g_ntr; i++) if (g_tr[i].item == it) return (int)i; return -1; }
static int doom_has(u32 it) { for (u32 i = 0; i < g_ndoom; i++) if (g_doom_from[i] == it) return 1; return 0; }
static void doom_add(u32 it) { if (!doom_has(it) && g_ndoom < 32) g_doom_from[g_ndoom++] = it; }
static void doom_del(u32 it) { for (u32 i = 0; i < g_ndoom; i++) if (g_doom_from[i] == it) { g_doom_from[i] = g_doom_from[--g_ndoom]; return; } }
static void items_send_list(void) {
    static pkt_items pk;
    pk.magic = ITEM_MAGIC; pk.seq++; pk.epoch = g_epoch; pk.count = 0;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    for (u32 i = 0; i < g_ntr && pk.count < MAX_SHARED; i++) {
        if (g_tr[i].doomed || !item_present(m, g_tr[i].item)) continue;
        item_ent *e = &pk.e[pk.count++]; e->id = g_tr[i].id; item_fill(g_tr[i].item, e);
    }
    sendto(g_sock, &pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
}
static void scene_caches_reset(void) {
    g_scene_gen++;
    g_nc_n = 0; g_nc_built = 0; g_nc_mission = 0;
    g_drv_mis = 0; for (int i = 0; i < DRVN; i++) g_drv_act[i] = 0;
    g_trf_mission = 0; g_trf_m = 0;
    g_door_mis = 0; g_ndoors = 0;
    g_pc_car = 0; g_pc_hash = 0; g_miss_t = 0;
    put("scene: NPC / driver / traffic / door lists dropped (scene "); putn(g_scene_gen); put(")\r\n");
}
static void items_tick(u32 mission) {
    static u32 last, mis;
    u32 now = GetTickCount();
    if (!g_items_on || g_sock == 0xFFFFFFFFu) return;
    static u32 lgen; if (mission != mis || lgen != g_scene_gen) { mis = mission; lgen = g_scene_gen; g_ntr = 0; g_nkill = 0; g_ndoom = 0; g_nmir = 0; g_nmine = 0; g_ev_n = 0; g_last_land_from = 0; put("ITEMS: new mission, item tracking reset\r\n"); }
    u32 me = rdf(mission + 0xE4);
    if (now - last >= 150) { last = now; held_scan(mission, me); }
    /* drain the event queue */
    u32 n = g_ev_n;
    for (u32 i = 0; i < n; i++) {
        u32 add = g_ev[i].add, it = g_ev[i].item, c = g_ev[i].caller;
        const char *b = g_ev[i].model;
        int ours = c >= 0x10000000u;
        if (!b[0] || ours) continue;
        if (add && c == 0x00443942u) {                       /* thrown */
            int vt = van_take(b);
            int mine = vt == 2;
            if (!mine && me && rdf(me + 0x68)) {             /* fall back to distance from my Tommy */
                float *mp = (float *)(rdf(me + 0x68) + 0x40), dx = mp[0] - g_ev[i].pos[0], dz = mp[2] - g_ev[i].pos[2];
                if (dx * dx + dz * dz < 4.0f && g_my_held_prev[0] && lstrcmpiA(g_my_held_prev, b) == 0) mine = 1;
            }
            put("ITEMS: thrown \""); putsafe(b, 39); put(mine ? "\" by my Tommy" : "\" by someone");
            if (g_role == 0) {
                if (g_ntr < MAX_SHARED) { g_tr[g_ntr].id = g_next_id++; g_tr[g_ntr].item = it; g_tr[g_ntr].doomed = 0; g_tr[g_ntr].landed = 0; g_ntr++; put(" -> shared #"); putn(g_next_id - 1); }
            } else {
                if (item_present(mission, it)) item_ghost(it);   /* our copy must not exist: the host's is the real one */
                doom_add(it);
                if (mine) {
                    pkt_item1 d; d.magic = ITEM_DROP; d.seq = ++g_dead_seq; d.epoch = g_host_epoch; d.id = 0;
                    int k = 0; for (; k < 39 && b[k]; k++) d.e.model[k] = b[k]; d.e.model[k] = 0;
                    d.e.wid = *(u16 *)(it + 0x28); d.e.ammo1 = rdf(it + 0x2C); d.e.ammo2 = rdf(it + 0x30);
                    for (k = 0; k < 3; k++) d.e.pos[k] = g_ev[i].pos[k];
                    for (k = 0; k < 4; k++) d.e.rot[k] = ((float *)(rdf(it + 0x18) + 0x9C))[k];
                    u32 mf = me ? rdf(me + 0x68) : 0;
                    if (mf) d.e.pos[1] = ((float *)(mf + 0x40))[1] + 0.05f;
                    for (int q = 0; q < 3; q++) sendto(g_sock, &d, sizeof(d), 0, &g_peer, sizeof(g_peer));
                    put(" -> sent to the host");
                }
                put(" -> ghosted here");
            }
            put("\r\n");
        } else if (!add && c == 0x0044374Fu) {                /* landing: the falling item goes ... */
            g_last_land_from = it;
        } else if (add && c == 0x0044381Bu) {                 /* ... and its landed copy comes */
            u32 from = g_last_land_from; g_last_land_from = 0;
            int t = tr_find_item(from);
            if (g_role == 0 && t >= 0) {
                g_tr[t].item = it; g_tr[t].landed = 1;
                if (g_tr[t].doomed) { if (g_nkill < 32) g_kill[g_nkill++] = it; put("ITEMS: taken weapon landed -> freeing it\r\n"); g_tr[t] = g_tr[--g_ntr]; }
            } else if (doom_has(from)) {
                doom_del(from);
                item_ghost(it); if (g_nkill < 32) g_kill[g_nkill++] = it;
            }
        } else if (!add && (c == 0x00594948u || c == 0x004436EAu)) {   /* picked up */
            if (g_role == 0) {
                int t = tr_find_item(it);
                if (t >= 0) { put("ITEMS: shared #"); putn(g_tr[t].id); put(" picked up on the host\r\n"); g_tr[t] = g_tr[--g_ntr]; }
            } else {
                for (u32 j = 0; j < g_nmir; j++) if (g_mir_item[j] == it) {
                    pkt_item1 tk; tk.magic = ITEM_TAKEN; tk.seq = ++g_dead_seq; tk.epoch = g_host_epoch; tk.id = g_mir_id[j];
                    for (int q = 0; q < 3; q++) sendto(g_sock, &tk, sizeof(tk), 0, &g_peer, sizeof(g_peer));
                    put("ITEMS: took shared #"); putn(g_mir_id[j]); put(", told the host\r\n");
                    g_mir_id[j] = g_mir_id[g_nmir - 1]; g_mir_item[j] = g_mir_item[g_nmir - 1]; g_nmir--;
                    break;
                }
                if (doom_has(it)) {
                    /* the client picked up its own ghosted copy (pick-up goes by the frame, so the ghost is still reachable):
                       count it as taking the host's copy of that weapon */
                    int best = -1; float bd = 9.0f;
                    for (u32 j = 0; j < g_nmir; j++) {
                        if (!item_present(mission, g_mir_item[j])) continue;
                        const char *mb = item_model(g_mir_item[j]);
                        if (!mb || lstrcmpiA(mb, b) != 0) continue;
                        float *w = (float *)(rdf(g_mir_item[j] + 0x18) + 0x40), dx = w[0] - g_ev[i].pos[0], dz = w[2] - g_ev[i].pos[2];
                        if (dx * dx + dz * dz < bd) { bd = dx * dx + dz * dz; best = (int)j; }
                    }
                    if (best >= 0) {
                        pkt_item1 tk; tk.magic = ITEM_TAKEN; tk.seq = ++g_dead_seq; tk.epoch = g_host_epoch; tk.id = g_mir_id[best];
                        for (int q = 0; q < 3; q++) sendto(g_sock, &tk, sizeof(tk), 0, &g_peer, sizeof(g_peer));
                        item_remove(mission, g_mir_item[best]);
                        put("ITEMS: picked up my own ghost -> took shared #"); putn(g_mir_id[best]); put(" instead\r\n");
                        g_mir_id[best] = g_mir_id[g_nmir - 1]; g_mir_item[best] = g_mir_item[g_nmir - 1]; g_nmir--;
                    } else {
                        int k = 0; for (; k < 39 && b[k]; k++) g_ptake.model[k] = b[k]; g_ptake.model[k] = 0;
                        for (k = 0; k < 3; k++) g_ptake.pos[k] = g_ev[i].pos[k];
                        g_ptake.t = now;
                        put("ITEMS: picked up my own ghost before the host's copy arrived -> will take it on arrival\r\n");
                    }
                }
                doom_del(it);
            }
        }
    }
    g_ev_n = 0;
    /* free what must go (landed items only, so it is safe here) */
    for (u32 i = 0; i < g_nkill; i++) item_remove(mission, g_kill[i]);
    g_nkill = 0;
    if (g_role == 0) {
        for (u32 i = 0; i < g_ntr; ) if (!g_tr[i].doomed && !item_present(mission, g_tr[i].item)) g_tr[i] = g_tr[--g_ntr]; else i++;
        static u32 lastsend; if (now - lastsend >= 150) { lastsend = now; items_send_list(); }
    }
}
static void items_recv(void *buf, int len) {
    u32 magic = *(u32 *)buf;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m || !g_items_on) return;
    if (magic == ITEM_MAGIC && g_role == 1 && len == (int)sizeof(pkt_items)) {
        static u32 last_seq; pkt_items *pk = (pkt_items *)buf;
        if (pk->seq <= last_seq || pk->epoch != g_host_epoch || pk->count > MAX_SHARED) return;
        last_seq = pk->seq;
        for (u32 i = 0; i < pk->count; i++) {
            int have = -1; for (u32 j = 0; j < g_nmir; j++) if (g_mir_id[j] == pk->e[i].id) { have = (int)j; break; }
            pk->e[i].model[39] = 0;
            if (have >= 0) {                                     /* keep the mirror where the host's copy lies */
                u32 mi = g_mir_item[have];
                if (!item_present(m, mi)) continue;
                u32 f = rdf(mi + 0x18); float *w = (float *)(f + 0x40), *p = pk->e[i].pos;
                float dx = w[0] - p[0], dy = w[1] - p[1], dz = w[2] - p[2];
                if (dx * dx + dy * dy + dz * dz > 0.01f) {
                    ((frame_set_pos_t)FN_SET_POS)(f, p); ((frame_set_rot_t)FN_SET_ROT)(f, pk->e[i].rot); ((frame_update_t)vfn(f, 0x18))(f);
                    float *ip = (float *)mi; ip[0] = p[0]; ip[1] = p[1]; ip[2] = p[2];
                }
                continue;
            }
            if (g_ptake.t && GetTickCount() - g_ptake.t < 3000 && lstrcmpiA(g_ptake.model, pk->e[i].model) == 0) {
                float dx = g_ptake.pos[0] - pk->e[i].pos[0], dz = g_ptake.pos[2] - pk->e[i].pos[2];
                if (dx * dx + dz * dz < 9.0f) {           /* already picked up here: take it instead of mirroring */
                    pkt_item1 tk; tk.magic = ITEM_TAKEN; tk.seq = ++g_dead_seq; tk.epoch = g_host_epoch; tk.id = pk->e[i].id;
                    for (int q = 0; q < 3; q++) sendto(g_sock, &tk, sizeof(tk), 0, &g_peer, sizeof(g_peer));
                    put("ITEMS: shared #"); putn(pk->e[i].id); put(" was already picked up here -> taken\r\n");
                    g_ptake.t = 0;
                    continue;
                }
            }
            if (g_nmir >= MAX_SHARED) continue;
            u32 it = item_spawn(m, &pk->e[i]);
            put("ITEMS: mirror shared #"); putn(pk->e[i].id); put(" \""); putsafe(pk->e[i].model, 39); put(it ? "\" built\r\n" : "\" FAILED\r\n");
            if (it) { g_mir_id[g_nmir] = pk->e[i].id; g_mir_item[g_nmir++] = it; }
        }
        u32 w = 0;
        for (u32 j = 0; j < g_nmir; j++) {
            int still = 0; for (u32 i = 0; i < pk->count; i++) if (pk->e[i].id == g_mir_id[j]) { still = 1; break; }
            if (still) { g_mir_id[w] = g_mir_id[j]; g_mir_item[w++] = g_mir_item[j]; continue; }
            item_remove(m, g_mir_item[j]);
            put("ITEMS: shared #"); putn(g_mir_id[j]); put(" gone on the host, mirror removed\r\n");
        }
        g_nmir = w;
    } else if (magic == ITEM_DROP && g_role == 0 && len == (int)sizeof(pkt_item1)) {
        static u32 last_seq; pkt_item1 *d = (pkt_item1 *)buf;
        if (d->seq <= last_seq) return;
        last_seq = d->seq;
        if (d->epoch != g_epoch || g_ntr >= MAX_SHARED) return;
        d->e.model[39] = 0;
        u32 it = item_spawn(m, &d->e);
        put("ITEMS: client dropped \""); putsafe(d->e.model, 39); put(it ? "\" -> spawned here, shared\r\n" : "\" -> spawn FAILED\r\n");
        if (it) { g_tr[g_ntr].id = g_next_id++; g_tr[g_ntr].item = it; g_tr[g_ntr].doomed = 0; g_tr[g_ntr].landed = 1; g_ntr++; }
    } else if (magic == ITEM_TAKEN && g_role == 0 && len == (int)sizeof(pkt_item1)) {
        static u32 last_seq; pkt_item1 *t = (pkt_item1 *)buf;
        if (t->seq <= last_seq) return;
        last_seq = t->seq;
        for (u32 i = 0; i < g_ntr; i++) if (g_tr[i].id == t->id) {
            put("ITEMS: client took shared #"); putn(t->id);
            if (g_tr[i].landed) { item_remove(m, g_tr[i].item); g_tr[i] = g_tr[--g_ntr]; put(", removed here\r\n"); }
            else { item_ghost(g_tr[i].item); g_tr[i].doomed = 1; put(", still falling: ghosted, freed when it lands\r\n"); }
            break;
        }
    }
}
/* diagnostic: weapon models (base name starting with '2', e.g. 2c1911.i3d) anywhere in the scene's frame tree. Every 2 s,
   logs the ones that appear or vanish, with their parent's name, to learn how a dropped weapon lives in the scene. */
static u32 g_gw_cur[128], g_gw_n, g_gw_budget;
static void gw_walk(u32 f, int depth) {
    for (u32 c = f; c && g_gw_budget; c = rdf(c + 0x12C)) {
        g_gw_budget--;
        if (rdf(c + 0x110) == 9) {
            const char *mdl = (const char *)rdf(c + 0x154);
            if (mdl && !IsBadReadPtr(mdl, 8)) {
                const char *b = mdl; for (const char *q = mdl; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
                if (b[0] == '2' && g_gw_n < 128) g_gw_cur[g_gw_n++] = c;
            }
        }
        u32 ch = rdf(c + 0x124);
        if (ch && depth < 24) gw_walk(ch, depth + 1);
    }
}
static void ground_watch(u32 mission) {
    static u32 last, mis, prev[128], np;
    u32 now = GetTickCount();
    if (now - last < 2000) return;
    last = now;
    u32 g = rdf(0x0063788Cu), scene = g ? rdf(g + 0x10) : 0, root = scene ? rdf(scene + 0x210) : 0;
    if (!root) return;
    g_gw_n = 0; g_gw_budget = 40000;
    gw_walk(rdf(root + 0x124), 0);
    if (mission != mis) { mis = mission; np = 0; put("GROUND: "); putn(g_gw_n); put(" weapon models in the scene at start"); put(g_gw_budget ? "\r\n" : " (walk budget hit)\r\n"); }
    for (u32 i = 0; i < g_gw_n; i++) {
        int seen = 0; for (u32 j = 0; j < np; j++) if (prev[j] == g_gw_cur[i]) { seen = 1; break; }
        if (seen) continue;
        u32 f = g_gw_cur[i], par = rdf(f + 0x120); float *w = (float *)(f + 0x40);
        put("GROUND + "); putx(f); put(" \""); putsafe(frame_name(f), 30); put("\" model=\""); putsafe((const char *)rdf(f + 0x154), 40);
        put("\" parent=\""); putsafe(par ? frame_name(par) : "-", 30); put("\" fl="); putx(rdf(f + 0xAC));
        put(" w="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); put("\r\n");
    }
    for (u32 j = 0; j < np; j++) {
        int still = 0; for (u32 i = 0; i < g_gw_n; i++) if (g_gw_cur[i] == prev[j]) { still = 1; break; }
        if (!still) { put("GROUND - "); putx(prev[j]); put("\r\n"); }
    }
    np = 0; for (u32 i = 0; i < g_gw_n; i++) prev[np++] = g_gw_cur[i];
}
/* diagnostic for world items: log actors that appear or disappear after the first scan of a mission (type, name, model, pos) */
static void actor_watch(u32 mission) {
    static u32 last, mis, prev[1024], np, logged;
    u32 now = GetTickCount();
    if (now - last < 500) return;
    last = now;
    static u32 cur[1024]; u32 n = npc_list(mission, cur, 1024);
    if (mission != mis) { mis = mission; np = 0; for (u32 i = 0; i < n; i++) prev[np++] = cur[i]; put("WATCH: "); putn(n); put(" actors at start\r\n"); return; }
    for (u32 i = 0; i < n && logged < 400; i++) {
        int seen = 0; for (u32 j = 0; j < np; j++) if (prev[j] == cur[i]) { seen = 1; break; }
        if (seen) continue;
        u32 a = cur[i], f = rdf(a + 0x68);
        const char *mdl = f ? (const char *)rdf(f + 0x154) : 0;
        put("WATCH + type="); putn(rdf(a + 0x10)); put(" actor="); putx(a); put(" \""); putsafe(f ? frame_name(f) : "-", 30);
        put("\" model=\""); putsafe(mdl && !IsBadReadPtr(mdl, 1) ? mdl : "-", 40); put("\"");
        if (f) { float *w = (float *)(f + 0x40); put(" w="); putf(w[0]); put(" "); putf(w[1]); put(" "); putf(w[2]); }
        put("\r\n"); logged++;
    }
    for (u32 j = 0; j < np && logged < 400; j++) {
        int still = 0; for (u32 i = 0; i < n; i++) if (cur[i] == prev[j]) { still = 1; break; }
        if (!still) { put("WATCH - actor="); putx(prev[j]); put("\r\n"); logged++; }
    }
    np = 0; for (u32 i = 0; i < n; i++) prev[np++] = cur[i];
}
static void phit_recv(void *buf, int len) {
    pkt_hit *h = (pkt_hit *)buf;
    static u32 last_seq;
    if (len != (int)sizeof(pkt_hit) || h->magic != PHIT_MAGIC || h->seq <= last_seq) return;
    last_seq = h->seq; g_phit_rx++;
    if (g_role != 1) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    h->name[31] = 0;
    put("PHIT rx #"); putn(h->seq); put(" by \""); putsafe(h->name, 31); put("\"");
    if (!me) { put(" -> no player here\r\n"); return; }
    /* 0.306: the race (host authority, the client only waits): the host's race cars run over my proxy on the track
       (0.305: "racing_car12" killed the client standing by): no damage from them */
    { const char *hn = h->name; if (hn[0] == 'r' && hn[1] == 'a' && hn[2] == 'c' && hn[3] == 'i' && hn[4] == 'n' && hn[5] == 'g' && hn[6] == '_') { put(" -> a race car: ignored\r\n"); return; } }
    float before = *(float *)(me + 0x644);
    ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))vfn(me, 0x7C))(
        me, h->a2, (h->has & 1) ? (u32)h->v3 : 0, (h->has & 2) ? (u32)h->v4 : 0, h->a5, h->a6, 0, h->a8, (h->has & 4) ? (u32)h->v9 : 0);
    put(" -> my energy "); putf(before); put(" -> "); putf(*(float *)(me + 0x644)); put("\r\n");
}
static void install_hit_hook(void) {
    u32 cur = *(u32 *)HUMAN27_VT_HIT, old;
    if (cur != 0x00507ED0u) { put("hit hook: slot holds "); putx(cur); put(", expected 0x507ed0: not installed\r\n"); return; }
    g_hit_orig = cur;
    if (!VirtualProtect((void *)HUMAN27_VT_HIT, 4, 0x04, &old)) { put("hit hook: VirtualProtect failed\r\n"); return; }
    *(u32 *)HUMAN27_VT_HIT = (u32)human27_hit;
    VirtualProtect((void *)HUMAN27_VT_HIT, 4, old, &old);
    put("hit hook: type-27 Hit (vtable 0x625090 +0x7C) hooked\r\n");
}

/* ---- 0.158: lobby ----
   A small window of our own on top of the game (its own thread, like the "Waiting for host" overlay): "Host" or "Join".
   The role is no longer the launch order: the choice binds the port (host base, client base+1, 127.0.0.1 for now) and
   installs the role's own hooks (host: player hooks, arrest, crime text; client: no chase cars). Both send "MLB1" hellos;
   when the host picks New Game in the main menu (modal 0x5EBA40 from 0x5BEE7F, result 0x12) it tells the client, whose
   own main menu then ends with the same result (written into the modal result 0x6BD8A8, as the game-over menu does), so
   both start the new game together; the intro cutscene then starts together and is skipped together (0.155..0.157). */
typedef struct { u32 magic, kind, role, flags; char name[24]; } pkt_lb;   /* 0.161: + player name */   /* kind 1 hello, 2 start new game */
static volatile u32 g_lb_peer_t, g_lb_peer_role = 9, g_lb_start_pending, g_lb_done, g_lb_bindfail, g_lb_host_loaded;
static char g_lb_name[24] = "Player", g_lb_ip[24] = "127.0.0.1", g_lb_port[8] = "27801", g_peer_name[24];
static HANDLE g_lb_wnd, g_lb_status, g_lb_bhost, g_lb_bjoin;
static void client_role_patches(void) {
    u8 *p = (u8 *)0x004B8940u; u32 old;   /* 0.126: the police's chase-car maker off on the client */
    if (p[0] == 0x6A && p[1] == 0xFF && VirtualProtect(p, 3, 0x40, &old)) {
        p[0] = 0xC2; p[1] = 0x10; p[2] = 0x00; VirtualProtect(p, 3, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 3);
        put("police: client chase cars off (0x4B8940 -> ret 0x10)\r\n");
    } else put("police: 0x4B8940 unexpected bytes\r\n");
    /* 0.457 (user): the client wanted and armed: a foot cop seeing it made new cops at its spot, again and again (0.456
       log: 35 "p_traff_elem" humans built by 0x450281, one every ~330 ms). 0x44FDE0 (called only from the police
       manager, 0x49FAE7) builds those foot cops from the traffic elements; ret 0x10 on the client, as the chase cars. */
    u8 *q = (u8 *)0x0044FDE0u;
    if (q[0] == 0x6A && q[1] == 0xFF && q[2] == 0x68 && VirtualProtect(q, 3, 0x40, &old)) {
        q[0] = 0xC2; q[1] = 0x10; q[2] = 0x00; VirtualProtect(q, 3, old, &old); FlushInstructionCache(GetCurrentProcess(), q, 3);
        put("police: client foot cop spawner off (0x44FDE0 -> ret 0x10)\r\n");
    } else put("police: 0x44FDE0 unexpected bytes\r\n");
}
/* 0.217: co-op saves in their own folder. The game builds every save path from three .rdata strings: 0x6395F4
   "savegame\\mafia%03d.sav" (profiles: list 0x605260, load 0x6057F0, write 0x6059F0), 0x63960C "savegame"
   (CreateDirectory in 0x6055C0) and 0x639618 "savegame\\mafia%03d.%03d" (slots: list 0x605B20, read 0x606020,
   load 0x606150, delete 0x605740, autosave). In co-op (a Host/Join role) they read "savecoop"; leaving the lobby
   puts "savegame" back. The first time, each profile file is copied over so the profile exists there too. */
static int g_save_coop;
static void save_dir(int coop) {
    static const u32 site[3] = { 0x006395F4u, 0x0063960Cu, 0x00639618u };
    /* 0.337: the client has a folder of its own ("savecocl"): since 0.334 it writes the mission autosaves too, and two
       games on one PC (the test copy) shared "savecoop": the host's Retry loaded the client's file -> host crash in the
       save load (0x606150 .. memcpy to 0). On two PCs nothing changes. */
    const char *w = coop ? (g_role == 1 ? "savecocl" : "savecoop") : "savegame";
    if (g_save_coop == coop) return;
    for (int i = 0; i < 3; i++) {
        char *p = (char *)site[i]; u32 old;
        if (!(p[0] == 's' && p[1] == 'a' && p[2] == 'v' && p[3] == 'e' && ((p[4] == 'g' && p[5] == 'a' && p[6] == 'm' && p[7] == 'e') || (p[4] == 'c' && p[5] == 'o' && p[6] == 'o' && p[7] == 'p') || (p[4] == 'c' && p[5] == 'o' && p[6] == 'c' && p[7] == 'l')))) {
            put("SAVE: folder string "); putx(site[i]); put(" unexpected, saves NOT redirected\r\n"); return;
        }
        if (!VirtualProtect(p, 8, 0x04, &old)) { put("SAVE: VirtualProtect failed\r\n"); return; }
        for (int k = 0; k < 8; k++) p[k] = w[k];
        VirtualProtect(p, 8, old, &old);
    }
    g_save_coop = coop;
    if (coop) {
        CreateDirectoryA(w, 0);
        char a[24], b[24]; const char *t = "savegame\\mafia000.sav";
        for (int k = 0; k < 22; k++) a[k] = b[k] = t[k];
        b[4] = w[4]; b[5] = w[5]; b[6] = w[6]; b[7] = w[7];
        for (int n = 0; n < 16; n++) {
            a[15] = b[15] = (char)('0' + n / 10); a[16] = b[16] = (char)('0' + n % 10);
            if (CopyFileA(a, b, 1)) { put("SAVE: profile "); put(a); put(" copied to the co-op folder\r\n"); }
        }
    }
    put("SAVE: saves -> "); put(w); put("\\\r\n");
}
static int g_role_fixed = -1;   /* 0.167: the role's game hooks stay once installed: the other role needs a restart */
static int role_commit(int role, const char *why) {
    if (g_role >= 0 || role < 0 || role > 1) return g_role == role;
    if (g_role_fixed >= 0 && g_role_fixed != role) { put("LOBBY: the other role needs a game restart\r\n"); return 0; }
    g_role = role;
    net_init();
    if (g_sock == 0xFFFFFFFFu) { put("LOBBY: port taken, "); put(role == 0 ? "there is a host here already" : "there is a client here already"); put("\r\n"); g_role = -1; g_lb_bindfail = 1; return 0; }
    g_net_started = 1;
    put("LOBBY: I am the "); put(role == 0 ? "host" : "client"); put(" ("); put(why); put(")\r\n");
    save_dir(1);   /* 0.217 */
    if (g_role_fixed < 0) {
        g_role_fixed = role;
        if (role == 0) { install_player_hooks(); install_ar_hooks(); install_tx_hooks(); }
        else { client_role_patches(); install_player_hooks(); }   /* 0.447: the client too (BRIDGE); proxy branches stay host-only */
    }
    flush();
    return 1;
}
static void lb_send(u32 kind) {
    if (g_sock == 0xFFFFFFFFu || g_role < 0) return;
    if (!g_peer.port) return;   /* host: no client yet */
    pkt_lb pk = { LB_MAGIC, kind, (u32)g_role, (u32)(g_menu_open ? 1 : 0), {0} };
    for (int k = 0; k < 23 && g_lb_name[k]; k++) pk.name[k] = g_lb_name[k];
    sendto(g_sock, (const char *)&pk, sizeof(pk), 0, &g_peer, sizeof(g_peer));
}
static void lb_recv(void *buf, int len, void *fromp) {
    if (len != (int)sizeof(pkt_lb)) return;
    pkt_lb *pk = (pkt_lb *)buf;
    sockaddr_in *from = (sockaddr_in *)fromp;
    if (g_role == 0 && g_lobby_on && from && pk->role == 1 && (g_peer.addr != from->addr || g_peer.port != from->port)) {
        g_peer = *from;
        put("LOBBY: a client joined from "); putn(from->addr & 255); put("."); putn((from->addr >> 8) & 255); put("."); putn((from->addr >> 16) & 255); put("."); putn(from->addr >> 24);
        put(":"); putn(((from->port & 255) << 8) | (from->port >> 8)); put("\r\n");
    }
    { int k = 0; for (; k < 23 && pk->name[k]; k++) g_peer_name[k] = pk->name[k]; g_peer_name[k] = 0; }
    if (g_lb_peer_role != pk->role) { put("LOBBY: the other player is the "); put(pk->role == 0 ? "host" : "client"); put("\r\n"); }
    g_lb_peer_t = GetTickCount(); g_lb_peer_role = pk->role;
    if (pk->kind == 3 && g_role == 1 && !g_lb_host_loaded) { g_lb_host_loaded = 1; put("LOBBY: the host is loading a save\r\n"); }
    if (pk->kind == 2 && g_role == 1 && !g_lb_done && !g_lb_start_pending) { g_lb_start_pending = 1; put("LOBBY: the host started a new game\r\n"); }
}
/* 0.159 diagnostic: the main menu's items (menus come from tables\menu\<name>.mnu in the DTA archives; the menu
   object keeps its items at +0x14..+0x18, item +4 = id (the result), +8 = flags 0x20 shown, 0x10 selectable) */
static void menu_dump(u32 obj) {
    static u32 done, tried; if (done >= 3 || tried >= 3) return;
    tried++;
    if (!okp(obj, 0x30)) { put("MENUDUMP obj "); putx(obj); put(" not readable\r\n"); return; }
    u32 b = rdf(obj + 0x14), e = rdf(obj + 0x18);
    put("MENUDUMP head:"); for (int k = 0; k < 0x30; k += 4) { put(" "); putx(rdf(obj + k)); } put("\r\n");
    if (!b || e < b || (e - b) / 4 > 200) return;
    done++;
    put("MENUDUMP obj "); putx(obj); put(" vt "); putx(rdf(obj)); put(" items "); putn((e - b) / 4); put("\r\n");
    for (u32 a = b; a < e; a += 4) {
        u32 it = rdf(a); if (!okp(it, 0x80)) continue;
        put("  item "); putx(it); put(" vt "); putx(rdf(it)); put(" :");
        for (int k = 0; k < 0x80; k += 4) { put(" "); putx(rdf(it + k)); }
        put("\r\n");
    }
    flush();
}
/* ---- 0.161: the lobby inside the game's own main menu ----
   Main menu class vtable 0x625EB8: slot 1 (0x5E0690) runs once its items are loaded, slot 9 (0x5E06E0, thiscall(menu,
   item id) ret 4) runs when an item is chosen (0xF1B97 New Game -> closes the menu with 0x12 via 0x5EAE40(menu, -1, r)).
   Items are 0x40-byte objects in the vector menu+0x14..+0x1C: +4 id, +8 flags (0x20 shown, 0x10 selectable, bit 15
   enabled, bit 31 selected), +0x10 the text (UTF-16, from the text table), +0x14/+0x18 x/y, +0x1C/+0x20 w/h, +0x24/+0x28
   drawn x/y, +0x2C parent, +0x34..+0x3C children. We copy the New Game item for "Host Game", "Join Game" and six lobby
   lines, and switch pages by showing / hiding items. Text input: WM_CHAR from the game window while a field is open. */
#define MM_VT 0x00625EB8u
#define MM_NEWGAME 0x000F1B97u
#define MM_LOADGAME 0x000F1B98u
#define MM_ID_COOP 0x00077A01u
#define MM_ID_SLOT 0x00077A10u
#define MM_SLOTS 6
/* 0.165: one "Host/Join Game" line under Quit; pages reuse the menu's own lines (id + text swapped):
   coop (Host Game, Join Game, Back) -> host (name, port, Create server, Back) -> host lobby (status, New Game,
   Load Game, Back); join (name, IP, port, Join, Back) -> join lobby (status, status, Load Game, Back).
   Typing: the keyboard is polled (GetAsyncKeyState, only while our window is the foreground one) from the lobby
   thread; the field is the selected line (item flag bit 31) or the one opened with Enter. 0.161-0.164 waited for
   WM_CHAR, which the game window never gets. */
enum { PG_MAIN, PG_COOP, PG_HOST, PG_HOSTLOBBY, PG_JOIN, PG_JOINLOBBY };
static volatile u32 g_mm;
static u32 g_mm_coopit;
static u32 g_mm_col[64], g_mm_colid[64], g_mm_coltx[64], g_mm_colfl[64], g_mm_ncol;
static u32 g_mm_hid[8], g_mm_hidfl[8], g_mm_nhid;   /* 0.349: greyed main menu lines */
static char g_mm_empty[2];
static char g_mm_txt[MM_SLOTS + 1][72];
static volatile int g_page;
static u32 g_join_t;
static char *volatile g_edit;
static int g_mm_ini_read;
static float fx(u32 a) { return *(float *)a; }
static void sx_(u32 a, float v) { *(float *)a = v; }
static u32 game_new(u32 n) { return ((u32(*)(u32))0x006106FCu)(n); }
static void game_free(u32 p) { ((void(*)(u32))0x0060FCF6u)(p); }
static void vec_insert(u32 v, u32 idx, u32 val) {
    u32 *b = (u32 *)rdf(v), *e = (u32 *)rdf(v + 4), *c = (u32 *)rdf(v + 8);
    u32 n = b ? (u32)(e - b) : 0; if (idx > n) idx = n;
    if (!b || e >= c) {
        u32 cap = n * 2 + 8, *nb = (u32 *)game_new(cap * 4);
        if (!nb) return;
        for (u32 k = 0; k < n; k++) nb[k] = b[k];
        if (b) game_free((u32)b);
        b = nb; *(u32 *)v = (u32)nb; *(u32 *)(v + 8) = (u32)(nb + cap);
    }
    for (u32 k = n; k > idx; k--) b[k] = b[k - 1];
    b[idx] = val; *(u32 *)(v + 4) = (u32)(b + n + 1);
}
/* builds aside, then copies back to front: the game thread draws these strings while the lobby thread rewrites them */
static void mm_wset(char *w, const char *a, const char *b, const char *c) {
    char t[72]; int n = 0;
    for (const char *p = a; p && *p && n < 70; p++) t[n++] = *p;
    for (const char *p = b; p && *p && n < 70; p++) t[n++] = *p;
    for (const char *p = c; p && *p && n < 70; p++) t[n++] = *p;
    t[n] = 0;
    int same_ = 1; for (int k = 0; k <= n; k++) if (w[k] != t[k]) { same_ = 0; break; }
    if (same_) return;
    for (int k = n; k >= 0; k--) w[k] = t[k];
}
static u32 mm_clone(u32 src, u32 id, char *txt) {
    u32 it = game_new(0x40);
    if (!it) return 0;
    for (int k = 0; k < 0x40; k += 4) *(u32 *)(it + k) = rdf(src + k);
    *(u32 *)(it + 4) = id; *(u32 *)(it + 8) = rdf(src + 8) & 0x7FFFFFFFu;
    *(u32 *)(it + 0x10) = (u32)txt;
    *(u32 *)(it + 0x34) = 0; *(u32 *)(it + 0x38) = 0; *(u32 *)(it + 0x3C) = 0;
    u32 par = rdf(src + 0x2C);
    if (par && okp(par, 0x40)) vec_insert(par + 0x34, 0xFFFF, it);
    return it;
}
static int mm_peer(void) { return g_lb_peer_t && GetTickCount() - g_lb_peer_t < 3000; }
/* the text field of line k on this page: 0 none; kind 0 any text, 1 digits, 2 digits and dots */
static char *mm_field(int pg, int k, int *max, int *kind) {
    if ((pg == PG_HOST || pg == PG_JOIN) && k == 0) { *max = 16; *kind = 0; return g_lb_name; }
    if (pg == PG_HOST && k == 1) { *max = 5; *kind = 1; return g_lb_port; }
    if (pg == PG_JOIN && k == 1) { *max = 15; *kind = 2; return g_lb_ip; }
    if (pg == PG_JOIN && k == 2) { *max = 5; *kind = 1; return g_lb_port; }
    return 0;
}
static char *mm_active(int *max, int *kind) {
    int pg = g_page;
    if (!g_mm || (pg != PG_HOST && pg != PG_JOIN)) return 0;
    for (u32 i = 0; i < g_mm_ncol && i < MM_SLOTS; i++)
        if (rdf(g_mm_col[i] + 8) & 0x80000000u) { char *f = mm_field(pg, (int)i, max, kind); if (f) return f; }
    char *e = g_edit;
    for (int k = 0; e && k < MM_SLOTS; k++) if (mm_field(pg, k, max, kind) == e) return e;
    return 0;
}
static const char *mm_cur(char *f) { int a, b; return mm_active(&a, &b) == f ? "_" : ""; }
static int mm_label(int k, char *w) {   /* returns 1 if the line can be chosen; empty text: no line */
    static char ipport[48];
    switch (g_page) {
    case PG_COOP:
        if (k == 0) mm_wset(w, g_role_fixed == 1 ? "Host (restart game)" : "Host Game", 0, 0);
        else if (k == 1) mm_wset(w, g_role_fixed == 0 ? "Join (restart game)" : "Join Game", 0, 0);
        else if (k == 2) mm_wset(w, "Back", 0, 0);
        else mm_wset(w, 0, 0, 0);
        return 1;
    case PG_HOST:
        if (k == 0) mm_wset(w, "Name: ", g_lb_name, mm_cur(g_lb_name));
        else if (k == 1) mm_wset(w, "Port: ", g_lb_port, mm_cur(g_lb_port));
        else if (k == 2) mm_wset(w, g_lb_bindfail ? "Port in use!" : "Create server", 0, 0);
        else if (k == 3) mm_wset(w, "Back", 0, 0);
        else mm_wset(w, 0, 0, 0);
        return 1;
    case PG_HOSTLOBBY:
        if (k == 0) { if (mm_peer()) mm_wset(w, g_peer_name[0] ? g_peer_name : "Player", " joined", 0); else mm_wset(w, "Waiting for player", 0, 0); return 0; }
        if (k == 1) mm_wset(w, "New Game", 0, 0);
        else if (k == 2) mm_wset(w, "Load Game", 0, 0);
        else if (k == 3) mm_wset(w, "Back", 0, 0);
        else mm_wset(w, 0, 0, 0);
        return 1;
    case PG_JOIN:
        if (k == 0) mm_wset(w, "Name: ", g_lb_name, mm_cur(g_lb_name));
        else if (k == 1) mm_wset(w, "IP: ", g_lb_ip, mm_cur(g_lb_ip));
        else if (k == 2) mm_wset(w, "Port: ", g_lb_port, mm_cur(g_lb_port));
        else if (k == 3) mm_wset(w, "Join", 0, 0);
        else if (k == 4) mm_wset(w, "Back", 0, 0);
        else mm_wset(w, 0, 0, 0);
        return 1;
    case PG_JOINLOBBY:   /* 0.167: no Load Game here: the client only waits for the host */
        if (k == 0) {
            (void)ipport;
            if (mm_peer()) mm_wset(w, "Host: ", g_peer_name[0] ? g_peer_name : "connected", 0);
            else mm_wset(w, GetTickCount() - g_join_t > 5000 ? "No server found" : "Connecting...", 0, 0);
            return 0;
        }
        if (k == 1) { mm_wset(w, !mm_peer() ? (GetTickCount() - g_join_t > 5000 ? "Check IP and port" : "") : g_lb_host_loaded ? (g_svr_state == 1 ? "Receiving the save..." : g_svr_state >= 2 ? "Save received, loading" : "Host is loading a save") : "Waiting for host", 0, 0); return 0; }
        if (k == 2) mm_wset(w, "Back", 0, 0);
        else mm_wset(w, 0, 0, 0);
        return 1;
    }
    return 0;
}
static void mm_setflag(u32 it, u32 bit, int on);
static void mm_refresh(void) {
    if (g_page == PG_MAIN || !g_mm) return;
    for (int k = 0; k < MM_SLOTS; k++) { mm_label(k, g_mm_txt[k]); if ((u32)k < g_mm_ncol) mm_setflag(g_mm_col[k], 0x10, g_mm_txt[k][0] != 0); }
}
static void mm_setflag(u32 it, u32 bit, int on) { if (!it) return; u32 f = rdf(it + 8); *(u32 *)(it + 8) = on ? (f | bit) : (f & ~bit); }
static void mm_page(int pg, int select) {
    u32 m = g_mm; g_page = pg; g_edit = 0;
    if (!m) return;
    u32 first = 0;
    for (u32 i = 0; i < g_mm_ncol; i++) {
        u32 it = g_mm_col[i];
        if (pg == PG_MAIN) { *(u32 *)(it + 4) = g_mm_colid[i]; *(u32 *)(it + 0x10) = g_mm_coltx[i]; *(u32 *)(it + 8) = (rdf(it + 8) & 0x80000000u) | (g_mm_colfl[i] & 0x7FFFFFFFu); continue; }
        int sel = 0;
        if (i < MM_SLOTS) sel = mm_label((int)i, g_mm_txt[i]);
        int on = i < MM_SLOTS && g_mm_txt[i][0];
        *(u32 *)(it + 4) = MM_ID_SLOT + i;
        *(u32 *)(it + 0x10) = i < MM_SLOTS ? (u32)g_mm_txt[i] : (u32)g_mm_empty;
        mm_setflag(it, 0x10, on);   /* 0.168: a line without 0x10 is not drawn (0.167: the join lobby's status lines vanished) */
        if (on && sel && !first) first = MM_ID_SLOT + i;
    }
    for (u32 i = 0; i < g_mm_nhid; i++) if (okp(g_mm_hid[i], 0x40)) mm_setflag(g_mm_hid[i], 0x10, pg == PG_MAIN && (g_mm_hidfl[i] & 0x10));   /* 0.349 */
    *(u32 *)(g_mm_coopit + 0x10) = pg == PG_MAIN ? (u32)g_mm_txt[MM_SLOTS] : (u32)g_mm_empty;
    mm_setflag(g_mm_coopit, 0x10, pg == PG_MAIN);
    if (select) ((void(THISCALL *)(u32, u32))0x005EB210u)(m, pg == PG_MAIN ? MM_ID_COOP : first);
    put("LOBBY: menu page "); putn((u32)pg); put("\r\n");
}
/* lobby thread, every 30 ms */
static void mm_keys_tick(void) {
    static u8 was[256];
    int max = 0, kind = 0;
    char *f = mm_active(&max, &kind);
    int fg = g_game_hwnd && GetForegroundWindow() == g_game_hwnd && !chat_busy();
    int shift = fg && (GetAsyncKeyState(0x10) & 0x8000);
    for (int vk = 8; vk < 0xC0; vk++) {
        int ok = vk == 8 || vk == 0x20 || (vk >= 0x30 && vk <= 0x39) || (vk >= 0x41 && vk <= 0x5A) || (vk >= 0x60 && vk <= 0x69) || vk == 0x6E || vk == 0xBD || vk == 0xBE;
        if (!ok) continue;
        int down = fg && (GetAsyncKeyState(vk) & 0x8000) ? 1 : 0;
        int hit = down && !was[vk];
        was[vk] = (u8)down;
        if (!hit || !f) continue;
        int n = 0; while (f[n]) n++;
        if (vk == 8) { if (n) f[n - 1] = 0; continue; }
        char c = 0;
        if (vk >= 0x30 && vk <= 0x39) c = shift ? 0 : (char)vk;
        else if (vk >= 0x60 && vk <= 0x69) c = (char)('0' + vk - 0x60);
        else if (vk >= 0x41 && vk <= 0x5A) c = (char)(shift ? vk : vk + 32);
        else if (vk == 0x20) c = ' ';
        else if (vk == 0xBD) c = shift ? '_' : '-';
        else if (vk == 0xBE || vk == 0x6E) c = '.';
        if (!c || n >= max) continue;
        if (kind >= 1 && !((c >= '0' && c <= '9') || (kind == 2 && c == '.'))) continue;
        if (kind == 0 && c == ' ') continue;   /* names: letters, digits, - _ . (as in SA:COOP) */
        f[n] = c; f[n + 1] = 0;
    }
}
static int mm_parse_port(void) { int v = 0; for (const char *p = g_lb_port; *p; p++) v = v * 10 + (*p - '0'); return v > 0 && v < 65536 ? v : 0; }
static u32 mm_parse_ip(void) {
    u32 a = 0; int part = 0, v = -1;
    for (const char *p = g_lb_ip;; p++) {
        if (*p >= '0' && *p <= '9') { v = (v < 0 ? 0 : v) * 10 + (*p - '0'); if (v > 255) return 0; }
        else if (*p == '.' || !*p) { if (v < 0 || part > 3) return 0; a |= (u32)v << (8 * part); part++; v = -1; if (!*p) break; }
        else return 0;
    }
    return part == 4 ? a : 0;
}
static void mm_save_ini(void) {
    WritePrivateProfileStringA("coop", "name", g_lb_name, g_ini);
    WritePrivateProfileStringA("coop", "join_ip", g_lb_ip, g_ini);
    WritePrivateProfileStringA("coop", "lobby_port", g_lb_port, g_ini);
}
static void mm_toggle(char *f) { g_edit = g_edit == f ? 0 : f; }
/* ---- 0.190: Load Game together ----
   The main menu's Load Game returns 0x13; the game then loads savegame\mafia<profile>.<index> (0x606150, this 0x6D4628:
   +0x28 profile, +0x7C index; format at 0x639618) from the call at 0x5BEEAF. Host: that call goes through sv_host_load,
   which reads the file and sends it ("MSV1": header {size, crc, profile, index}, then 1 KB chunks; a thread resends what
   the client still lacks, by its "MSV2" reports). Client: writes it to the same name in its own savegame folder (the old
   file, if different, is kept once as <name>.coopbak), sets +0x28 / +0x7C and answers its main menu with 0x13. */
#define SV_CHUNK 1024
#define SV_MAX (2u << 20)
typedef struct { u32 magic, kind, a, b, c, d; u8 data[SV_CHUNK]; } pkt_sv;
typedef struct { u32 magic, crc, have, first_missing, done; } pkt_sva;
static u8 g_sv_buf[SV_MAX];
static volatile u32 g_sv_size, g_sv_crc, g_sv_prof, g_sv_idx, g_sv_first, g_sv_done, g_sv_active, g_sv_have;
static u32 g_svr_idx;   /* client: the save the host sent (0.356: declared here for the CLS code) */
static u32 crc32_buf(const u8 *p, u32 n) {
    u32 c = 0xFFFFFFFFu;
    for (u32 i = 0; i < n; i++) { c ^= p[i]; for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1))); }
    return ~c;
}
static void sv_name(char *out, u32 prof, u32 idx, const char *ext) {
    const char *pre = g_save_coop ? (g_role == 1 ? "savecocl\\mafia" : "savecoop\\mafia") : "savegame\\mafia"; int n = 0;
    for (; pre[n]; n++) out[n] = pre[n];
    out[n++] = (char)('0' + prof / 100 % 10); out[n++] = (char)('0' + prof / 10 % 10); out[n++] = (char)('0' + prof % 10); out[n++] = '.';
    out[n++] = (char)('0' + idx / 100 % 10); out[n++] = (char)('0' + idx / 10 % 10); out[n++] = (char)('0' + idx % 10);
    for (int k = 0; ext && ext[k]; k++) out[n++] = ext[k];
    out[n] = 0;
}
static u32 sv_read_file(const char *path, u8 *buf, u32 max) {   /* bytes read, or 0xFFFFFFFF */
    HANDLE h = CreateFileA(path, 0x80000000u /* GENERIC_READ */, 1 | 2, 0, 3 /* OPEN_EXISTING */, 0x80, 0);
    if (h == (HANDLE)-1 || !h) return 0xFFFFFFFFu;
    u32 sz = GetFileSize(h, 0), got = 0;
    if (sz > max) { CloseHandle(h); return 0xFFFFFFFFu; }
    while (got < sz) { u32 r = 0; if (!ReadFile(h, buf + got, sz - got, &r, 0) || !r) break; got += r; }
    CloseHandle(h);
    return got == sz ? sz : 0xFFFFFFFFu;
}
static int sv_exists(const char *path) {
    HANDLE h = CreateFileA(path, 0x80000000u, 1 | 2, 0, 3, 0x80, 0);
    if (h == (HANDLE)-1 || !h) return 0;
    CloseHandle(h); return 1;
}
static int sv_write_file(const char *path, const u8 *buf, u32 n) {
    HANDLE h = CreateFileA(path, 0x40000000u /* GENERIC_WRITE */, 0, 0, 2 /* CREATE_ALWAYS */, 0x80, 0);
    if (h == (HANDLE)-1 || !h) return 0;
    u32 w = 0; int ok = WriteFile(h, buf, n, &w, 0) && w == n;
    CloseHandle(h);
    return ok;
}
static u32 WINAPI sv_send_thread(void *arg) {
    (void)arg;
    static pkt_sv pk;
    u32 n = (g_sv_size + SV_CHUNK - 1) / SV_CHUNK, t0 = GetTickCount(), rounds = 0;
    while (!g_sv_done && GetTickCount() - t0 < 180000 && g_sock != 0xFFFFFFFFu) {
        pk.magic = SV_MAGIC; pk.kind = 0; pk.a = g_sv_size; pk.b = g_sv_crc; pk.c = g_sv_prof; pk.d = g_sv_idx;
        sendto(g_sock, &pk, 24, 0, &g_peer, sizeof(g_peer));
        u32 start = g_sv_first;
        for (u32 i = start; i < n && !g_sv_done; i++) {
            u32 off = i * SV_CHUNK, len = g_sv_size - off < SV_CHUNK ? g_sv_size - off : SV_CHUNK;
            pk.kind = 1; pk.a = i; pk.b = len; pk.c = g_sv_crc; pk.d = 0;
            for (u32 k = 0; k < len; k++) pk.data[k] = g_sv_buf[off + k];
            sendto(g_sock, &pk, (int)(24 + len), 0, &g_peer, sizeof(g_peer));
            if ((i - start) % 16 == 15) Sleep(4);
        }
        rounds++;
        Sleep(250);
    }
    put("SAVE: sender done="); putn(g_sv_done); put(" rounds="); putn(rounds); put(" t="); putn(GetTickCount() - t0); put(" ms\r\n"); flush();
    g_sv_active = 0;
    return 0;
}
static void race_save_send(u32 idx) {
    if (g_sock == 0xFFFFFFFFu || g_sv_active) { put("RACE: save not sent (busy)\r\n"); return; }
    u32 prof = rdf(0x006D4628u + 0x28);
    char path[64]; sv_name(path, prof, idx, 0);
    u32 n = sv_read_file(path, g_sv_buf, SV_MAX);
    if (n == 0xFFFFFFFFu || !n) { put("RACE: could not read "); put(path); put("\r\n"); flush(); return; }
    g_sv_size = n; g_sv_crc = crc32_buf(g_sv_buf, n); g_sv_prof = prof; g_sv_idx = idx; g_sv_first = 0; g_sv_done = 0; g_sv_active = 1;
    put("RACE: sending "); put(path); put(" ("); putn(n); put(" bytes) to the client\r\n"); flush();
    CreateThread(0, 0, sv_send_thread, 0, 0, 0);
}
typedef struct { u32 magic, kind, idx, prof; float energy; u8 slots[0x70]; } pkt_cls;
static u32 g_cls_applied_scene;   /* 0.360 */
static u32 g_cls_menu_t, g_cls_took, g_cls_ask_t0;   /* 0.363 */
static u32 g_cls_hud_t;   /* 0.370 */
static pkt_cls g_cls_have; static u32 g_cls_have_t, g_cls_ask_idx, g_cls_ask_t, g_cls_send_t0, g_cls_sending, g_cls_done_idx;
/* 0.474 (user): F3 / Retry in mise08-mesto: the reload runs "autosave" again (human_setproperty from the host's number):
   211.99 (the host's 53 %) instead of my 84.26. The energy override is armed with my own snapshot of that save. */
static void encarry_arm_restart(void) {
    if (g_role != 1 || !g_cls_have_t || !(g_cls_have.energy > 0.0f)) return;
    g_cm_e = g_cls_have.energy; g_cm_e_t = GetTickCount() | 1;
    put("ENCARRY: restart: my energy from my snapshot of this save "); putf(g_cm_e); put("\r\n");
}
static void cls_copy(pkt_cls *d, const pkt_cls *src) { for (u32 k = 0; k < sizeof(pkt_cls); k++) ((u8 *)d)[k] = ((const u8 *)src)[k]; }
static void THISCALL sv_host_load(u32 self) {
    if (g_role == 0 && g_sock != 0xFFFFFFFFu && !g_sv_active) {
        u32 prof = rdf(self + 0x28), idx = rdf(self + 0x7C);
        char path[64]; sv_name(path, prof, idx, 0);
        u32 n = sv_read_file(path, g_sv_buf, SV_MAX);
        if (n != 0xFFFFFFFFu && n) {
            g_sv_size = n; g_sv_crc = crc32_buf(g_sv_buf, n); g_sv_prof = prof; g_sv_idx = idx; g_sv_first = 0; g_sv_done = 0; g_sv_active = 1;
            put("SAVE: loading "); put(path); put(" ("); putn(n); put(" bytes, crc "); putx(g_sv_crc); put("), sending it to the client\r\n"); flush();
            CreateThread(0, 0, sv_send_thread, 0, 0, 0);
            {   /* 0.356: the client's Tommy kept with it */
                char cp[72]; sv_name(cp, prof, idx, ".cl");
                g_cls_menu_t = GetTickCount() | 1; g_cls_took = 0; g_cls_menu_cl = 0; g_cls_menu_cm = 0;   /* 0.363; 0.432 */
                static pkt_cls cb; u32 cn = sv_read_file(cp, (u8 *)&cb, sizeof(cb));
                if (cn == sizeof(cb) && cb.magic == CLS_MAGIC) { g_cls_menu_cl = 1; cls_copy(&g_cls_have, &cb); g_cls_have.idx = idx; g_cls_sending = 1; g_cls_send_t0 = GetTickCount(); put("CLSAVE: "); put(cp); put(" found: the client gets its own Tommy back\r\n"); }
                else { g_cls_sending = 0; put("CLSAVE: no "); put(cp); put(": the client starts with this save's Tommy\r\n"); }
            }
        } else { put("SAVE: could not read "); put(path); put("\r\n"); flush(); }
    }
    ((void(THISCALL *)(u32))0x00606150u)(self);
}
/* ---- 0.356: the client's Tommy in the host's saves ----
   A save holds the host's Tommy only; loaded from the menu, the client got the host's energy and weapons. At each host
   autosave (AUTOSAVEGAME / ...FULL, slot = arg - 5000) the host asks the client for its Tommy: energy (+0x644) and the
   7 weapon slots of its inventory (human+0x480: hand +0x20, 5 slots +0x30.., one +0x80; 16 bytes each, u16 id, ammo,
   ammo), and writes them next to the save as "<save>.cl". Loading that save from the menu, the host sends it along;
   the client, 4 s after its Tommy appears in that scene, takes them over (slots emptied, every weapon added again with
   0x6092B0, the hand one first, then 0x57EC20). No .cl file: nothing changes. */
static void cls_on_save(const u32 *instr) {
    if (g_sock == 0xFFFFFFFFu || !instr[1] || IsBadReadPtr((void *)instr[1], 4)) return;
    int a = *(int *)instr[1]; if (a < 5000 || a > 5999) return;
    g_cls_ask_idx = (u32)(a - 5000); g_cls_ask_t = GetTickCount() | 1; g_cls_ask_t0 = g_cls_ask_t;
    pkt_cls q; for (u32 k = 0; k < sizeof(q); k++) ((u8 *)&q)[k] = 0;
    q.magic = CLS_MAGIC; q.kind = 0; q.idx = g_cls_ask_idx; q.prof = rdf(0x006D4628u + 0x28);
    for (int r = 0; r < 3; r++) sendto(g_sock, (const char *)&q, sizeof(q), 0, &g_peer, sizeof(g_peer));
    put("CLSAVE: save slot "); putn(g_cls_ask_idx); put(": asked the client for its Tommy\r\n");
}
/* 0.427 (user): inventory measurement. A Tommy's inventory: actor+0x4A0, 7 slots of 16 bytes (u16 weapon id, then
   u32 words: [1] [2] ammo-like counts; slot 0 = the weapon in hand). Logged as "INV <why>: energy | id:w1/w2 ...". */
static int reg_has(u32 sc) { for (u32 i = 0; i < REG; i++) if (g_reg_ptr[i] == sc) return 1; return 0; }   /* 0.457: all slots (it is a hash table; 0.433 looked at the first g_reg_n only: the held POP was always dropped) */
static void inv_log_slots(const char *why, const u8 *sl, float energy) {
    put("INV "); put(why); put(": energy "); putf(energy); put(" |");
    u32 n = 0;
    for (u32 j = 0; j < 7; j++) {
        const u8 *it = sl + j * 16; u16 id = *(const u16 *)it; if (!id) continue;
        put(" "); putn(id); put(":"); putn(*(const u32 *)(it + 4)); put("/"); putn(*(const u32 *)(it + 8)); n++;
    }
    if (!n) put(" (no weapons)");
    put("\r\n");
}
static void inv_log_me(const char *why) {
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!okp(me, 0x650)) { put("INV "); put(why); put(": no player\r\n"); return; }
    inv_log_slots(why, (const u8 *)(me + 0x4A0), *(float *)(me + 0x644));
}
/* every scene: my inventory 4 s and 12 s after its start (outside the dark) */
static void inv_scene_tick(u32 now) {
    static u32 sc, step;
    if (g_ipop_defer_t && (int)(now - g_ipop_defer_t) > 4000) {   /* 0.457: signed (held later in the same tick: dropped at once) */
        u32 s0 = g_ipop_defer_sc, ip = g_ipop_defer_ip; g_ipop_defer_t = 0;
        if (g_scene_t == g_ipop_defer_scene && !g_dark && !g_reload_t && reg_has((u32)s0) && okp(s0, 0x30)) {
            inv_log_me("client, before the host's held INVENTORY_POP"); g_inv_push_t = 0;   /* 0.493 */
            u32 s_ip = *(u32 *)(s0 + 0x1C), s_prev = *(u32 *)(s0 + 0x20), s_timer = *(u32 *)(s0 + 0x24);
            *(u32 *)(s0 + 0x1C) = ip; g_replaying = 1; ((void(THISCALL *)(u32, u32))vfn(s0, 0x1C))(s0, 0); g_replaying = 0;
            *(u32 *)(s0 + 0x1C) = s_ip; *(u32 *)(s0 + 0x20) = s_prev; *(u32 *)(s0 + 0x24) = s_timer;
            g_ipop_own_t = now | 1; g_ipop_own_sc = g_scene_t; g_inv_after_t = now | 1;
            put("INVSYNC: the host's INVENTORY_POP run after 4 s (my own did not come)\r\n");
        } else { put("INVSYNC: the host's held INVENTORY_POP dropped ("); put(g_scene_t != g_ipop_defer_scene ? "scene changed" : g_dark ? "dark" : g_reload_t ? "reloading" : "script gone"); put(")\r\n"); }
    }
    if (g_inv_after_t && now - g_inv_after_t > 1000) { g_inv_after_t = 0; inv_log_me("client, 1 s after the host's inventory op"); }
    if (!g_scene_t) return;
    if (g_scene_t != sc) { sc = g_scene_t; step = 0; }
    if (g_dark || g_reload_t) return;
    if (step == 0 && now - g_scene_t > 4000) { step = 1; inv_log_me(g_role == 1 ? "client, 4 s into the scene" : "host, 4 s into the scene"); }
    else if (step == 1 && now - g_scene_t > 12000) { step = 2; inv_log_me(g_role == 1 ? "client, 12 s into the scene" : "host, 12 s into the scene"); }
}
static void cls_recv(void *buf, int len) {
    pkt_cls *c = (pkt_cls *)buf;
    if (len != (int)sizeof(pkt_cls)) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (g_role == 1 && c->kind == 0) {   /* the host saved: my Tommy to it */
        if (!okp(me, 0x650)) return;
        static pkt_cls r; r.magic = CLS_MAGIC; r.kind = 1; r.idx = c->idx; r.prof = c->prof;
        /* 0.360: my own Tommy not taken over yet in this scene (the mission's first autosave comes right after the load,
           while I still have the host's Tommy from its save): what I am about to take over is what I am */
        /* 0.406 (user): a Retry/restart reload in progress: the autosave of the reloaded mission came before the new scene
           was seen (g_scene_t still the old one, already taken over): the pending take-over was dropped, the Tommy being
           loaded (the host's, from its save) went into the .cl as mine, and after the restart I kept the host's weapons
           (mise13-mesto2: the Thompson lost, then carried into mise13-zradce). While loading: what I am about to take over
           is sent; with nothing to take over, no answer (the host asks again every 1.5 s for 30 s). */
        u32 nw0 = GetTickCount();
        int busy = g_reload_t || g_restart_pending || g_dark || !g_scene_t || (g_reload_done_t && nw0 - g_reload_done_t < 3000) || nw0 - g_scene_t < 1000;
        if (g_cls_have_t && (g_cls_applied_scene != g_scene_t || busy)) {
            r.energy = g_cls_have.energy; for (u32 k = 0; k < 0x70; k++) r.slots[k] = g_cls_have.slots[k];
            if (busy) { static u32 lb; if (nw0 - lb > 3000) { lb = nw0; put("CLSAVE: a save while I load: my own Tommy (still to take over) is sent\r\n"); } }
        } else if (busy) {
            static u32 lb2; if (nw0 - lb2 > 3000) { lb2 = nw0; put("CLSAVE: a save while I load, nothing of mine to send yet: no answer now\r\n"); }
            return;
        } else {
            r.energy = *(float *)(me + 0x644);
            for (u32 k = 0; k < 0x70; k++) r.slots[k] = *(u8 *)(me + 0x4A0 + k);
            /* 0.493: my inventory is pushed + cleared by the host's dialogue right now (no POP yet, same scene) and I have
               nothing in hand: the save gets what I had at the PUSH */
            /* only while the host's POP has come and is held here (g_ipop_defer_t): an inventory kept empty on purpose
               (the prison: push + clear, saves inside with nothing) is not touched */
            if (g_inv_push_t && g_inv_push_sc == g_scene_t && g_ipop_defer_t && g_ipop_defer_scene == g_scene_t) {
                int any = 0; for (u32 j = 0; j < 7; j++) if (*(u16 *)(r.slots + j * 16)) any = 1;
                if (!any) { for (u32 k = 0; k < 0x70; k++) r.slots[k] = g_inv_push_slots[k]; put("CLSAVE: the host's POP is held here: the save gets my weapons from the PUSH\r\n"); }
            }
            /* 0.406: my own Tommy, kept for this save slot (was: forgotten): a Retry reloads my copy of the host's file
               (the host's Tommy) and gets it back from here */
            cls_copy(&g_cls_have, &r); g_cls_have.idx = c->idx; g_cls_have.kind = 2;
            if (!g_cls_have_t) put("CLSAVE: my own Tommy kept for this save (for Retries)\r\n");
            g_cls_have_t = nw0 | 1; g_cls_applied_scene = g_scene_t; g_cls_done_idx = 0; g_cls_have_own = 1;
        }
        for (u32 j = 0; j < 7; j++) { *(u32 *)(r.slots + j * 16 + 12) = 0; if (!*(u16 *)(r.slots + j * 16)) for (int q = 0; q < 16; q++) r.slots[j * 16 + q] = 0; }   /* no pointers, empty slots zero */
        for (int q = 0; q < 3; q++) sendto(g_sock, (const char *)&r, sizeof(r), 0, &g_peer, sizeof(g_peer));
        static u32 lt; if (GetTickCount() - lt > 1000) { lt = GetTickCount(); put("CLSAVE: my Tommy sent for the host's save slot "); putn(c->idx); put("\r\n"); inv_log_slots("client, sent for the save", r.slots, r.energy); inv_log_me("client, my Tommy right now"); }
        {   /* 0.382 (user): the car I left the last scene in, next to this save (the mission's first autosave right after a
               garage exit): a menu load of it makes that car again (as a Retry does), instead of me riding in the host's */
            static u32 lidx, lwt; u32 nw = GetTickCount();
            /* 0.383: only right after a real mission change (carry_freeze within 2 minutes). The autosave that follows a menu
               load came first and wrote "no car" over the file before it was read (0.382: never made). */
            if ((c->idx != lidx || nw - lwt > 5000) && g_carry_mark_t && nw - g_carry_mark_t < 120000) {
                lidx = c->idx; lwt = nw;
                static u8 cc[80]; for (int k = 0; k < 80; k++) cc[k] = 0;
                u32 mode = g_carry_my;
                *(u32 *)cc = 0x314B4343u; *(u32 *)(cc + 4) = mode;
                if (mode == 2) { for (int k = 0; k < 39; k++) cc[8 + k] = (u8)g_carry_my_model[k]; for (int k = 0; k < 31; k++) cc[48 + k] = (u8)g_keep_cname[k]; }
                else if (g_ej_model[0]) { mode = 3; *(u32 *)(cc + 4) = 3; for (int k = 0; k < 39; k++) cc[8 + k] = (u8)g_ej_model[k]; for (int k = 0; k < 31; k++) cc[48 + k] = (u8)g_ej_cname[k]; }   /* 0.402 */
                char path[72]; sv_name(path, c->prof, c->idx, ".cc");
                if (sv_write_file(path, cc, 80)) { put("CLCAR: "); put(path); put(mode == 2 ? ": my own car \"" : mode == 3 ? ": no car of my own (kept from the checkpoint: \"" : ": no car of my own"); if (mode == 3) { putsafe(g_ej_model, 39); put("\")"); } if (mode == 2) { putsafe(g_carry_my_model, 39); put("\""); } put("\r\n"); }
            }
        }
        return;
    }
    if (g_role == 0 && c->kind == 1) {   /* keep it next to the save */
        if (c->idx != g_cls_ask_idx || !g_cls_ask_t || GetTickCount() - g_cls_ask_t > 30000) return;
        g_cls_ask_t = 0;
        /* 0.363: right after a menu load the client still has this save's (the host's) Tommy unless it took over its own:
           the mission's first autosave wrote the host's Tommy (energy 200, no weapons) as the client's. Not kept then. */
        /* 0.432 (user): only when the loaded save HAD a .cl to take over and no mission change came since. With no .cl
           there is nothing better than what the client has (the chain never started: the mission start save and the
           next ones were all refused, a new session got the host's Tommy again); after a mission change the client
           carries its own (0.428 inventory sync). */
        if (g_cls_menu_t && GetTickCount() - g_cls_menu_t < 180000 && !g_cls_took && g_scene_t && (int)(g_cls_ask_t0 - g_scene_t) < 30000 && g_cls_menu_cl && !g_cls_menu_cm) {
            put("CLSAVE: save slot "); putn(c->idx); put(" right after a menu load, the client has not got its own Tommy back: not kept\r\n");
            inv_log_slots("host, refused from the client", c->slots, c->energy);
            return;
        }
        char path[72]; sv_name(path, c->prof, c->idx, ".cl");
        if (sv_write_file(path, (const u8 *)c, sizeof(*c))) { put("CLSAVE: the client's Tommy written to "); put(path); put(" (energy "); putf(c->energy); put(")\r\n"); inv_log_slots("host, written for the client", c->slots, c->energy); inv_log_me("host, my own Tommy at this save"); }
        else { put("CLSAVE: could not write "); put(path); put("\r\n"); }
        return;
    }
    if (g_role == 1 && c->kind == 2) {   /* the host loads a save that has mine: take it over in that scene */
        if (g_cls_done_idx == c->idx + 1 && g_cls_have_t) return;
        /* 0.410: a mission change since my last menu load (g_carry_mark_t is cleared by the menu load): the host still
           repeats the take-over of the save it loaded, which belongs to the previous mission: ignored */
        if (g_carry_mark_t) { static u32 lg; if (GetTickCount() - lg > 10000) { lg = GetTickCount(); put("CLSAVE: the host's take-over is for the mission before the last change: ignored\r\n"); } return; }
        if (!g_cls_have_t || g_cls_have.idx != c->idx) { put("CLSAVE: the host's save slot "); putn(c->idx); put(" has my Tommy (energy "); putf(c->energy); put("), taken over once I am in\r\n"); inv_log_slots("client, the host's .cl for this save", c->slots, c->energy); }
        cls_copy(&g_cls_have, c); g_cls_have_t = GetTickCount() | 1; g_cls_done_idx = 0; g_cls_have_own = 0;
        return;
    }
    if (g_role == 0 && c->kind == 3) { if (g_cls_sending) put("CLSAVE: the client took over its Tommy\r\n"); g_cls_sending = 0; g_cls_took = 1; return; }
}
static void cls_tick(u32 now) {
    if (g_sock == 0xFFFFFFFFu) return;
    if (g_role == 0) {
        {   /* 0.363: ask again until the answer is kept (at a mission change the game stands still while it loads and the
               lobby thread swallows the answer: slot 240 was never written) */
            static u32 la;
            if (g_cls_ask_t && now - g_cls_ask_t < 30000 && now - la > 1500 && now - g_cls_ask_t > 1500) {
                la = now;
                static pkt_cls q; for (u32 k = 0; k < sizeof(q); k++) ((u8 *)&q)[k] = 0;
                q.magic = CLS_MAGIC; q.kind = 0; q.idx = g_cls_ask_idx; q.prof = rdf(0x006D4628u + 0x28);
                sendto(g_sock, (const char *)&q, sizeof(q), 0, &g_peer, sizeof(g_peer));
            }
        }
        static u32 last;
        if (!g_cls_sending || now - last < 1000) return;
        last = now;
        if (now - g_cls_send_t0 > 120000) { g_cls_sending = 0; return; }
        g_cls_have.kind = 2;
        sendto(g_sock, (const char *)&g_cls_have, sizeof(g_cls_have), 0, &g_peer, sizeof(g_peer));
        return;
    }
    {   /* 0.370: 2 s after the take-over, a tiny hit through my own Hit (vtbl +0x7C) so the HUD's health bar shows the
           energy taken over (it only followed at the next real hit) */
        if (g_cls_hud_t && now - g_cls_hud_t > 2000) {
            g_cls_hud_t = 0;
            u32 g2 = rdf(0x0063788Cu), m2 = g2 ? rdf(g2 + 0x24) : 0, me2 = m2 ? rdf(m2 + 0xE4) : 0;
            if (okp(me2, 0x650) && *(float *)(me2 + 0x644) > 1.0f && !g_dark && !cs_playing()) {
                float *pp = (float *)(me2 + 0x24);
                float at[3] = { pp[0], pp[1] + 1.0f, pp[2] }, from[3] = { pp[0], pp[1] + 1.0f, pp[2] + 1.0f }, dir[3] = { 0.0f, 0.0f, -1.0f }, dmg = 0.01f;
                float before = *(float *)(me2 + 0x644);
                ((u32(THISCALL *)(u32, u32, u32, u32, u32, u32, u32, u32, u32))vfn(me2, 0x7C))(me2, 0, (u32)at, (u32)from, 0, *(u32 *)&dmg, me2, 6, (u32)dir);
                if (*(float *)(me2 + 0x644) < before - 1.0f) *(float *)(me2 + 0x644) = before;   /* never more than the touch */
                put("CLSAVE: HUD health refreshed (energy "); putf(*(float *)(me2 + 0x644)); put(")\r\n");
            }
        }
    }
    /* once per scene (a Retry reloads my copy of the host's file again) until my own next autosave has me in it */
    if (!g_cls_have_t || g_cls_applied_scene == g_scene_t) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, me = m ? rdf(m + 0xE4) : 0;
    if (!okp(me, 0x650) || g_dark || g_reload_t || !g_scene_t || (int)(g_scene_t - g_cls_have_t) < -60000 || now - g_scene_t < 4000 || cs_playing()) return;
    if (g_svr_idx != g_cls_have.idx) return;   /* only in the save it belongs to */
    g_cls_done_idx = g_cls_have.idx + 1; g_cls_applied_scene = g_scene_t; g_cls_hud_t = now | 1;
    if (g_cls_have.energy > 0.0f) *(float *)(me + 0x644) = g_cls_have.energy;
    u32 inv = me + 0x480;
    u8 *sl = g_cls_have.slots;
    u32 n = 0, sn = 0;
    for (u32 j = 0; j < 7; j++) if (*(u16 *)(sl + j * 16)) sn++;
    /* 0.377: a snapshot with no weapon at all keeps what I have: mise12-garage's mission-start save (slot 290) held my Tommy
       from before GameInitEnd gave the Thompson: the take-over cleared it (client without a gun, again after a restart) */
    if (!sn) put("CLSAVE: the save has no weapon of mine: my weapons are kept\r\n");
    if (sn) for (u32 k = 0; k < 0x70; k++) *(u8 *)(me + 0x4A0 + k) = 0;
    for (u32 j = 0; j < 7 && sn; j++) {
        u8 *it = sl + j * 16; if (!*(u16 *)it) continue;
        u32 item[4]; for (int q = 0; q < 4; q++) item[q] = ((u32 *)it)[q];
        item[3] = 0;   /* 0.360: the 4th word is a live pointer in the game (as HUMAN_ADDWEAPON: zero) */
        ((void(THISCALL *)(u32, u32, u32))0x006092B0u)(inv, (u32)item, 0);
        n++;
    }
    ((void(THISCALL *)(u32))0x0057EC20u)(me);
    inv_log_slots("client, the take-over snapshot", g_cls_have.slots, g_cls_have.energy);
    inv_log_me("client, after the take-over");
    put("CLSAVE: took over my Tommy from the host's save slot "); putn(g_cls_have.idx); put(": energy "); putf(*(float *)(me + 0x644)); put(", "); putn(n); put(" weapon(s), hand "); putn(*(u16 *)(me + 0x4A0)); put("\r\n");
    static pkt_cls a; cls_copy(&a, &g_cls_have); a.kind = 3;
    for (int q = 0; q < 3; q++) sendto(g_sock, (const char *)&a, sizeof(a), 0, &g_peer, sizeof(g_peer));
}
static void sva_recv(void *buf, int len) {
    pkt_sva *a = (pkt_sva *)buf;
    if (g_role != 0 || len != (int)sizeof(pkt_sva) || !g_sv_active || a->crc != g_sv_crc) return;
    g_sv_first = a->first_missing; g_sv_have = a->have;
    if (a->done && !g_sv_done) { g_sv_done = 1; put("SAVE: the client has the save\r\n"); }
}
/* client */
static u8 g_svr_buf[SV_MAX], g_svr_got[(SV_MAX / SV_CHUNK + 7) / 8];
static u32 g_svr_size, g_svr_crc, g_svr_prof, g_svr_n, g_svr_have, g_svr_t, g_svr_ack_t;
static void sv_ack(int done) {
    pkt_sva a; a.magic = SVA_MAGIC; a.crc = g_svr_crc; a.have = g_svr_have; a.done = (u32)done;
    u32 f = 0; while (f < g_svr_n && (g_svr_got[f >> 3] & (1 << (f & 7)))) f++;
    a.first_missing = f;
    if (g_sock != 0xFFFFFFFFu) sendto(g_sock, &a, sizeof(a), 0, &g_peer, sizeof(g_peer));
}
static void sv_recv(void *buf, int len) {
    pkt_sv *p = (pkt_sv *)buf;
    if (g_role != 1 || len < 24) return;
    if (p->kind == 0) {
        if (p->a == 0 || p->a > SV_MAX) return;
        if (g_svr_state && g_svr_crc == p->b && g_svr_size == p->a) { if (g_svr_state >= 2) sv_ack(1); return; }
        g_svr_size = p->a; g_svr_crc = p->b; g_svr_prof = p->c; g_svr_idx = p->d; g_svr_n = (p->a + SV_CHUNK - 1) / SV_CHUNK;
        for (u32 k = 0; k < sizeof(g_svr_got); k++) g_svr_got[k] = 0;
        g_svr_have = 0; g_svr_state = 1; g_svr_t = GetTickCount(); g_svr_pct = 0;
        put("SAVE: host sends mafia"); putn(p->c); put("."); putn(p->d); put(" ("); putn(p->a); put(" bytes)\r\n");
        return;
    }
    if (p->kind != 1 || g_svr_state != 1 || p->c != g_svr_crc || p->a >= g_svr_n || p->b > SV_CHUNK || len != (int)(24 + p->b)) return;
    u32 i = p->a;
    if (g_svr_got[i >> 3] & (1 << (i & 7))) return;
    for (u32 k = 0; k < p->b; k++) g_svr_buf[i * SV_CHUNK + k] = p->data[k];
    g_svr_got[i >> 3] |= (u8)(1 << (i & 7)); g_svr_have++;
    g_svr_pct = g_svr_have * 100 / g_svr_n;
    if (g_svr_have == g_svr_n) {
        u32 c = crc32_buf(g_svr_buf, g_svr_size);
        if (c != g_svr_crc) { put("SAVE: crc mismatch, again\r\n"); for (u32 k = 0; k < sizeof(g_svr_got); k++) g_svr_got[k] = 0; g_svr_have = 0; return; }
        char path[64], bak[72]; sv_name(path, g_svr_prof, g_svr_idx, 0); sv_name(bak, g_svr_prof, g_svr_idx, ".coopbak");
        static u8 old[SV_MAX]; u32 on = sv_read_file(path, old, SV_MAX), same = 0;
        if (on == g_svr_size) { same = 1; for (u32 k = 0; k < on; k++) if (old[k] != g_svr_buf[k]) { same = 0; break; } }
        if (same) put("SAVE: I already have the same file\r\n");
        else {
            if (on != 0xFFFFFFFFu && !sv_exists(bak)) { sv_write_file(bak, old, on); put("SAVE: my old "); put(path); put(" kept as .coopbak\r\n"); }   /* keep my own once */
            if (!sv_write_file(path, g_svr_buf, g_svr_size)) { put("SAVE: could not write "); put(path); put("\r\n"); g_svr_state = 0; return; }
            put("SAVE: written "); put(path); put("\r\n");
        }
        g_svr_state = 2; g_svr_pct = 100;
        put("SAVE: received in "); putn(GetTickCount() - g_svr_t); put(" ms\r\n"); flush();
        sv_ack(1);
    }
}
/* client: a save came while I hang after a CHANGE_MISSION (no new scene for 3 s): load it like Retry
   (mission+0x48 = 3 -> 0x606150 loads 0x6D4628's profile +0x28 / index +0x7C) */
static void race_save_load(u32 now) {
    static u32 done_crc;
    if (1) return;   /* 0.311: off (the hang's cause is found; it could fire during a normal slow load) */
    if (g_svr_state != 2 || g_svr_crc == done_crc) return;
    if (!(g_cm_seen_t && now - g_cm_seen_t > 3000 && g_scene_new_t < g_cm_seen_t)) return;
    u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0;
    if (!m) return;
    done_crc = g_svr_crc; g_svr_state = 3;
    *(u32 *)(0x006D4628u + 0x28) = g_svr_prof; *(u32 *)(0x006D4628u + 0x7C) = g_svr_idx;
    speccoll_off_all(m); *(u8 *)(m + 0x3665) = 0; *(u32 *)(m + 0x48) = 3;
    put("RACE: the host's save mafia"); putn(g_svr_prof); put("."); putn(g_svr_idx); put(" arrived while I hang: loading it (mission+0x48 = 3)\r\n"); flush();
}
static void sv_client_tick(void) {
    if (g_role != 1) return;
    u32 now = GetTickCount();
    if (g_svr_state == 1 && now - g_svr_ack_t > 200) { g_svr_ack_t = now; sv_ack(0); }
    if (g_svr_state == 2 && g_menu_open && g_menu_caller == 0x005BEE7Fu && !g_lb_done) {
        g_svr_state = 3; g_lb_done = 1; g_lb_start_pending = 0;
        *(u32 *)(0x006D4628u + 0x28) = g_svr_prof; *(u32 *)(0x006D4628u + 0x7C) = g_svr_idx;
        *(volatile u32 *)0x006BD8A8u = 0x13;
        put("SAVE: my main menu -> Load Game mafia"); putn(g_svr_prof); put("."); putn(g_svr_idx); put(" (with the host)\r\n"); flush();
        g_cck_idx = g_svr_idx + 1; g_cck_scene = g_scene_t; g_carry_mark_t = 0;   /* 0.382 (0.383: no .cc write from the load's own autosave) */
    }
}
static void install_sv_hook(void) {
    u8 *p = (u8 *)0x005BEEAFu;
    if (p[0] != 0xE8 || 0x005BEEAFu + 5 + *(int *)(p + 1) != 0x00606150u) { put("SAVE: menu load call site unexpected, not hooked\r\n"); return; }
    call_site(0x005BEEAFu, 5, (void *)sv_host_load);
    put("SAVE: menu Load Game hooked\r\n");
}
static void mm_load(u32 menu) {   /* the game's own Load Game */
    put("LOBBY: Load Game from the lobby\r\n");
    if (g_role == 0) for (int i = 0; i < 5; i++) lb_send(3);
    mm_page(PG_MAIN, 0);
    ((u32(THISCALL *)(u32, u32))0x005E06E0u)(menu, MM_LOADGAME);
}
static void mm_leave(int pg) {
    if (g_sock != 0xFFFFFFFFu) { closesocket(g_sock); g_sock = 0xFFFFFFFFu; }
    /* 0.282: a second session in the same game: the client's save receiver still said "loaded" (state 3) and the same
       save came again: it only acked "have it" and never loaded (host: "Waiting for client", client: "Host is loading
       a save" for ever). Everything the lobby and the save transfer keep goes back to the start. */
    g_svr_state = 0; g_svr_have = 0; g_svr_pct = 0; g_lb_done = 0; g_lb_start_pending = 0;
    g_role = -1; g_net_started = 0; g_lb_peer_t = 0; g_lb_peer_role = 9; g_peer_name[0] = 0; g_lb_host_loaded = 0;
    g_peer.port = 0; g_peer.addr = 0;
    put("LOBBY: left the lobby\r\n");
    save_dir(0);   /* 0.217 */
    mm_page(pg, 1);
}
static int mm_activate(u32 menu, u32 id) {
    if (id == MM_ID_COOP) { mm_page(g_role == 0 ? PG_HOSTLOBBY : g_role == 1 ? PG_JOINLOBBY : PG_COOP, 1); return 1; }
    if (g_page == PG_MAIN || id < MM_ID_SLOT || id >= MM_ID_SLOT + 64) return 0;
    int k = (int)(id - MM_ID_SLOT);
    switch (g_page) {
    case PG_COOP:
        if (k == 0 && g_role_fixed != 1) mm_page(PG_HOST, 1); else if (k == 1 && g_role_fixed != 0) mm_page(PG_JOIN, 1); else if (k == 2) mm_page(PG_MAIN, 1);
        return 1;
    case PG_HOST:
        if (k == 0) mm_toggle(g_lb_name);
        else if (k == 1) mm_toggle(g_lb_port);
        else if (k == 2) {
            int port = mm_parse_port(); g_edit = 0;
            if (!port || !g_lb_name[0] || !g_lb_name[1]) return 1;
            mm_save_ini(); g_net_port = (u32)port; g_lb_bindfail = 0;
            if (role_commit(0, "Host Game in the main menu")) mm_page(PG_HOSTLOBBY, 1);
        } else if (k == 3) mm_page(PG_COOP, 1);
        return 1;
    case PG_HOSTLOBBY:
        if (k == 1) { put("LOBBY: New Game from the lobby\r\n"); mm_page(PG_MAIN, 0); ((void(THISCALL *)(u32, u32, u32))0x005EAE40u)(menu, 0xFFFFFFFFu, 0x12); }
        else if (k == 2) mm_load(menu);
        else if (k == 3) mm_leave(PG_HOST);
        return 1;
    case PG_JOIN:
        if (k == 0) mm_toggle(g_lb_name);
        else if (k == 1) mm_toggle(g_lb_ip);
        else if (k == 2) mm_toggle(g_lb_port);
        else if (k == 3) {
            int port = mm_parse_port(); u32 ip = mm_parse_ip(); g_edit = 0;
            if (!port || !ip || !g_lb_name[0] || !g_lb_name[1]) return 1;
            mm_save_ini(); g_net_port = (u32)port; g_net_ip = ip;
            g_join_t = GetTickCount();
            if (role_commit(1, "Join Game in the main menu")) { lb_send(1); mm_page(PG_JOINLOBBY, 1); }
        } else if (k == 4) mm_page(PG_COOP, 1);
        return 1;
    case PG_JOINLOBBY:
        if (k == 2) mm_leave(PG_JOIN);
        return 1;
    }
    return 1;
}
static void mm_add(u32 menu) {
    static u32 logged;
    g_mm = 0; g_lb_done = 0;
    if (g_svr_state == 3) { g_svr_state = 0; g_svr_have = 0; g_svr_pct = 0; put("SAVE: back in the main menu, save receiver reset\r\n"); }   /* 0.282 */
    if (g_was_in_mission) {   /* 0.283: back from a mission: the old scene's actors are gone (client crash in the next session:
                              a car stream slot still held a freed car, frame read from garbage at +0x31FE8) */
        g_was_in_mission = 0;
        cars_forget_all(); scene_caches_reset();
        for (int i = 0; i < 4; i++) g_dog[i].actor = 0;
        for (int i = 0; i < 8; i++) { g_pcd[i].car = 0; g_pcd_trk[i] = 0; }
        /* 0.284: the mission timing / epoch state too. Next session's log: the client's mission start time stayed from the
           last session (its player pointer is not cleared in the main menu), so the host's start #4 counted as "after this
           client": every effect dropped, the client stuck at the end of the loading screen with its player at 0,0,0, the
           host waiting for it at the first checkpoint ("Both players must be...") */
        g_my_start_t = 0; g_host_epoch = 0; g_host_epoch_t = 0; g_seen_ep = 0; g_stale_logged = 0;
        g_restart_pending = 0; g_end_epoch = 0; g_eq_tail = g_eq_head;
        g_gating = 0; g_cs_replay_hold = 0; g_mission_t = 0; g_gate_mission = 0; g_reload_t = 0; g_retry_cc_t = 0;
        g_cs_replayed_t = 0; g_cs_hold_last = 0; g_last_recwait = 0;
        g_epoch_retry = 0; g_retry_pending = 0; g_cm_seen_t = 0;
        g_csz_t = 0; g_csz_last = 0; g_csz_seen = 0; g_csz_show = 0; g_samhint_t = 0; g_zone_t = 0; g_zone_last = 0;
        put("SESSION: back in the main menu, scene references dropped\r\n");
    }
    if (!g_mm_ini_read) {
        g_mm_ini_read = 1;
        GetPrivateProfileStringA("coop", "name", "Player", g_lb_name, 17, g_ini);
        GetPrivateProfileStringA("coop", "join_ip", "127.0.0.1", g_lb_ip, 16, g_ini);
        GetPrivateProfileStringA("coop", "lobby_port", "27801", g_lb_port, 6, g_ini);
    }
    u32 b = rdf(menu + 0x14), e = rdf(menu + 0x18);
    if (!b || e < b || (e - b) / 4 > 60) { put("LOBBY: main menu items not found\r\n"); return; }
    u32 n = (e - b) / 4, src = 0;
    for (u32 i = 0; i < n; i++) {
        u32 it = rdf(b + i * 4); if (!okp(it, 0x40)) continue;
        if (rdf(it + 4) == MM_NEWGAME) src = it;
    }
    if (!src) { put("LOBBY: no New Game item in this menu\r\n"); return; }
    /* 0.166: only the choices (same class and same parent as New Game). 0.161-0.165 also took the menu window
       itself (id 1, y 40, its centre close enough): it became "line 2", so every third lobby line was invisible,
       and when it got selected the whole page vanished */
    u32 col[64], nc = 0, svt = rdf(src), spar = rdf(src + 0x2C);
    for (u32 i = 0; i < n && nc < 60; i++) {
        u32 it = rdf(b + i * 4); if (!okp(it, 0x40)) continue;
        u32 f = rdf(it + 8);
        if (rdf(it) == svt && rdf(it + 0x2C) == spar && (f & 0x30) == 0x30) col[nc++] = it;
    }
    /* 0.349: greyed lines (shown, not choosable: "Free Ride Extreme" before the game is finished) stayed on the lobby
       pages under our lines: kept here and hidden on every page but the main one */
    g_mm_nhid = 0;
    for (u32 i = 0; i < n && g_mm_nhid < 8; i++) {
        u32 it = rdf(b + i * 4); if (!okp(it, 0x40)) continue;
        u32 f = rdf(it + 8);
        if (rdf(it) == svt && rdf(it + 0x2C) == spar && (f & 0x30) == 0x10) { g_mm_hid[g_mm_nhid] = it; g_mm_hidfl[g_mm_nhid] = f; g_mm_nhid++; }
    }
    for (u32 i = 1; i < nc; i++) for (u32 j = i; j > 0 && fx(col[j - 1] + 0x18) > fx(col[j] + 0x18); j--) { u32 t = col[j]; col[j] = col[j - 1]; col[j - 1] = t; }
    if (nc < MM_SLOTS) { put("LOBBY: too few lines in the main menu\r\n"); return; }
    mm_wset(g_mm_txt[MM_SLOTS], "Host/Join Game", 0, 0);
    g_mm_coopit = mm_clone(src, MM_ID_COOP, g_mm_txt[MM_SLOTS]);
    if (!g_mm_coopit) { put("LOBBY: out of memory\r\n"); return; }
    float last = fx(col[nc - 1] + 0x18), gap = fx(col[1] + 0x18) - fx(col[0] + 0x18);
    float hy = last + gap - 2.0f;
    sx_(g_mm_coopit + 0x18, hy); sx_(g_mm_coopit + 0x28, hy);
    vec_insert(menu + 0x14, 0xFFFF, g_mm_coopit);
    g_mm_ncol = 0;
    for (u32 i = 0; i < nc && i < 64; i++) { u32 it = col[i]; g_mm_col[i] = it; g_mm_colid[i] = rdf(it + 4); g_mm_coltx[i] = rdf(it + 0x10); g_mm_colfl[i] = rdf(it + 8); g_mm_ncol++; }
    if (logged++ < 2) { put("LOBBY: Host/Join Game added under the last line at y "); putf(hy); put(" ("); putn(nc); put(" lines, "); putn(g_mm_nhid); put(" greyed)\r\n");
        for (u32 i = 0; i < n; i++) { u32 it = rdf(b + i * 4); if (!okp(it, 0x40)) continue; put("  item id "); putn(rdf(it + 4)); put(" fl "); putx(rdf(it + 8)); put(" y "); putf(fx(it + 0x18)); put(rdf(it) == svt && rdf(it + 0x2C) == spar ? " (line)\r\n" : "\r\n"); } }
    g_mm = menu;
    mm_page(g_role < 0 ? PG_MAIN : g_role == 0 ? PG_HOSTLOBBY : PG_JOINLOBBY, g_role >= 0);
}
static u32 THISCALL mm_build(u32 menu) {
    u32 r = ((u32(THISCALL *)(u32))0x005E0690u)(menu);
    mm_add(menu);
    return r;
}
static u32 THISCALL mm_act(u32 menu, u32 id) {
    if (menu == g_mm && mm_activate(menu, id)) return 0;
    return ((u32(THISCALL *)(u32, u32))0x005E06E0u)(menu, id);
}
static void mm_status_tick(u32 now) {
    static u32 last;
    if (!g_mm) return;
    mm_keys_tick();
    if (now - last < 90) return;
    last = now;
    mm_refresh();
}
static int patch32(u32 a, u32 v) {
    u32 old; if (!VirtualProtect((void *)a, 4, 0x40, &old)) return 0;
    *(u32 *)a = v; VirtualProtect((void *)a, 4, old, &old); return 1;
}
static void install_mm_hooks(void) {
    if (!g_lobby_on) return;
    if (rdf(MM_VT + 4) == 0x005E0690u && rdf(MM_VT + 0x24) == 0x005E06E0u && patch32(MM_VT + 4, (u32)mm_build) && patch32(MM_VT + 0x24, (u32)mm_act))
        put("LOBBY: main menu hooks installed\r\n");
    else put("LOBBY: main menu hooks NOT installed (vtable)\r\n");
}
static void lobby_menu_result(u32 r) {
    if (g_role == 1 && g_menu_caller == 0x005BE984u && r == 0x21) { g_leaving_t = GetTickCount() ? GetTickCount() : 1; g_gating = 0; put("EXIT: the client leaves the mission from its menu (no script holds from now)\r\n"); flush(); }
    if (g_menu_caller == 0x005BEE7Fu) { g_leaving_t = 0; g_keep_mode = 0; g_keep_model[0] = 0; g_retry_cc_t = 0; }   /* back in the main menu (0.202: the garage choice is forgotten) */
    if (g_menu_caller == 0x005BEE7Fu) { g_mm = 0; g_edit = 0; }
    if (g_role == 0 && g_menu_caller == 0x005BEE7Fu && r == 0x12 && !g_lb_done) {
        g_lb_done = 1;
        for (int i = 0; i < 5; i++) lb_send(2);
        put("LOBBY: I started a new game -> the client starts it too\r\n");
    }
}
static long WINAPI lb_proc(HANDLE h, u32 msg, u32 wp, long lp) {
    if (msg == 0x0111 /* WM_COMMAND */) {
        u32 id = wp & 0xFFFF;
        if (id == 1 || id == 2) {
            g_lb_bindfail = 0;
            if (role_commit(id == 1 ? 0 : 1, "lobby button")) { EnableWindow(g_lb_bhost, 0); EnableWindow(g_lb_bjoin, 0); }
        }
        return 0;
    }
    if (msg == 0x0010 /* WM_CLOSE */) { ShowWindow(h, 0); return 0; }
    return DefWindowProcA(h, msg, wp, lp);
}
static u32 WINAPI lobby_thread(void *arg) {
    (void)arg;
    for (int i = 0; i < 600 && !g_game_hwnd; i++) Sleep(100);
    if (1) {   /* 0.159: no window: only the menu-time network and the New Game hand-over (0.161: for ever; the lobby is in the main menu) */
        u32 lastsend = 0;
        for (;;) {
            u32 now = GetTickCount();
            if (g_role >= 0 && !g_net_started) { g_net_started = 1; net_init(); }
            if (g_sock != 0xFFFFFFFFu && g_role >= 0 && now - g_net_rx_t > 1000) {
                static u8 buf[1200];   /* 0.190: save chunks */
                for (int k = 0; k < 64; k++) {
                    sockaddr_in from; int fl = sizeof(from);
                    int n = recvfrom(g_sock, buf, sizeof(buf), 0, &from, &fl);
                    if (n <= 0) break;
                    if (n == (int)sizeof(pkt_lb) && *(u32 *)buf == LB_MAGIC) lb_recv(buf, n, &from);
                    else if (n == (int)sizeof(pkt_cs) && *(u32 *)buf == CS_MAGIC) cs_recv(buf, n);
                    else if (n == (int)sizeof(pkt_dead) && *(u32 *)buf == DEAD_MAGIC && g_in_race && g_role == 0) { if (!g_race_client_dead) { g_race_client_dead = 1; put("RACE: the client's Tommy died (during the race)\r\n"); } }   /* 0.297 */
                    else if (n == (int)sizeof(pkt_dead) && *(u32 *)buf == DEAD_MAGIC && g_role == 0) {
                        /* 0.342: the host's game thread had not read the network for > 1 s (its window in the background:
                           the game stands still) and this thread ate the client's death: lost, the host never faded, the
                           client stayed dark. Kept for the game thread now. */
                        for (int k = 0; k < 12; k++) g_dead_defer[k] = buf[k];
                        g_dead_defer_on = 1;
                    }
                    else if (n >= 4 && *(u32 *)buf == SV_MAGIC) sv_recv(buf, n);
                    else if (n >= 4 && *(u32 *)buf == SVA_MAGIC) sva_recv(buf, n);
                }
            }
            sv_client_tick();
            {   /* 0.196: the game thread may hang (client: black screen after Exit): flush from here, and say when it stopped */
                static u32 lf, stall_logged;
                if (now - lf > 1000) { lf = now; flush(); }
                if (g_tick_t && now - g_tick_t > 5000 && !g_menu_open) {
                    if (!stall_logged) { stall_logged = 1; put("STALL: the game thread has not ticked for "); putn(now - g_tick_t); put(" ms (gating="); putn((u32)g_gating);
                        put(" dark="); putn((u32)g_dark); put(" leaving="); putn(g_leaving_t ? 1 : 0); put(" reload="); putn(g_reload_t ? 1 : 0); put(" cs_wait="); putn(g_cs_wait_t ? 1 : 0); put(")\r\n"); flush(); }
                } else stall_logged = 0;
            }
            if (g_role >= 0 && now - lastsend > 500) { lastsend = now; lb_send(1); }
            if (g_role == 1 && g_lb_start_pending && g_menu_open && g_menu_caller == 0x005BEE7Fu) {
                g_lb_start_pending = 0; g_lb_done = 1;
                *(volatile u32 *)0x006BD8A8u = 0x12;
                put("LOBBY: my main menu -> New Game (with the host)\r\n"); flush();
            }
            {   /* 0.309: client, a CHANGE_MISSION seen more than 5 s ago and no new scene since ("Please wait"): every 2.5 s
                   (12 times) the main loop's state and where the game thread is */
                static u32 lw, nw, wcm;
                if (g_role == 1 && g_cm_seen_t && now - g_cm_seen_t > 5000 && g_scene_new_t < g_cm_seen_t && g_game_tid) {
                    if (wcm != g_cm_seen_t) { wcm = g_cm_seen_t; nw = 0; }
                    if (nw < 12 && now - lw > 2500) {
                        lw = now; nw++;
                        u32 g = rdf(0x0063788Cu), m = g ? rdf(g + 0x24) : 0, rc = rdf(0x00646DBCu);
                        put("WAITDIAG: "); putn(now - g_cm_seen_t); put(" ms after CHANGE_MISSION: m="); putx(m);
                        if (m) { put(" +0x40="); putn(*(u8 *)(m + 0x40)); put(" +0x48="); putn(rdf(m + 0x48)); put(" +0x3665="); putn(*(u8 *)(m + 0x3665));
                                 put(" +0x2EDC="); putn(rdf(m + 0x2EDC)); put(" +0x3668="); putn(rdf(m + 0x3668)); put(" +0x3670="); putn(*(u8 *)(m + 0x3670)); put(" +0x2AD8="); putn(*(u8 *)(m + 0x2AD8)); }
                        put(" b9c="); putn(*(volatile u8 *)0x00647B9Cu); put(" name=\""); putsafe((const char *)0x00647BA0u, 31); put("\" place=\""); putsafe((const char *)0x00647B7Cu, 31); put("\"");
                        put(" bc0="); putn(*(volatile u8 *)0x00647BC0u); put(" d28c="); putn(*(volatile u8 *)0x0063D28Cu); put(" menu="); putn(g_menu_open); put(" mres="); putx(*(volatile u32 *)0x006BD8A8u);
                        if (rc) { put(" racer+1="); putn(*(u8 *)(rc + 1)); put(" +2="); putn(*(u8 *)(rc + 2)); put(" +3="); putn(*(u8 *)(rc + 3)); put(" +0x80="); putn(*(u8 *)(rc + 0x80)); put(" +0x24="); putn(rdf(rc + 0x24)); put(" +0x28="); putn(rdf(rc + 0x28)); put(" +0x9C="); putn(rdf(rc + 0x9C)); }
                        put(" tick age="); putn(now - g_tick_t);
                        HANDLE th = OpenThread(0x0002 | 0x0008 | 0x0040, 0, g_game_tid);
                        if (th) {
                            static u32 ctx2[0x2CC / 4];
                            for (int k = 0; k < 0x2CC / 4; k++) ctx2[k] = 0;
                            ctx2[0] = 0x10001 | 0x10002;
                            SuspendThread(th);
                            int ok = GetThreadContext(th, ctx2);
                            u32 eip = ctx2[0xB8 / 4], esp = ctx2[0xC4 / 4];
                            put(" eip "); putx(ok ? eip : 0); put(" stack:");
                            int nc = 0;
                            for (int k = 0; k < 6000 && nc < 30 && ok; k++) {
                                u32 a = esp + k * 4; if (IsBadReadPtr((void *)a, 4)) break;
                                u32 v = *(u32 *)a; if (v >= 0x00401000u && v < 0x00630000u) { put(" "); putx(v); nc++; }
                            }
                            ResumeThread(th); CloseHandle(th);
                        }
                        put("\r\n"); flush();
                    }
                }
            }
            {   /* 0.305: the game thread has not run a script tick for 8 s (a load that never ends?): where is it? Every 3 s,
                   6 times per stall: its eip / esp and the code addresses on its stack */
                static u32 ld, nd, stall_since;
                if (g_tick_t && now - g_tick_t > 8000 && g_game_tid && g_role >= 0) {
                    if (stall_since != g_tick_t) { stall_since = g_tick_t; nd = 0; }
                    if (nd < 6 && now - ld > 3000) {
                        ld = now; nd++;
                        HANDLE th = OpenThread(0x0002 | 0x0008 | 0x0040, 0, g_game_tid);
                        if (th) {
                            static u32 ctx[0x2CC / 4];
                            for (int k = 0; k < 0x2CC / 4; k++) ctx[k] = 0;
                            ctx[0] = 0x10001 | 0x10002;   /* CONTEXT_CONTROL | CONTEXT_INTEGER */
                            SuspendThread(th);
                            int ok = GetThreadContext(th, ctx);
                            u32 eip = ctx[0xB8 / 4], esp = ctx[0xC4 / 4], ebp = ctx[0xB4 / 4];
                            put("SAMPLE: game thread (no tick for "); putn(now - g_tick_t); put(" ms, menu "); putn(g_menu_open); put(") eip "); putx(ok ? eip : 0);
                            put(" ebp "); putx(ebp); put(" ecx "); putx(ctx[0xAC / 4]); put(" stack:");
                            int nc = 0;
                            for (int k = 0; k < 256 && nc < 20 && ok; k++) {
                                u32 a = esp + k * 4; if (IsBadReadPtr((void *)a, 4)) break;
                                u32 v = *(u32 *)a; if (v >= 0x00401000u && v < 0x00630000u) { put(" "); putx(v); nc++; }
                            }
                            ResumeThread(th); CloseHandle(th);
                            put("\r\n"); flush();
                        }
                    }
                }
            }
            mm_status_tick(now);
            Sleep(30);
        }
        return 0;
    }
    WNDCLASSA_ wc = {0, (void *)lb_proc, 0, 0, 0, 0, 0, (HANDLE)(16 /* COLOR_BTNFACE + 1 */), 0, "coop_lobby"};
    RegisterClassA(&wc);
    RECT_ r = {0, 0, 0, 0}; if (g_game_hwnd) GetWindowRect(g_game_hwnd, &r);
    g_lb_wnd = CreateWindowExA(0x00000008 /* TOPMOST */ | 0x00000080 /* TOOLWINDOW */, "coop_lobby", "Mafia Co-op lobby",
                               0x00C00000 /* WS_CAPTION */ | 0x00080000 /* WS_SYSMENU */, r.l + 20, r.t + 40, 330, 150, 0, 0, 0, 0);
    if (!g_lb_wnd) { put("LOBBY: window FAILED\r\n"); return 0; }
    g_lb_bhost = CreateWindowExA(0, "BUTTON", "Host ol", 0x50000000, 12, 10, 140, 30, g_lb_wnd, (HANDLE)1, 0, 0);
    g_lb_bjoin = CreateWindowExA(0, "BUTTON", "Katil", 0x50000000, 166, 10, 140, 30, g_lb_wnd, (HANDLE)2, 0, 0);
    g_lb_status = CreateWindowExA(0, "STATIC", "Host ol ya da Katil sec.", 0x50000000, 12, 50, 300, 54, g_lb_wnd, (HANDLE)3, 0, 0);
    ShowWindow(g_lb_wnd, 4 /* SW_SHOWNOACTIVATE */);
    put("LOBBY: window shown\r\n"); flush();
    static char last[128]; u32 lastsend = 0, gone_t = 0;
    for (;;) {
        MSG_ msg;
        while (PeekMessageA(&msg, 0, 0, 0, 1)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        u32 now = GetTickCount();
        /* in the menu the game thread runs almost no scripts (no net_tick): read the socket here until the game ticks */
        if (g_sock != 0xFFFFFFFFu && g_role >= 0 && now - g_net_rx_t > 1000) {
            u8 buf[64];
            for (int k = 0; k < 32; k++) {
                sockaddr_in from; int fl = sizeof(from);
                int n = recvfrom(g_sock, buf, sizeof(buf), 0, &from, &fl);
                if (n <= 0) break;
                if (n == (int)sizeof(pkt_lb) && *(u32 *)buf == LB_MAGIC) lb_recv(buf, n, &from);
                    else if (n == (int)sizeof(pkt_cs) && *(u32 *)buf == CS_MAGIC) cs_recv(buf, n);
            }
        }
        if (g_role >= 0 && now - lastsend > 500) { lastsend = now; lb_send(1); }
        if (g_role == 1 && g_lb_start_pending && g_menu_open && g_menu_caller == 0x005BEE7Fu) {
            g_lb_start_pending = 0; g_lb_done = 1;
            *(volatile u32 *)0x006BD8A8u = 0x12;
            put("LOBBY: my main menu -> New Game (with the host)\r\n"); flush();
        }
        int peer = g_lb_peer_t && now - g_lb_peer_t < 2000;
        const char *t;
        if (g_lb_bindfail) t = "Bu bilgisayarda bu rol zaten var. Digerini sec.";
        else if (g_role < 0) t = "Host ol ya da Katil sec.";
        else if (g_role == 0) t = g_lb_done ? "Oyun basladi." : peer ? "Oyuncu baglandi. New Game'e basabilirsin." : "Host oldun. Oyuncu bekleniyor...";
        else t = g_lb_done ? "Oyun basliyor..." : peer ? "Hosta baglandin. Host New Game'e basinca oyun kendiligindan baslayacak." : "Hosta baglaniliyor...";
        int same = 1; for (int k = 0; k < 127; k++) { if (last[k] != t[k]) { same = 0; break; } if (!t[k]) break; }
        if (!same) { int k = 0; for (; k < 127 && t[k]; k++) last[k] = t[k]; last[k] = 0; SetWindowTextA(g_lb_status, t); }
        /* in a mission for a while: the lobby goes away */
        if (g_role >= 0 && g_tick_t && now - g_tick_t < 500 && player_pos()) { if (!gone_t) gone_t = now; else if (now - gone_t > 3000) break; }
        else gone_t = 0;
        Sleep(20);
    }
    DestroyWindow(g_lb_wnd); g_lb_wnd = 0;
    put("LOBBY: window closed (in the game)\r\n"); flush();
    for (;;) { MSG_ msg; while (PeekMessageA(&msg, 0, 0, 0, 1)) { TranslateMessage(&msg); DispatchMessageA(&msg); } Sleep(200); }
    return 0;
}
/* 0.251: client crash while loading mission 2 (mise02a-taxi after the host's CHANGE_MISSION): 0x402F46 in 0x402DC0, the
   city-caching manager (0x63D268, the one CITYCACHING_TICK op 0x148 runs), called by the loader at 0x5A4AB2 when
   caching is on (0x63D28C): one of its cached objects was already freed (pointer 0xC0B33AC4). The loader's call now
   goes through cc_guard: an access violation inside 0x402DC0 ends that call (registers and stack as before it) instead
   of the game. Logged as "CCGUARD". */
volatile u32 g_ccg_esp, g_ccg_on, g_ccg_hits;
extern void cc_guard_resume(void);
__attribute__((naked)) static void cc_guard(void) {
    __asm__ volatile(
        "pushal\n\t"
        "movl %esp, _g_ccg_esp\n\t"
        "movl $1, _g_ccg_on\n\t"
        "movl $0x00402DC0, %eax\n\t"
        "call *%eax\n\t"
        ".globl _cc_guard_resume\n"
        "_cc_guard_resume:\n\t"
        "movl $0, _g_ccg_on\n\t"
        "popal\n\t"
        "ret\n\t");
}
static void install_cc_guard(void) {
    u8 *p = (u8 *)0x005A4AB2u; u32 old;
    static const u8 want[5] = { 0xE8, 0x09, 0xE3, 0xE5, 0xFF };
    for (int k = 0; k < 5; k++) if (p[k] != want[k]) { put("CCGUARD: loader call site unexpected, not installed\r\n"); return; }
    if (!VirtualProtect(p, 5, 0x40, &old)) return;
    *(u32 *)(p + 1) = (u32)cc_guard - 0x005A4AB7u;
    VirtualProtect(p, 5, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 5);
    put("CCGUARD: city-caching flush at mission load guarded\r\n");
}
/* 0.174: crash report. A vectored handler sees every exception first; only those raised in Game.exe or in this module are
   logged (IsBadReadPtr's own faults are inside kernel32 and are skipped), at most 6, then the game goes on as before. */
static u32 g_mod_lo, g_mod_hi;
volatile u32 g_quitting;   /* 0.375 */
static long WINAPI crash_veh(void *ep) {
    static volatile u32 n;
    u32 *er = *(u32 **)ep, *ctx = ((u32 **)ep)[1];
    u32 code = er[0], eip = (u32)er[3];
    if (g_ccg_on && code == 0xC0000005u && eip >= 0x00402DC0u && eip < 0x00402F90u) {   /* 0.251 */
        g_ccg_on = 0; g_ccg_hits++;
        ctx[0xC4 / 4] = g_ccg_esp; ctx[0xB8 / 4] = (u32)cc_guard_resume;
        if (g_ccg_hits <= 5) { put("CCGUARD: bad cached object in the city-caching flush (at "); putx(eip); put(", reading "); putx(er[6]); put("): flush cut short, the load goes on\r\n"); }
        return -1;   /* EXCEPTION_CONTINUE_EXECUTION */
    }
    static u32 ls_lo, ls_hi;
    if (!ls_lo) { u32 b = (u32)GetModuleHandleA("LS3DF.dll"); if (b && !IsBadReadPtr((void *)b, 0x200)) { u32 pe = b + rdf(b + 0x3C); ls_lo = b; ls_hi = b + rdf(pe + 0x50); } else ls_lo = 1; }
    int ours = eip >= g_mod_lo && eip < g_mod_hi, game = (eip >= 0x00401000u && eip < 0x00700000u) || (eip >= ls_lo && eip < ls_hi && ls_lo > 1);
    if (!(code == 0xC0000005u || code == 0xC000001Du || code == 0xC0000094u || code == 0xC00000FDu) || !(ours || game) || n >= 6) return 0;
    /* 0.375: the long-standing exit crash (since 0.183: LS3DF+0x5AC2E in the game's own shutdown 0x5C0080, right after its
       last settings write) - the game was closing anyway: end the process quietly instead of Windows' crash report */
    if (g_quitting && code == 0xC0000005u) {
        put("EXIT: the game's own shutdown faulted at "); putx(eip); put(": the process is ended here (nothing is lost)\r\n"); flush();
        TerminateProcess(GetCurrentProcess(), 0);
    }
    n++;
    put("CRASH: code "); putx(code); put(" at "); putx(eip); put(ours ? " (coop_probe +" : " (Game.exe)"); if (ours) { putx(eip - g_mod_lo); put(")"); }
    if (code == 0xC0000005u) { put(er[5] ? " writing " : " reading "); putx(er[6]); }
    /* CONTEXT (x86): +0x9C edi, +0xA0 esi, +0xA4 ebx, +0xA8 edx, +0xAC ecx, +0xB0 eax, +0xB4 ebp, +0xC4 esp */
    put("\r\n  eax "); putx(ctx[0xB0 / 4]); put(" ebx "); putx(ctx[0xA4 / 4]); put(" ecx "); putx(ctx[0xAC / 4]); put(" edx "); putx(ctx[0xA8 / 4]);
    put(" esi "); putx(ctx[0xA0 / 4]); put(" edi "); putx(ctx[0x9C / 4]); put(" ebp "); putx(ctx[0xB4 / 4]); put(" esp "); putx(ctx[0xC4 / 4]);
    put("\r\n  stack code addresses:");
    u32 sp = ctx[0xC4 / 4], shown = 0;
    for (u32 k = 0; k < 256 && shown < 16; k++) {
        u32 a = sp + k * 4; if (IsBadReadPtr((void *)a, 4)) break;
        u32 v = *(u32 *)a;
        if ((v >= 0x00401000u && v < 0x00620000u) || (v >= g_mod_lo && v < g_mod_hi)) { put(" "); putx(v); if (v >= g_mod_lo && v < g_mod_hi) { put("(+"); putx(v - g_mod_lo); put(")"); } shown++; }
    }
    put("\r\n  last: version 0.283, role "); putn((u32)g_role); put(", t="); putn(GetTickCount() - g_t0); put("\r\n");
    flush();
    return 0;
}
static void start(HANDLE self) {
    char path[300];
    u32 n = GetModuleFileNameA(self, path, sizeof(path) - 20);
    while (n && path[n - 1] != '\\' && path[n - 1] != '/') n--;
    for (u32 i = 0; i < n; i++) g_ini[i] = path[i];
    { const char *ini = "coop.ini"; u32 j = n; for (u32 i = 0; ini[i]; i++) g_ini[j++] = ini[i]; g_ini[j] = 0; }
    const char *name = "coop_probe_";
    for (u32 i = 0; name[i]; i++) path[n++] = name[i];
    { u32 pid = GetCurrentProcessId(); char t[12]; int i = 11; t[i] = 0;
      do { t[--i] = (char)('0' + pid % 10); pid /= 10; } while (pid);
      while (t[i]) path[n++] = t[i++]; }
    { const char *ext = ".log"; for (u32 i = 0; ext[i]; i++) path[n++] = ext[i]; }
    path[n] = 0;
    /* GENERIC_WRITE, FILE_SHARE_READ, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL */
    g_log = CreateFileA(path, 0x40000000u, 1, 0, 2, 0x80, 0);
    g_t0 = g_lastflush = g_lastsummary = GetTickCount();
    {   u32 b = (u32)self, pe = b + rdf(b + 0x3C); g_mod_lo = b; g_mod_hi = b + rdf(pe + 0x50);
        AddVectoredExceptionHandler(1, crash_veh); }

    char exe[300];
    exe[GetModuleFileNameA(0, exe, sizeof(exe) - 1)] = 0;
    put("coop_probe 0.513 pid="); putn(GetCurrentProcessId());
    put(" exe=\""); putsafe(exe, 299); put("\"\r\n");

    u32 base = (u32)GetModuleHandleA(0);
    put("image base "); putx(base); put("\r\n");
    int ok = base == 0x400000u &&
             same(BASE_SITE - 5, BASE_CTX, 5) && same(BASE_SITE, BASE_BYTES, 8) &&
             same(BASE_SITE + 14, BASE_JT, 7) &&
             same(ENEMY_SITE, ENEMY_BYTES, 9) && same(ENEMY_SITE + 25, ENEMY_JT, 7);
    if (!ok) {
        put("build gate FAILED, nothing patched. bytes at base site:");
        if (base == 0x400000u) { dump(BASE_SITE - 5, 26); put(" | enemy site:"); dump(ENEMY_SITE, 32); }
        put("\r\n");
        flush();
        return;
    }
    put("build gate passed\r\n");
    g_log_commands = cfg("log_commands", 0);
    g_windowed = cfg("windowed", 1);
    g_width = cfg("width", 800);
    g_height = cfg("height", 600);
    g_pos_ms = cfg("position_ms", 1000);
    g_pos_ms_fwd = g_pos_ms;
    g_puppet_on = cfg("puppet", 1);
    g_proxy_on = cfg("proxy", 1);
    g_proxy_type = cfg("proxy_type", 27) == 2 ? 2 : 27;
    g_provoke_on = cfg("provoke", 0);
    g_items_on = cfg("items", 1);
    g_passenger = cfg("passenger", 0);
    g_trf_on = (u32)cfg("traffic", 1);
    g_trf_upd = (u32)cfg("traffic_upd", 1);
    g_trf_scene = (u32)cfg("traffic_scene", 1);
    g_trf_init = (u32)cfg("traffic_init", 1);
    g_trs_on = (u32)cfg("traffic_state", 1);
    g_trf_mats = (u32)cfg("traffic_mats", 1);
    g_trf_phys = (u32)cfg("traffic_phys", 1);
    g_trf_native = (u32)cfg("traffic_native", 0);
    g_ped_on = (u32)cfg("peds", 1);
    g_ped_dump = (u32)cfg("peds_dump", 0);   /* 0.105: 0.104 made the front wheels steer wildly (its AI vs our placement) and did not help */
    g_rotate = cfg("rotate", 1);
    g_send_ms = cfg("send_ms", 16);
    g_bones_on = cfg("bones", 1);
    g_bone_ms = cfg("bone_ms", 33);
    g_gate_cfg = cfg("gate", 1);
    g_gate_delay = cfg("gate_delay_ms", 3000);
    g_replay_on = cfg("replay", 1);
    g_npc_on = cfg("npc", 1);
    g_npc_ms = cfg("npc_ms", 33);
    g_npc_radius = cfg("npc_radius", 60);
    g_npc_far = cfg("npc_far", 250);
    g_npc_far_ms = cfg("npc_far_ms", 300);
    g_npc_budget = cfg("npc_budget", 40);
    g_npc_freeze = cfg("npc_freeze", 1);
    slot_init();
    g_lobby_on = cfg("lobby", 1);   /* 0.161: the lobby is in the main menu (Host Game / Join Game) */   /* 0.159: the window could not be clicked (the game holds the mouse); off, the role is the launch order again */
    if (g_lobby_on) { g_role = -1; put("role: chosen in the lobby window gate="); putn((u32)g_gate_cfg); put("\r\n"); }
    else {
        g_role = cfg("role", -1); if (g_role < 0 || g_role > 1) g_role = g_slot;
        put("role "); put(g_role == 0 ? "host" : "client"); put(" gate="); putn((u32)g_gate_cfg); put("\r\n");
    }
    CreateThread(0, 0, window_thread, 0, 0, 0); /* starts after the loader lock is released */
    put("config: log_commands="); putn((u32)g_log_commands); put(" windowed="); putn((u32)g_windowed);
    put(" puppet="); putn((u32)cfg("puppet", 1));
    put(" size="); putn((u32)g_width); put("x"); putn((u32)g_height); put(" position_ms="); putn((u32)g_pos_ms); put("\r\n");
    o_CreateMutexA = (CreateMutexA_t)iat_hook("KERNEL32.dll", "CreateMutexA", (void *)h_CreateMutexA);
    put("iat: CreateMutexA "); put(o_CreateMutexA ? "ok" : "FAILED"); put("\r\n");
    if (same(0x005BECF5u, GFX_CALL, 5) && same(0x005BEB55u, REGSET_CALL, 6) && same(0x005BF48Eu, REGSET_CALL, 6) &&
        same(0x005BEB4Fu, PUSH_LS3D, 5) && same(0x005BF488u, PUSH_LS3D, 5)) {
        int g1 = call_site(0x005BECF5u, 5, (void *)stub_pre_graphics);
        int w1 = call_site(0x005BEB55u, 6, (void *)h_RegSetValueExA);
        int w2 = call_site(0x005BF48Eu, 6, (void *)h_RegSetValueExA);
        put("settings sites: pre-graphics "); put(g1 ? "ok" : "FAILED");
        put(", LS3D_setup writes "); put(w1 && w2 ? "blocked" : "FAILED"); put("\r\n");
    } else {
        put("settings sites gate FAILED, settings left alone\r\n");
    }
    int a = detour(BASE_SITE, 8, (void *)stub_base);
    int b = detour(ENEMY_SITE, 9, (void *)stub_enemy);
    install_update_hook(); install_hit_hook(); install_car_hit_hook(); install_dog_hooks(); /* both roles: on the host they handle the proxy (0.30-0.35 had them on the client only) */
    if (!g_lobby_on && g_role == 0) install_player_hooks();
    install_menu_hook();
    install_state_hooks();   /* 0.233 */   /* 0.125: the host too (logging; g_block_menu is never set there) */
    install_aa_hook();
    install_cx_hooks();
    install_cxw_hook();
    install_grg_hook();   /* 0.411 */
    install_gfm_hook();   /* 0.479 */
    install_incar_hook();   /* 0.435 */
    if (!g_lobby_on) { install_ar_hooks(); install_tx_hooks(); }
    install_cs_hook();
    install_path_hook();   /* 0.384 */
    install_esc_nopause();
    install_race_esc_nopause();
    /* install_inv_nopause();  0.362: off - with the world running the game's own inventory key opened a second inventory
       inside the first (0x593A25 -> 0x59015F from the world update), and closing crashed (0x5EA8C9) */
    install_help_hook();
    install_hud_hook();   /* 0.214 */
    install_mm_hooks();
    if (!g_lobby_on && g_role == 1) client_role_patches();
    CreateThread(0, 0, lobby_thread, 0, 0, 0);   /* 0.159: always (net + New Game together); its window only with lobby=1 */
    if (0) {   /* 0.126: the police manager's chase-car maker 0x4B8940 (ret 0x10; fills the caller's list, empty if
                            it returns at once) off on the client: with the mirrored traffic it converted the same police car
                            again and again (0.125: "Police auto0..9" in 2 s, ~30 cops out of one car) */
        u8 *p = (u8 *)0x004B8940u; u32 old;
        if (p[0] == 0x6A && p[1] == 0xFF && VirtualProtect(p, 3, 0x40, &old)) {
            p[0] = 0xC2; p[1] = 0x10; p[2] = 0x00; VirtualProtect(p, 3, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 3);
            put("police: client chase cars off (0x4B8940 -> ret 0x10)\r\n");
        } else put("police: 0x4B8940 unexpected bytes\r\n");
    }
    CreateThread(0, 0, ovl_thread, 0, 0, 0);   /* 0.156: both sides (cutscene wait) */
    install_item_hooks();
    install_car_hook();
    if (g_trf_on) install_cnv_hook();
    install_avi_hook();   /* 0.247 */
    install_cc_guard();   /* 0.251 */
    install_cc_hook();
    install_fire_hook();   /* 0.350 */
    install_sv_hook();
    install_race_hook();   /* 0.296 */
    if (g_ped_on) install_pedmodel_hook();
    if (g_trf_on) install_drv_hooks();
    install_damage_hooks();
    if (g_passenger) install_exit_hook();
    put("detour base "); put(a ? "ok" : "FAILED"); put(", enemy "); put(b ? "ok" : "FAILED"); put("\r\n");
    flush();
}

BOOL WINAPI DllMain(HANDLE self, u32 reason, void *reserved) {
    (void)reserved;
    if (reason == 1) { /* DLL_PROCESS_ATTACH */
        DisableThreadLibraryCalls(self);
        start(self);
    } else if (reason == 0 && g_log != (HANDLE)-1) { /* DLL_PROCESS_DETACH */
        summary("exit");
        {   /* 0.263: the game quit by itself during a restart load (no exception): who called ExitProcess */
            u32 *sp; __asm__ volatile("movl %%esp, %0" : "=r"(sp));
            u32 shown = 0; put("EXIT: stack code addresses:");
            for (u32 k = 0; k < 4096 && shown < 40; k++) {
                if (IsBadReadPtr(sp + k, 4)) break;
                u32 v = sp[k];
                if ((v >= 0x00401000u && v < 0x00620000u) || (v >= 0x10001000u && v < 0x10200000u)) { put(" "); putx(v); shown++; }
            }
            put("\r\n");
        }
        CloseHandle(g_log);
        g_log = (HANDLE)-1;
    }
    return 1;
}
