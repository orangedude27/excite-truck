extern unsigned char btaHhEnableEvtLogStr[];
extern unsigned char gWudDevInfo[];
extern unsigned char gHiddControlBlock[];
extern unsigned char gHcisuH2ChunkCfg[];
extern void WUDiMoveTopStdDevInfoPtr(unsigned char *);
void l2cu_send_peer_disc_rsp(void *p_lcb, int remote_id, int local_cid, int remote_cid);
extern unsigned char l2cu_lcb_disconnecting(void);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <stdarg.h>
#include <printf.h>
#include "revolution/BTE/stack/include/btm_api.h"
struct BtaHhFindMessages { u8 found[0x24]; u8 inUse[0x34]; u8 limit[0x2C]; };
#include "revolution/BTE/stack/include/gap_api.h"
#define btm_sco_chk_pend_unpark btm_sco_chk_pend_unpark_old2
#include "revolution/BTE/stack/btm/btm_int.h"
#undef btm_sco_chk_pend_unpark
#define btsnd_hcic_reject_conn btsnd_hcic_reject_conn_public
#define btsnd_hcic_reject_esco_conn btsnd_hcic_reject_esco_conn_public
#define btsnd_hcic_accept_conn btsnd_hcic_accept_conn_public
#define btsnd_hcic_write_cur_iac_lap btsnd_hcic_write_cur_iac_lap_hcimsgs
#define btsnd_hcic_exit_sniff_mode btsnd_hcic_exit_sniff_mode_api
#define btsnd_hcic_sniff_mode btsnd_hcic_sniff_mode_api
#define btsnd_hcic_hold_mode btsnd_hcic_hold_mode_api
#define btsnd_hcic_accept_esco_conn btsnd_hcic_accept_esco_conn_api
 #define btsnd_hcic_set_event_filter btsnd_hcic_set_event_filter_4arg
 #define btsnd_hcic_read_stored_key btsnd_hcic_read_stored_key_public
 #include "revolution/BTE/stack/include/hcimsgs.h"
 #undef btsnd_hcic_read_stored_key
 extern int btsnd_hcic_read_stored_key(void *, u8 *, u8);
 #undef btsnd_hcic_set_event_filter
extern BOOLEAN btsnd_hcic_set_event_filter(void *, UINT8, UINT8, UINT8 *, UINT8);
#undef btsnd_hcic_accept_esco_conn
#undef btsnd_hcic_sniff_mode
#undef btsnd_hcic_exit_sniff_mode
#undef btsnd_hcic_write_cur_iac_lap
#undef btsnd_hcic_accept_conn
#undef btsnd_hcic_reject_esco_conn
#undef btsnd_hcic_reject_conn
#undef btsnd_hcic_hold_mode
extern s32 btsnd_hcic_hold_mode(u8 *, u16, u16, u16);
#include "revolution/BTE/bta/include/ptim.h"
extern int btsnd_hcic_reject_conn(void *, u8 *, u8);
extern int btsnd_hcic_reject_esco_conn(void *, u8 *, u8);
#include "revolution/BTE/gki/platform/gki_int.h"
#include "revolution/BTE/gki/common/gki.h"
#include <revolution/OS.h>
#include "revolution/BTE/stack/include/hiddefs.h"
extern void BTA_DmSetVisibility(unsigned char, unsigned char);
typedef struct {
    u8 _p0[0x110];
    u32 earlyMode;
    f32 preDelayTimeMax;
    f32 preDelayTime;
    u32 fusedMode;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 crosstalk;
    f32 earlyGain;
    f32 fusedGain;
    void *busIn;
    void *busOut;
    f32 outGain;
    f32 sendGain;
} AutoReverbExp;
typedef struct {
    AutoReverbExp exp;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
    f32 crosstalk;
} AutoReverbHi;


/* Forward declare tL2C_CONN_INFO for l2c_csm_w4_l2ca_connect_rsp */
typedef struct {
    u8 bd_addr[6];
    u8 status;
    u16 psm;
    u16 l2cap_result;
    u16 l2cap_status;
    u16 remote_cid;
} tL2C_CONN_INFO;
typedef struct { UINT8 tod; UINT8 app_id; } BtaHhSptTodLocal;
typedef struct { UINT8 max_devt_spt; UINT8 _pad[3]; BtaHhSptTodLocal *p_devt_list; } BtaHhCfgLocal;
extern u8 gkiTaskIdStub(void);
  extern char gkiErrStrBufSizeTooBig[];
  extern char l2capLogW4L2caConRspEvtStr[];
  void rfc_send_buf_uih();
void rfc_process_mx_message();

/* logical struct used for decoding RFCOMM MX frames (see rfc_int.h) */
typedef struct {
    UINT8 dlci;
    UINT8 type;
    UINT8 cr;
    UINT8 ea;
    UINT8 pf;
    UINT8 credit;
    union {
        struct { UINT8 dlci; UINT8 frame_type; UINT8 conv_layer; UINT8 priority; UINT8 t1; UINT16 mtu; UINT8 n2; UINT8 k; } pn;
        struct { UINT8 *p_data; UINT16 data_len; } test;
        struct { UINT8 dlci; UINT8 signals; UINT8 break_present; UINT8 break_duration; } msc;
        struct { UINT8 ea; UINT8 cr; UINT8 type; } nsc;
        struct { UINT8 dlci; UINT8 is_request; UINT8 baud_rate; UINT8 byte_size; UINT8 stop_bits; UINT8 parity; UINT8 parity_type; UINT8 fc_type; UINT8 xon_char; UINT8 xoff_char; UINT16 param_mask; } rpn;
        struct { UINT8 dlci; UINT8 line_status; } rls;
    } u;
} MX_FRAME;
extern s32 gUusbDeviceFd;
extern void wudInitSub(void);
extern void l2cu_release_ccb(void *);
extern void l2cu_send_peer_connect_req(void *);
extern void *iosAllocAligned(s32, u32, u32);
extern s32 iosFree(s32, void *);
static void USB_LOG(const char *, ...);
static void USB_ERR(const char *, ...);
extern void bta_hh_add_device_to_list(void *, s8, s16, void *, s32, s32);
extern char btmPairingDoneStr[];
extern char l2capNoBufEchoReqStr[];
extern char gkiErrStrBufSizeZero[];
extern u32 gkiControlBlock[];
extern u8 *pBtaHhCfg;
extern void gkiExceptionHandler();
extern char btmSecEncryptChangeLogStr[];
extern char btmRoleSwitchEventStr[];
extern char btmReadLinkQualityLogStr[];
extern s32 btsnd_hcic_auth_request_800858B0(u16);
extern void btm_sec_collision_timeout(void);
extern void rfc_send_rpn();
extern void rfc_send_msc();
extern u8 HID_HostCloseDev(u8);
static tBTM_STATUS btm_set_inq_event_filter(UINT8, UINT8 *);

typedef struct {
    u8 pad[0x554];
    tBTM_PM_RCB pm_reg_db[BTM_MAX_PM_RECORDS + 1];
} tBTM_PM_REG_DB_MATCH_VIEW;

/* ACL and power-manager fields in this build's BTM control block. */
typedef struct {
    u8 pad00[8];
    BD_ADDR remote_addr;
    u8 pad0E[0x10E];
} tBTM_ACL_PM_VIEW;

typedef struct {
    u8 pad000[0x34];
    tBTM_ACL_PM_VIEW acl_db[4];
    u8 pad4A4[0xB0];
    tBTM_PM_RCB pm_reg_db[2];
    u8 pm_pend_link;
    u8 pm_pend_id;
} tBTM_CB_PM_VIEW;

/* The power manager's per-ACL-link mode control block (btm_int.h's tBTM_PM_MCB)
   as this stack lays it out: 0x22 bytes, one per link in btm_cb at +0x4CC.  The
   header's version is bigger - it holds BTM_MAX_PM_RECORDS + 1 requests and the
   SSR fields this build has - so only the fields this unit reaches are named. */
typedef struct {
    tBTM_PM_PWR_MD req_mode[BTM_MAX_PM_RECORDS]; /* +0x00 what each registered module asked for */
    tBTM_PM_PWR_MD set_mode;    /* +0x14 the mode sent down to the controller */
    UINT16         interval;    /* +0x1E interval from the last mode change */
    tBTM_PM_STATE  state;       /* +0x20 the current mode of the connection */
    BOOLEAN        chg_ind;     /* +0x21 a mode change is on its way */
} tBTM_PM_MCB_VIEW;

typedef struct {
    u8 pad0[0x25];
    u8 link_key[16];
    u8 pad35[0x41];
    u8 sec_flags_76;
    u8 pad77[0x0A];
    u8 sec_flags_81;
} tBTM_SEC_DEV_REC_MATCH_VIEW;

typedef struct {
    u8 pad0[4];
    u32 unk_0x04;
    u8 pad08[0x10];
    u16 hci_handle;
    u8 pad1A[2];
    u8 bd_addr[6];
    u8 dev_class[3];
    u8 pad25[0x10];
    u8 sec_bd_name[0x41];
    u8 sec_flags;
    u8 pad77[8];
    u8 sec_state;
    u8 pad80;
    u8 sm4;
} tBTM_SEC_DEV_REC_DISCONNECT_VIEW;

/* Number of extra link key notifiers registered in btm_cb (btm_cb+0x1924). */
#define BTM_SEC_MAX_LINK_KEY_NOTIFY_CALLBACKS 2

/* The security-manager callbacks as btm_cb holds them.  The app installs the
   first six with BTM_SecRegister(); the header's typedefs for them use the
   248-byte name buffer this stack does not carry, so the name is a plain
   string here (tBTM_SEC_DEV_REC_FULL_VIEW.sec_bd_name). */
typedef UINT8 (tBTM_LINK_KEY_NOTIFY_CB) (BD_ADDR bd_addr, DEV_CLASS dev_class,
                                         u8 *bd_name, LINK_KEY link_key,
                                         UINT8 key_type);
typedef UINT8 (tBTM_AUTH_COMPLETE_CB) (BD_ADDR bd_addr, DEV_CLASS dev_class,
                                       u8 *bd_name, UINT32 result);

/*
 * btm_cb - the BTM module's control block (btmControlBlock) - as this stack lays
 * it out, with the members the security manager uses named.
 */
typedef struct {
    u8      pad_0000[0x0020];
    u8      cfg_pin_type;                /* 0x0020 PIN type from BTM_SetPinType() */
    u8      pad_0021[0x18F3];
    tBTM_LINK_KEY_NOTIFY_CB *p_link_key_callback;    /* 0x1914 new link key */
    u8      pad_1918[0x04];              /* 0x1918 link key request callback */
    tBTM_AUTH_COMPLETE_CB *p_auth_complete_callback; /* 0x191C pairing done */
    u8      pad_1920[0x04];              /* 0x1920 abort callback */
    tBTM_LINK_KEY_NOTIFY_CB *p_link_key_notify_callback
        [BTM_SEC_MAX_LINK_KEY_NOTIFY_CALLBACKS];     /* 0x1924 extra notifiers */
        tBTM_RMT_NAME_CALLBACK *p_rmt_name_callback
        [4];                                  /* 0x192C remote name callbacks */
    u8      pin_code_tle[0x10];          /* 0x193C timer waiting for a local PIN */
    void    *pin_code_tle_cback;         /* 0x194C non-NULL while that timer runs */
    u8      pad_1950[0x04];
    BD_ADDR pin_code_bda;                /* 0x1954 device the PIN was asked for */
    u8      pad_195A[0x001A];
    UINT32  dev_rec_count;               /* 0x1974 counter stamped into dev records */
    UINT8   security_mode;               /* 0x1978 BTM_SEC_MODE_* */
    u8      pad_1979[0x02];              /* 0x1979 pairing_disabled, connect_only_paired */
    UINT8   security_mode_changed;       /* 0x197B security_mode raised for pairing */
    UINT8   pin_type_changed;            /* 0x197C PIN type changed for pairing */
    u8      pad_197D[0x0E42];
    UINT8   acl_disc_reason;             /* 0x27BF reason to report when the ACL drops */
    UINT8   trace_level;                 /* 0x27C0 BTM trace level */
} tBTM_CB_SEC_VIEW;

#define btm_cb_sec (*(tBTM_CB_SEC_VIEW *)btmControlBlock)

/*
 * The btm_cb (btmControlBlock) members the security manager uses, named from the
 * code that reads them.  Reading them through tBTM_CB_SEC_VIEW instead changes
 * how the compiler allocates registers, so the code keeps the byte offsets and
 * these macros.
 */
#define btm_cb_cfg_pin_type     (btmControlBlock[0x0020]) /* PIN type from BTM_SetPinType() */
#define btm_cb_security_mode    (btmControlBlock[0x1978]) /* BTM_SEC_MODE_*; 3 is secure pairing here */
#define btm_cb_mode_changed     (btmControlBlock[0x197B]) /* security mode was raised for this pairing */
#define btm_cb_pin_type_changed (btmControlBlock[0x197C]) /* PIN type was changed for this pairing */
#define btm_cb_bonding          (btmControlBlock[0x197D]) /* pairing is bringing a link up */
#define btm_cb_disc_reason      (btmControlBlock[0x197E]) /* reason to report when that link drops */
#define btm_cb_pin_code_len     (btmControlBlock[0x197F]) /* length of the PIN below */
#define btm_cb_pin_code         (btmControlBlock + 0x1980) /* PIN kept for the controller to ask for */
#define btm_cb_trace_level      (btmControlBlock[0x27C0]) /* BTM_TRACE_LEVEL_* */
#define btm_cb_cfg_pin_code_len (btmControlBlock[0x0021]) /* fixed PIN length from BTM_SetPinType() */
#define btm_cb_cfg_pin_code     (btmControlBlock + 0x0022) /* fixed PIN from BTM_SetPinType() */
#define btm_cb_p_pin_callback   (btmControlBlock + 0x1910) /* upper-layer PIN request callback slot */
#define btm_cb_pin_timer        (btmControlBlock + 0x193C) /* PIN request timeout timer */
#define btm_cb_pin_timer_cback  (btmControlBlock + 0x194C) /* its timeout function */
#define btm_cb_pairing_bda      (btmControlBlock + 0x1954) /* BDA of the device being paired */
#define btm_cb_pairing_disabled (btmControlBlock[0x1979]) /* upper layer disabled pairing */
#define btm_cb_connecting_bda   (btmControlBlock + 0x27B4) /* BDA of the device being connected */
#define btm_cb_connecting_dc    (btmControlBlock + 0x27BA) /* its class of device */

/*
 * btm_cb.p_rmt_name_callback[]: the profiles waiting for a remote device's
 * name, BTM_SecAddRmtNameNotifyCallback() filling the slots.  Reading them
 * through a typed pointer of the array's own changes how the compiler
 * addresses them, so the walk keeps a byte pointer at btm_cb and these macros
 * hold the offsets.
 */
#define btm_cb_rmt_name_cb(p)    (*(tBTM_RMT_NAME_CALLBACK **)((p) + 0x192C))
#define btm_cb_rmt_name_cb_at(i) (*(tBTM_RMT_NAME_CALLBACK **)(btmControlBlock + (i) * 4 + 0x192C))

/* The HCI Write_Authentication_Enable command (opcode 0x0C20); the game's
   symbol for it still carries the name of the PIN-type helper next to it. */
#define btsnd_hcic_write_auth_enable btsnd_hcic_write_pin_type_8008543C

/*
 * tBTM_SEC_DEV_REC as this stack lays it out: 0x88 bytes, and 0x10 of them
 * (this build's BTM_SEC_MAX_DEVICE_RECORDS; the header's 100 is a newer
 * config) in btm_cb at 0x1F30, ending where connecting_bda starts at 0x27B0.  The
 * header's struct agrees up to is_originator and then describes a newer
 * stack, so the security-manager bytes at the end are named from the code.
 */
typedef struct {
    tBTM_SEC_SERV_REC *p_cur_service;    /* 0x00 service this connection is for */
    tBTM_SEC_CBACK    *p_callback;       /* 0x04 who asked for security */
    void              *p_ref_data;       /* 0x08 its reference value */
    UINT32             timestamp;        /* 0x0C when the link last came up */
    UINT32             trusted_mask[2];  /* 0x10 bitwise OR of trusted services */
    UINT16             hci_handle;       /* 0x18 */
    UINT16             clock_offset;     /* 0x1A */
    BD_ADDR            bd_addr;          /* 0x1C */
    DEV_CLASS          dev_class;        /* 0x22 */
    LINK_KEY           link_key;         /* 0x25 */
    u8                 sec_bd_name[0x41];/* 0x35 name of the device */
    UINT8              sec_flags;        /* 0x76 BTM_SEC_* flags of what is done */
    u8                 features[8];      /* 0x77 LMP features of the device */
    UINT8              sec_state;        /* 0x7F BTM_SEC_STATE_* */
    UINT8              is_originator;    /* 0x80 we opened the connection */
    UINT8              sec_req;          /* 0x81 BTM_SEC_* requirements of p_cur_service */
    UINT8              link_key_not_sent;/* 0x82 link key notification still owed */
    UINT8              link_key_type;    /* 0x83 */
    UINT8              link_key_changed; /* 0x84 */
    UINT8              conn_up;          /* 0x85 set when a link to a known record comes up */
    UINT8              sm4;              /* 0x86 */
    UINT8              rmt_io_caps;      /* 0x87 */
} tBTM_SEC_DEV_REC_FULL_VIEW;

/* This stack has no role-switch security state, so the "disconnecting" state
   the security manager parks a record in while it drops the link is the
   header's BTM_SEC_STATE_SWITCHING_ROLE (5); its BTM_SEC_STATE_DISCONNECTING
   (6) belongs to a newer stack. */
#define BTM_SEC_STATE_DISCONNECTING_HERE 5

typedef struct {
    char first;
} tRFCOMM_TRACE_TEXT_VIEW;

typedef struct {
    u8 pad0[0x10];
    u8 cb[0x10];
} tBTA_HH_DEV_ENTRY_VIEW;

typedef struct {
    u8 pad0[0x0C];
    u8 sync_state;
    u8 delete_state;
    u8 pad0E;
    u8 stack_state;
    u8 init_state;
    u8 pad11[0x655];
    u8 synced_num;
    u8 sync_skip_checks;
    s8 sync_loop_num;
    u8 sync_type;
    u8 pad66A[0x1E];
    volatile s8 lib_status;
    u8 pad689[7];
    OSAlarm sync_alarm;
} WUDSyncControlView;

typedef struct {
    u8 in_use;
    u8 pad_0x01[9];
    u8 state;
    u8 pad_0x0B;
    u8 conn_tries;
    u8 pad_0x0D[0x0F];
    u8 timer_entry[0x18];
} tHID_HOST_DEV_VIEW;

extern void *WUDiGetNewDevInfo(void);
extern void rfc_port_sm_execute(void *, u16, void *);
extern char rfcNullPortEventStr[];
extern char btmSetAfhChannelsLogStr[];
extern char l2capNoBufConnReqStr[];
typedef struct uusb_cb_t {
    s32 fd;
    u8 pad4[0x0D];
    u8 endpoint;
    u8 intr_endpoint;
    u8 pad13[0x09];
    u8 intr_pool_id;
    u8 pool_id;
    u8 pad1E[0x0A];
    u8 at_0x28;
    u8 state;
    u8 pad2A[2];
    BUFFER_Q acl_q;
    u8 pad38[4];
    BUFFER_Q sco_q;
} uusb_cb_t;
typedef struct {
    u8 pad0[0x12];
    u8 index;
    u8 pad13[3];
    u8 hid_handle;
    u8 pad17[5];
    u8 state;
    u8 pad1D[3];
} tBTA_HH_DEV_CB_MATCH;

typedef struct {
    u8 pad0[0x10];
    tBTA_HH_DEV_CB_MATCH kdev[0x10];
    u8 p_cur[4];
    u8 cb_index[0x10];
    void *p_cback;
    u8 pad228[8];
} tBTA_HH_CB_MATCH;

#define UUSB_CB_DEFINED_EARLY 1
extern u8 btmControlBlock[];
extern char btmCancelRemoteDeviceNameLogStr[];
extern void bteLogMsg0(u32, void *);
extern s32 btsnd_hcic_link_key_neg_reply_800843D8(u8 *);
extern BOOLEAN l2c_link_hci_conn_comp(UINT8 status, UINT16 handle, UINT8 *p_bda);
static inline u8 *btm_bda_to_acl_inl(u8 *bda) {
    u8 *q = btmControlBlock + 0x34;
    u32 j = 0;
    for (; j < 4; j++, q += 0x11C) {
        if (q[0x119] && memcmp(q + 8, bda, 6) == 0) return q;
    }
    return 0;
}
extern uusb_cb_t gUusbControlBlock;
#define gUusbControl gUusbControlBlock
extern char hcisuLogReadIntrDataCBStr[];
extern char gUusbFiberStack[];
__declspec(section ".sdata") extern char sHexByteSpace[];
__declspec(section ".sdata") extern char sNewlineStr[];
extern void a2dpSendMediaTaskMsg(void *);
extern BT_HDR *l2cap_link_chk_pkt_start(BT_HDR *);
extern BOOL l2cap_link_chk_pkt_end(void);
extern u8 gUusbDeviceOpenFlag;
extern u8 gUusbInitializedFlag;
#define gUusbDeviceOpen gUusbDeviceOpenFlag
#define gUusbInitialized gUusbInitializedFlag
extern void uusb_CloseDeviceCB(s8);
extern void uusb_issue_intr_read(void);
extern void uusb_issue_bulk_read(void);
extern s32 IUSB_ReadIntrMsgAsync(s32, u32, u32, void *, void (*)(void), void *);
extern void rfc_port_sm_state_closed(void *, u16, void *);
extern void rfc_port_sm_sabme_wait_ua(void *, u16, void *);
extern void rfc_port_sm_orig_wait_sec_check(void *, u16, void *);
extern void rfc_port_sm_term_wait_sec_check(void *, u16, void *);
extern void rfc_port_sm_opened(void *, u16, void *);
extern void rfc_port_sm_disc_wait_ua(void *, s32, void *);
extern void GAP_Init(void);
extern void bta_sys_init(void);
extern void ptim_timer_init(void *, s32, u8);
extern u8 *pBtaPmCfg;
extern u8 btaDmBondedDevList[];
extern void bta_dm_pm_cback(u8, u8, u8, u8 *);
extern void bta_dm_pm_btm_cback(void *, s8, s16, s8);

extern void bta_hh_free_buf(void *);
extern void bta_hh_clean_up_kdev(void *);
extern void wudAppCallback(void *, void *, void *, void *, void *, u32);
extern void btmInitHook(void);
extern void btmSetInitDefaults(void);
extern void btmInitSecurityMode(s8);
extern void btm_sco_init_defaults(void);

extern void BTM_SendHciReset(void (*)(void));
extern void btsndHcicWriteScanEnable(u8 *, u8);
extern void RFCOMM_Init(void);
extern void rfcomm_l2cap_if_init(void);
extern int btu_hcif_send_cmd();
extern void btsndHcicWriteClassOfDevice(void *, void *);
extern void hidh_init(void);
extern void debugPrint(const char *, ...);
extern s32 SCCheckStatus(void);
extern s32 SCSetBtDeviceInfoArray(void *);
extern char btaInitStartedStr[];
extern char btaInitDoneStr[];
extern u32 gWudReady;
extern u8 gTraceLevel;
extern int bteInitStack(void);
extern void GKIDisable(void);
extern void GKI_enableRVL(void);
extern void setBtaTraceLevel(u8);
extern void stopProtocolTimer(void *, s32, void *);
extern u8 setL2capTraceLevel(u8);
extern u8 setBteTraceLevel(u8);
extern void SCInit(void);
extern char btmWrongDevHandleStr[];
extern u8 btaHhActionTbl[];
extern u8 rfcCrctable[];
extern u8 rfcCalcFcs(u16, u8 *);
extern u8 gapControlBlock[];
extern void gap_conn_cb(void *);
extern void gap_inq_cb(void *);
extern u8 btaHhStateTbls[];
extern char *bta_hh_evt_code(u32);
extern char sdpServiceDiscoveryNameStr[];
extern char rfcPortParNegIndLogStr[];
extern char rfcPortParNegIndNoPortStr[];
extern void *port_find_dlci_port(unsigned int);
extern void rfc_port_timer_start(void *, u16);
extern void port_select_mtu(void *);
extern void rfcommParNegRsp(void *, u16, u16, u16, u16, u16, u16);
extern void rfc_send_dm(void *, u8, u8);
extern unsigned char gHcisuH2ChunkCfg[];
extern u16 UUSB_Write(s32, u8 *, u16, BT_HDR *);
extern void sdp_connect_ind(u8 *, u16, u16, u8);
extern void sdp_connect_cfm(u16, u16);
extern void sdp_config_ind(u16, void *);
extern void sdp_config_cfm(u16, u16 *);
extern void sdp_disconnect_ind(u16, u8);
extern void sdp_disconnect_cfm(u16, u16);
extern void sdp_data_ind(u16, void *);
extern u8 l2capRegisterCalledLogStr[];
extern u8 HID_HostOpenDev(u32);
extern u8 HID_HostRemoveDev(u32);
extern u8 HID_HostAddDev(u8 *, u16, u8 *);
extern s32 HID_HostSetSecurityLevel(void *, u8);
extern char lbl_803152B0[];
extern char lbl_803152D0[];
extern u8 lbl_80559058;
extern char lbl_80319278[];
extern char lbl_80319290[];
extern void RFCOMM_ParNegReq(void *, s32, s32);
extern void rfc_release_multiplexer_channel(void *);
extern void port_release_port(void *);
extern void rfc_check_mcb_active(void *);
extern u8 gHiddControlBlock[];
extern char lbl_80317700[];
extern void hidd_pm_timer(void *);
u8 btm_sec_start_authorization(u8 *p);
extern void *l2cu_allocate_lcb(u8 *);
extern BOOLEAN l2cu_create_conn(void *);
extern u8 l2cbControlBlock[];

/* The L2CAP control block l2cb (l2c_int.h's tL2C_CB): l2cbControlBlock is its
   address and byte 0 is its first field, l2cb.l2cap_trace_level. The stack's
   L2CAP_TRACE_* macros compare it with bt_types.h's BT_TRACE_LEVEL_* values
   (1 error, 2 warning, 3 API, 4 event) and hand the message to the LogMsg_N()
   trace functions (bteLogMsg0/_954/_96C/_984/_9CC take the number of
   parameters to print, plus the trace code TRACE_CTRL_GENERAL |
   TRACE_LAYER_L2CAP | TRACE_ORG_STACK | TRACE_TYPE_*). */
#define l2cb_trace_level l2cbControlBlock[0]
#define l2cb_link_role    l2cbControlBlock[1] /* default ACL link role (master/slave) copied into new LCBs */
#define l2cb_num_links_active (*(u16 *)(l2cbControlBlock + 0x7B8)) /* LCBs handed out and not released */
#define l2cb_idle_timeout     (*(u16 *)(l2cbControlBlock + 0x7BA)) /* seconds a link may stay idle */

/* The L2CAP link control block, as far as this unit reaches into it (the game
   runs an older stack than l2c_int.h, so only the fields it uses are named). */
typedef struct {
    u8      pad_00[4];
    s32     link_state;     /* +0x04  a LST_* link state */
    void   *p_first_ccb;    /* +0x08  first channel on this link (ccb_queue.p_first_ccb) */
    u8      pad_0C[4];
    TIMER_LIST_ENT timer_entry; /* +0x10  this link's timeout entry (btu_start/stop_timer) */
    u16     handle;         /* +0x28  ACL connection handle, used with the LM */
    u8      remote_bd_addr[6]; /* +0x2A  the peer's Bluetooth address (BD_ADDR) */
    u8      link_role;      /* +0x30  master or slave */
    u8      id;             /* +0x31  identifier of the next command we send */
    u16     link_flush_tout;/* +0x32  flush timeout in use on this link, in the units the
                               L2CAP flush_to option uses; HCI_INVALID_HANDLE when unset */
    u8      pad_34[0xD];
    u8      is_congested;   /* +0x41  set while the link's transmit queue is at or over
                               its quota; channels answer L2CA_DataWrite with CONGESTED */
    u8      pad_42[0x12];
    void   *p_echo_rsp_cb;  /* +0x54  echo response callback, NULL when none is set */
} tL2C_LCB_VIEW;

/* The L2CAP channel state machine states (l2c_int.h's tL2C_CHNL_STATE); the game
   numbers them the same way, so these are the header's names. */
typedef enum {
    CST_CLOSED,                   /* channel is in closed state */
    CST_ORIG_W4_SEC_COMP,         /* originator waits for security clearance */
    CST_TERM_W4_SEC_COMP,         /* acceptor waits for security clearance */
    CST_W4_L2CAP_CONNECT_RSP,     /* waiting for the peer's connect response */
    CST_W4_L2CA_CONNECT_RSP,      /* waiting for the upper layer's connect response */
    CST_CONFIG,                   /* negotiating configuration */
    CST_OPEN,                     /* data transfer state */
    CST_W4_L2CAP_DISCONNECT_RSP,  /* waiting for the peer's disconnect response */
    CST_W4_L2CA_DISCONNECT_RSP    /* waiting for the upper layer's disconnect response */
} tL2C_CHNL_STATE;

/* The registration control block (l2c_int.h's tL2C_RCB): one per PSM an
   application registered with L2CA_Register(), 0x2C bytes each in the pool
   l2cu_register_for_connection hands out, holding the API callbacks L2CAP
   calls back into (their prototypes are l2c_api.h's tL2CA_*_CB). */
typedef struct {
    u8   in_use;                                              /* +0x00 */
    u8   pad_01;
    u16  psm;                                                 /* +0x02  PSM this is registered for */
    void (*pL2CA_ConnectInd_Cb)(u8 *bd_addr, u16 lcid, u16 psm, u8 status);
                                                              /* +0x04  peer wants to connect */
    void (*pL2CA_ConnectCfm_Cb)(u16 lcid, u16 status);        /* +0x08  our connect request done */
    void (*pL2CA_ConnectPnd_Cb)(u16 lcid);                    /* +0x0C  peer's connect still pending */
    void (*pL2CA_ConfigInd_Cb)(u16 lcid, void *p_cfg);        /* +0x10  peer wants to configure */
    void (*pL2CA_ConfigCfm_Cb)(u16 lcid, void *p_cfg);        /* +0x14  our config request done */
    void (*pL2CA_DisconnectInd_Cb)(u16 lcid, u16 need_confirm);
                                                              /* +0x18  channel is going away */
    void (*pL2CA_DisconnectCfm_Cb)(u16 lcid, u16 result);     /* +0x1C  our disconnect done */
    void (*pL2CA_QoSViolationInd_Cb)(u8 *bd_addr);            /* +0x20  link QOS was violated */
    void (*pL2CA_DataInd_Cb)(u16 lcid, void *p_buf);          /* +0x24  data from the peer */
    void (*pL2CA_CongestionStatus_Cb)(u16 lcid, u16 congested);/* +0x28  transmit queue filled up */
} tL2C_RCB_VIEW;

/* A two-word piece of the 24-byte FLOW_SPEC. The stack copies a whole QOS block
   three of these at a time, which is how the compiler lays that struct copy out. */
typedef struct { u32 word[2]; } tL2CAP_QOS_PART;

/* The L2CAP channel control block (l2c_int.h's tL2C_CCB); the game lays it out
   the same way, so the names below are the header's. */
typedef struct t_l2c_ccb_view {
    u8              pad_00[4];
    tL2C_CHNL_STATE chnl_state;   /* +0x04  where this channel is in the CSM */
    u8              pad_08[8];
    tL2C_LCB_VIEW  *p_lcb;        /* +0x10  the link this channel is assigned to */
    u16             local_cid;    /* +0x14  our CID on that link */
    u16             remote_cid;   /* +0x16  the peer's CID */
    TIMER_LIST_ENT  timer_entry;  /* +0x18  this channel's timeout entry */
    tL2C_RCB_VIEW  *p_rcb;        /* +0x30  registration control block of the PSM */
    u8              config_done;  /* +0x34  IB_CFG_DONE / OB_CFG_DONE flags */
    u8              local_id;     /* +0x35  identifier of the last command we sent */
    u8              remote_id;    /* +0x36  identifier of the peer's last command */
    u8              pad_37;
    u16             our_mtu;      /* +0x38  MTU our configuration asked for (l2cu_process_our_cfg_req) */
    u16             peer_mtu;     /* +0x3A  MTU the peer's configuration allows us to send
                                     (l2cu_process_peer_cfg_req, clamped to 0x69B) */
    u16             our_flush_to; /* +0x3C  flush timeout our configuration asks for */
    u8              pad_3E[0x1A];
    tL2CAP_QOS_PART our_qos[3];   /* +0x58  the FLOW_SPEC our configuration sends */
} tL2C_CCB_VIEW;

/* Events l2c_csm_execute() (fn_80089E40) feeds the state handlers. This stack
   predates l2c_int.h's L2CEVT_ list: it has no L2CEVT_L2CAP_INFO_RSP and no
   L2CA_FLUSH_REQ, and numbers the security events after the link ones, so the
   values are the game's own. Checked against the senders: the HCI connect
   complete sends 0/1, a link disconnect 3, a QOS violation 6, the peer's
   connect signalling 10..13, a data indication 19, L2CA_ConnectReq 20,
   L2CA_ConfigRsp 24/25, L2CA_DisconnectReq 26, L2CA_DisconnectRsp 27,
   L2CA_DataWrite 29 and l2c_process_timeout 30. */
#define L2CEVT_LP_CONNECT_CFM        0  /* lower layer connect confirm */
#define L2CEVT_LP_CONNECT_CFM_NEG    1  /* lower layer connect confirm (failed) */
#define L2CEVT_LP_DISCONNECT_IND     3  /* link was disconnected */
#define L2CEVT_LP_QOS_VIOLATION_IND  6  /* lower layer QOS violation indication */
#define L2CEVT_L2CAP_CONNECT_REQ     10 /* peer connection request */
#define L2CEVT_L2CAP_CONNECT_RSP     11 /* peer connection response */
#define L2CEVT_L2CAP_CONNECT_RSP_PND 12 /* peer connection response pending */
#define L2CEVT_L2CAP_CONNECT_RSP_NEG 13 /* peer connection response (failed) */
#define L2CEVT_L2CAP_CONFIG_REQ      14 /* peer configuration request */
#define L2CEVT_L2CAP_CONFIG_RSP      15 /* peer configuration response */
#define L2CEVT_L2CAP_CONFIG_RSP_NEG  16 /* peer configuration response (failed) */
#define L2CEVT_L2CAP_DISCONNECT_REQ  17 /* peer disconnect request */
#define L2CEVT_L2CAP_DISCONNECT_RSP  18 /* peer disconnect response */
#define L2CEVT_L2CAP_DATA            19 /* peer data */
#define L2CEVT_L2CA_CONNECT_REQ      20 /* upper layer connect request */
#define L2CEVT_L2CA_CONNECT_RSP      21 /* upper layer connect response */
#define L2CEVT_L2CA_CONNECT_RSP_NEG  22 /* upper layer connect response (failed) */
#define L2CEVT_L2CA_CONFIG_REQ       23 /* upper layer config request */
#define L2CEVT_L2CA_CONFIG_RSP       24 /* upper layer config response */
#define L2CEVT_L2CA_CONFIG_RSP_NEG   25 /* upper layer config response (failed) */
#define L2CEVT_L2CA_DISCONNECT_REQ   26 /* upper layer disconnect request */
#define L2CEVT_L2CA_DISCONNECT_RSP   27 /* upper layer disconnect response */
#define L2CEVT_L2CA_DATA_WRITE       29 /* upper layer data to send */
#define L2CEVT_TIMEOUT               30 /* channel timeout */

/* Bits of the CCB's config_done byte (l2c_int.h's IB_CFG_DONE / OB_CFG_DONE). */
#define IB_CFG_DONE                  0x01 /* our config response was received */
#define OB_CFG_DONE                  0x02 /* peer config response was received */

/* The L2CAP link states (l2c_int.h's tL2C_LINK_STATE); the game numbers them
   the same way. p_lcb's +0x04 link_state field holds one of these. */
#define LST_DISCONNECTED             0  /* link control block is free */
#define LST_CONNECT_HOLDING          1  /* waiting for another link to drop */
#define LST_CONNECTING_WAIT_SWITCH   2  /* waiting for a role switch to connect */
#define LST_CONNECTING               3  /* ACL connect request has been sent */
#define LST_CONNECTED                4  /* link is up */
#define LST_DISCONNECTING            5  /* tearing the link down */

/* Link timeouts in seconds passed to btu_start_timer() (l2c_int.h / bt_target.h). */
#define L2CAP_ECHO_RSP_TOUT          30 /* waiting for the peer's echo response */
#define L2CAP_LINK_STARTUP_TOUT      60 /* link left idle right after connecting */

/* Seconds an L2CAP channel waits for the peer; this stack uses 30 both while
   negotiating a configuration and while tearing the channel down. */
#define L2CAP_CHNL_TIMEOUT           30

/* Extra seconds it waits after the peer answered a connect request with
   "pending" (l2c_int.h's L2CAP_CHNL_CONNECT_TOUT_EXT). */
#define L2CAP_CHNL_CONNECT_TOUT_EXT  120

extern void l2c_init(void);
extern char lbl_803181F0[];
extern void fn_80089E40(void *, u8, void *);
extern u8 lbl_803151D8[];
extern char lbl_8031801C[];
extern char lbl_80318040[];
extern char lbl_8031806C[];
extern char lbl_80318090[];
extern void *l2cu_find_lcb_by_bd_addr(u8 *addr);
extern void l2c_link_hci_conn_req(u8 *bd_addr);
extern u8 l2cuGetDefaultLinkRole(void);
extern char lbl_80318BE8[];
extern char lbl_80318C08[];
typedef BOOLEAN l2c_conn_ret;
extern l2c_conn_ret l2cu_create_conn_after_switch(void *p_lcb);
extern u8 gWudStringTable[];
extern u8 wudCB[];
extern u8 gBtDeviceInfoDirty;
extern u8 lbl_803934C0[];
extern u8 gWudFoundRssi;
extern u8 gWudFoundCount;
extern void btaDmSearchCallback(s32, void *);
extern s32 wudSyncBtDeviceInfo(void);
extern s32 wudHandlePairingDone(void);
extern void wudRegisterDevice(void);
extern int wudRemoveDevice(void *);
extern void *WUDiGetDevInfo(u8 *);
extern void *WUDiGetNewDevInfo(void);
extern void WUDiMoveTopSmpDevInfoPtr(u8 *, void *);
extern void WUDiMoveBottomSmpDevInfoPtr_8006B98C(void *);
extern void BTA_DmSearch(u8 *, u32, u32);
extern void BTA_HhOpen(const u8 *, s8, s8);
extern tBTM_STATUS BTM_ReadStoredLinkKey(BD_ADDR, tBTM_CMPL_CB *);
extern tBTM_STATUS BTM_WriteStoredLinkKey(UINT8, BD_ADDR *, LINK_KEY *, tBTM_CMPL_CB *);
extern void SCFlushAsync(void *);
extern void btaDmSearchCancel(void);
extern void WUDStoredLinkKeyCallback(void *);
extern void debugPrint(const char *, ...);
extern u8 gBtDeviceInfoArray[];
extern char lbl_80313238[];
extern u8 lbl_803C0D48[];
extern u8 hidHostCb[];
extern u8 HID_HostWriteDev(u8 dev_handle, u8 t_type, u8 param, u16 data, u8 report_id, BT_HDR *pbuf);
typedef s32 hidh_trans_t;
extern u8 hidh_conn_snd_data(u8 dev_handle, hidh_trans_t trans_type, u8 param, u16 data, u8 report_id, BT_HDR *buf);
extern u8 lbl_8031787C[];
extern char lbl_80317838[];
extern void *l2cu_find_ccb_by_cid(void *, u16);
extern u8 sBtaDmSearch[];
extern char lbl_80316E08[];
extern u32 euartEnabled;
extern void removeTimerFromBtuQueue(void *ptr);
extern u8 btcb[];
extern char lbl_8031A50C[];
extern u8 lbl_80317298[];
extern UINT8 lbl_802EED40[];
extern void sdp_deactivate_ccb(void *);
#include "revolution/BTE/stack/sdp/sdpint.h"
typedef struct {
    UINT32 record_handle;
    UINT32 free_pad_ptr;
    UINT16 num_attributes;
    tSDP_ATTRIBUTE attribute[0x36];
    UINT8 attr_pad[4];
} tSDP_RECORD_VIEW;

/* tSDP_RECORD as this build lays it out: SDP_MAX_PAD_LEN is 350 here, not the 600
   bt_target.h gives the header's tSDP_RECORD, so a record is 0x298 bytes - 0x10 of
   header, SDP_MAX_REC_ATTR attributes and the value pool at 0x138. */
#define SDP_BUILD_MAX_PAD_LEN   350

typedef struct {
    UINT32          record_handle;
    UINT32          free_pad_ptr;
    UINT16          num_attributes;
    tSDP_ATTRIBUTE  attribute[SDP_MAX_REC_ATTR];
    UINT8           attr_pad[SDP_BUILD_MAX_PAD_LEN];
} tSDP_RECORD_BUILD_VIEW;                 /* 0x298 */

/* tSDP_DB with those records: the server database as this build lays it out,
   num_records at +6 and record[] at +8. */
typedef struct {
    UINT32                  di_primary_handle;
    UINT8                   brcm_di_registered;
    UINT16                  num_records;
    tSDP_RECORD_BUILD_VIEW  record[SDP_MAX_RECORDS];
} tSDP_DB_BUILD_VIEW;
#define sdp_cb_server_db_view   ((tSDP_DB_BUILD_VIEW *)(btcb + 0x121C))

/* btcb is the SDP control block (tSDP_CB of stack/sdp/sdpint.h).  Its
   server database starts at 0x121C - di_primary_handle, brcm_di_registered at
   0x1220, num_records at 0x1222 and record[] at 0x1224 - and sdp_cb.trace_level
   is at 0x4630.  The header's tSDP_DB only serves for the first three fields;
   its record[] is followed by the wrong-sized records. */
#define sdp_cb_server_db        ((tSDP_DB *)(btcb + 0x121C))
/* sdp_cb.server_db.num_records.  Reading it through tSDP_DB schedules the record
   pointer's setup differently, so the server-database loops count with this. */
#define sdp_cb_num_records      (*(UINT16 *)(btcb + 0x1222))
#define sdp_cb_record_db        ((tSDP_RECORD_BUILD_VIEW *)(btcb + 0x1224))
#define sdp_cb_trace_level      (btcb[0x4630])
#define sdp_cb_max_attr_list_size   (*(UINT16 *)(btcb + 0x462C))

/* sdp_utils.c's sdpu_find_ccb_by_cid(): looks an SDP connection up in sdp_cb.ccb[]
   (SDP_MAX_CONNECTIONS blocks of 0x478 at sdp_cb + 0x3C) by its L2CAP CID.  It is
   not the L2CAP l2cu_find_lcb_by_handle() its symbol suggests, but this project
   cannot rename the game's symbol, so the source uses the SDK name through this. */
#define sdpu_find_ccb_by_cid sdpu_find_ccb_by_cid_80099E54
extern tCONN_CB *sdpu_find_ccb_by_cid_80099E54(UINT16 cid);

typedef struct { UINT8 pad[0x476]; UINT16 cont_offset; } tSDP_CCB_CONT_VIEW;
static void process_service_attr_rsp(tCONN_CB *, UINT8 *, UINT16);
typedef struct { UINT8 pad[0x418]; UINT32 handles[0x15]; } tSDP_CCB_HANDLE_VIEW;
typedef struct {
    UINT8 pad_0x000[0x418];
    UINT32 handles[0x15];
    UINT16 num_handles;
    UINT8 pad_0x46E[6];
    UINT8 disc_state;
} tCONN_CB_SEARCH_VIEW;
/* tCONN_CB as this build lays it out: the response list is stored inline at 0x26
   (its SDP_MAX_LIST_BYTE_COUNT is 1000 here, not the 4096 of bt_target.h) where
   sdpint.h declares "UINT8 *rsp_list", so every field after it moves: p_db at
   0x410, transaction_id at 0x470.  Fields before 0x26 are still the header's. */
#define SDP_BUILD_MAX_LIST_BYTE_COUNT 1000
#define SDP_CCB_RSP_LIST_OFFSET       0x26
typedef struct {
    UINT8               pad_0x000[0x22];
    UINT16              connection_id;                            /* 0x22 */
    UINT16              list_len;                                 /* 0x24 */
    UINT8               rsp_list[SDP_BUILD_MAX_LIST_BYTE_COUNT];  /* 0x26 */
    UINT8               pad_0x40E[2];
    tSDP_DISCOVERY_DB  *p_db;                                     /* 0x410 */
    UINT8               pad_0x414[4];
    UINT32              handles[SDP_MAX_DISC_SERVER_RECS];        /* 0x418 */
    UINT16              num_handles;                              /* 0x46C */
    UINT16              cur_handle;                               /* 0x46E */
    UINT16              transaction_id;                           /* 0x470 */
} tCONN_CB_ATTR_VIEW;
typedef struct { UINT8 pad[0x24]; UINT16 list_len; UINT8 list_data[1]; } tSDP_CCB_RAW_LIST_VIEW;
/* tCONN_CB as this build lays it out (see tCONN_CB_ATTR_VIEW): the response list
   is stored inline at 0x26, which makes a CCB 0x478 bytes.  Everything up to the
   list sits where sdpint.h puts it. */
typedef struct {
    UINT8            con_state;                               /* 0x00 */
    UINT8            con_flags;                               /* 0x01 */
    BD_ADDR          device_address;                          /* 0x02 */
    TIMER_LIST_ENT   timer_entry;                             /* 0x08 */
    UINT16           rem_mtu_size;                            /* 0x20 */
    UINT16           connection_id;                           /* 0x22 */
    UINT16           list_len;                                /* 0x24 */
    UINT8            rsp_list[SDP_BUILD_MAX_LIST_BYTE_COUNT]; /* 0x26 */
    UINT8            pad_0x40E[0x6A];                         /* 0x40E */
} tCONN_CB_BUILD_VIEW;                                        /* 0x478 */

/* tCONN_CB's client (discovery) fields where this build puts them, after the
   inline response list of tCONN_CB_ATTR_VIEW: the discovery database and its
   callback at 0x410/0x414, and the two discovery state bytes at the end of the
   0x478-byte block (sdpint.h's disc_state and is_attr_search). */
typedef struct {
    UINT8               pad_0x000[0x410];
    tSDP_DISCOVERY_DB  *p_db;                                     /* 0x410 */
    tSDP_DISC_CMPL_CB  *p_cb;                                     /* 0x414 */
    UINT8               pad_0x418[0x5C];
    UINT8               disc_state;                               /* 0x474 */
    UINT8               is_attr_search;                           /* 0x475 */
} tCONN_CB_DISC_VIEW;

/* sdp_cb.ccb[]: the SDP_MAX_CONNECTIONS connection control blocks, after the
   control block's tL2CAP_CFG_INFO. */
#define sdp_cb_ccb    ((tCONN_CB_BUILD_VIEW *)(btcb + 0x3C))
extern char lbl_80317A54[];
extern char lbl_80317A80[];
#include "revolution/BTE/stack/include/wbt_api.h"
extern void AXFXReverbHiExpShutdown();
BOOL AXFXReverbHiExpInit(void*);
extern void __FreeDelayLine(void*);
typedef struct AXFX_BUFFERUPDATE_VIEW {
    s32 *left;
    s32 *right;
    s32 *surround;
} AXFX_BUFFERUPDATE_VIEW;

typedef struct AXFX_BUS_VIEW {
    s32 *left;
    s32 *right;
    s32 *surround;
} AXFX_BUS_VIEW;

typedef struct AXFX_REVERBHI_EXP_VIEW {
    f32 *earlyLine[3];             /* 0x00 */
    u32 earlyPos[3];               /* 0x0C */
    u32 earlyLength;               /* 0x18 */
    u32 earlyMaxLength;            /* 0x1C */
    f32 earlyCoef[3];              /* 0x20 */
    f32 *preDelayLine[3];          /* 0x2C */
    u32 preDelayPos;               /* 0x38 */
    u32 preDelayLength;            /* 0x3C */
    u32 preDelayMaxLength;         /* 0x40 */
    f32 *combLine[3][3];           /* 0x44 */
    u32 combPos[3];                /* 0x68 */
    u32 combLength[3];             /* 0x74 */
    u32 combMaxLength[3];          /* 0x80 */
    f32 combCoef[3];               /* 0x8C */
    f32 *allpassLine[3][2];        /* 0x98 */
    u32 allpassPos[2];             /* 0xB0 */
    u32 allpassLength[2];          /* 0xB8 */
    u32 allpassMaxLength[2];       /* 0xC0 */
    f32 *lastAllpassLine[3];       /* 0xC8 */
    u32 lastAllpassPos[3];         /* 0xD4 */
    u32 lastAllpassLength[3];      /* 0xE0 */
    u32 lastAllpassMaxLength[3];   /* 0xEC */
    f32 allpassCoef;               /* 0xF8 */
    f32 lastLpfOut[3];             /* 0xFC */
    f32 lpfCoef;                   /* 0x108 */
    u32 active;                    /* 0x10C */
    u32 earlyMode;                 /* 0x110 */
    f32 preDelayTimeMax;           /* 0x114 */
    f32 preDelayTime;              /* 0x118 */
    u32 fusedMode;                 /* 0x11C */
    f32 fusedTime;                 /* 0x120 */
    f32 coloration;                /* 0x124 */
    f32 damping;                   /* 0x128 */
    f32 crosstalk;                 /* 0x12C */
    f32 earlyGain;                 /* 0x130 */
    f32 fusedGain;                 /* 0x134 */
    AXFX_BUS_VIEW *busIn;          /* 0x138 */
    AXFX_BUS_VIEW *busOut;         /* 0x13C */
    f32 outGain;                   /* 0x140 */
    f32 sendGain;                  /* 0x144 */
} AXFX_REVERBHI_EXP_VIEW;

extern void AXFXReverbHiExpCallback();
extern u8 lbl_8031ABD8[];
extern f32 lbl_80560D58;
extern f32 lbl_80560D5C;
extern f32 lbl_80560D60;
extern f32 lbl_80560D64;
extern f32 lbl_80560D78;
extern f64 lbl_80560D80;
extern f32 lbl_80560D88;
extern f64 lbl_80560D90;
extern u8 lbl_8031AC98[];
extern f32 lbl_80560D50;
extern f32 lbl_80560D54;
extern u32 lbl_80560D28;

typedef struct {
    void *earlyLine[3];
    u32 earlyPos[3];
    u32 earlyLength;
    u32 earlyMaxLength;
    f32 earlyCoef[3];
    void *preDelayLine[3];
    u32 preDelayPos;
    u32 preDelayLength;
    u32 preDelayMaxLength;
    void *combLine[3][3];
    u32 combPos[3];
    u32 combLength[3];
    u32 combMaxLength[3];
    f32 combCoef[3];
    void *allpassLine[3][2];
    u32 allpassPos[2];
    u32 allpassLength[2];
    u32 allpassMaxLength[2];
    void *lastAllpassLine[3];
    u32 lastAllpassPos[3];
    u32 lastAllpassLength[3];
    u32 lastAllpassMaxLength[3];
} AXFX_REVERBHI_EXP_FREE_VIEW;

extern u8 btmControlBlock[];
extern u8 lbl_80316320[];
extern char btmWarningSetEventFilterFailedStr[];
__declspec(section ".sdata") extern u8 lbl_80560D30[];
__declspec(section ".sdata") extern u8 lbl_80560D34[];
extern u8 btmEscoConnRspNoResourcesStr[];
extern void btaDmRmtNameNotifyCback(u8 *, u8 *, u8 *);
extern void bta_dm_disc_remname_cback(u8 *);
extern void bta_dm_find_services(u8 *);
extern u16 lbl_802EE990[];
void *sdpFindAttributeInRec(void **head, u32 attr);
extern char lbl_80316870[];
extern char lbl_80315D00[];
extern char lbl_8031669C[];
extern char lbl_80317720[];
extern tBTM_SEC_DEV_REC *btm_find_oldest_dev(void);
extern u8 btmEscoConnRspNoResourcesStr[];
extern u8 lbl_80315FBC[];

typedef struct {
    UINT16 dl_len;
    UINT8 *dsc_list;
} tBTA_HH_DEV_DESCR;

typedef struct {
    UINT16 vendor_id;
    UINT16 product_id;
    UINT16 version;
    UINT16 ssr_max_latency;
    UINT16 ssr_min_tout;
    UINT8 ctry_code;
    tBTA_HH_DEV_DESCR descriptor;
} tBTA_HH_DEV_DSCP_INFO;

/* The device control block.  The field types below follow the newer SDK headers
 * and do NOT reproduce this build's layout: the code reads addr at +0x08,
 * attr_mask at +0x0E, w4_evt at +0x10, index at +0x12, app_id at +0x15,
 * hid_handle at +0x16 and vp at +0x17, and walks the kdev[] array in steps of
 * 0x20 -- so here dscp_info is only 8 bytes and mode/state are single bytes.
 * Matched functions therefore address the block by offset (see
 * bta_hh_write_dev_act). */
typedef struct {
    tBTA_HH_DEV_DSCP_INFO dscp_info;
    UINT8 addr[6];
    UINT16 attr_mask;
    UINT16 w4_evt;
    UINT8 index;
    UINT8 sub_class;
    UINT8 sec_mask;
    UINT8 app_id;
    UINT8 hid_handle;
    UINT8 vp;
    UINT8 in_use;
    UINT8 incoming_conn;
    UINT8 opened;
    UINT8 mode;
    UINT8 state;
} tBTA_HH_DEV_CB;

typedef struct {
    UINT8 kb_cb[0x100];
    tBTA_HH_DEV_CB kdev[0x10];
    tBTA_HH_DEV_CB *p_cur;
    UINT8 cb_index[0x10];
    void (*p_cback)(int, void *);
    void *p_disc_db;
    UINT8 trace_level;
    UINT8 cnt_num;
    UINT8 w4_disable;
} tBTA_HH_CB;

extern tBTA_HH_CB *bta_hh_cb_ptr;
#define bta_hh_cb (*bta_hh_cb_ptr)

/* tBTA_HH_STATUS (bta_hh_api.h): BTA_HH_OK, then the handshake errors a device
 * reports, then the BTA-side errors. */
enum {
    BTA_HH_OK,
    BTA_HH_HS_HID_NOT_READY,    /* handshake error : device not ready */
    BTA_HH_HS_INVALID_RPT_ID,   /* handshake error : invalid report ID */
    BTA_HH_HS_TRANS_NOT_SPT,    /* handshake error : transaction not spt */
    BTA_HH_HS_INVALID_PARAM,    /* handshake error : invalid parameter */
    BTA_HH_HS_ERROR,            /* handshake error : unspecified HS error */
    BTA_HH_ERR,                 /* general BTA HH error */
    BTA_HH_ERR_SDP,             /* SDP error */
    BTA_HH_ERR_PROTO,           /* SET_PROTOCOL error, OPEN_EVT only */
    BTA_HH_ERR_DB_FULL,         /* device database full */
    BTA_HH_ERR_TOD_UNSPT,       /* type of device not supported */
    BTA_HH_ERR_NO_RES,          /* out of system resources */
    BTA_HH_ERR_AUTH_FAILED,     /* authentication failed */
    BTA_HH_ERR_HDL
};

/* The callback payload of the events that only carry a result (bta_hh_api.h). */
typedef struct {
    UINT8 status;               /* tBTA_HH_STATUS */
    UINT8 handle;               /* HID device handle */
} tBTA_HH_CBDATA;

/* HID_CONTROL operation code used in BTA_HhSendCtrl() (bta_hh_api.h). */
enum {
    BTA_HH_CTRL_NOP = 0,
    BTA_HH_CTRL_HARD_RESET,
    BTA_HH_CTRL_SOFT_RESET,
    BTA_HH_CTRL_SUSPEND,
    BTA_HH_CTRL_EXIT_SUSPEND,
    BTA_HH_CTRL_VIRTUAL_CABLE_UNPLUG
};

#define BTA_HH_VC_UNPLUG_EVT 13 /* callback event: virtually unplugged */
#define BTA_ID_HH            23 /* this subsystem's id in the BTA system manager */
#define HID_SUCCESS 0
#define BTA_HH_MAX_KNOWN 0x10
extern u8 HID_HostDeregister(void);

/* BTM (btm_int.h / btm_api.h / bt_types.h) types for btm_read_link_policy_complete */
typedef struct {
    UINT16 hci_handle;
    UINT16 pkt_types_mask;
    UINT16 restore_pkt_types;
    UINT16 clock_offset;
    UINT8 remote_addr[6];
    UINT8 remote_dc[3];
    char remote_name[24];
    UINT16 manufacturer;
    UINT16 lmp_subversion;
    UINT16 link_super_tout;
    UINT8 features[8];
    UINT8 lmp_version;
    UINT8 in_use;
    UINT8 link_role;
    UINT8 link_up_issued;
    UINT8 switch_role_state;
    UINT8 change_key_state;
    UINT8 encrypt_state;
    UINT8 mode;
} tACL_CONN_LKP;

typedef struct {
    UINT16 dummy;
    void *p_rlinkp_cmpl_cb;
    void *rlinkp_timer;
} tBTM_DEVCB_LKP;

typedef struct {
    tACL_CONN_LKP acl_db[7];
    tBTM_DEVCB_LKP devcb;
} tBTM_CB_LKP;

extern tBTM_CB_LKP *btm_cb_ptr_lkp;
#define btm_cb_lkp (*btm_cb_ptr_lkp)

typedef void (*tBTM_CMPL_CB_LKP)(void *p1);
typedef struct {
    UINT8 status;
    UINT8 hci_status;
    UINT8 rem_bda[6];
    UINT16 settings;
} tBTM_LNK_POLICY_RESULTS_LKP;
void btu_stop_timer(void *);
#define BTA_HH_DISABLE_EVT 1
#define BTA_HH_API_CLOSE_EVT 0x1701
extern void bta_hh_sm_execute(tBTA_HH_DEV_CB *p_cb, UINT16 event, void *p_data);
extern u8 lbl_80315CA0[];
extern u8 lbl_80559060[1];
extern s32 btsnd_hcic_reset_800857CC(void);
extern u8 sBtaSys[];
extern u8 sBtaTraceLevel;
extern u8 *lbl_80559038;
extern void bta_hh_trace_dev_db(void);

static inline u8 hh_get_trans_status(s32 result) {
    switch (result) {
    case 0:
        return 0;
    case 1: case 2: case 3: case 4:
        return (u8)result;
    case 5: case 6: case 7: case 8: case 9: case 10:
    case 11: case 12: case 13: case 14: case 15:
        return 5;
    default:
        return 5;
    }
}
extern void initTimerListQueue(void *);
extern void btaPostTaskMsg(void *);
  extern void bteLogMsg1(u32 code, void *msg, u16 param);
  extern char lbl_803196B8[];
extern char lbl_803164F4[];
extern char lbl_80319D48[];
extern char lbl_80319EC0[];
extern void bteLogMsg2(u32 code, void *msg, u16 param1, u16 param2);
extern void bteLogMsg6(u32 code, void *msg, s32 param1, s32 param2, u16 param3, u16 param4, u8 param5, u16 param6);
extern u8 lbl_803C4828[];
struct t_port_info;
extern void port_rfc_closed(struct t_port_info *, u8);
extern void rfc_inc_credit(struct t_port_info *, u8);
extern void rfc_send_fcon(void *, s32, void *);
extern void rfc_send_fcon_80093FDC(void *, s32);
extern void PORT_FlowInd(void *, s32, s32);
extern void PORT_LineStatusInd(void *, u8, u8);
extern u32 port_rfc_send_tx_data(void *);
extern void rfc_process_l2cap_congestion(void *, s32);
extern void *port_find_mcb_dlci_port(void *mcb, u8 dlci);
extern void rfc_port_timer_stop(void *);
extern void rfc_timer_stop(void *);
extern void rfc_send_rls(void *, u8, s32, u8);
extern void rfc_check_send_cmd(void *, void *);
extern void rfc_send_pn(void *, s32, s32, s32, s32, s32);
extern void rfcMxSmExecute(void *, s32, s16 *);
extern char lbl_803140D0[];
extern char lbl_80315048[];
extern u8 btaDmControlBlock[];
extern void bta_dm_signal_strength_timer_cback(void *);
extern s32 btmSecReadTrustedMask(void *);
extern char sBtaHhCoOpenText[];
extern char lbl_8031A2C0[];
extern char lbl_8031A2EC[];
extern char lbl_803157DC[];
extern char lbl_803BF240[2000];
extern char lbl_803BFA20[0x5000];
extern char lbl_80559040[4]; /* "%s\n" */
extern u8 sBteTargetMode;
extern u32 uusbCloseNoop(void);
extern void btu_task_msg_handler(void);
extern int vsprintf(char *s, const char *format, va_list arg);
extern int sprintf(char *s, const char *format, ...);
extern void OSReport(const char *msg, ...);

extern void OSReport(const char *msg, ...);

extern const char lbl_80313BB0[];
extern const char lbl_80313BCC[];
extern const char lbl_805590A4;
extern char lbl_8031A620[];
extern u8 lbl_8055DC90;
#include "revolution/BTE/stack/include/sdp_api.h"
#include "revolution/BTE/stack/include/l2c_api.h"
#include "revolution/BTE/stack/include/hidd_api.h"
typedef struct hcisu_if {
    void (*init)(u32, u32, u32);
    void (*open)(void *);
    void (*close)(s32, void *);
} hcisu_if;

typedef struct tUUSB {
    u8 pad0[4];
    u16 at_0x04; // at 0x4
    u16 at_0x06; // at 0x6
    u16 at_0x08; // at 0x8
    u8 padA;     // at 0xA
    u8 at_0x0B;  // at 0xB
    u8 padC[2];
} tUUSB;

typedef struct hcisu_h2_cb_t {
    u8 pad[0x1E];
    u8 at_0x1E; // at 0x1E
    u8 at_0x1F; // at 0x1F
} hcisu_h2_cb_t;

typedef struct tHCI_CFG {
    u16 at_0x00; // at 0x0
    u16 at_0x02; // at 0x2
} tHCI_CFG;

extern hcisu_h2_cb_t gHcisuH2Control;
#define hcisu_h2_cb gHcisuH2Control
extern void UUSB_Register(tUUSB *uusb);
extern void UUSB_Open(tUUSB *uusb, void *cback);
extern s32 IUSB_OpenLib(void);
extern s32 uusb_get_devId(u32 arg0, u32 arg1);
extern void UUSB_Close(void *uusb);
void uusbClose(void);

extern hcisu_if *sHcisuIf;
extern void *lbl_8055DC6C;
extern s32 lbl_8055DC74;
extern void GKI_freebuf(void *);
extern void GKI_shutdown(void);
extern u8 lbl_80559050;
extern s32 lbl_80559054;
extern s32 lbl_8055DC78;
extern s32 lbl_8055DC7C;
extern void initBteProfiles(void);
extern void initBteCoreLayers(void);
extern void OSCancelAlarm(OSAlarm *alarm);


extern char lbl_803131A4[];
s32 wudAppMemAlloc(void *size);

extern char lbl_803131B4[];
void appMemFree(s32 block);

extern char lbl_803131C4[];

extern u8 gWudSyncAlarm[];

/* Interrupt-protected reads of the WUD control block state bytes. */
static inline u8 WUDGetState665(void) {
    BOOL interrupts = OSDisableInterrupts();
    u8 state = wudCB[0x665];
    OSRestoreInterrupts(interrupts);
    return state;
}

static inline u8 WUDGetState664(void) {
    BOOL interrupts = OSDisableInterrupts();
    u8 state = wudCB[0x664];
    OSRestoreInterrupts(interrupts);
    return state;
}

/* Interrupt-protected lookup of device record `index`: records 0-9 at +0x64,
 * the rest at +0x424, each 0x60 bytes. */
static inline u8 *WUDGetDevRecord(s32 index) {
    BOOL interrupts = OSDisableInterrupts();
    u8 *record;
    if (index >= 0 && index < 0xA) {
        record = (u8 *)((u32)wudCB + (u32)index * 0x60u + 0x64);
    } else {
        record = (u8 *)((u32)wudCB + ((u32)(index - 0xA) * 0x60u) + 0x424);
    }
    OSRestoreInterrupts(interrupts);
    return record;
}

#pragma use_lmw_stmw off
#pragma use_lmw_stmw off

void wudSyncDeviceFiber(void);

extern u8 wudFiberStack[];
extern void wudSyncDeviceFiber(void);
extern void deleteAllDevicesFiber(void);

/* --- WUD paired-device database -------------------------------------------------
   One of the device records the WUD control block keeps, as this build lays it out
   (0x60 bytes; same fields and offsets as the SDK's WUDDevInfo in
   include/revolution/WUD/WUD.h, which needs SCDevInfo, so it is repeated here). */
typedef struct {
    u8 conf[0x40];  /* SCDevInfo: device name, class of device, ... */
    u8 devAddr[6];  /* 0x40: BD_ADDR */
    u8 linkKey[16]; /* 0x46: LINK_KEY */
    u8 devHandle;   /* 0x56: HID device handle */
    u8 subclass;    /* 0x57 */
    u8 appID;       /* 0x58 */
    u8 status;      /* 0x59: 0 = free, 1 = registered, >1 while a link is up */
    u8 flags[4];    /* 0x5A: link-key/registration flags */
    u16 hhAttrMask; /* 0x5E: tBTA_HH_ATTR_MASK, the HID attributes read from the device */
} WUDDevInfoSlot;

/* The WUD control block (wudCB, the SDK's "WUDCB _wcb").  This build has no
   stdList[] array, so from the device records on everything sits 0x80 below the
   layout in include/revolution/WUD/WUDInternal.h. */
typedef struct {
    u8 pad0[0x64];
    WUDDevInfoSlot stdDevs[10]; /* WUD_MAX_DEV_ENTRY_FOR_STD standard-pairing devices */
    WUDDevInfoSlot smpDevs[6];  /* WUD_MAX_DEV_ENTRY_FOR_SMP simple-pairing devices */
    u8 connectedNum;            /* 0x664: devices HID is talking to */
    u8 linkedNum;               /* 0x665: devices with a link up */
    u8 pad1[0x22];              /* 0x666..0x687 */
    s8 disableChannel;          /* 0x688: AFH channel to avoid (WUDSetDisableChannel) */
} WUDCBView;

/* include/revolution/WUD/WUDInternal.h's WUDDeleteState; spelled out here because this
   unit does not include the WUD headers. */
#define WUD_STATE_DELETE_CLEANUP_DATABASE 3
#define WUD_STATE_DELETE_CLEANUP_SETTING 5
#define WUDiRemoveDevice wudRemoveDevice /* drops a paired device given its BD_ADDR */

#pragma push
#pragma dont_inline on
#pragma pop

extern void WUDStoredLinkKeyCallback(void *);
extern void *WUDiGetDevInfo(u8 *);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
void wudInitFiber(void);

extern u8 wudCB[];
extern u8 gBtDeviceInfoArray[];
extern void wudInitFiber(void);
extern u8 fn_8006A1DC(void);
extern void fn_8006BAD8(u32, u8 *);
extern s32 SCCheckStatus(void);
extern s32 BTA_EnableBluetooth(void *);
extern s32 SCSetBtDeviceInfoArray(void *);
extern void SCFlushAsync(void *);

#pragma use_lmw_stmw off


void wudSaveBtInfo(void);

void wudSaveBtInfo(void);

typedef struct {
    u8 pad0[0xCC8];
    u32 words[16];
    u8 pad1[0x1D20 - 0xCC8 - 0x40];
    u16 shorts1[16];
    u16 shorts2[16];
} WUDCtrlClearView;

typedef struct {
    u8 pad0[0xCC8];
    u32 words[16];
    u8 pad1[0x1018];
    u16 shorts1[16];
    u16 shorts2[16];
} WUDInitClearView;

extern u8 wudCB[];


extern char lbl_803134A0[];
/* Sets the simple-sync completion callback and returns the previous one. */
void (*WUDSetSyncSimpleCallback(void (*callback)(s32, s32)))(s32, s32) {
    void (*previousCallback)(s32, s32);
    s32 enabled;

    debugPrint(lbl_803134A0);
    enabled = OSDisableInterrupts();
    previousCallback = *(void (**)(s32, s32))(wudCB + 4);
    *(void (**)(s32, s32))(wudCB + 4) = callback;
    OSRestoreInterrupts(enabled);
    return previousCallback;
}

#pragma use_lmw_stmw off
static inline BOOL StartSyncDeviceBusy(void) {
    u8 *base = wudCB;
    BOOL enabled = OSDisableInterrupts();
    if (base[0xC] == 0 && base[0xD] == 0 &&
        base[0xF] == 4 && base[0x10] == 4) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

s32 StartSyncDevice(u8 syncType, s8 syncLoopNum, BOOL syncSkipChecks);
#pragma use_lmw_stmw reset

extern char lbl_803134F0[];
extern s32 StartSyncDevice(u8, s8, BOOL);

extern char lbl_80313520[];
extern void btaDmSearchCancel(void);

s32 WUDSetDisableChannel(s8 afhChannel);

extern u32 wudDownloadHeader;
extern u32 wudDownloadOffset;
extern u32 wudDownloadTotal;
extern u8 wudDownloadData[];
extern void WUDiDownloadPatchCallback(tBTM_VSC_CMPL *);
#pragma unroll 8

extern u8 BTA_DmAddDevice(u8 *, u8 *, u32, u8);
extern void BTA_HhAddDev(const u8 *, u16, u8, u8, const void *);

extern void BTA_HhRemoveDev(u8);
extern u8 wudDeleteSecDevice(u8 *);

#pragma use_lmw_stmw off
#pragma use_lmw_stmw on
extern char lbl_8031377C[];

#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset
extern char lbl_80319994[];
extern u16 gWudQueuedSize[];
extern u32 wudDevAddrTable[]; 

extern u16 gWudQueuedTxSize[];

#pragma push
#pragma use_lmw_stmw off
void gki_init_free_queue(UINT8 id, UINT16 size, UINT16 total, void *p_mem);
#pragma pop
extern void gki_init_free_queue(UINT8, UINT16, UINT16, void *);


void *GKI_getbuf(UINT16 size);

void *GKI_getpoolbuf(UINT8 pool_id);

/* GKI_exception() message strings, as offsets into the GKI strings block that
   starts at gkiErrStrBufSizeZero ("getbuf: Size is zero").  See gki_buffer.c. */
#define GKI_STR_FREE_BUF_CORRUPTED  0x30  /* "Free - Buf Corrupted" */
#define GKI_STR_FREEING_LINKED_BUF  0x48  /* "Freeing Linked Buf" */
#define GKI_STR_BAD_BUF_QID         0x5C  /* "Bad Buf QId" */
#define GKI_STR_SEND_BAD_DEST       0x68  /* "Sending to unknown dest" */
#define GKI_STR_SEND_BUF_CORRUPTED  0x80  /* "Send - Buffer corrupted" */
#define GKI_STR_SEND_BUF_LINKED     0x98  /* "Send - buffer linked" */

void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);


void *GKI_dequeue(BUFFER_Q *p_q);

extern void GKIDisable(void);
extern void GKI_enableRVL(void);
extern u8 gkiTaskIdStub(void);
extern u32 gkiControlBlock[];
extern u8 wudCB[0x1000];
extern u16 gWudQueuedSize[];
extern u32 wudDevAddrTable[];


static UINT8 gki_set_pool_permission_local(UINT8 pool_id, UINT8 permission)
{
    tGKI_COM_CB *p_cb = &((tGKI_CB *)gkiControlBlock)->com;

    if (pool_id < GKI_NUM_TOTAL_BUF_POOLS) {
        if (permission == GKI_RESTRICTED_POOL)
            p_cb->pool_access_mask = (UINT16)(p_cb->pool_access_mask | (1 << pool_id));
        else
            p_cb->pool_access_mask = (UINT16)(p_cb->pool_access_mask & ~(1 << pool_id));
        return GKI_SUCCESS;
    }

    return GKI_INVALID_POOL;
}

static void gki_add_to_pool_list(UINT8 pool_id)
{
    INT32 i;
    INT32 j;
    tGKI_COM_CB *p_cb = (tGKI_COM_CB *)((u8 *)gkiControlBlock + 0x54);

    for (i = 0; i < p_cb->curr_total_no_of_pools; i++) {
        if (p_cb->freeq[pool_id].size <= p_cb->freeq[p_cb->pool_list[i]].size)
            break;
    }

    for (j = p_cb->curr_total_no_of_pools; j > i; j--)
        p_cb->pool_list[j] = p_cb->pool_list[j - 1];

    p_cb->pool_list[i] = pool_id;
}

static void gki_remove_pool_from_list_local(UINT8 pool_id)
{
    UINT8 i;
    tGKI_COM_CB *p_cb = (tGKI_COM_CB *)((u8 *)gkiControlBlock + 0x54);

    for (i = 0; i < p_cb->curr_total_no_of_pools; i++) {
        if (pool_id == p_cb->pool_list[i])
            break;
    }

    while (i < (p_cb->curr_total_no_of_pools - 1)) {
        p_cb->pool_list[i] = p_cb->pool_list[i + 1];
        i++;
    }
}

extern s32 gkiOsMalloc(void);
#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset
extern void gkiExceptionHandler();
extern void gkiPoolFree();
extern char lbl_80314240[];
static void gki_remove_pool_from_list_del(UINT8 pool_id) {
    tGKI_COM_CB *p_cb = (tGKI_COM_CB *)((u8 *)gkiControlBlock + 0x54);
    UINT8 i;
    for (i = 0; i < p_cb->curr_total_no_of_pools; i++) {
        if (pool_id == p_cb->pool_list[i])
            break;
    }
    while (i < (p_cb->curr_total_no_of_pools - 1)) {
        p_cb->pool_list[i] = p_cb->pool_list[i + 1];
        i++;
    }
}
#pragma push
#pragma use_lmw_stmw off
#pragma pop


#pragma push
#pragma use_lmw_stmw off
#pragma push
#pragma scheduling on
#pragma pop
#pragma pop

#pragma dont_inline on

extern s32 wudAppMemAlloc();

extern void appMemFree(s32);


__declspec(section ".sdata") extern u8 gHcisuTypeLengths[];
__declspec(section ".sdata") extern u8 gHcisuTypeMarkers[];
#pragma push
#pragma use_lmw_stmw off
#pragma push
#pragma use_lmw_stmw off
#pragma pop

extern char sHexByteSpace[];
extern char sNewlineStr[];

extern s32 IUSB_ReadBlkMsgAsync(s32, u32, u32, void *, void (*)(void), void *);
#pragma push
#pragma use_lmw_stmw off

#pragma push
#pragma use_lmw_stmw off
#pragma pop

#pragma pop

#pragma pop
extern s32 IUSB_OpenDeviceIds(const char *, u16, u16, s32 *);
extern char lbl_80314898[];
extern char lbl_803148F8[];
extern char sIusbOh0[4];
extern char sIusbOh1[4];
extern s32 lbl_80558FF4;
extern u32 lbl_8055DC54;
extern u32 lbl_8055DC58;

/* uusb control block at gUusbControlBlock (96 bytes): fd @0, state u8 @0x29,
 * BUFFER_Q acl_q @0x2C, BUFFER_Q sco_q @0x3C. */
#ifndef UUSB_CB_DEFINED_EARLY
typedef struct uusb_cb_t {
    s32 fd;              /* 0x0 */
    u8 pad4[0x24];
    u8 at_0x28;
    u8 state;            /* 0x29 */
    u8 pad2A[2];
    BUFFER_Q acl_q;      /* 0x2C */
    u8 pad38[4];
    BUFFER_Q sco_q;      /* 0x3C */
} uusb_cb_t;
#endif

extern uusb_cb_t gUusbControlBlock;
extern OSAlarm lbl_803C0A20;
extern void uusb_CloseDeviceCB(s8);
extern u8 gUusbInitializedFlag;
extern s32 IUSB_CloseDeviceAsync(s32 fd, void (*callback)(void), void *arg);
typedef enum {
    USB_IOCTLV_CTRLMSG,
    USB_IOCTLV_BLKMSG,
    USB_IOCTLV_INTRMSG
} USBIoctl;
#pragma use_lmw_stmw off
extern void DCInvalidateRange(const void* buf, u32 len);
extern s32 __IntrBlkMsgInt(s32 fd, u32 endpoint, u32 length, void* buffer, s32 ioctl, void (*callback)(void), void* callbackArg, s32 async);

extern void hcisuClose(void);
void hcisuSendEvent(u16 *p_buf, u16 event);


extern u32 uusbCloseNoop(void);

void bteLogMsg3(u32 traceMask, void *format);

extern s32 lbl_80558FF0;
extern char lbl_802EE8D8[];
extern u8 lbl_80559048;
extern void initBteLayers();
extern void btuInit();
extern u8 btaDmIsDeviceUp(void);


typedef int (*ShutdownCallbackFn)(int);


/*
 * The BTU (Bluetooth Upper Layers) control block, a tBTU_CB as described by
 * revolution/BTE/stack/include/btu.h:
 *
 *   0x00  tBTU_TIMER_REG  timer_reg[BTU_MAX_REG_TIMER]  { p_tle, timer_cb }
 *   0x10  tBTU_EVENT_REG  event_reg[BTU_MAX_REG_EVENT]  { event_range, event_cb }
 *   0x40  TIMER_LIST_Q    timer_queue                   (1 second per tick)
 *
 * The rest of the block (HCI buffer sizes, command queue) is used by
 * btu_hcif_send_cmd() and btm_read_hci_buf_size_complete().
 */
#define btu_cb                  gHcisuH2ChunkCfg
#define btu_cb_timer_reg(i)     (btu_cb + (i) * 8)          /* tBTU_TIMER_REG  */
#define btu_cb_event_reg(i)     (btu_cb + 0x10 + (i) * 8)   /* tBTU_EVENT_REG  */
#define btu_cb_timer_queue      ((TIMER_LIST_Q *)(btu_cb + 0x40))

/* callback types of btu.h */
typedef void (*tBTU_TIMER_CALLBACK)(TIMER_LIST_ENT *p_tle);
typedef void (*tBTU_EVENT_CALLBACK)(BT_HDR *p_hdr);

#define BTU_MAX_REG_TIMER       2   /* max # timer callbacks which may register */
#define BTU_MAX_REG_EVENT       6   /* max # event callbacks which may register */

/* The BTU task's own state, kept next to the fiber it runs in. */
#define btu_task_dropped_ticks  lbl_80559050 /* alarm ticks lost while the fiber ran */
#define btu_task_is_idle        lbl_80559054 /* TRUE while the fiber is not running */
#define btu_task_ticks          lbl_8055DC78 /* alarm ticks; 500 of them are a second */
#define btu_task_second_tick    lbl_8055DC7C /* tick the last second of work ran on */

/* Timer types held in btu_cb.timer_queue, named as in btu.h. This stack still
   numbers the HCI command complete timeout 60, and has no handler for type 8. */
#define BTU_TTYPE_BTM_DEV_CTL       1
#define BTU_TTYPE_L2CAP_LINK        2
#define BTU_TTYPE_L2CAP_CHNL        3
#define BTU_TTYPE_L2CAP_HOLD        4
#define BTU_TTYPE_SDP               5
#define BTU_TTYPE_BTM_ACL           9
#define BTU_TTYPE_BTM_RMT_NAME      10
#define BTU_TTYPE_RFCOMM_MFC        11
#define BTU_TTYPE_RFCOMM_PORT       12
#define BTU_TTYPE_USER_FUNC         22
#define BTU_TTYPE_BTU_CMD_CMPL      60
#define BTU_TTYPE_HID_HOST_REPAGE_TO 66

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off

void btu_start_timer(void *p_tle, UINT16 event, UINT32 timeout);

#pragma pop

extern unsigned char gHcisuH2ChunkCfg[];
extern unsigned char sBtaSys[];

extern void (*lbl_803C0AD8_callback)(void);
void bdAddrCopy(void *dst_addr, const void *src_addr);

typedef void (*tConnOpenCb)(u8, u8, u16);

void btaSysStopTimer(s32 p_tle);

void btaStartTimer(s32 p_tle, u16 type, s32 timeout);


extern char lbl_80315088[];
extern int strncpy(char *, const char *, unsigned int);
extern u32 lbl_802EE9C0[];

/* bta_dm_cb, the BTA Device Manager control block.  The SDK name belongs to the
 * unbuilt reference source src/revolution/BTE/bta/dm/bta_dm_act.c, so its
 * fields are reached through these.  A PIN request for a peer whose name is not
 * known saves the address, class of device and PIN numeric here while BTM looks
 * the name up; bta_dm_pinname_cback is what BTM then calls back. */
#define bta_dm_cb_p_sec_cback   (*(tBTA_DM_SEC_CBACK **)(btaDmControlBlock + 0x50)) /* the registered DM callback */
#define bta_dm_cb_pin_bd_addr   (btaDmControlBlock + 0xF8)   /* pin_bd_addr */
#define bta_dm_cb_pin_dev_class (btaDmControlBlock + 0xFE)   /* pin_dev_class */
/* bdcpy() of bd.h: the six byte BD_ADDR copy. */
#define bdcpy bdAddrCopy
/* This build's BD_NAME_LEN (the reference headers say 248): a device name in a
 * DM security event is this long, the terminating NUL included. */
#define DM_BD_NAME_LEN 0x21
#define BTA_DM_PIN_REQ_EVT 2 /* tBTA_DM_SEC_EVT of bta_api.h, which is not included here */
#define BTA_DM_LINK_UP_EVT 5
#define BTA_DM_LINK_DOWN_EVT 6
/* The part of tBTA_DM_SEC - the union of the DM security event data - that the
 * PIN-request path fills; the rest of the 0x108 byte event belongs to the other
 * members of that union. */
typedef struct {
    BD_ADDR   bd_addr;                 /* 0x00 peer address */
    u8        bd_name[DM_BD_NAME_LEN]; /* 0x06 peer name, NUL-terminated */
    u8        pad_27[0xFE - 0x27];
    DEV_CLASS dev_class;               /* 0xFE peer class of device */
    u8        pad_101[0x108 - 0x101];
} tDmSecEvent;
/* The security callback an upper layer registers with the Device Manager.  The
 * SDK calls it (event, &event data); the game's code loads it through the
 * control block and keeps that in a register for the call, so the block travels
 * as a third argument here to match what the compiler did. */
typedef void (tBTA_DM_SEC_CBACK)(int event, void *p_sec_event, void *p_dm_cb);
void bta_dm_pinname_cback(tBTM_REMOTE_DEV_NAME *p_result);

static UINT8 bta_dm_new_link_key_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, UINT8 *link_key) {
    /* Build and dispatch a BTA security event for a newly generated link key. */
    u8 sec_event[0x110];
    void (*callback)(int, void *);

    #pragma unused(dev_class)
    bdAddrCopy(sec_event, bd_addr);
    memcpy(sec_event + 6, bd_name, 0x1F);
    sec_event[0x25] = 0;
    memcpy(sec_event + 0xFF, link_key, 0x10);
    sec_event[0xFE] = 1;
    sec_event[0x10F] = 1;
    callback = *(void (**)(int, void *))(btaDmControlBlock + 0x50);
    if (callback != NULL)
        callback(3, sec_event);
    return 1;
}

/* BTM authentication-complete callback: on failure, notify BTA with an AUTH_CMPL event. */
static UINT8 bta_dm_authentication_complete_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, int result) {
    u8 auth_cmpl_event[0x110];
    void (*sec_callback)(int, void *);

    #pragma unused(dev_class)
    if (result != 0) {
        bdAddrCopy(auth_cmpl_event, bd_addr);
        memcpy(auth_cmpl_event + 6, bd_name, 0x1F);
        auth_cmpl_event[0x25] = 0;
        auth_cmpl_event[0x10F] = 0;
        auth_cmpl_event[0xFE] = 0;
        sec_callback = *(void (**)(int, void *))(btaDmControlBlock + 0x50);
        if (sec_callback != NULL)
            sec_callback(3, auth_cmpl_event);
    }
    return 0;
}

extern void bta_dm_rssi_cback(unsigned char *);
extern void bta_dm_link_quality_cback(unsigned char *);


extern u8 lbl_803150C8[];
extern u8 getBtmAclDiscReason(void);
extern void bta_dm_discover_next_device(void);
extern void signalBtaDmDisableEvent(void);
#pragma opt_propagation off
#pragma opt_propagation reset
extern void bdAddrCopy(void *, const void *);
extern void *GKI_getbuf(unsigned short);

extern u8 lbl_803C0B68[];
extern u8 lbl_803150DC[];

void bta_dm_compress_cback(s32 event, u8 service, u8 id, s32 addr);

extern u8 *lbl_80559010;

u8 btmIsDeviceUp(void);

/* Event code posted by this no-payload BTA device-manager request, and the
 * helper that forwards a GKI buffer to the BTA task. */
#define BTA_DM_API_REQUEST_EVT 0x10C
#define bta_sys_sendmsg         btaPostTaskMsg

/* BTA device manager, DM search state machine (SDK bta_dm_main.c).
 * bta_dm_search_st_tbl holds one table per search state (idle, search active,
 * search cancelling, discover active); every row of a table is the event's two
 * action indices into bta_dm_search_action[] followed by the next state.
 * The SDK spells these bta_dm_search_cb / bta_dm_search_st_tbl /
 * bta_dm_search_action, names the reference sources already use, so alias them
 * to the labels this unit was given. */
#define bta_dm_search_st_tbl                    lbl_802EEB50
#define bta_dm_search_action                    lbl_802EEA98

/* state table layout */
#define BTA_DM_SEARCH_NUM_COLS                  3   /* columns of a state table row */
#define BTA_DM_SEARCH_ACTIONS                   2   /* action columns of a state table row */
#define BTA_DM_SEARCH_NEXT_STATE                2   /* row column holding the next state */
#define BTA_DM_SEARCH_IGNORE                    18  /* BTA_DM_SEARCH_NUM_ACTIONS: no action */

/* bta_dm_search_cb.state */
#define DM_SCB_STATE                            (*(u16 *)(sBtaDmSearch + 0x18))

/* type for action functions, and for one state table */
typedef void (*tBTA_DM_ACTION)(BT_HDR *p_data);
typedef const u8 (*tBTA_DM_ST_TBL)[BTA_DM_SEARCH_NUM_COLS];

extern const tBTA_DM_ST_TBL bta_dm_search_st_tbl[];
extern const tBTA_DM_ACTION bta_dm_search_action[];

BOOLEAN bta_dm_search_sm_execute(BT_HDR *p_msg);

extern u8 *pBtaPmCfg;
extern u8 *lbl_8055901C;
extern u8 lbl_802EE8F0[];
extern u8 lbl_80315188[];
extern u8 btaDmBondedDevList[];
extern tBTM_STATUS fn_8007A2C8(u16 *);
extern void bta_dm_pm_set_mode(u8 *, u8);
typedef struct { u8 f0, f1, f2; } PmCfgEntry;
#pragma scheduling 750
extern tBTM_PM_PWR_MD *lbl_80559020;
extern u8 lbl_803151B4[];
extern void bta_dm_pm_timer_cback(void *);

extern u8 HID_HostRegister(void *);
extern void bta_hh_cback(u8, u8, u32, BT_HDR *);
void bta_hh_api_enable(void *enableRequest);

void bta_hh_api_disable(void);

#pragma scheduling 750
void bta_hh_disc_cmpl(void);
extern u8 bta_hh_tod_spt(void *, u8);

extern char lbl_80315230[];
extern char lbl_80315260[];
extern s32 HID_HostGetSDPRecord(void *, void *, u32, void *);
void bta_hh_start_sdp(void *arg0, void *arg1);

extern void btaHhCoOpen();

extern char lbl_8031531C[];
extern void bta_hh_start_sdp(void *, void *);

extern void btaHhCoClose();

#pragma push
#pragma processor 750
void bta_hh_get_acl_q_info(void);
#pragma pop
void bta_hh_write_dev_act(void *p_dev, void *p_msg);

extern char lbl_803156D0[];


/* BTA-HID device maintenance request, this BTE revision's tBTA_HH_MAINT_DEV
 * (bta_hh_int.h).  BTA_HhAddDev() and BTA_HhRemoveDev() queue one for the BTA
 * task; here dscp_info is only the report descriptor, where the newer stack the
 * reference headers describe carries a whole tBTA_HH_DEV_DSCP_INFO. */
typedef u16 tBTA_HH_ATTR_MASK;      /* HID attribute mask (bta_hh_api.h) */
typedef struct {
    BT_HDR              hdr;        /* 0x00 event; layer_specific = device handle */
    BD_ADDR             bda;        /* 0x08 device address */
    UINT16              attr_mask;  /* 0x0E HID attribute mask */
    UINT16              sub_event;  /* 0x10 BTA_HH_ADD_DEV_EVT / BTA_HH_RMV_DEV_EVT */
    UINT8               sub_class;  /* 0x12 class-of-device sub-class */
    UINT8               app_id;     /* 0x13 application ID for this connection */
    tBTA_HH_DEV_DESCR   dscp_info;  /* 0x14 report descriptor */
} tBTA_HH_MAINT_DEV;

#define BTA_HH_API_MAINT_DEV_EVT                  0x170A  /* tBTA_HH_INT_EVT */
#define BTA_HH_ADD_DEV_EVT                        11      /* sub_event: add device */
#define BTA_HH_INVALID_HANDLE                     0xff    /* no device handle yet */
#define bta_sys_sendmsg                           btaPostTaskMsg  /* -> BTA task */

extern void bta_hh_api_enable(void *);
extern void bta_hh_api_disable(void);
extern void bta_hh_disc_cmpl(void);
extern void bta_hh_get_acl_q_info(void);
extern UINT8 bta_hh_find_cb(BD_ADDR);

extern char btmWrongDevHandleStr[];
extern void *jumptable_803159A0[];

#pragma push
#pragma cplusplus on
#pragma pop

extern u8 btmControlBlock[];
extern u8 lbl_80317008[];
extern u8 *pBtaHhCfg;
extern u8 sBtaTraceLevel;
extern u8 lbl_803C0D48[];
extern u8 lbl_80315A64[];
extern void *GKI_getbuf(u16);
extern void bta_hh_free_buf(void *);

extern u8 *pBtaHhCfg;
extern u8 lbl_80315A64[];
extern void bta_hh_free_buf(void *);


extern u8 setPacketTypeMaskStr[];
s32 btsnd_hcic_auth_request_80084478(u16);
s32 btsnd_hcic_auth_request_800844F4(u16);
s32 btsnd_hcic_auth_request_80084570(u16);
s32 btsnd_hcic_write_policy_set_80085668(u16, u16);
#pragma push
#pragma optimization_level 3
#pragma dont_inline off
#pragma pop
#pragma push
#pragma dont_inline off
void btm_acl_removed(u8 *bdAddr);
#pragma pop
extern BOOLEAN l2c_link_hci_disc_comp(UINT16, UINT8);
void btm_acl_device_down(void);

#pragma push
#pragma optimization_level 3
#pragma dont_inline off
#pragma pop

extern void *btmGetLocalFeatures(void);
#pragma push
#pragma dont_inline off
#pragma pop

void btm_read_link_policy_complete(u8 *event);


/* btm_cb.btm_def_link_policy: link policy to ask for on every new ACL link. */
#define btm_cb_def_link_policy      (*(u16 *)(btmControlBlock + 0x4C4))
/* btm_cb.btm_link_policy_settings: policy settings kept for new ACL links; copied into
   the acl_db entry and written to the controller when the link is set up. */
#define btm_cb_link_policy_settings (*(u16 *)(btmControlBlock + 0x4C6))
/* btm_cb.p_acl_change_cback: the upper layer's (BTA's) ACL link up/down notification. */
#define btm_cb_acl_change_cback     (*(void (**)(u8 *, u8 *, u8 *, u8 *, s32))(btmControlBlock + 0x4C8))

#pragma push
#pragma dont_inline off
#pragma pop

#pragma optimization_level 3
#pragma optimization_level 4

extern char lbl_80315F24[];
#pragma opt_lifetimes reset
static __inline u8 *btm_find_dev_by_addr_rssi_80068D68(BD_ADDR bd_addr) {
    u8 *p_dev_rec = btmControlBlock + 0x34;
    u32 i;
    for (i = 0; i < 4; i++, p_dev_rec += 0x11C) {
        if (p_dev_rec[0x119] == 0) continue;
        if (memcmp(p_dev_rec + 8, bd_addr, 6) == 0)
            return p_dev_rec;
    }
    return 0;
}
#pragma push
#pragma dont_inline off
#pragma pop

#pragma inline_max_size 10000
#pragma inline_max_total_size 10000
static __inline u8 *btm_find_dev_by_addr_80068D68(BD_ADDR bd_addr) {
    u8 *p_dev_rec = btmControlBlock + 0x34;
    u32 i;
    for (i = 0; i < 4; i++, p_dev_rec += 0x11C) {
        if (p_dev_rec[0x119] == 0) continue;
        if (memcmp(p_dev_rec + 8, bd_addr, 6) == 0)
            return p_dev_rec;
    }
    return 0;
}
#pragma push
#pragma optimization_level 3
#pragma dont_inline off
#pragma pop

extern char lbl_80315FEC[];

/* btm_cb.devcb.p_lnk_qual_cmpl_cb: callback of the outstanding BTM_ReadLinkQuality */
#define btm_cb_lnk_qual_cmpl_cb (*(tBTM_CMPL_CB **)(btmControlBlock + 0x5FC))
/* btm_cb.devcb.rssi_timer: the timeout the read-RSSI/link-quality commands share */
#define btm_cb_rssi_timer       (btmControlBlock + 0x5C8)
/* btm_cb.acl_db[0]: one tACL_CONN every 0x11C bytes (this build's tACL_CONN is 0x120) */
#define btm_cb_acl_db           (btmControlBlock + 0x34)
#define BTM_LNK_QUALITY_TRACE_FMT lbl_80315FEC /* "BTM Link Quality Complete: Link Quality %d, hci status 0x%02x" */


#pragma push
#pragma dont_inline off
#pragma pop
void btm_chg_all_acl_pkt_types(BOOLEAN start);

static inline u8 *btm_find_dev_entry(BD_ADDR bd_addr) {
    u8 *p_dev_rec;
    s32 i;
    p_dev_rec = btmControlBlock + 0x1F30;
    i = 0;
    do {
        if ((p_dev_rec[0x76] & 0x80) && memcmp(p_dev_rec + 0x1C, bd_addr, 6) == 0)
            return p_dev_rec;
        i++;
        p_dev_rec += 0x88;
    } while (i < 16);
    return 0;
}

#pragma push
#pragma dont_inline off
static inline void btm_stamp_dev_rec(u8 *entry) {
    tBTM_CB_SEC_VIEW *cb = (tBTM_CB_SEC_VIEW *)btmControlBlock;
    UINT32 ts = cb->dev_rec_count;
    *(UINT32 *)(entry + 0xC) = ts;
    cb->dev_rec_count = ts + 1;
}

#pragma pop
#pragma push
#pragma dont_inline off
#pragma pop

#pragma push
#pragma dont_inline off
#pragma pop

/* btm_cb device-control block (devcb): the HCI-reset state machine and the
 * local controller capabilities that get read back after a reset.  Named from
 * btm_dev_init, BTM_DeviceReset and the btm_read_local_*_complete handlers.
 * BTM_CB_PAGE_TIMEOUT and btm_cb_sco_pkt_types are re-defined here (identical
 * to their later definitions) so btm_dev_init, which sits above them, can use
 * the project's names. */
#define btm_cb_hci_cmd_timer (btmControlBlock + 0x574) /* timer waiting on an HCI command reply */
#define btm_cb_dev_class     (btmControlBlock + 0x648) /* local class of device (3 bytes) */
#define BTM_CB_PAGE_TIMEOUT  (*(u16 *)(btmControlBlock + 0x64C)) /* page timeout, 0.625 ms slots */
#define btm_cb_dev_state     (btmControlBlock[0x64E])  /* reset/init state, BTM_DEV_STATE_* */
#define btm_cb_dev_retry     (btmControlBlock[0x64F])  /* retries left for the current step */
#define btm_cb_pkt_types     (*(u16 *)(btmControlBlock + 0x654)) /* supported packet types */
#define btm_cb_sco_pkt_types (*(UINT16 *)(btmControlBlock + 0x656)) /* supported eSCO packet types */
#define btm_cb_afh_first     (btmControlBlock[0x27BD]) /* AFH bad-frame range, first channel */
#define btm_cb_afh_last      (btmControlBlock[0x27BE]) /* AFH bad-frame range, last channel */

#pragma small_data on
void btm_dev_init(void);
void btm_discovery_db_reset(void);
void btm_db_reset(void);

void BTM_DeviceReset(void (*pResetCback)(void *)) {
    /* Resets the BTM device: tears down ACL/DB state, arms the reset timer, and issues HCI reset. */
    register u8 zeroFlag = 0;
    if (*(u32 *)(btmControlBlock + 0x58C) != 0 &&
        *(u32 *)(btmControlBlock + 0x58C) != (u32)pResetCback)
        return;
    btm_acl_device_down();
    btm_db_reset();
    *(volatile u32 *)(btmControlBlock + 0x58C) = (u32)pResetCback;
    *(volatile u8 *)(btmControlBlock + 0x64E) = zeroFlag;
    *(volatile u8 *)(btmControlBlock + 0x64F) = 5;
    btu_start_timer((TIMER_LIST_ENT *)(btmControlBlock + 0x574), 1, 4);
    ((void (*)(void))btsnd_hcic_reset)();
    if (*(void (**)(void *))(btmControlBlock + 0x568) != NULL)
        (*(void (**)(void *))(btmControlBlock + 0x568))((void *)1);
}

/* Send an HCI reset if no other reset callback owns it, tearing down ACL/DB state and starting the reset timer. */
void BTM_SendHciReset_dup(void (*p_cb)(void)) {
    u32 zero = 0;
    if (*(u32 *)(btmControlBlock + 0x58C) != 0 &&
        *(u32 *)(btmControlBlock + 0x58C) != (u32)p_cb &&
        *(u32 *)(btmControlBlock + 0x620) != (u32)p_cb)
        return;
    btm_acl_device_down();
    btm_db_reset();
    *(volatile u32 *)(btmControlBlock + 0x620) = (u32)p_cb;
    *(volatile u8 *)(btmControlBlock + 0x64E) = zero;
    *(volatile u8 *)(btmControlBlock + 0x64F) = 5;
    btu_start_timer((TIMER_LIST_ENT *)(btmControlBlock + 0x574), 1, 4);
    ((void (*)(void))btsnd_hcic_reset)();
    if (*(void (**)(void *))(btmControlBlock + 0x568) != NULL)
        (*(void (**)(void *))(btmControlBlock + 0x568))((void *)1);
}

extern void l2cu_device_reset(void);

void setL2cNumAclBuffers(s16);
s32 btsnd_hcic_inq_cancel_8008576C(void);
s32 btsnd_hcic_inq_cancel_80085850(void);
#pragma scheduling on

extern char btmSetAfhChannelsLogStr[];
extern void btmSecDevReset(void);

/* BTM_ReadLocalDeviceAddr: hand the local BD_ADDR (btm_cb+0x630) and the BTM
 * control block to cb, if one was supplied, then report success. */
tBTM_STATUS btmReadLocalDeviceAddr(void (*cb)(void *, void *)) {
    if (cb != 0) cb(btmControlBlock + 0x630, btmControlBlock);
    return 0;
}

void *btmGetLocalDeviceClass(void);


/* btm_cb.dev_status_cb: the WUD device-status callback slot (+0x568). */
#define vsb_p_dev_status_cb(b) (*(s32 *)((b) + 0x568))

extern char lbl_803161E0[];
extern char btmCancelRemoteDeviceNameLogStr[];

/* btm_cb (btmControlBlock) members the vendor-specific-event handler uses, kept as
   byte offsets so the compiler still reuses one base register for them. */
#define vsb_p_vend_spec_cb(b) (*(void (**)(UINT8, UINT8 *))((b) + 0x56C)) /* registered vendor-event handler */
#define vsb_p_vsc_cback(b)    (*(UINT32 *)((b) + 0x61C))                  /* pending VSC command's callback */
#define vsb_lmp_subversion(b) (*(UINT16 *)((b) + 0x63C))                  /* controller LMP subversion */
#define vsb_vsc_busy(b)       ((b)[0x650])                                /* a VSC command awaits its event */

/* btm_cb.page_timeout: the page timeout in milliseconds.  BTM_WritePageTimeout
   takes it in 0.625 ms slots and converts it; the BTA search times its SDP
   database with it. */
#define BTM_CB_PAGE_TIMEOUT (*(u16 *)(btmControlBlock + 0x64C))

/* The game's btsnd_hcic_write_page_tout: writes the HCI Write_Page_Timeout
   command (opcode 0x0C18) into a buffer the caller took from the command pool
   and hands it to the BTU task. */
#define btsnd_hcic_write_page_tout btsndHcicWritePageTimeout

extern char btmWritePageTimeoutStr[]; /* "BTM: BTM_WritePageTimeout: Timeout: %d." */
extern void btsndHcicWritePageTimeout(void *, u16);


extern char lbl_803162BC[];

/* btm_cb's service-discovery session, the 0x1020 bytes at btm_cb + 0x658: a
 * GKI timer entry first (the search timeout, taken off the BTU timer list when
 * the session is reset), then a state word and the one UUID a search filters
 * on, the completion callback at +0x78, and the SDP database the records are
 * collected into from +0x7C to the end of the block.  The byte at its very end
 * says a search is running; the pointer to the database sits just past the
 * block, at btm_cb + 0x1678. */
#define btm_cb_disc        (btmControlBlock + 0x658)  /* the session block */
#define BTM_DISC_CB_SIZE   0x1020                  /* its size */
#define btm_cb_disc_active (*(u16 *)(btmControlBlock + 0x670)) /* session up with its database */
#define btm_cb_disc_uuid   (*(tBT_UUID *)(btmControlBlock + 0x674)) /* the service class a search looks for */
#define btm_cb_disc_db     ((tSDP_DISCOVERY_DB *)(btmControlBlock + 0x6D4)) /* the database itself */
#define BTM_DISC_DB_SIZE   0xFA0                   /* its size */
#define btm_cb_p_disc_db   (*(tSDP_DISCOVERY_DB **)(btmControlBlock + 0x1678))

extern void btsndHcicWriteInquiryScanActivity(u8 *, u16, u16);
extern void *btmGetLocalDeviceClass(void);
extern void btsnd_hcic_write_cur_iac_lap(u8 *, u8, u8 *);


extern void btsndHcicWritePageScanType(void *, u8);

extern void btsndHcicWriteInquiryMode(void *, UINT8);
extern u8 btmIsDeviceUp(void);

extern u8 lbl_8031637C[];
extern void btsndHcicWriteScanEnable(u8 *, u8);
extern void btsndHcicWritePageScanActivity(u8 *, u16, u16);


extern u8 lbl_803163D0[];


#pragma push
#pragma use_lmw_stmw off


#pragma pop

tINQ_DB_ENT *btm_inq_db_new(BD_ADDR p_bda);

static tBTM_STATUS btm_set_inq_event_filter(UINT8 filter_cond_type, UINT8 *p_filt_cond) {
    /* Set the HCI inquiry event filter (clear, device class, or BD address)
     * and record that an inquiry filter is active. */
    void *p_buf;
    UINT8 condition_length = 6;
    UINT8 condition_buf[6];
    UINT8 *p_cond = condition_buf;

    p_buf = GKI_getpoolbuf(2);
    if (p_buf != NULL) {
        switch (filter_cond_type) {
        case 1:
            memcpy(condition_buf, p_filt_cond, 3);
            memcpy(&condition_buf[3], p_filt_cond + 3, 3);
            break;
        case 2:
            p_cond = p_filt_cond;
            break;
        case 0:
            condition_length = 0;
            break;
        default:
            return 5;
        }

        btmControlBlock[0x1844] = 1;
        ((BOOLEAN (*)(void *, UINT8, UINT8, UINT8 *, UINT8))btsnd_hcic_set_event_filter)(
            p_buf, 1, filter_cond_type, p_cond, condition_length);
        return 1;
    }

    return 3;
}

/*
 * btm_cb.btm_inq_vars - the inquiry variables inside the BTM control block
 * (btmControlBlock) - as this build lays them out.  btm_int.h's
 * tBTM_INQUIRY_VAR_ST describes a newer stack (inq_db[BTM_INQ_DB_SIZE] with
 * 40 entries, an extra tBTM_INQ_PARMS.report_dup, other inq_active masks),
 * while this one has 12 inquiry database entries of 0x1C bytes (see
 * btm_inq_db_new) and an inqparms without report_dup, starting at 0x1834:
 * mode, duration, max_resps, filter_cond_type and the 3-byte filter_cond.
 * So the members are named by offset and read through a byte pointer; reading
 * them through a struct view changes how the compiler allocates registers.
 */
#define BTM_INQ_DB_SIZE_HERE      12  /* inq_db[] entries in this build */
#define btm_cb_inqfilter_cmpl_cb  (*(tBTM_CMPL_CB **)(btmControlBlock + 0x16B8))
#define btm_cb_inq_p_bd_db        (*(tINQ_BDADDR **)(btmControlBlock + 0x16DC))
#define btm_cb_inq_num_bd_entries (*(UINT16 *)(btmControlBlock + 0x16E0))
#define btm_cb_inq_max_bd_entries (*(UINT16 *)(btmControlBlock + 0x16E2))
#define btm_cb_inq_mode           (btmControlBlock[0x1834]) /* tBTM_INQ_PARMS.mode */
#define btm_cb_inq_duration       (btmControlBlock[0x1835])
#define btm_cb_inq_max_resps      (btmControlBlock[0x1836])
#define btm_cb_inq_filter_type    (btmControlBlock[0x1837])
#define btm_cb_inq_filter_cond    (btmControlBlock + 0x1838)
#define btm_cb_per_inq_min_delay  (*(UINT16 *)(btmControlBlock + 0x1840))
#define btm_cb_per_inq_max_delay  (*(UINT16 *)(btmControlBlock + 0x1842))
#define btm_cb_inqfilt_active     (btmControlBlock[0x1844])
#define btm_cb_pending_filt_cmpl  (btmControlBlock[0x1845])
#define btm_cb_inq_state          (btmControlBlock[0x1847])
#define btm_cb_inq_active         (btmControlBlock[0x1848])

/* btm_inq.c's two static inquiry access codes; the game's symbols still carry
   their lbl_ names, so they are aliased here (0x9e8b33 / 0x9e8b00). */
#define general_inq_lap           lbl_80560D30
#define limited_inq_lap           lbl_80560D34

/* inq_active masks as this build numbers them; btm_api.h's are the newer
   stack's (LIMITED 0x2, SSP 0x4, PERIODIC 0x8). */
#define BTM_LIMITED_INQUIRY_ACTIVE_HERE   0x1
#define BTM_PERIODIC_INQUIRY_ACTIVE_HERE  0x4

/*
 * The same btm_cb.btm_inq_vars members through the byte pointer a function
 * keeps in a register (btm_event_filter_complete holds &btm_cb in one, and
 * btm_initiate_inquiry is inlined into it).  The macros above fold to
 * btmControlBlock and cost the compiler an extra address load, so these take the
 * pointer as an argument.
 */
#define btm_inq_filt_cmpl_cb(b)   (*(tBTM_CMPL_CB **)((b) + 0x16B8)) /* p_inqfilter_cmpl_cb */
#define btm_inq_bd_db(b)          (*(tINQ_BDADDR **)((b) + 0x16DC))  /* p_bd_db: answers so far */
#define btm_inq_num_bd(b)         (*(UINT16 *)((b) + 0x16E0))        /* num_bd_entries */
#define btm_inq_max_bd(b)         (*(UINT16 *)((b) + 0x16E2))        /* max_bd_entries */
#define btm_inq_duration(b)       ((b)[0x1835])                      /* inqparms.duration */
#define btm_inq_max_resps(b)      ((b)[0x1836])                      /* inqparms.max_resps */
#define btm_inq_filt_type(b)      ((b)[0x1837])                      /* inqparms.filter_cond_type */
#define btm_inq_filt_cond(b)      ((b) + 0x1838)                     /* inqparms.filter_cond */
#define btm_inq_per_min_delay(b)  (*(UINT16 *)((b) + 0x1840))        /* per_min_delay */
#define btm_inq_per_max_delay(b)  (*(UINT16 *)((b) + 0x1842))        /* per_max_delay */
#define btm_inq_filt_active(b)    ((b)[0x1844])                      /* inqfilt_active */
#define btm_inq_pending_cmpl(b)   ((b)[0x1845])                      /* pending_filt_complete_event */
#define btm_inq_state(b)          ((b)[0x1847])                      /* BTM_INQ_*_STATE */
#define btm_inq_active(b)         ((b)[0x1848])                      /* BTM_*_INQUIRY_ACTIVE masks */

/* This build's largest GKI buffer (pool 3, see gki_buffer_init) and how many
   12-byte tINQ_BDADDR entries fit in it; btm_initiate_inquiry() allocates one
   to record the addresses that answer an inquiry.  gki_target.h's
   GKI_MAX_BUF_SIZE is a newer, bigger configuration. */
#define BTM_INQ_BD_BUF_SIZE_HERE    0x708
#define BTM_INQ_BD_BUF_ENTRIES_HERE (BTM_INQ_BD_BUF_SIZE_HERE / sizeof(tINQ_BDADDR))

void btm_event_filter_complete(UINT8 *p_param);

#pragma push
#pragma use_lmw_stmw off


#pragma pop

extern u8 lbl_80560D38;
extern u8 lbl_80560D3C;
extern tBTM_STATUS btm_pm_snd_md_req(UINT8, int, tBTM_PM_PWR_MD *);
#pragma dont_inline off
static __inline UINT8 btm_pm_find_acl_ind(BD_ADDR remote_bda) {
    UINT8 xx;
    u8 *p_acl = btmControlBlock + 0x34;
    for (xx = 0; xx < 4; xx++, p_acl += 0x11C) {
        if (p_acl[0x119] && memcmp(p_acl + 8, remote_bda, 6) == 0)
            break;
    }
    return xx;
}
#pragma dont_inline reset

extern u8 lbl_802EEBE8[];
/* The stack's own names for the power mode comparison (stack/btm/btm_pm.c). */
#define btm_pm_md_comp_matrix   lbl_802EEBE8 /* who wins each pair of set modes */
#define BTM_PM_NUM_SET_MODES    3             /* only hold, sniff & park */
#define BTM_PM_GET_MD1          1             /* the first mode wins */
#define BTM_PM_GET_MD2          2             /* the second mode wins */
#define BTM_PM_GET_COMP         3             /* the same mode twice: merge the parameters */

/* btm_cb's power-management members and the ACL handle of a link, named from
   the code that reads them.  btm_int.h's tBTM_CB cannot be used here: its
   tACL_CONN is 0x120 bytes where this stack's is 0x11C, and it counts
   MAX_L2CAP_LINKS links where this build has four, so the byte offsets stay. */
#define btm_cb_pm_pend_link  (btmControlBlock[0x564]) /* acl_db entry with a mode change outstanding, 4 (this build's MAX_L2CAP_LINKS) when none */
#define btm_cb_pm_pend_id    (btmControlBlock[0x565]) /* the module waiting for its command status, BTM_PM_SET_ONLY_ID when none */
#define btm_cb_acl_handle(i) (*(u16 *)(btmControlBlock + (i) * 0x11c + 0x34)) /* acl_db[i].hci_handle */

/* The two park-mode command senders.  Like the other senders in this unit they
   build the packet in the buffer they are handed (NULL = allocate one) and the
   game's symbols kept the names of the sniff/hold senders next to them: the
   first writes HCI opcode 0x0805 (Link Policy / Park_Mode, parameters handle,
   interval, interval) and the second 0x0806 (Exit_Park_Mode, parameter handle). */
#define btsnd_hcic_park_mode      btsnd_hcic_hold_mode_80084A34
#define btsnd_hcic_exit_park_mode btsnd_hcic_exit_sniff_mode_80084AE8

/* Continue a role switch / encryption change that waited for the mode change. */
static inline void btm_pm_cont_rswitch_inl(u8 *link, u8 *conn, u16 handle, u8 status) {
    u8 *addr;
    u8 *dev;
    if (link[0x14f] == 1) {
        addr = link + 0x3c;
        dev = (u8 *)btm_find_dev(addr);
        if (dev != 0 && (dev[0x76] & 4)) {
            if (btsnd_hcic_set_conn_encrypt(handle, 0)) {
                link[0x14f] = 2;
                return;
            }
        } else {
            if (btsnd_hcic_switch_role(addr, conn[0x14e] == 0)) {
                link[0x14f] = 0;
                return;
            }
        }
        link[0x14f] = 0;
        if (*(void (**)(void *))(btmControlBlock + 0x62c) != 0) {
            btmControlBlock[0x624] = status;
            (*(void (**)(void *))(btmControlBlock + 0x62c))(btmControlBlock + 0x624);
            *(void (**)(void *))(btmControlBlock + 0x62c) = 0;
        }
    }
}

#pragma opt_propagation off
#pragma opt_propagation reset

/* One entry of btm_cb.sco_cb.sco_db[] - the game's tSCO_CONN, 0x34 bytes.  The
 * header's tSCO_CONN sits at another offset in this build, so this describes
 * the record where it really is and names only what the SCO code reads. */
typedef struct {
    UINT8  _00[8];            /* 0x00: the connect/disconnect callbacks */
    UINT16 state;             /* 0x08: SCO_ST_* */
    UINT8  _0A[0x14 - 0x0A];  /* 0x0A: the HCI handle and the flags after it */
    tBTM_ESCO_PARAMS setup;   /* 0x14: esco.setup - parameters to negotiate with */
    UINT8  _24[4];            /* 0x24: esco.data - the SCO handle of the link */
    BD_ADDR bd_addr;          /* 0x28: esco.data.bd_addr - the peer of the link */
    UINT8  link_type;         /* 0x2E: esco.data.link_type, BTM_LINK_TYPE_* */
    UINT8  _2F[5];            /* 0x2F: the rest of esco.data and its HCI status */
} ScoConnView;

#define SCO_ST_UNUSED       0 /* the record is free */
#define SCO_ST_LISTENING    1 /* waiting for an (e)SCO connection */
#define SCO_ST_W4_CONN_RSP  2 /* an (e)SCO request is waiting for the application */
#define SCO_ST_CONNECTING   3
#define SCO_ST_PEND_UNPARK  6 /* an (e)SCO connect waits for the parked link to come back */

#define BTM_SCO_DB          0x1854 /* btm_cb.sco_cb.sco_db[] */
#define BTM_SCO_DB_LINKS    3      /* BTM_MAX_SCO_LINKS as this build counts it */

#define btm_cb_esco_supported (btmControlBlock[0x1908]) /* btm_cb.sco_cb.esco_supported: 1.2 cntlr with eSCO links */
#define btm_cb_desired_sco_mode (btmControlBlock[0x1909]) /* btm_cb.sco_cb.desired_sco_mode: 0 unknown, 1 SCO, 2 eSCO (BTM_DEFAULT_SCO_MODE) */
#define btm_cb_def_pkt_types  (*(UINT16 *)(btmControlBlock + 0x1904)) /* btm_cb.sco_cb.def_esco_parms.packet_types */
#define btm_cb_sco_pkt_types  (*(UINT16 *)(btmControlBlock + 0x656))  /* btm_cb.btm_sco_pkt_types_supported */
#define btm_cb_hci_version    (btmControlBlock[0x636]) /* btm_cb.devcb.local_version.hci_version */

int btsnd_hcic_accept_conn(void *p_buf, u8 *bda, u8 link_type);
void btsnd_hcic_accept_esco_conn(BT_HDR *p_buf, BD_ADDR bda, UINT32 tx_bw, UINT32 rx_bw,
                                 UINT16 max_latency, UINT16 voice_contfmt,
                                 UINT8 retrans_effort, UINT16 packet_types);
void btm_chg_all_acl_pkt_types(UINT8);
/* Answer an incoming (e)SCO connection request (the BTM_ESCO_CONN_REQ_EVT the
 * application replies to through BTM_EscoConnResponse): with hci_status other
 * than HCI_SUCCESS the record goes back to listening (or is freed) and HCI is
 * told to reject, otherwise the link is taken up - as an eSCO link with the
 * negotiated parameters, or as a plain SCO one when the controller has no eSCO
 * or the request arrived as SCO.  p_parms is NULL to keep the parameters last
 * set by BTM_SetEscoMode, of which only the packet types are taken here. */
static void btm_esco_conn_rsp(UINT16 sco_inx, UINT8 hci_status, BD_ADDR bda, tBTM_ESCO_PARAMS *p_parms) {
    ScoConnView *p_sco;
    void *p_buf;
    UINT16 pkt_types;
    p_sco = 0;
    p_buf = GKI_getpoolbuf(2); /* the HCI command to answer with */
    if (p_buf == 0) {
        if (btm_cb_trace_level >= BTM_TRACE_LEVEL_ERROR) {
            bteLogMsg0(0xD0000, (void *)btmEscoConnRspNoResourcesStr); /* "btm_esco_conn_rsp -> No Resources" */
        }
        return;
    }
    if (sco_inx < BTM_SCO_DB_LINKS) {
        u32 tmp = (u32)btmControlBlock + (u32)(sco_inx * 0x34);
        p_sco = (ScoConnView *)(tmp + BTM_SCO_DB);
    }
    if (hci_status != HCI_SUCCESS) {
        if (p_sco != 0) {
            /* SCO_ST_LISTENING when the request was only awaited, else SCO_ST_UNUSED */
            p_sco->state = (p_sco->state - SCO_ST_W4_CONN_RSP) == 0;
        }
        if (btm_cb_esco_supported == 0) {
            btsnd_hcic_reject_conn(p_buf, bda, hci_status);
        } else {
            btsnd_hcic_reject_esco_conn(p_buf, bda, hci_status);
        }
        return;
    }
    btm_chg_all_acl_pkt_types(TRUE);
    p_sco->state = SCO_ST_CONNECTING;
    if (btm_cb_esco_supported != 0 && p_sco->link_type == BTM_LINK_TYPE_ESCO) {
        if (p_parms != 0) {
            p_sco->setup = *p_parms;
        }
        p_sco->setup.packet_types = btm_cb_def_pkt_types;
        pkt_types = p_sco->setup.packet_types & btm_cb_sco_pkt_types;
        pkt_types &= BTM_SCO_SUPPORTED_PKTS_MASK;
        /* ask for at least one eSCO packet type, or the peer may get confused */
        if ((pkt_types & BTM_ESCO_LINK_ONLY_MASK) == 0) {
            pkt_types |= BTM_SCO_PKT_TYPES_MASK_EV3;
        }
        if (btm_cb_hci_version >= HCI_PROTO_VERSION_2_0) {
            pkt_types |= (p_sco->setup.packet_types | btm_cb_sco_pkt_types) & BTM_SCO_EXCEPTION_PKTS_MASK;
        }
        btsnd_hcic_accept_esco_conn(
            p_buf, bda, p_sco->setup.tx_bw, p_sco->setup.rx_bw,
            p_sco->setup.max_latency, p_sco->setup.voice_contfmt,
            p_sco->setup.retrans_effort, pkt_types);
        p_sco->setup.packet_types = pkt_types;
        return;
    }
    btsnd_hcic_accept_conn(p_buf, bda, 0); /* accept it as a SCO link */
}

extern char lbl_803165FC[];
extern char lbl_8031664C[];
extern void btm_chg_all_acl_pkt_types(BOOLEAN);
void btm_sco_chk_pend_unpark(UINT8 hci_status, UINT16 hci_handle, UINT8 mode);

void btm_remove_sco_links(BD_ADDR bd_addr);


extern u8 lbl_8031A3B0[];
void btm_sco_acl_removed(BD_ADDR addr);

/* GKI tick conversion, as in revolution/BTE/include/gki_target.h (a header this
   file does not include): the stack runs at 100 ticks per second, so a tick is
   10 ms and a protocol timer period in ms converts by dividing by 10. */
#define TICKS_PER_SEC      100
#define GKI_MS_TO_TICKS(x) ((x) / (1000 / TICKS_PER_SEC))

extern tBTM_APPL_INFO lbl_802EEA20;
extern void bta_dm_compress_cback(s32, u8, u8, s32);
extern void registerL2capCompressCallback(void);

extern const BD_ADDR BT_BD_ANY;

/* tBTA_DM_MSG's auth_reply event (BTA device manager, bta_dm_int.h's
 * tBTA_DM_AUTH_REPLY): the peer asking to be authorized, the BTA service id it
 * asked for, and the answer the application gave. */
typedef struct {
    u16 event;          /* BT_HDR: BTA_DM_API_AUTH_REPLY_EVT */
    u16 len;            /* BT_HDR */
    u32 _reserved;      /* start of the union's payload */
    u8  bd_addr[6];     /* BD_ADDR of the peer */
    u8  service;        /* BTA service id, an index into the table below */
    u8  response;       /* one of BTA_DM_AUTH_* / BTA_DM_NOT_AUTH */
} tBTA_DM_AUTH_REPLY;

/* The application's answer to an authorization request. */
#define BTA_DM_AUTH_PERM        0   /* allow, and remember the service from now on */
#define BTA_DM_AUTH_TEMP        1   /* allow for this connection only */
#define BTA_DM_NOT_AUTH         2   /* refuse */

/* This BTE revision keeps BTM_SEC_MAX_SERVICES authorization bits per device
 * in BTM's device record (2 words here), and BTA knows this many service ids;
 * the table maps a BTA service id onto the BTM_SEC_SERVICE_* bit it grants. */
#define BTM_TRUSTED_MASK_WORDS  2
#define BTA_DM_LAST_SERVICE_ID  0x17

#define bta_service_id_to_btm_srv_id_lkup_tbl   lbl_802EE9C0
#define BTM_ReadTrustedMask                     btmSecReadTrustedMask  /* -> device record + 0x10 */


extern void bta_dm_inq_results_cb(u8 *);
extern void fn_80072A98(void *);
void bta_dm_search_start(void *p_msg);

/* BTA device-manager search: SDK names for this (older) BTE revision's DM
 * search control block and the BTA system helpers around it.  bta_dm_int.h and
 * bd.h declare these names for the newer stack the reference sources use, so
 * alias them to the labels this unit was given.
 *
 * bta_dm_search_cb is the SDK's tBTA_DM_SEARCH_CB; the field offsets below are
 * the ones this revision uses.
 */
#define bta_dm_search_cb                        sBtaDmSearch
#define bdcpy                                   bdAddrCopy  /* copy a BD_ADDR */
#define bta_sys_sendmsg                         btaPostTaskMsg  /* -> BTA task */
#define bta_sys_start_timer                     btaStartTimer
#define bta_sys_stop_timer                      btaSysStopTimer
#define bta_dm_service_search_remname_cback     btaDmRmtNameNotifyCback

/* bta_dm_search_cb fields */
#define DM_SCB_P_SEARCH_CBACK                   ((void (*)(int, void *))*(u32 *)bta_dm_search_cb)
#define DM_SCB_P_INQ_INFO                       (*(void **)(bta_dm_search_cb + 4))
#define DM_SCB_SERVICES                         (*(u32 *)(bta_dm_search_cb + 8))
#define DM_SCB_SERVICES_TO_SEARCH               (*(u32 *)(bta_dm_search_cb + 0xC))
#define DM_SCB_SERVICES_FOUND                   (*(u32 *)(bta_dm_search_cb + 0x10))
#define DM_SCB_P_SDP_DB                         (*(tSDP_DISCOVERY_DB **)(bta_dm_search_cb + 0x14))
#define DM_SCB_PEER_BDADDR                      (bta_dm_search_cb + 0x1A)
#define DM_SCB_PEER_NAME                        (bta_dm_search_cb + 0x20)
#define DM_SCB_SDP_DB_TIMER                     (bta_dm_search_cb + 0x58)
#define DM_SCB_SERVICE_INDEX                    (bta_dm_search_cb[0x70])
#define DM_SCB_WAIT_LINK                        (bta_dm_search_cb[0x78])
#define DM_SCB_LINK_TOUT_PENDING                (bta_dm_search_cb[0x79])

/* bta_service_id_to_uuid_lkup_tbl (SDK bta_dm_int.c): the service class UUID to
 * look for in the SDP database, one per (1-based) service index. */
#define bta_service_id_to_uuid_lkup_tbl         lbl_802EE990

/* bta_dm_sdp_callback (SDK bta_dm_act.c): what the SDP search calls when it
 * ends; it posts BTA_DM_SDP_RESULT_EVT with the SDP status. */
#define bta_dm_sdp_callback                     postSdpResultToDmTask

/* This BTE revision's service table holds 0x17 entries -- its
 * BTA_MAX_SERVICE_ID, which the SDK headers raise to 30/31 -- and one search
 * gets the 250 byte SDP discovery database bta_dm_int.h calls
 * BTA_DM_SDP_DB_SIZE (bt_target.h, which this file includes, has the newer,
 * larger size).  The peer name a discovery result carries is 0x20 bytes here,
 * not the SDK's BD_NAME_LEN. */
#ifndef DM_MAX_SERVICE_ID
#define DM_MAX_SERVICE_ID                       0x17
#define DM_SDP_DB_SIZE                          0xFA
#define DM_PEER_NAME_LEN                        0x20
#endif

/* BTA_SERVICE_ID_TO_SERVICE_MASK (SDK bta_api.h): the bit a service index sets
 * in bta_dm_search_cb.services_found. */
#ifndef BTA_SERVICE_ID_TO_SERVICE_MASK
#define BTA_SERVICE_ID_TO_SERVICE_MASK(id)      (1 << (id))
#endif

/* tBTM_INQ_INFO of this revision: the peer's address, and the flag saying
 * whether its remote name is already known. */
#define INQ_INFO_BD_ADDR(p)                     ((u8 *)(p) + 2)
#define INQ_INFO_KNOWS_REM_NAME(p)              (((u8 *)(p))[0x10])

/* tBTA_DM_MSG: BT_HDR followed by the event's payload. */
#define DM_MSG_EVENT(p)                         (*(u16 *)(p))
#define DM_MSG_BD_ADDR(p)                       ((u8 *)(p) + 8)
#define DM_MSG_BD_NAME(p)                       ((u8 *)(p) + 0xE)
#define BTA_DM_MSG_SIZE                         0x110

/* Past the message's bd_name, the discovery result carries the services found
 * and how the discovery went (tBTA_STATUS, SDK bta_api.h). */
#define DM_MSG_SERVICES(p)                      (*(u32 *)((u8 *)(p) + 0x108))
#define DM_MSG_STATUS(p)                        (((u8 *)(p))[0x10C])

#ifndef BTA_SUCCESS
#define BTA_SUCCESS                             0
#define BTA_FAILURE                             1
#endif

/* tBTA_DM_MSG events: the DM search state machine's events.  They are numbered
 * from BTA_SYS_EVT_START(BTA_ID_DM_SEARCH) = 0x200: bta_dm_search_sm_execute()
 * indexes its state tables with event & 0xFF, and the idle state's first row is
 * bta_dm_search_start.  This BTE revision has one event the SDK reference
 * sources do not, at 0x205 - the timer watching a remote name request, whose
 * only action is BTM_CancelRemoteDeviceName() - so the three events after it
 * are numbered one higher than the reference sources have them. */
#ifndef BTA_DM_REMT_NAME_EVT
#define BTA_DM_API_SEARCH_EVT                   0x200
#define BTA_DM_API_SEARCH_CANCEL_EVT            0x201
#define BTA_DM_API_DISCOVER_EVT                 0x202
#define BTA_DM_INQUIRY_CMPL_EVT                 0x203
#define BTA_DM_REMT_NAME_EVT                    0x204
#define BTA_DM_REMT_NAME_TOUT_EVT               0x205
#define BTA_DM_SDP_RESULT_EVT                   0x206
#define BTA_DM_SEARCH_CMPL_EVT                  0x207
#define BTA_DM_DISCOVERY_RESULT_EVT             0x208
#endif

/* tBTA_DM_SEARCH_EVT codes for the application's search callback. */
#ifndef BTA_DM_INQ_CMPL_EVT
#define BTA_DM_INQ_RES_EVT                      0
#define BTA_DM_INQ_CMPL_EVT                     1
#define BTA_DM_DISC_RES_EVT                     2
#define BTA_DM_DISC_CMPL_EVT                    3
#define BTA_DM_SEARCH_CANCEL_CMPL_EVT           4
#endif

/* tBTA_DM_SEARCH: what the search callback is handed with each event. */
typedef union {
    u8  num_resps;                              /* BTA_DM_INQ_CMPL_EVT */
    struct {
        u8  bd_addr[6];                         /* 0x00 */
        u8  bd_name[0xFA];                      /* 0x06 */
        u32 db_search_time;                     /* 0x100 */
        u8  _tail[4];                           /* 0x104 */
    } disc_res;                                 /* BTA_DM_DISC_RES_EVT */
} BtaDmSearch;

typedef void (*DmSearchCallback)(u32 event, u32 data);


extern void fn_80072524(void);
void bta_dm_discover_next_device(void);

extern u8 sBtaDmSearch[];
extern void *GKI_getbuf(u16);

extern u16 lbl_80560D10;
extern u16 lbl_80560D12;
extern u16 lbl_802EE990[];
extern void postSdpResultToDmTask(s16);

extern u8 lbl_80316834[];


extern unsigned char btmControlBlock[];
extern int memcmp(const void *, const void *, unsigned long);

extern char lbl_80316908[];

/*
 * tBTM_SEC_SERV_REC as this stack lays it out: 0x3C bytes, and
 * BTM_SEC_MAX_SERVICE_RECORDS_HERE of them in btm_cb at 0x1990.  The header's
 * version has a 16-bit security_flags (and newer configs add UCD flags), so
 * its field offsets no longer fit this build.
 */
typedef struct {
    UINT32 mx_proto_id;             /* 0x00 multiplexer protocol below L2CAP */
    UINT32 orig_mx_chan_id;         /* 0x04 its channel, for a connection we open */
    UINT32 term_mx_chan_id;         /* 0x08 its channel, for a connection we accept */
    UINT16 psm;                     /* 0x0C L2CAP PSM of the service */
    UINT8  security_flags;          /* 0x0E BTM_SEC_* required; BTM_SEC_IN_USE when taken */
    UINT8  service_id;              /* 0x0F passed to the authorization callback */
    UINT8  orig_service_name[0x16]; /* 0x10 name to show, for a connection we open */
    UINT8  term_service_name[0x16]; /* 0x26 name to show, for a connection we accept */
} tBTM_SEC_SERV_REC_HERE;           /* 0x3C */

/* This stack's service-record config; bt_target.h describes a newer one. */
#define BTM_SEC_MAX_SERVICE_RECORDS_HERE 0x18
#define BTM_SEC_SERVICE_NAME_LEN_HERE    0x15
#define btm_cb_sec_serv_rec ((tBTM_SEC_SERV_REC_HERE *)(btmControlBlock + 0x1990))
#ifndef BTM_NO_AVAIL_SEC_SERVICES
#define BTM_NO_AVAIL_SEC_SERVICES ((UINT16)0xffff) /* btm_sec.c's "no free record" */
#endif

extern u8 btm_sec_execute_procedure(void *);
extern u8 lbl_80316A10[];
extern u8 lbl_80316A70[];

 extern u8 lbl_80316DC8[];

tBTM_STATUS btm_sec_mx_access_request(BD_ADDR bd_addr, UINT16 psm, BOOLEAN is_originator,
                               UINT32 mx_proto_id, UINT32 mx_chan_id,
                               tBTM_SEC_CALLBACK *p_callback, void *p_ref_data);

void btm_sec_abort_access_req(BD_ADDR bd_addr);

extern char lbl_80316E44[];

extern UINT8 btm_sec_execute_procedure(void *);
extern UINT8 lbl_80316F14[];

extern char lbl_80316FC8[];

extern u8 lbl_80317008[];

extern char lbl_80317280[];
extern void l2c_link_role_changed(u8 *, u8);
extern void hidd_pm_proc_mode_change(s32, u8, s32);
extern void l2cPinCodeRequest(u8 *);
extern void btu_hcif_connection_comp_evt(u8 *);
extern void btu_hcif_connection_request_evt(u8 *);
extern void btu_hcif_qos_setup_comp_evt(void *);
extern void btu_hcif_command_complete_evt(UINT8 *, UINT16);
extern void btu_hcif_command_status_evt(UINT8 *, UINT16);
extern void btu_hcif_link_key_notification_evt(u8 *, u16);
extern void btu_hcif_esco_connection_comp_evt(u8 *);
extern s32 l2c_link_hci_qos_violation(u16);
extern void l2c_link_process_num_completed_pkts(u8 *, u16);
extern BOOLEAN l2c_link_hci_disc_comp(UINT16, UINT8);


#pragma cplusplus on
#pragma cplusplus reset
int btu_hcif_send_cmd(arg0)
void *arg0;
{
    u8 *msg = (u8 *)arg0;
    u8 *queueBase;
    u8 *newMsg;
    register u8 *payload;
    u16 count;
    u16 opcode;
    u16 offset;
    u8 highByte;
    u8 lowByte;

    if (msg != 0 && *(u16 *)(gHcisuH2ChunkCfg + 0x6C) != 0) {
        GKI_enqueue((BUFFER_Q *)(gHcisuH2ChunkCfg + 0x64), msg);
        msg = 0;
    }

    if (*(u16 *)(gHcisuH2ChunkCfg + 0x80) == 0 && btmControlBlock[0x64E] == 0)
        *(u16 *)(gHcisuH2ChunkCfg + 0x80) = *(u16 *)(gHcisuH2ChunkCfg + 0x6C) + 1;

    queueBase = gHcisuH2ChunkCfg;
    while (*(u16 *)(queueBase + 0x80) != 0) {
        if (msg == 0)
            msg = (u8 *)GKI_dequeue((BUFFER_Q *)(queueBase + 0x64));
        if (msg == 0)
            break;

        offset = *(u16 *)(msg + 4);
        payload = msg + offset;
        lowByte = payload[8];
        highByte = payload[9];
        opcode = (u16)(lowByte + ((u16)highByte << 8));
        if (opcode != 0x0C03 && opcode != 0x0C35) {
            newMsg = (u8 *)GKI_getpoolbuf(2);
            if (newMsg != 0) {
                memcpy(newMsg, msg, 8);
                memcpy(newMsg + *(u16 *)(newMsg + 4) + 8,
                       msg + *(u16 *)(msg + 4) + 8,
                       *(u16 *)(msg + 2));
                GKI_enqueue((BUFFER_Q *)(queueBase + 0x70), newMsg);
                btu_start_timer((TIMER_LIST_ENT *)(queueBase + 0x4C), 0x3C, 8);
            }
        }
        count = *(u16 *)(queueBase + 0x80);
        *(u16 *)(queueBase + 0x80) = count - 1;
        ((void (*)(void *, u16, u16))hcisuSendEvent)(msg, 0x2000, count);
        msg = 0;
    }

    if (msg != 0)
        GKI_enqueue((BUFFER_Q *)(gHcisuH2ChunkCfg + 0x64), msg);
}

extern void l2c_link_role_change_failed(void);

/* --- the GAP control block, gapControlBlock, 0x3AC bytes zeroed by GAP_Init ---
 * trace level at 0x28 (BT_TRACE_LEVEL_*), the two BTM callbacks at 0x20/0x24,
 * the L2CAP callbacks at 0x84..0xA8 and the eight connection blocks
 * (tGAP_CONN_VIEW below) from 0xAC.  What is left is the single
 * GAP_FindAddr_byname request the stack can have running, whose fields the
 * macros below name: */
#define gap_cb                    gapControlBlock
#define gap_find_addr_cback(cb)   (*(void (**)(u32, u16 *))((u8 *)(cb) + 0x2C)) /* the user's tGAP_CALLBACK, called with a GAP_EVT_* and the result below */
#define gap_find_addr_inq_rec(cb) (*(void **)((u8 *)(cb) + 0x30))               /* inquiry DB record whose name is being read */
#define gap_find_addr_result(cb)  ((u16 *)((u8 *)(cb) + 0x34))                  /* status for that callback, its BD_ADDR at +2, the name looked for at +8 */
#define gap_find_addr_busy(cb)    (((u8 *)(cb))[0x7E])                          /* set while the request is running */

/* How many connections GAP can have at once (gap_int.h's GAP_NUM_CONNECTIONS);
   the control block's array of them starts at +0xAC. */
#define GAP_NUM_CONNECTIONS 8

/* Where a GAP connection is in its setup (gap_int.h's tGAP_CONN_STATE); the
   values are the game's, read off what its callbacks store in state. */
typedef enum {
    GAP_CONN_STATE_DISCONNECTED,    /* the block is free */
    GAP_CONN_STATE_WF_SEC_CMP,      /* waiting for BTM security to clear the peer */
    GAP_CONN_STATE_WF_L2CA_CONN,    /* L2CA_ConnectReq sent, waiting for its confirm */
    GAP_CONN_STATE_WF_L2CA_CFG,     /* channel up, both sides still configuring */
    GAP_CONN_STATE_OPEN             /* configured: data can flow */
} tGAP_CONN_STATE;

/* One GAP connection (gap_int.h's tGAP_CONNECTION), as far as this unit reaches
   into it; only the fields it uses are named. */
typedef struct {
    u8                  state;          /* +0x00 a tGAP_CONN_STATE */
    u8                  conn_flags;     /* +0x01 2: the peer's configuration is done, 4: ours is */
    u8                  pad_02[2];
    u16                 id;             /* +0x04 the GAP handle the client was given */
    u16                 cid;            /* +0x06 the L2CAP channel it rides on */
    u8                  wildcard;       /* +0x08 the BD_ADDR below stands for any address */
    BD_ADDR             bd_addr;        /* +0x09 the peer's address */
    u16                 psm;            /* +0x10 the PSM the client registered for */
    u16                 rem_mtu;        /* +0x12 MTU the peer's configuration allows (clamped to 0x69B) */
    BUFFER_Q            pending_data;   /* +0x14 buffers that arrived before the client had a callback */
    tGAP_CONN_CALLBACK *p_conn_cb;      /* +0x20 the client's callback, called with a GAP_EVT_CONN_* */
    u8                  my_cfg[0x3C];   /* +0x24 the tL2CAP_CFG_INFO we ask L2CAP for (the game's is smaller than l2c_api.h's) */
} tGAP_CONN_VIEW;                       
extern u8 gapControlBlock[];
typedef struct {
    u8 inq[0x3C];
    u8 disc_comp[0x34];
    u8 disc_succ[0x28];
    u8 rem_name[1];
} GapTraceStrings;
extern void gap_connect_cfm(), gap_config_ind(u16, void *), gap_config_cfm(u32, u16 *), gap_disconnect_ind(u16, BOOLEAN), gap_data_ind(u16, void *), gap_congestion_ind(u16, u16);
void gap_connect_ind(BD_ADDR addr, UINT16 cid, UINT16 psm, UINT8 status);

extern u8 lbl_80559078[],lbl_80317310[],lbl_80317354[];

#pragma optimization_level 4
#pragma opt_propagation off
#pragma opt_dead_assignments off

#pragma push
#pragma optimization_level 4
#pragma pop
extern char lbl_80317380[];


extern char lbl_803173A8[];

extern u8 lbl_803173E0[];
#pragma scheduling on


extern char lbl_80317558[];
extern char lbl_8031759C[];
void gap_find_addr_name_cb(void *param);

extern char lbl_80317620[];
extern void gap_find_addr_name_cb(void *);

BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable);

s32 btsnd_hcic_hold_mode_80084A34(u8 *p, u16 handle, u16 max_interval, u16 min_interval);

s32 btsnd_hcic_exit_sniff_mode_80084AE8(u8 *p, u16 handle);

BOOLEAN btsnd_hcic_switch_role(BD_ADDR bd_addr, UINT8 role);


BOOLEAN btsnd_hcic_reset(UINT8 local_controller_id);

BOOLEAN btsnd_hcic_read_stored_key_public(BD_ADDR bd_addr, BOOLEAN read_all_flag);

/* .rodata image of the default AFH channel map: all 79 Bluetooth channels
   (0-78) enabled. A set bit means the channel is in use, so disabling a
   channel clears its bit; the compiler pools the local initialiser here. */
extern u8 lbl_802EEC08[];
typedef struct { u8 channels[HCI_AFH_CHANNEL_MAP_LEN]; } tAFH_CHANNEL_MAP;

extern void hidd_proc_repage_timeout(void);

extern char lbl_803176D0[];
extern char lbl_803176E8[];


#pragma opt_common_subs off
#pragma opt_common_subs reset
typedef void (*hidd_pm_callback)(u32, u8, void *);

/* sdpFindAttributeInRec is the stack's SDP_FindAttributeInRec(). */
void *sdpFindAttributeInRec(void **head, u32 attr);

/* HID host SDP result codes and attribute mask bits, from
   stack/include/hidh_api.h - that header can't be included here, its prototypes
   clash with this unit's own declarations. */
#define HID_SDP_NO_SERV_UUID      (SDP_ILLEGAL_PARAMETER + 1)
#define HID_SDP_MANDATORY_MISSING (SDP_ILLEGAL_PARAMETER + 2)
#define HID_VIRTUAL_CABLE         0x0001
#define HID_RECONN_INIT           0x0004
#define HID_NORMALLY_CONNECTABLE  0x0002
#define HID_SDP_DISABLE           0x0008
#define HID_BATTERY_POWER         0x0010
#define HID_REMOTE_WAKE           0x0020
#define HID_SUP_TOUT_AVLBL        0x0040

/* tHID_HOST_SDP_CALLBACK, from the header we can't include either. */
typedef void (*tHID_HOST_SDP_CALLBACK)(UINT16 result, UINT16 attr_mask,
                                       void *p_sdp_rec /* tHID_DEV_SDP_INFO * */);

/* Events the HID host reports to the application, and the callback's type
   (tHID_HOST_DEV_CALLBACK), both from that same hidh_api.h. */
enum {
    HID_HDEV_EVT_OPEN,
    HID_HDEV_EVT_CLOSE,
    HID_HDEV_EVT_RETRYING,
    HID_HDEV_EVT_INTR_DATA,
    HID_HDEV_EVT_INTR_DATC,
    HID_HDEV_EVT_CTRL_DATA,
    HID_HDEV_EVT_CTRL_DATC,
    HID_HDEV_EVT_HANDSHAKE,
    HID_HDEV_EVT_VC_UNPLUG
};
typedef void (*tHID_HOST_DEV_CALLBACK)(UINT8 dev_handle, UINT8 event, UINT32 data,
                                       BT_HDR *p_buf);

/* tHID_CONN (stack/hid/hid_conn.h) as the device record holds it at 0x10, and the
   record itself (tHID_HOST_DEV_CTB of stack/hid/hidh_int.h). */
#define HID_CONN_STATE_UNUSED         (0)  /* record free */
#define HID_CONN_STATE_CONNECTING     (1)  /* control channel connect pending */
#define HID_CONN_STATE_INTR_CONNECTING (2) /* interrupt channel connect pending */
#define HID_CONN_STATE_CONFIG         (3)  /* both channels up, L2CAP config pending */
#define HID_CONN_STATE_OPENED         (4)  /* reports may flow */
#define HID_CONN_STATE_DISCONNECTING  (5)  /* tearing the channels down */
#define HID_CONN_STATE_SECURITY       (6)  /* control up, BTM security check running */

/* conn_flags, from the same hid_conn.h. Bit 0 says we opened the channels (the
   originator); the four L2CAP config events masked by 0x1E are what
   hidh_l2cif_config_cfm waits for before it reports HID_CONN_STATE_OPENED. */
#define HID_CONN_FLAGS_IS_ORIG            0x01
#define HID_CONN_FLAGS_HIS_CTRL_CFG_DONE  0x02  /* peer's config of the control channel */
#define HID_CONN_FLAGS_MY_CTRL_CFG_DONE   0x04  /* our config of the control channel */
#define HID_CONN_FLAGS_HIS_INTR_CFG_DONE  0x08  /* peer's config of the interrupt channel */
#define HID_CONN_FLAGS_MY_INTR_CFG_DONE   0x10  /* our config of the interrupt channel */
#define HID_CONN_FLAGS_ALL_CONFIGURED     0x1E  /* all four done */
#define HID_CONN_FLAGS_CONGESTED          0x20
#define HID_CONN_FLAGS_INACTIVE           0x40

/* The security channel a HID connection asks BTM for (hid_conn.h), and the
   hidh_api.h attribute bit that says the device wants that check at all. */
#define HID_SEC_CHN                       1
#define HID_NOSEC_CHN                     2
#define HID_SEC_REQUIRED                  0x8000

/* hh_cb.devices[].state, the tHID_HOST_DEV_STATE of hidh_api.h. */
#define HID_DEV_NO_CONN                   0
#define HID_DEV_CONNECTED                 1

/* hh_cb.l2cap_cfg: the L2CAP config options every HID channel is opened with. */
#define hh_cb_l2cap_cfg               (hidHostCb + 0x344)

typedef struct {
    /* 0x10 */ u8 conn_state;        /* HID_CONN_STATE_* */
               u8 conn_flags;        /* HID_CONN_FLAGS_* */
               u8 ctrl_id;
               u8 pad_0x13;
               u16 ctrl_cid;
               u16 intr_cid;
               u16 rem_mtu_size;
               u16 disc_reason;
               u8 timer_entry[0x18];
} tHID_CONN_VIEW;                    /* 0x24 */

typedef struct {
    /* 0x00 */ u8 in_use;
               u8 addr[6];           /* BD_ADDR of the host device */
               u8 pad_0x07;
               u16 attr_mask;        /* HID_VIRTUAL_CABLE .. HID_SUP_TOUT_AVLBL */
    /* 0x0A */ u8 state;
               u8 conn_substate;
               u8 conn_tries;
               u8 pad_0x0D[3];
    /* 0x10 */ tHID_CONN_VIEW conn;
} tHID_HOST_DEV_CTB_VIEW;            /* 0x34 */

/* The HID host control block hh_cb (tHID_HOST_CTB).  This build compiles with
   HID_HOST_MAX_DEVICES = 16 rather than bt_target.h's 7, so devices[] runs to
   0x340, where the application callback follows; then l2cap_cfg at 0x344,
   sdp_busy 0x380, sdp_cback 0x384, p_sdp_db 0x388, sdp_rec 0x38c, reg_flag 0x400
   and trace_level 0x401. */
#define HIDH_MAX_DEVICES        16
#define hh_cb_devices           (hidHostCb)
#define hh_cb_dev(d)            ((tHID_HOST_DEV_CTB_VIEW *)(hh_cb_devices + (d) * sizeof(tHID_HOST_DEV_CTB_VIEW)))
#define hh_cb_callback          (*(tHID_HOST_DEV_CALLBACK *)(hidHostCb + 0x340))
#define hh_cb_trace_level       (hidHostCb[0x401])

extern u8 hidHostCb[];
extern u8 gHiddControlBlock[];
extern u8 hidh_conn_reg(void);
extern u8 hidh_conn_initiate();

#pragma push
#pragma use_lmw_stmw off

#pragma optimize_for_size on
#pragma optimize_for_size reset

#pragma push
#pragma use_lmw_stmw on
#pragma pop

#pragma push
#pragma optimization_level 3
#pragma pop
#pragma pop

extern u8 lbl_8031787C[];


extern char lbl_8031799C[];

void hidh_sec_check_complete_orig(BD_ADDR bd_addr, void *p_ref_data, UINT8 res);

/* L2CAP connect confirmation for a channel we opened (hidh_l2cif_connect_cfm of
   stack/hid/hidh_api.c).  Finds the device that owns the control or interrupt
   channel that just came up: on a failure it drops the channel and, if nothing
   is left, tears the device down and reports HID_HDEV_EVT_CLOSE; on success it
   runs the BTM security check for the control channel (or marks the interrupt
   channel as waiting for its configuration) and asks for the L2CAP config. */
static void hidh_l2cif_connect_cfm(u32 l2cap_cid, s32 result) {
    char *strings = lbl_80317838;
    UINT8 dhandle;
    tHID_CONN_VIEW *p_hcon = NULL;
    tHID_HOST_DEV_CTB_VIEW *p_dev = NULL;
    tHID_HOST_DEV_CTB_VIEW *entry;

    /* Which device does this channel belong to? */
    for (dhandle = 0; dhandle < HIDH_MAX_DEVICES; dhandle++) {
        entry = hh_cb_dev(dhandle);
        if (entry->in_use != 0 && entry->conn.conn_state != 0 &&
            (l2cap_cid == entry->conn.ctrl_cid ||
             l2cap_cid == entry->conn.intr_cid)) break;
    }
    if (dhandle != HIDH_MAX_DEVICES) {
        p_dev = hh_cb_dev(dhandle);
        p_hcon = &p_dev->conn;
    }

    /* Not ours, we did not open it, or the channel already answered. */
    if (p_hcon == NULL || (p_hcon->conn_flags & HID_CONN_FLAGS_IS_ORIG) == 0 ||
        (l2cap_cid == p_hcon->ctrl_cid && p_hcon->conn_state != HID_CONN_STATE_CONNECTING) ||
        (l2cap_cid == p_hcon->intr_cid && p_hcon->conn_state != HID_CONN_STATE_INTR_CONNECTING)) {
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_WARNING)
            ((void (*)(u32, void *, u32))bteLogMsg1)(
                TRACE_LAYER_HID | TRACE_TYPE_WARNING, strings + 0x1BC, l2cap_cid); /* "HID - Rcvd unexpected conn cnf, CID 0x%x " */
        return;
    }

    if (result != 0) {
        /* The channel is gone; forget its CID. */
        if (l2cap_cid == p_hcon->ctrl_cid)
            p_hcon->ctrl_cid = 0;
        else
            p_hcon->intr_cid = 0;
        p_dev = hh_cb_dev(dhandle);
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
            bteLogMsg0(TRACE_LAYER_HID | TRACE_TYPE_EVENT, strings + 0x44); /* "HID - disconnect" */
        if (p_dev->conn.ctrl_cid != 0 || p_dev->conn.intr_cid != 0) {
            /* The other channel is still up, so take the device down with it. */
            p_dev->conn.conn_state = HID_CONN_STATE_DISCONNECTING;
            if (p_dev->conn.intr_cid != 0)
                L2CA_DisconnectReq(p_dev->conn.intr_cid);
            if (p_dev->conn.ctrl_cid != 0)
                L2CA_DisconnectReq(p_dev->conn.ctrl_cid);
        } else {
            p_dev->conn.conn_state = HID_CONN_STATE_UNUSED;
        }
        hh_cb_callback(dhandle, HID_HDEV_EVT_CLOSE, result | 0x100, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid) {
        /* Control channel: the interrupt one may only be opened once the device
           passed the security check for this connection. */
        p_hcon->conn_state = HID_CONN_STATE_SECURITY;
        p_hcon->disc_reason = 0x100;
        {
            u16 attr = p_dev->attr_mask;
            s32 sec_level = (attr & 0x8000) ? 1 : 2;
            btm_sec_mx_access_request(
                p_dev->addr, 0x11 /* PSM_HID_CONTROL */, 1 /* we are the originator */,
                6, sec_level,
                &hidh_sec_check_complete_orig, p_dev);
        }
    } else {
        p_hcon->conn_state = HID_CONN_STATE_CONFIG;
    }

    /* Widened cast: the CID is passed as a full word, not truncated to u16. */
    ((void (*)(u32, void *))L2CA_ConfigReq)(l2cap_cid, (void *)hh_cb_l2cap_cfg);
    if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
        ((void (*)(u32, void *, u32))bteLogMsg1)(
            TRACE_LAYER_HID | TRACE_TYPE_EVENT, strings + 0x1E8, l2cap_cid); /* "HID - got CTRL conn cnf, sent cfg req, CID: 0x%x" */
}

/* L2CAP configuration indication for one of this device's HID channels
   (hidh_l2cif_config_ind of stack/hid/hidh_conn.c).  Finds which host device
   owns the control or interrupt channel being configured, remembers the peer's
   MTU (capped at HID_HOST_MTU) and always accepts its configuration with
   L2CA_ConfigRsp.  The peer's "config done" flag for that channel is set; when
   all four configuration events are in and the channels are still in
   HID_CONN_STATE_CONFIG, the device is marked connected and the application is
   told HID_HDEV_EVT_OPEN. */
static void hidh_l2cif_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg)
{
    UINT8 dhandle;
    tHID_CONN_VIEW *p_hcon = NULL;

    /* Find the device this channel belongs to */
    for (dhandle = 0; dhandle < HIDH_MAX_DEVICES; dhandle++) {
        tHID_HOST_DEV_CTB_VIEW *p_dev = hh_cb_dev(dhandle);
        if (p_dev->in_use != 0 && p_dev->conn.conn_state != 0 &&
            (l2cap_cid == p_dev->conn.ctrl_cid ||
             l2cap_cid == p_dev->conn.intr_cid))
            break;
    }

    if (dhandle != HIDH_MAX_DEVICES)
        p_hcon = &hh_cb_dev(dhandle)->conn;

    if (p_hcon == NULL) {
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_WARNING)
            bteLogMsg1(TRACE_LAYER_HID | TRACE_TYPE_WARNING, lbl_80317A54, l2cap_cid); /* "HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x" */
    } else {
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
            bteLogMsg1(TRACE_LAYER_HID | TRACE_TYPE_EVENT, lbl_80317A80, l2cap_cid); /* "HID - Rcvd cfg ind, sent cfg cfm, CID: 0x%x" */

        /* Remember the remote MTU size, never trusting the peer to send more
           than we can take */
        if (!p_cfg->mtu_present || p_cfg->mtu > HID_HOST_MTU)
            p_hcon->rem_mtu_size = HID_HOST_MTU;
        else
            p_hcon->rem_mtu_size = p_cfg->mtu;

        /* For now, always accept configuration from the other side */
        p_cfg->flush_to_present = FALSE;
        p_cfg->mtu_present = FALSE;
        p_cfg->result = L2CAP_CFG_OK;
        L2CA_ConfigRsp(l2cap_cid, p_cfg);

        if (l2cap_cid == p_hcon->ctrl_cid)
            p_hcon->conn_flags |= HID_CONN_FLAGS_HIS_CTRL_CFG_DONE;
        else
            p_hcon->conn_flags |= HID_CONN_FLAGS_HIS_INTR_CFG_DONE;

        /* If all configuration is complete, change state and tell management we are up */
        if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) == HID_CONN_FLAGS_ALL_CONFIGURED &&
            p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
            p_hcon->conn_state = HID_CONN_STATE_OPENED;
            hh_cb_dev(dhandle)->state = HID_DEV_CONNECTED;
            hh_cb_callback(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
        }
    }
}

/* L2CAP configuration confirmation for one of our HID channels
   (hidh_l2cif_config_cfm of stack/hid/hidh_conn.c).  Finds the device that owns
   the control or interrupt channel whose configuration was just confirmed.  A
   configuration the peer rejected tears the channels down (the work of
   hidh_conn_disconnect) and reports HID_HDEV_EVT_CLOSE with HID_L2CAP_CFG_FAIL;
   otherwise this side's "config done" flag for that channel is set, and once all
   four configurations are done on a device still waiting in
   HID_CONN_STATE_CONFIG, the device is marked connected and the application is
   told HID_HDEV_EVT_OPEN. */
static void hidh_l2cif_config_cfm(u32 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    char *strings = lbl_80317838;
    UINT8 dhandle;
    tHID_HOST_DEV_CTB_VIEW *p_dev;
    tHID_CONN_VIEW *p_hcon = NULL;

    if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
        ((void (*)(u32, void *, u32, u16))bteLogMsg2)(TRACE_LAYER_HID | TRACE_TYPE_EVENT, strings + 0x274, l2cap_cid, p_cfg->result); /* "HID - Rcvd cfg cfm, CID: 0x%x  Result: %d" */

    /* Find the device this channel belongs to */
    for (dhandle = 0; dhandle < HIDH_MAX_DEVICES; dhandle++) {
        p_dev = hh_cb_dev(dhandle);
        if (p_dev->in_use != 0 && p_dev->conn.conn_state != 0 &&
            (l2cap_cid == p_dev->conn.ctrl_cid ||
             l2cap_cid == p_dev->conn.intr_cid))
            break;
    }

    if (dhandle != HIDH_MAX_DEVICES)
        p_hcon = &hh_cb_dev(dhandle)->conn;

    if (p_hcon == NULL) {
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_WARNING)
            ((void (*)(u32, void *, u32))bteLogMsg1)(TRACE_LAYER_HID | TRACE_TYPE_WARNING, strings + 0x21C, l2cap_cid); /* "HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x" */
        return;
    }

    /* If configuration failed, disconnect the channel(s) */
    if (p_cfg->result != L2CAP_CFG_OK) {
        p_dev = hh_cb_dev(dhandle);
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
            bteLogMsg0(TRACE_LAYER_HID | TRACE_TYPE_EVENT, strings + 0x44); /* "HID - disconnect" */
        if (p_dev->conn.ctrl_cid != 0 || p_dev->conn.intr_cid != 0) {
            /* The other channel is still up, so take the device down with it. */
            p_dev->conn.conn_state = HID_CONN_STATE_DISCONNECTING;
            if (p_dev->conn.intr_cid != 0)
                L2CA_DisconnectReq(p_dev->conn.intr_cid);
            if (p_dev->conn.ctrl_cid != 0)
                L2CA_DisconnectReq(p_dev->conn.ctrl_cid);
        } else {
            p_dev->conn.conn_state = HID_CONN_STATE_UNUSED;
        }
        hh_cb_callback(dhandle, HID_HDEV_EVT_CLOSE, p_cfg->result | HID_L2CAP_CFG_FAIL, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid)
        p_hcon->conn_flags |= HID_CONN_FLAGS_MY_CTRL_CFG_DONE;
    else
        p_hcon->conn_flags |= HID_CONN_FLAGS_MY_INTR_CFG_DONE;

    /* If all configuration is complete, change state and tell management we are up */
    if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) == HID_CONN_FLAGS_ALL_CONFIGURED &&
        p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
        p_hcon->conn_state = HID_CONN_STATE_OPENED;
        p_dev = hh_cb_dev(dhandle);
        p_dev->state = HID_DEV_CONNECTED;
        hh_cb_callback(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
    }
}

extern char lbl_80317AD8[];
extern char lbl_80317B04[];
/* getBtmAclDiscReason is btm_get_acl_disc_reason_code() of stack/btm/btm_acl.c; this unit
   defines it as u8, so the UINT16 the stack wants needs the cast. */
#define btm_get_acl_disc_reason_code() ((UINT16 (*)(void))getBtmAclDiscReason)()

/* L2CAP disconnect indication for one of a HID device's channels
   (hidh_l2cif_disconnect_ind of stack/hid/hidh_conn.c).  Finds the device that
   owns the channel that just went down, answers the disconnect first when L2CAP
   asked for it, and clears that channel's CID.  Once the control and the
   interrupt channel are both gone the device is closed: the application gets
   HID_HDEV_EVT_CLOSE, with its reason changed to HID_ERR_AUTH_FAILED when the
   baseband dropped the link for one of the security errors below. */
static void hidh_l2cif_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed)
{
    UINT8 dhandle;
    tHID_CONN_VIEW *p_hcon = NULL;
    UINT16 disc_res = HCI_SUCCESS;
    UINT16 hid_close_evt_reason;

    /* Find the device this channel belongs to */
    for (dhandle = 0; dhandle < HIDH_MAX_DEVICES; dhandle++) {
        tHID_HOST_DEV_CTB_VIEW *p_dev = hh_cb_dev(dhandle);
        if (p_dev->in_use != 0 && p_dev->conn.conn_state != 0 &&
            (l2cap_cid == p_dev->conn.ctrl_cid ||
             l2cap_cid == p_dev->conn.intr_cid))
            break;
    }

    if (dhandle != HIDH_MAX_DEVICES)
        p_hcon = &hh_cb_dev(dhandle)->conn;

    if (p_hcon == NULL) {
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_WARNING)
            bteLogMsg1(TRACE_LAYER_HID | TRACE_TYPE_WARNING, lbl_80317AD8, l2cap_cid); /* "HID - Rcvd L2CAP disc, unknown CID: 0x%x" */
    } else {
        if (ack_needed)
            L2CA_DisconnectRsp(l2cap_cid);

        if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
            bteLogMsg1(TRACE_LAYER_HID | TRACE_TYPE_EVENT, lbl_80317B04, l2cap_cid); /* "HID - Rcvd L2CAP disc, CID: 0x%x" */

        p_hcon->conn_state = HID_CONN_STATE_DISCONNECTING;
        if (l2cap_cid == p_hcon->ctrl_cid)
            p_hcon->ctrl_cid = 0;
        else
            p_hcon->intr_cid = 0;

        /* Both channels down: the device is closed. */
        if (p_hcon->ctrl_cid == 0 && p_hcon->intr_cid == 0) {
            hh_cb_dev(dhandle)->state = HID_DEV_NO_CONN;
            p_hcon->conn_state = HID_CONN_STATE_UNUSED;

            if (!ack_needed)
                disc_res = btm_get_acl_disc_reason_code();

            hid_close_evt_reason = p_hcon->disc_reason;
            if (disc_res == HCI_ERR_AUTH_FAILURE || disc_res == HCI_ERR_KEY_MISSING ||
                disc_res == HCI_ERR_HOST_REJECT_SECURITY ||
                disc_res == HCI_ERR_PAIRING_NOT_ALLOWED ||
                disc_res == HCI_ERR_UNIT_KEY_USED ||
                disc_res == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED ||
                disc_res == HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE ||
                disc_res == HCI_ERR_REPEATED_ATTEMPTS)
                hid_close_evt_reason = HID_ERR_AUTH_FAILED;

            hh_cb_callback(dhandle, HID_HDEV_EVT_CLOSE, hid_close_evt_reason, NULL);
        }
    }
}

extern char lbl_80317B28[];
extern char lbl_80317B58[];

extern u8 lbl_80317B80[];
extern u8 lbl_80317BB8[];

extern u8 lbl_80317BF0[];
static void hidh_l2cif_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg) {
    /* HID header byte: transaction type in the high nibble, parameter in the low. */
    UINT8 *p_data = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT8 ttype, param, rep_type, evt;
    UINT8 dhandle;
    tHID_HOST_DEV_CTB_VIEW *dev;
    tHID_CONN_VIEW *p_hcon = NULL;
    tHID_HOST_DEV_CTB_VIEW *p_dev = NULL;

    /* Find the device that owns this control or interrupt channel. */
    for (dhandle = 0; dhandle < HIDH_MAX_DEVICES; dhandle++) {
        dev = hh_cb_dev(dhandle);
        if (dev->in_use != 0 && dev->conn.conn_state != 0 &&
            (l2cap_cid == dev->conn.ctrl_cid ||
             l2cap_cid == dev->conn.intr_cid)) {
            break;
        }
    }

    if (dhandle != HIDH_MAX_DEVICES) {
        p_hcon = &hh_cb_dev(dhandle)->conn;
    }

    if (p_hcon == NULL) {
        if (hh_cb_trace_level >= BT_TRACE_LEVEL_WARNING) {
            bteLogMsg1(TRACE_LAYER_HID | TRACE_TYPE_WARNING, lbl_80317BF0, l2cap_cid); /* "HID - Rcvd L2CAP data, unknown CID: 0x%x" */
        }
        GKI_freebuf(p_msg);
        return;
    }

    ttype = HID_GET_TRANS_FROM_HDR(*p_data);
    param = HID_GET_PARAM_FROM_HDR(*p_data);
    rep_type = param & HID_PAR_REP_TYPE_MASK;
    p_data++;

    /* Get rid of the data type */
    p_msg->len--;
    p_msg->offset++;

    switch (ttype) {
    case HID_TRANS_HANDSHAKE:
        /* The device answered one of our requests with a handshake. */
        hh_cb_callback(dhandle, HID_HDEV_EVT_HANDSHAKE, param, NULL);
        GKI_freebuf(p_msg);
        break;

    case HID_TRANS_CONTROL:
        switch (param) {
        case HID_PAR_CONTROL_VIRTUAL_CABLE_UNPLUG:
            /* hidh_conn_disconnect(dhandle): the device is unplugging from us. */
            p_dev = hh_cb_dev(dhandle);
            if (hh_cb_trace_level >= BT_TRACE_LEVEL_EVENT) {
                bteLogMsg0(TRACE_LAYER_HID | TRACE_TYPE_EVENT, lbl_8031787C); /* "HID - disconnect" */
            }
            if (p_dev->conn.ctrl_cid != 0 ||
                p_dev->conn.intr_cid != 0) {
                p_dev->conn.conn_state = HID_CONN_STATE_DISCONNECTING;
                if (p_dev->conn.intr_cid != 0) {
                    L2CA_DisconnectReq(p_dev->conn.intr_cid);
                }
                if (p_dev->conn.ctrl_cid != 0) {
                    L2CA_DisconnectReq(p_dev->conn.ctrl_cid);
                }
            } else {
                p_dev->conn.conn_state = HID_CONN_STATE_UNUSED;
            }
            /* Tell the application. */
            hh_cb_callback(dhandle, HID_HDEV_EVT_VC_UNPLUG, 0, NULL);
            break;
        default:
            break;
        }
        GKI_freebuf(p_msg);
        break;

    case HID_TRANS_DATA:
        evt = (hh_cb_dev(dhandle)->conn.intr_cid == l2cap_cid) ?
                    HID_HDEV_EVT_INTR_DATA : HID_HDEV_EVT_CTRL_DATA;
        hh_cb_callback(dhandle, evt, rep_type, p_msg);
        break;

    case HID_TRANS_DATAC:
        evt = (hh_cb_dev(dhandle)->conn.intr_cid == l2cap_cid) ?
                    HID_HDEV_EVT_INTR_DATC : HID_HDEV_EVT_CTRL_DATC;
        hh_cb_callback(dhandle, evt, rep_type, p_msg);
        break;

    default:
        GKI_freebuf(p_msg);
        break;
    }
}

extern UINT8 L2CA_DataWrite(UINT16, BT_HDR *);
#pragma scheduling 750

extern char lbl_80317CC8[];
extern char lbl_80317CFC[];
extern char lbl_80318C8C[];

UINT16 L2CA_Register(UINT16 psm, tL2CAP_APPL_INFO *info);

extern u8 lbl_80317F78[];
extern u8 lbl_80317F98[];

extern u8 l2capRegisterCalledLogStr[];


extern u8 lbl_80560D48[];

extern void bteLogMsg1(u32, void *, u16);
extern void *l2cu_find_ccb_by_cid(void *, u16);
extern void fn_80089E40(void *, u8, void *);
extern char lbl_8031801C[];
extern char lbl_80318040[];
extern char lbl_8031806C[];
extern char lbl_80318090[];


extern void l2c_csm_closed(void *, u16, void *);
extern void l2c_csm_orig_w4_sec_comp(void *, u16, void *);
extern void l2c_csm_term_w4_sec_comp(void *, s32, void *);
extern void l2c_csm_w4_l2cap_connect_rsp(tL2C_CCB_VIEW *, u16, void *);
extern void l2c_csm_w4_l2ca_connect_rsp(void *, u16, void *);
extern void *jumptable_803187D4[];
#define L2C_CSM_EVT u16
extern void l2c_csm_config(void *, L2C_CSM_EVT, void *);
extern void l2c_csm_open(tL2C_CCB_VIEW *, u16, void *);
extern void l2c_csm_w4_l2cap_disconnect_rsp(void *, u16, void *);
extern void l2c_csm_w4_l2ca_disconnect_rsp(void *, u16, void *);
extern void *jumptable_803183B0[];
extern void l2cu_process_peer_cfg_req();
extern void l2cu_send_peer_config_rsp(tL2C_CCB_VIEW *, tL2CAP_CFG_INFO *);
extern void l2cu_send_peer_disc_req(void *);
extern void forward_peer_data(void *, void *);
extern void l2cu_process_our_cfg_req(void *, void *);
extern void l2cu_send_peer_config_req(tL2C_CCB_VIEW *, tL2CAP_CFG_INFO *);
extern void l2cu_save_cfg_qos(void *, void *);
extern void l2cu_save_our_cfg_qos(void *, void *);

extern char lbl_80318580[];
extern char lbl_803185A8[];
extern void l2cu_send_peer_connect_rsp(void *, u16, u16);
extern void l2c_csm_closed(void *, u16, void *);
extern void l2c_csm_orig_w4_sec_comp(void *, u16, void *);
extern void l2c_csm_w4_l2ca_connect_rsp(void *, u16, void *);
extern void l2c_csm_config(void *, L2C_CSM_EVT, void *);

extern char lbl_803183B0[];


#pragma push
#pragma scheduling on
#pragma pop
extern void l2cu_process_peer_cfg_req();
extern void l2cu_send_peer_config_rsp(tL2C_CCB_VIEW *, tL2CAP_CFG_INFO *);
extern void l2cu_send_peer_disc_req(void *);
extern void forward_peer_data(void *, void *);
extern void l2cu_process_our_cfg_req(void *, void *);
extern void l2cu_send_peer_config_req(tL2C_CCB_VIEW *, tL2CAP_CFG_INFO *);


extern char lbl_80318B28[];
extern char lbl_803183F0[];

extern void *l2cu_find_lcb_by_handle(u16);
extern void *l2cu_find_lcb_by_state(s32);
extern BOOLEAN l2cu_create_conn(void *);
extern void l2cu_release_lcb(void *);
extern void btm_sco_acl_removed(u8 *);

extern void *l2cu_find_lcb_by_handle(u16 handle);

extern char lbl_80318BE8[];

extern char lbl_80318D98[];
void l2c_link_adjust_allocation(void);

extern char lbl_80318E20[];

char check_offset[offsetof(tL2CAP_CFG_INFO, flags)];
void bteLogMsg3(u32, void *);
extern char lbl_80318E58[];
void *l2cu_find_rcb_by_psm(u16 psm);
void l2cu_send_peer_echo_rsp(void *arg0, s32 arg1, u8 *arg2, u32 arg3);
void l2cu_send_peer_info_rsp(void *arg0, s32 arg1, u16 arg2);
void l2cu_reject_connection(void *, u16, u8, u16);
void *l2cu_allocate_ccb(void *, u16);
void l2cu_send_peer_config_rej(void *, u8 *, u16, u16);
void l2cu_send_peer_cmd_reject(void *, u16, u8, u16, u16);
void btu_stop_timer(void *);
void l2cu_send_peer_info_req(void *arg0, u16 arg1);
void l2cu_process_fixed_chnl_resp(void *arg0);

extern char lbl_80315088[];
extern char lbl_8031912C[];
extern char lbl_80319140[];
extern void l2c_process_held_packets(u8 timed_out);


/* One entry of l2cb's LCB pool (l2c_int.h's tL2C_LCB, as this older stack lays it
 * out), sized the way the pool lays them out: 0x5C bytes each, MAX_L2CAP_LINKS of
 * them at l2cb + 8.  Only l2cu_allocate_lcb() uses this view of it, so the field
 * names live here rather than in tL2C_LCB_VIEW, whose layout the rest of the unit
 * is compiled against. */
typedef struct {
    u8      in_use;             /* +0x00  TRUE once the entry was handed out */
    u8      pad_01[3];
    s32     link_state;         /* +0x04  a LST_* link state */
    void   *p_first_ccb;        /* +0x08  first channel on this link */
    u8      pad_0C[4];
    TIMER_LIST_ENT timer_entry; /* +0x10  the link's timeout entry; .param points back here */
    u16     handle;             /* +0x28  ACL connection handle, used with the LM */
    u8      remote_bd_addr[6];  /* +0x2A  the peer's Bluetooth address */
    u8      link_role;          /* +0x30  master or slave */
    u8      id;                 /* +0x31  identifier of the next command we send */
    u16     link_flush_tout;    /* +0x32  flush timeout in use */
    u8      pad_34[4];
    u16     link_xmit_quota;    /* +0x38  packets we may still send; l2c_link_adjust_allocation() sets it */
    u8      pad_3A[7];
    u8      is_congested;       /* +0x41  transmit queue is at or over its quota */
    u8      pad_42[0xE];
    void   *p_pending_rx_buf;   /* +0x50  a segmented SDU waiting for the rest of it */
    void   *p_echo_rsp_cb;      /* +0x54  echo response callback, NULL when none is set */
    u16     idle_timeout;       /* +0x58  seconds this link may stay idle */
    u8      pad_5A[2];
} tL2C_LCB_ENTRY;

/* Entries in l2cb's LCB pool: MAX_L2CAP_LINKS as this build was configured.  The
 * bt_target.h shipped with the headers says 7, which is newer than this stack. */
#define L2C_LCB_POOL_SIZE 4


extern void *GKI_dequeue(BUFFER_Q *);
extern void btm_remove_sco_links(u8 *);
extern void btm_acl_removed(u8 *);
extern void l2c_link_adjust_allocation(void);

extern u8 l2cbControlBlock[];
extern void *l2cu_find_lcb_by_bd_addr(u8 *addr);
extern l2c_conn_ret l2cu_create_conn_after_switch(void *p_lcb);

void *l2cu_build_header(u16 arg0, u8 arg1, u8 arg2, s32 arg3);

extern char lbl_80319158[];

extern char lbl_80319194[];

extern void *l2cu_build_header(u16, u8, u8, s32);
extern void l2c_link_check_send_pkts(void *, u8, void *, u8);
extern void bteLogMsg0(u32, void *);
extern char l2capNoBufConnReqStr[];

/* l2cu_save_peer_cfg_rsp_qos: simplified l2cu_process_peer_cfg_rsp; saves the
   negotiated QoS from a peer config response into the CCB's our_qos. */
#define l2cu_save_peer_cfg_rsp_qos l2cu_save_cfg_qos

extern char lbl_803191D4[];
extern u8 lbl_80559080;
extern u8 lbl_80559088;

extern char lbl_80319218[];

void PORT_StartCnf(void *mux_id, u16 status);

void PORT_StartInd(void *arg0);

void PORT_ParNegInd(void *mcb, u8 dlci, u16 mtu, u8 mode, u8 param);

extern void RFCOMM_DlcEstablishReq(void *, u8);
extern char lbl_80319300[];
void PORT_ParNegCnf(void *p_mcb, u8 dlci, u16 mtu, u8 cl_type, u8 k);

void PORT_DlcEstablishInd(s32 arg0, s32 arg1, s32 arg2);

extern char lbl_80319350[];
void PORT_DlcEstablishCnf(void *p_mcb, u8 dlci, u16 mtu, u16 result);


extern char lbl_80319240[];
extern void rfcommDlcReleaseReq(void *, u8);
extern void RFCOMM_ControlReq(void *, u8, void *);

extern int port_get_signal_changes();
extern char lbl_803193E0[];
extern char lbl_803193F0[];

extern char lbl_80319454[];
void PORT_DlcReleaseInd(void *p_data, u8 id);

/* ---- RFCOMM port pool names (port_rfc.c) ----------------------------------
 * rfc_cb is the RFCOMM control block at lbl_803C4828 (0x418 bytes, cleared by
 * rfc_init_cb): its trace level (BT_TRACE_LEVEL_*) at +0x414 and the port pool
 * at +0x68, where this build keeps 5 tPORT entries of 0xA4 bytes -- its
 * MAX_RFC_PORTS, while the SDK's bt_target.h default is 30, so the count is
 * spelled out under its own name.  tPORT.rfc.p_mcb, the multiplexer control
 * block a port runs on, is at +0x6C.  port_api.h is not part of this unit, so
 * the close reason it passes to the port callback is spelled out here too.
 */
#define rfc_cb                        lbl_803C4828 /* tRFC_CB */
#define rfc_cb_ports                  (lbl_803C4828 + 0x68) /* tPORT port[0] */
#define RFC_PORT_COUNT                5     /* tPORT entries in the pool */
#define PORT_INFO_SIZE                0xA4  /* sizeof(tPORT) */
#define PORT_MCB                      0x6C  /* tPORT.rfc.p_mcb */
#define PORT_PEER_CONNECTION_FAILED   0x10  /* port_api.h: PORT_ERR_BASE + 16 */

void PORT_CloseInd(void *p_mcb);

void Port_TimeOutCloseMux(void *p_mcb);

extern void port_flow_control_peer(void *, s32, u16);
extern void RFCOMM_LineStatusReq(void *, u8, u8);
extern char lbl_80319490[];
extern char lbl_803194B4[];
void PORT_DataInd(void *p_mcb, u8 dlci, BT_HDR *p_buf);

extern char lbl_803194E8[];

extern char lbl_803194FC[];
extern void rfcomm_data_req(void *, u8, void *);
extern int port_flow_control_user(void *);

extern u8 lbl_80319514[],lbl_80319540[];

extern char lbl_80319570[];
#pragma push
#pragma opt_propagation off
#pragma pop

extern char lbl_80319688[];
void RFCOMM_FlowReq(void *, u8, u8);
void rfc_send_credit(void *, u8, u8);

extern void RFCOMM_ConnectInd(BD_ADDR, UINT16, UINT16, UINT8);
extern void RFCOMM_ConnectCnf(u16, s16);
extern void RFCOMM_ConfigInd(u32, u8 *);
extern void RFCOMM_ConfigCnf_800910D4(u32, u8 *);
extern void RFCOMM_QoSViolationInd_800911DC(void);
extern void RFCOMM_DisconnectInd(u16, s32);
extern void RFCOMM_BufDataInd(u32, BT_HDR *);
extern void RFCOMM_CongestionStatusInd(UINT16, BOOLEAN);

void *rfc_alloc_multiplexer_channel(u8 *, s8);

#pragma push
#pragma opt_propagation off
#pragma pop

extern s32 rfc_parse_data(void *, void *, u8 *);
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
#pragma push
#pragma opt_common_subs off
#pragma pop
/* Register an RFCOMM MCB in rfc_cb's lcid->MCB table (one slot per application L2CAP CID). */ void rfcRegisterLcidMcb(void *p_mcb, u32 lcid) {
    /* Register an RFCOMM multiplexer control block in rfc_cb's lcid -> MCB
       lookup table, one pointer slot per application L2CAP channel. */
#define RFCOMM_LCID_MCB_TABLE 0x3C
    u32 index = lcid - L2CAP_BASE_APPL_CID;
    u8 *base = rfc_cb;
    *(void **)(base + RFCOMM_LCID_MCB_TABLE + index * 4) = p_mcb;
#undef RFCOMM_LCID_MCB_TABLE
}

/* RFCOMM multiplexer control block (rfc_int.h's tRFC_MCB) as this build lays it
   out; only the fields the multiplexer state machine is known to touch are named.
   rfcMxSmExecute dispatches on state, +0x68 is the channel L2CA_DisconnectReq() is
   called with and +0x62 is the address handed to L2CA_ConnectReq(). */
typedef struct t_rfc_mcb_view {
    u8  pad_00[0x62];
    u8  sec_bd_addr[6]; /* +0x62  peer this multiplexer channel runs to */
    u16 lcid;           /* +0x68  L2CAP channel carrying the multiplexer */
    u16 peer_l2cap_mtu;  /* +0x6A  peer's L2CAP MTU, less the RFCOMM framing */
    u8  state;          /* +0x6C  RFC_MX_STATE_* */
    u8  is_initiator;   /* +0x6D  we asked for this multiplexer channel */
    u8  local_cfg_sent; /* +0x6E  our L2CA_ConfigReq() has been confirmed */
    u8  peer_cfg_rcvd;  /* +0x6F  the peer's L2CA_ConfigInd() has arrived */
    u8  pad_70;
    u8  peer_ready;     /* +0x71  peer is up on the multiplexer channel */
} tRFC_MCB_VIEW;

/* Multiplexer states (tRFC_MCB.state, 0..6 is the switch in rfcMxSmExecute) and the
   events rfc_mx_sm_execute() hands the state handlers. The names are rfc_int.h's
   and its values match this stack: the L2CAP layer's disconnect indication is 14,
   the peer's SABME is 0 and the start response carrying a status word is 7. */
#define RFC_MX_STATE_IDLE           0
#define RFC_MX_STATE_WAIT_CONN_CNF  1
#define RFC_MX_STATE_CONFIGURE      2
#define RFC_MX_STATE_SABME_WAIT_UA  3
#define RFC_MX_STATE_WAIT_SABME     4
#define RFC_MX_STATE_CONNECTED      5
#define RFC_MX_STATE_DISC_WAIT_UA   6
#define RFC_EVENT_SABME             0  /* peer sent SABME on the multiplexer channel */
#define RFC_MX_EVENT_START_RSP      7  /* our start request finished; status word in p_data */
#define RFC_MX_EVENT_DISC_IND       14 /* the L2CAP link under the multiplexer went down */
#define RFCOMM_MX_DLCI              0  /* DLCI of the multiplexer control channel */
#define RFCOMM_MIN_OFFSET           5  /* rfcdefs.h: ctrl 2, len 1 or 2 bytes, credit 1 byte */
#define rfc_cb_trace_level          (lbl_803C4828[0x414]) /* RFCOMM_TRACE_LEVEL_* */

extern void rfc_mx_sm_state_idle(void *, s32, void *);
extern void rfc_mx_sm_state_wait_conn_cnf(void *, s32, void *);
extern void rfc_mx_sm_state_configure(void *, s32, void *);
extern void rfc_mx_sm_sabme_wait_ua(void *, s32, void *);
extern void rfc_mx_sm_state_wait_sabme(void *, s32, void *);
extern void rfc_mx_sm_state_connected(void *, s32, void *);
extern void rfc_mx_sm_state_disc_wait_ua(void *, s32, void *);
/* Dispatches an RFCOMM multiplexer event to the handler for its current state. */
/* RFCOMM multiplexer dispatcher: call the state handler (rfc_mx_sm_state_*) selected by the MCB's state byte (+0x6C) with the event and its data. */ void rfcMxSmExecute(void *mcb, s32 event, s16 *eventData) {
    switch (((u8 *)mcb)[0x6c]) {
    case RFC_MX_STATE_IDLE:
        rfc_mx_sm_state_idle(mcb, event, eventData);
        return;
    case RFC_MX_STATE_WAIT_CONN_CNF:
        rfc_mx_sm_state_wait_conn_cnf(mcb, event, eventData);
        return;
    case RFC_MX_STATE_CONFIGURE:
        rfc_mx_sm_state_configure(mcb, event, eventData);
        return;
    case RFC_MX_STATE_SABME_WAIT_UA:
        rfc_mx_sm_sabme_wait_ua(mcb, event, eventData);
        return;
    case RFC_MX_STATE_WAIT_SABME:
        rfc_mx_sm_state_wait_sabme(mcb, event, eventData);
        return;
    case RFC_MX_STATE_CONNECTED:
        rfc_mx_sm_state_connected(mcb, event, eventData);
        return;
    case RFC_MX_STATE_DISC_WAIT_UA:
        rfc_mx_sm_state_disc_wait_ua(mcb, event, eventData);
        return;
    }
}

void rfc_mx_sm_state_idle(void *muxControlBlock, s32 event, void *eventData) {
    /* RFCOMM multiplexer state machine: IDLE state. Handles incoming events to
       initiate/accept an L2CAP channel, respond to connection indications, and
       transition the multiplexer control state. */
    extern u8 lbl_803C4828[];
    extern char jumptable_803197F8[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void PORT_StartCnf(void *, u16);
    extern void rfc_timer_start(void *, u16);
    char *traceStrings = jumptable_803197F8;
    u8 *mcb = (u8 *)muxControlBlock;
    u8 config[0x3C];

    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, traceStrings + 0x1C, event);

    switch (event) {
    case 6: {
        u16 lcid;
        *(u16 *)(mcb + 0x6A) = 0x29A;
        lcid = L2CA_ConnectReq(3, mcb + 0x62);
        *(u16 *)(mcb + 0x68) = lcid;
        if (lcid == 0) {
            PORT_StartCnf(muxControlBlock, 1);
            return;
        }
        rfcRegisterLcidMcb(muxControlBlock, lcid);
        mcb[0x6C] = 1;
        break;
    }
    case 7:
    case 9:
    case 11:
    case 12:
        if (lbl_803C4828[0x414] >= 1)
            ((void (*)(u32, void *, u8, s32))bteLogMsg2)(0x90000, traceStrings + 0x3C, mcb[0x6C], event);
        break;
    case 10:
        if (mcb[0x6D] != 0) {
            L2CA_ConnectRsp(mcb + 0x62, *(u8 *)eventData, *(u16 *)(mcb + 0x68), 1, 0);
            break;
        }
        rfc_timer_start(muxControlBlock, 0x78);
        L2CA_ConnectRsp(mcb + 0x62, *(u8 *)eventData, *(u16 *)(mcb + 0x68), 0, 0);
        if (lbl_803C4828[0x414] >= 4)
            bteLogMsg0(0x90003, traceStrings + 0x58);
        memset(config, 0, sizeof(config));
        config[2] = 1;
        *(u16 *)(config + 4) = 0x69B;
        config[0x20] = 0;
        config[6] = 0;
        ((void (*)(u32, void *))L2CA_ConfigReq)(*(u16 *)(mcb + 0x68), config);
        mcb[0x6C] = 2;
        break;
    case 1:
    case 2:
        return;
    case 3:
        rfc_send_dm(muxControlBlock, 0, 1);
        break;
    case 4:
        rfc_send_dm(muxControlBlock, 0, 0);
        break;
    default:
        if (lbl_803C4828[0x414] >= 4)
            ((void (*)(u32, void *, s32, u8))bteLogMsg2)(0x90003, traceStrings + 0x70, event, mcb[0x6C]);
        break;
    }
}

void rfc_mx_sm_state_wait_conn_cnf(void *muxCb, s32 event, void *eventData) {
    extern u8 lbl_803C4828[];
    extern char jumptable_803197F8[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    char *trace = jumptable_803197F8;
    u8 config[0x3C];

    /* RFCOMM multiplexer state: waiting for L2CAP connection/config confirmation. */
    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, trace + 0xCC, event);

    switch (event) {
    case 6:
        if (lbl_803C4828[0x414] >= 1)
            ((void (*)(u32, void *, u8, s32))bteLogMsg2)(0x90000, trace + 0x3C, *(u8 *)((u8 *)muxCb + 0x6C), event);
        break;
    case 9:
        if (*(u16 *)eventData != 0) {
            *(u8 *)((u8 *)muxCb + 0x6C) = 0;
            PORT_StartCnf(muxCb, *(u16 *)eventData);
        } else {
            *(u8 *)((u8 *)muxCb + 0x6C) = 2;
            if (lbl_803C4828[0x414] >= 4)
                bteLogMsg0(0x90003, trace + 0x58);
            memset(config, 0, sizeof(config));
            config[2] = 1;
            *(u16 *)(config + 4) = 0x69B;
            config[0x20] = 0;
            config[6] = 0;
            ((void (*)(u32, void *))L2CA_ConfigReq)(*(u16 *)((u8 *)muxCb + 0x68), config);
        }
        break;
    case 14:
        *(u8 *)((u8 *)muxCb + 0x6C) = 0;
        PORT_CloseInd(muxCb);
        break;
    case 5:
        *(u8 *)((u8 *)muxCb + 0x6C) = 0;
        L2CA_DisconnectReq(*(u16 *)((u8 *)muxCb + 0x68));
        PORT_CloseInd(muxCb);
        break;
    default:
        if (lbl_803C4828[0x414] >= 4)
            ((void (*)(u32, void *, s32, u8))bteLogMsg2)(0x90003, trace + 0x70, event, *(u8 *)((u8 *)muxCb + 0x6C));
        break;
    }
}

/* Handle RFCOMM multiplexer events while in the configure state. */
void rfc_mx_sm_state_configure(void *p_mcb, s32 event, void *p_data) {
    extern u8 lbl_803C4828[];
    extern char jumptable_803197F8[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void rfc_mx_conf_ind(void *, void *);
    extern void rfc_mx_conf_cnf(void *, u16 *);
    extern void PORT_CloseInd(void *);
    char *trace = jumptable_803197F8;

    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, trace + 0xF4, event);

    switch (event) {
    case 6:
    case 9:
        if (lbl_803C4828[0x414] >= 1)
            ((void (*)(u32, void *, s32, s32))bteLogMsg2)(0x90000, trace + 0x3C, *(u8 *)((u8 *)p_mcb + 0x6C), event);
        break;
    case 12:
        rfc_mx_conf_ind(p_mcb, p_data);
        break;
    case 11:
        rfc_mx_conf_cnf(p_mcb, (u16 *)p_data);
        break;
    case 14:
        *(u8 *)((u8 *)p_mcb + 0x6C) = 0;
        PORT_CloseInd(p_mcb);
        break;
    default:
        if (lbl_803C4828[0x414] >= 4)
            ((void (*)(u32, void *, s32, s32))bteLogMsg2)(0x90003, trace + 0x70, event, *(u8 *)((u8 *)p_mcb + 0x6C));
        break;
    }
}

/* RFCOMM multiplexer SABME-wait-UA state: handle UA/DM/disconnect/config events while awaiting peer UA. */
void rfc_mx_sm_sabme_wait_ua(void *p_mcb, s32 event, void *p_data) {
    extern u8 lbl_803C4828[];
    extern char jumptable_803197F8[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void rfc_mx_conf_ind(void *, void *);
    extern void rfc_mx_conf_cnf(void *, u16 *);
    extern void rfc_timer_stop(void *);
    extern void PORT_CloseInd(void *);
    extern void PORT_StartCnf(void *, u16);
    char *trace = jumptable_803197F8;
    u8 *mcb = (u8 *)p_mcb;
    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, trace + 0x13C, event);
    switch (event) {
    case 6:
    case 9:
        if (lbl_803C4828[0x414] >= 1)
            ((void (*)(u32, void *, s32, s32))bteLogMsg2)(0x90000, trace + 0x3C, mcb[0x6C], event);
        break;
    case 12:
        rfc_mx_conf_ind(p_mcb, p_data);
        break;
    case 11:
        rfc_mx_conf_cnf(p_mcb, (u16 *)p_data);
        break;
    case 14:
        mcb[0x6C] = 0;
        PORT_CloseInd(p_mcb);
        break;
    case 1:
        rfc_timer_stop(p_mcb);
        mcb[0x6C] = 5;
        mcb[0x71] = 1;
        PORT_StartCnf(p_mcb, 0);
        break;
    case 2:
        rfc_timer_stop(p_mcb);
    case 5:
        mcb[0x6C] = 0;
        L2CA_DisconnectReq(*(u16 *)(mcb + 0x68));
        PORT_StartCnf(p_mcb, 1);
        break;
    default:
        if (lbl_803C4828[0x414] >= 4)
            ((void (*)(u32, void *, s32, s32))bteLogMsg2)(0x90003, trace + 0x70, event, mcb[0x6C]);
        break;
    }
}

/* RFCOMM multiplexer state machine, WAIT_SABME state: the L2CAP link is configured
   and we wait for the peer to open the multiplexer channel with a SABME, or for
   our own start request to come back. */
void rfc_mx_sm_state_wait_sabme(void *p_mcb, s32 event, void *p_data) {
    extern char lbl_80319868[];
    extern void PORT_CloseInd(void *);
    extern void PORT_StartInd(void *);
    extern void rfc_send_ua(void *, s32, void *);
    tRFC_MCB_VIEW *mcb = (tRFC_MCB_VIEW *)p_mcb;

    if (rfc_cb_trace_level >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, lbl_80319994, event);

    switch (event) {
    case RFC_MX_EVENT_DISC_IND:
        mcb->state = RFC_MX_STATE_IDLE;
        PORT_CloseInd(p_mcb);
        return;
    case RFC_EVENT_SABME:
        PORT_StartInd(p_mcb);
        return;
    case RFC_MX_EVENT_START_RSP:
        if (*(u16 *)p_data != 0) { /* status != RFCOMM_SUCCESS: refuse the channel */
            rfc_send_dm(p_mcb, RFCOMM_MX_DLCI, TRUE);
            return;
        }
        ((void (*)(void *, s32))rfc_send_ua)(p_mcb, RFCOMM_MX_DLCI);
        mcb->state = RFC_MX_STATE_CONNECTED;
        mcb->peer_ready = TRUE;
        return;
    default:
        if (rfc_cb_trace_level >= 4)
            ((void (*)(u32, void *, s32, u16))bteLogMsg2)(0x90003, lbl_80319868, event, mcb->state);
        return;
    }
}

void rfc_mx_sm_state_connected(void *arg0, s32 arg1, void *arg2) {
    extern u8 lbl_803C4828[];
    extern char lbl_80319868[];
    extern char lbl_803199B8[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void rfc_timer_start(void *, u16);
    extern void rfc_send_disc(void *, s32, void *);
    extern void rfc_send_ua(void *, s32, void *);
    extern void PORT_CloseInd(void *);

    /* RFCOMM multiplexer state machine: CONNECTED state event handler. */
    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, lbl_803199B8, arg1);
    switch (arg1) {
    case 5:
    case 8:
        rfc_timer_start(arg0, 3);
        *(u8 *)((u8 *)arg0 + 0x6C) = 6;
        ((void (*)(void *, s32))rfc_send_disc)(arg0, 0);
        return;
    case 14:
        *(u8 *)((u8 *)arg0 + 0x6C) = 0;
        PORT_CloseInd(arg0);
        return;
    case 3:
        ((void (*)(void *, s32))rfc_send_ua)(arg0, 0);
        if (*(u8 *)((u8 *)arg0 + 0x6D)) L2CA_DisconnectReq(*(u16 *)((u8 *)arg0 + 0x68));
        PORT_CloseInd(arg0);
        return;
    default:
        if (lbl_803C4828[0x414] >= 4)
            ((void (*)(u32, void *, s32, u16))bteLogMsg2)(0x90003, lbl_80319868, arg1, *(u8 *)((u8 *)arg0 + 0x6C));
        return;
    }
}

/* RFCOMM multiplexer state machine: handle events while waiting for UA after disconnect. */
void rfc_mx_sm_state_disc_wait_ua(void *muxCb, s32 event, void *eventData) {
    extern u8 lbl_803C4828[];
    extern char lbl_80319A0C[];
    extern char lbl_80319868[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void rfc_send_ua(void *, s32, void *);
    extern void GKI_freebuf(void *);
    extern void PORT_CloseInd(void *);
    extern void PORT_StartCnf(void *, u16);
    u8 *muxCbBytes = (u8 *)muxCb;

    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32))bteLogMsg1)(0x90003, lbl_80319A0C, event);

    switch (event) {
    case 1:
    case 2:
    case 5:
        L2CA_DisconnectReq(*(u16 *)(muxCbBytes + 0x68));
        if (muxCbBytes[0x70]) {
            u16 lcid = L2CA_ConnectReq(3, muxCbBytes + 0x62);
            *(u16 *)(muxCbBytes + 0x68) = lcid;
            if (lcid == 0) {
                PORT_StartCnf(muxCb, 1);
                return;
            }
            rfcRegisterLcidMcb(muxCb, lcid);
            muxCbBytes[0x70] = 0;
            muxCbBytes[0x6e] = 0;
            muxCbBytes[0x6f] = 0;
            muxCbBytes[0x6c] = 1;
        } else {
            rfc_release_multiplexer_channel(muxCb);
        }
        return;
    case 3:
        ((void (*)(void *, u8))rfc_send_ua)(muxCb, 0);
        return;
    case 4:
        GKI_freebuf(eventData);
        rfc_send_dm(muxCb, 0, 0);
        return;
    case 6:
        muxCbBytes[0x70] = 1;
        return;
    case 14:
        muxCbBytes[0x6c] = 0;
        PORT_CloseInd(muxCb);
        return;
    case 8:
        return;
    case 13:
        break;
    default:
        break;
    }

    if (lbl_803C4828[0x414] >= 4)
        ((void (*)(u32, void *, s32, u32))bteLogMsg2)(0x90003, lbl_80319868, event, muxCbBytes[0x6c]);
}

/* Handle the L2CA_ConfigCnf event on the RFCOMM multiplexer channel. If L2CAP
   refused our configuration, tell the port layer that the start failed (when we
   opened the channel) and release the multiplexer channel; otherwise note that
   our configuration is out and, once the peer's has arrived as well, send the
   multiplexer SABME (initiator) or wait for the peer to send it (responder). */
void rfc_mx_conf_cnf(void *arg0, u16 *arg1) {
    extern u8 lbl_803C4828[];
    extern char lbl_80319A70[];
    extern void rfc_send_sabme();
    tRFC_MCB_VIEW *mcb = (tRFC_MCB_VIEW *)arg0;
    tL2CAP_CFG_INFO *p_cfg = (tL2CAP_CFG_INFO *)arg1;

    if (rfc_cb_trace_level >= BT_TRACE_LEVEL_EVENT) {
        /* "rfc_mx_conf_cnf p_cfg:%08x res:%d " - the cast keeps the pointer
           whole in the third argument. */
        ((void (*)(u32, void *, void *, u16))bteLogMsg2)(
            TRACE_LAYER_RFCOMM | TRACE_TYPE_EVENT, lbl_80319A70, p_cfg,
            p_cfg ? p_cfg->result : 0);
    }

    if (p_cfg->result != L2CAP_CFG_OK) {
        if (mcb->is_initiator) {
            PORT_StartCnf(arg0, p_cfg->result);
            L2CA_DisconnectReq(mcb->lcid);
        }
        rfc_release_multiplexer_channel(arg0);
        return;
    }

    mcb->local_cfg_sent = TRUE;
    if (mcb->state == RFC_MX_STATE_CONFIGURE && mcb->peer_cfg_rcvd) {
        if (mcb->is_initiator) {
            mcb->state = RFC_MX_STATE_SABME_WAIT_UA;
            /* rfc_send_sabme() is defined in this unit with one argument too
               many; the original symbol takes (p_mcb, dlci). */
            ((void (*)(void *, u8))rfc_send_sabme)(arg0, RFCOMM_MX_DLCI);
            return;
        }
        mcb->state = RFC_MX_STATE_WAIT_SABME;
    }
}

/* Handle the peer's L2CA_ConfigInd on the RFCOMM multiplexer channel: save the
   peer's L2CAP MTU (less the framing RFCOMM puts on every frame), answer the
   configuration with L2CAP_CFG_OK, and note that the peer's configuration has
   arrived.  Once our own configuration has been confirmed as well, send the
   multiplexer SABME (if we are the initiator) or wait for the peer's. */
void rfc_mx_conf_ind(void *p_mcb, void *p_data) {
    extern u8 lbl_803C4828[];
    extern char lbl_80319A94[];
    extern void rfc_send_sabme();
    tRFC_MCB_VIEW *mcb = (tRFC_MCB_VIEW *)p_mcb;
    /* the peer's L2CAP configuration, handed straight back in the response */
    tL2CAP_CFG_INFO *p_cfg = (tL2CAP_CFG_INFO *)p_data;

    if (rfc_cb_trace_level >= BT_TRACE_LEVEL_EVENT)
        /* "rfc_mx_conf_ind p_cfg:%0x" */
        ((void (*)(u32, void *, void *))bteLogMsg1)(
            TRACE_LAYER_RFCOMM | TRACE_TYPE_EVENT, lbl_80319A94, p_cfg);

    /* RFCOMM adds 3-4 bytes in the beginning and 1 byte FCS to the MTU */
    if (p_cfg->mtu_present) {
        mcb->peer_l2cap_mtu = p_cfg->mtu - RFCOMM_MIN_OFFSET - 1;
    } else {
        mcb->peer_l2cap_mtu = L2CAP_DEFAULT_MTU - RFCOMM_MIN_OFFSET - 1;
    }

    /* Nothing of ours to negotiate: reply to the peer's request as-is */
    p_cfg->mtu_present = FALSE;
    p_cfg->flush_to_present = FALSE;
    p_cfg->qos_present = FALSE;
    p_cfg->result = L2CAP_CFG_OK;
    L2CA_ConfigRsp(mcb->lcid, p_cfg);

    mcb->peer_cfg_rcvd = TRUE;
    if (mcb->state == RFC_MX_STATE_CONFIGURE && mcb->local_cfg_sent) {
        if (mcb->is_initiator) {
            mcb->state = RFC_MX_STATE_SABME_WAIT_UA;
            /* rfc_send_sabme() is defined in this unit with one argument too
               many; the original symbol takes (p_mcb, dlci). */
            ((void (*)(void *, u8))rfc_send_sabme)(p_mcb, RFCOMM_MX_DLCI);
            return;
        }
        mcb->state = RFC_MX_STATE_WAIT_SABME;
    }
}

/* Dispatch an RFCOMM port event to the handler for the port's current RFC state. */
void rfc_port_sm_execute(void *p_port, u16 event, void *p_data) {
    if (p_port == 0) {
        if (lbl_803C4828[0x414] >= 2)
            bteLogMsg1(0x90001, rfcNullPortEventStr, event);
        return;
    }

    switch (*((u8 *)p_port + 0x68)) {
    case 0:
        rfc_port_sm_state_closed(p_port, event, p_data);
        break;
    case 1:
        rfc_port_sm_sabme_wait_ua(p_port, event, p_data);
        break;
    case 2:
        rfc_port_sm_orig_wait_sec_check(p_port, event, p_data);
        break;
    case 3:
        rfc_port_sm_term_wait_sec_check(p_port, event, p_data);
        break;
    case 4:
        rfc_port_sm_opened(p_port, event, p_data);
        break;
    case 5:
        rfc_port_sm_disc_wait_ua(p_port, event, p_data);
        break;
    default:
        break;
    }
}

void rfc_port_sm_state_closed(void *p_port, u16 event, void *p_data) {
    /* RFCOMM port state machine (CLOSED): handle open/security/connect/close/timeout
     * events, requesting security checks or sending DM/freeing buffers as needed. */
    extern char lbl_80319AC4[];
    extern char lbl_80319AE4[];
    extern void rfc_sec_check_complete(void *bd_addr, void *p_ref_data, s8 res);
    extern void rfc_port_closed(void *);
    extern void rfc_send_dm(void *, u8, u8);
    extern void Port_TimeOutCloseMux(void *);
    u8 *port = (u8 *)p_port;
    switch (event) {
    case 9:
        port[0x68] = 2;
        btm_sec_mx_access_request(*(u8 **)(port + 0x6C) + 0x62, 3, 1, 3, (u32)(port[0xD] / 2),
                                  (tBTM_SEC_CALLBACK *)rfc_sec_check_complete, p_port);
        return;
    case 12:
        break;
    case 13:
        return;
    case 14:
        GKI_freebuf(p_data);
        break;
    case 0:
        port[0x68] = 3;
        btm_sec_mx_access_request(*(u8 **)(port + 0x6C) + 0x62, 3, 0, 3, (u32)(port[0xD] / 2),
                                  (tBTM_SEC_CALLBACK *)rfc_sec_check_complete, p_port);
        return;
    case 1:
        return;
    case 2:
        rfc_port_closed(p_port);
        return;
    case 4:
        GKI_freebuf(p_data);
        rfc_send_dm(*(void **)(port + 0x6C), port[0xD], 0);
        return;
    case 3:
        rfc_send_dm(*(void **)(port + 0x6C), port[0xD], 0);
        return;
    case 5:
        Port_TimeOutCloseMux(*(void **)(port + 0x6C));
        if (lbl_803C4828[0x414] >= 1)
            bteLogMsg2(0x90000, lbl_80319AC4, port[0x68], event);
        return;
    }
    if (lbl_803C4828[0x414] >= 2)
        bteLogMsg1(0x90001, lbl_80319AE4, event);
}

/* RFCOMM port state machine: handle events while waiting for UA after SABME. */
void rfc_port_sm_sabme_wait_ua(void *p_port, u16 event, void *p_data) {
    extern u8 lbl_803C4828[];
    extern char lbl_80319AC4[];
    extern char lbl_80319B44[];
    extern void rfc_port_closed(void *);
    extern void rfc_port_timer_stop(void *);
    extern void rfc_send_disc();
    extern void rfc_send_ua();
    u8 *portCb = (u8 *)p_port;

    switch (event) {
    case 9:
    case 11:
    log_event:
        if (lbl_803C4828[0x414] >= 1)
            bteLogMsg2(0x90000, lbl_80319AC4, portCb[0x68], event);
        return;
    case 12:
        rfc_port_timer_start(p_port, 3);
        ((void (*)(void *, u8))rfc_send_disc)(*(void **)(portCb + 0x6C), portCb[0xD]);
        portCb[0x69] = 0;
        portCb[0x68] = 5;
        return;
    case 13:
        rfc_port_closed(p_port);
        return;
    case 14:
        GKI_freebuf(p_data);
        goto log_default;
    case 2:
        rfc_port_timer_stop(p_port);
        portCb[0x68] = 4;
        PORT_DlcEstablishCnf(*(void **)(portCb + 0x6C), portCb[0xD],
                             *(u16 *)(*(u8 **)(portCb + 0x6C) + 0x6A), 0);
        return;
    case 3:
        PORT_DlcEstablishCnf(*(void **)(portCb + 0x6C), portCb[0xD],
                             *(u16 *)(*(u8 **)(portCb + 0x6C) + 0x6A), 1);
        rfc_port_closed(p_port);
        return;
    case 4:
        ((void (*)(void *, u8))rfc_send_ua)(*(void **)(portCb + 0x6C), portCb[0xD]);
        PORT_DlcEstablishCnf(*(void **)(portCb + 0x6C), portCb[0xD],
                             *(u16 *)(*(u8 **)(portCb + 0x6C) + 0x6A), 1);
        rfc_port_closed(p_port);
        return;
    case 5:
        ((void (*)(void *, u8))rfc_send_ua)(*(void **)(portCb + 0x6C), portCb[0xD]);
        return;
    case 1:
        GKI_freebuf(p_data);
        return;
    case 0:
        portCb[0x68] = 0;
        PORT_DlcEstablishCnf(*(void **)(portCb + 0x6C), portCb[0xD],
                             *(u16 *)(*(u8 **)(portCb + 0x6C) + 0x6A), 1);
        return;
    default:
    log_default:
        if (lbl_803C4828[0x414] >= 2)
            bteLogMsg1(0x90001, lbl_80319B44, event);
        return;
    }
}

/* RFCOMM port state machine: TERM_WAIT_SEC_CHECK state.
 * Handles security-check completion and teardown events while waiting to
 * establish/release the DLC after a security procedure.
 */
void rfc_port_sm_term_wait_sec_check(void *p_port, u16 event, void *p_data) {
    extern u8 lbl_803C4828[];
    extern char rfcNullPortEventStr[];
    extern void rfc_port_closed(void *);
    extern void rfc_send_ua();
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void bteLogMsg0(u32, void *);
    extern void bteLogMsg1(u32, void *, u16);
    u8 *port = (u8 *)p_port;
    u8 *data = (u8 *)p_data;
    char *messages = rfcNullPortEventStr;

    switch (event) {
    case 15:
        if (*data != 0) {
            if (*(void **)(port + 0x6C) != 0) {
                rfc_send_dm(*(void **)(port + 0x6C), port[0xD], 1);
                ((void (*)(void *, u8))port_rfc_closed)(p_port, 15);
            }
        } else {
            PORT_DlcEstablishInd((s32)*(void **)(port + 0x6C), (s32)port[0xD], (s32)*(u16 *)((u8 *)*(void **)(port + 0x6C) + 0x6A));
        }
        return;
    case 9:
    case 12:
        if (lbl_803C4828[0x414] >= 1)
            bteLogMsg2(0x90000, messages + 0x14, port[0x68], event);
        return;
    case 13:
        btm_sec_abort_access_req((u8 *)*(void **)(port + 0x6C) + 0x62);
        rfc_port_closed(p_port);
        return;
    case 14:
        if (lbl_803C4828[0x414] >= 1)
            bteLogMsg0(0x90000, messages + 0xFC);
        GKI_freebuf(p_data);
        return;
    case 0:
        return;
    case 3:
        btm_sec_abort_access_req((u8 *)*(void **)(port + 0x6C) + 0x62);
        port[0x68] = 0;
        ((void (*)(void *, u8))rfc_send_ua)(*(void **)(port + 0x6C), port[0xD]);
        PORT_DlcReleaseInd(*(void **)(port + 0x6C), port[0xD]);
        return;
    case 4:
        GKI_freebuf(p_data);
        return;
    case 11:
        if (*data != 0) {
            if (*(void **)(port + 0x6C) != 0)
                rfc_send_dm(*(void **)(port + 0x6C), port[0xD], 1);
        } else {
            ((void (*)(void *, u8))rfc_send_ua)(*(void **)(port + 0x6C), port[0xD]);
            port[0x68] = 4;
        }
        return;
    }
    if (lbl_803C4828[0x414] >= 2)
        bteLogMsg1(0x90001, messages + 0x128, event);
}

/* RFCOMM port state machine: originator waits for security check result. */
void rfc_port_sm_orig_wait_sec_check(void *port, u16 event, void *data) {
    extern char rfcNullPortEventStr[];
    extern void rfc_send_sabme();
    extern void rfc_port_closed(void *);
    u8 *portBytes = port;
    char *messages = rfcNullPortEventStr;
    switch (event) {
    case 15:
        if (*(u8 *)data != 0) {
            PORT_DlcEstablishCnf(*(void **)(portBytes + 0x6C), portBytes[0xD], 0, 0x70);
            rfc_port_closed(port);
            return;
        }
        ((void (*)(void *, u8))rfc_send_sabme)(*(void **)(portBytes + 0x6C), portBytes[0xD]);
        rfc_port_timer_start(port, 0x3C);
        portBytes[0x68] = 1;
        return;
    case 9:
    case 0:
        if (lbl_803C4828[0x414] >= 1) bteLogMsg2(0x90000, messages + 0x14, portBytes[0x68], event);
        return;
    case 12:
        btm_sec_abort_access_req((u8 *)*(void **)(portBytes + 0x6C) + 0x62);
        rfc_port_closed(port);
        return;
    case 14:
        if (lbl_803C4828[0x414] >= 1) bteLogMsg0(0x90000, messages + 0x198);
        GKI_freebuf(data);
        return;
    case 4:
        GKI_freebuf(data);
        return;
    }
    if (lbl_803C4828[0x414] >= 2) bteLogMsg1(0x90001, messages + 0x1C8, event);
}

/* RFCOMM port state machine handler for the OPENED state. */
void rfc_port_sm_opened(void *p_port, u16 event, void *p_data)
{
    extern u8 lbl_803C4828[];
    extern char lbl_80319AC4[];
    extern char lbl_80319CE8[];
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void bteLogMsg1(u32, void *, u16);
    extern void rfc_send_disc();
    extern void rfc_port_closed(void *);
    extern void rfc_spend_tx_credit(void *);
    extern void rfc_send_ua();
    extern void Port_TimeOutCloseMux(void *);

    u8 *port = (u8 *)p_port;

    switch (event) {
    case 9:
        if (lbl_803C4828[0x414] >= 1) {
            bteLogMsg2(0x90000, lbl_80319AC4, port[0x68], event);
        }
        return;

    case 12:
        rfc_port_timer_start(p_port, 3);
        ((void (*)(void *, u8))rfc_send_disc)(*(void **)(port + 0x6C), port[0xD]);
        port[0x69] = 0;
        port[0x68] = 5;
        return;

    case 13:
        rfc_port_closed(p_port);
        return;

    case 14:
        if (*(u8 *)(*(u8 **)(port + 0x6C) + 0x72) == 2
            && *(u16 *)((u8 *)p_data + 2) < *(u16 *)(port + 0x14)
            && port[0x3D] == 0
            && *(u16 *)(port + 0x9C) > *(u16 *)(port + 0x9A)) {
            *(u16 *)((u8 *)p_data + 6) = (u8)(*(u16 *)(port + 0x9C) - *(u16 *)(port + 0x9A));
            *(u16 *)(port + 0x9A) = *(u16 *)(port + 0x9C);
        } else {
            *(u16 *)((u8 *)p_data + 6) = 0;
        }
        rfc_send_buf_uih(*(void **)(port + 0x6C), port[0xD], p_data);
        rfc_spend_tx_credit(p_port);
        return;

    case 1:
        return;

    case 0:
        ((void (*)(void *, u8))rfc_send_ua)(*(void **)(port + 0x6C), port[0xD]);
        return;

    case 2:
        PORT_DlcReleaseInd(*(void **)(port + 0x6C), port[0xD]);
        rfc_port_closed(p_port);
        return;

    case 3:
        port[0x68] = 0;
        ((void (*)(void *, u8))rfc_send_ua)(*(void **)(port + 0x6C), port[0xD]);
        PORT_DlcReleaseInd(*(void **)(port + 0x6C), port[0xD]);
        return;

    case 4:
        PORT_DataInd(*(void **)(port + 0x6C), port[0xD], p_data);
        return;

    case 5:
        Port_TimeOutCloseMux(*(void **)(port + 0x6C));
        if (lbl_803C4828[0x414] >= 1) {
            bteLogMsg2(0x90000, lbl_80319AC4, port[0x68], event);
        }
        return;
    }

    if (lbl_803C4828[0x414] >= 2) {
        bteLogMsg1(0x90001, lbl_80319CE8, event);
    }
}

/* Handle RFCOMM port events while in the DISC_WAIT_UA state. */
void rfc_port_sm_disc_wait_ua(void *p_port, s32 event, void *p_data) {
    extern u8 lbl_803C4828[];
    extern char lbl_80319AC4[];
    extern char lbl_80319D48[];
    extern void bteLogMsg1(u32, void *, u16);
    extern void bteLogMsg2(u32, void *, u16, u16);
    extern void rfc_port_closed(void *);
    extern void GKI_freebuf(void *);
    extern void rfc_send_dm(void *, u8, BOOLEAN);

    u8 *port = (u8 *)p_port;

    switch (event) {
    case 9:
    case 11:
        if (lbl_803C4828[0x414] >= 1)
            ((void (*)(u32, void *, u32, u32))bteLogMsg2)(0x90000, lbl_80319AC4, port[0x68], event);
        return;
    case 13:
        rfc_port_closed(p_port);
        return;
    case 14:
        GKI_freebuf(p_data);
        return;
    case 1:
        *(u8 *)(*(u8 **)(port + 0x6C) + 0x74) = 1;
    case 2:
        rfc_port_closed(p_port);
        return;
    case 0:
        rfc_send_dm(*(void **)(port + 0x6C), port[0xD], TRUE);
        return;
    case 3:
        rfc_send_dm(*(void **)(port + 0x6C), port[0xD], TRUE);
        return;
    case 4:
        GKI_freebuf(p_data);
        rfc_send_dm(*(void **)(port + 0x6C), port[0xD], FALSE);
        return;
    case 5:
        rfc_port_closed(p_port);
        return;
    case 6:
    case 7:
    case 8:
    case 10:
    case 12:
    default:
        if (lbl_803C4828[0x414] >= 2)
            ((void (*)(u32, void *, u32))bteLogMsg1)(0x90001, lbl_80319D48, event);
        return;
    }
}

void PORT_ParNegInd(void *, u8, u16, u8, u8);
void PORT_ParNegCnf(void *, u8, u16, u8, u8);
  void rfc_send_dm(void *, u8, BOOLEAN);
void rfc_port_timer_stop(void *);
void *port_find_mcb_dlci_port(void *, u8);
extern u8 lbl_80319DB0[];

/* ---- RFCOMM Remote Port Negotiation (RPN) names ----------------------------
 * These live in include/revolution/BTE/stack/rfcomm/port_int.h,
 * .../stack/include/port_api.h and .../stack/include/rfcdefs.h.  This auto unit
 * carries its own MX_FRAME / tRFC_MCB declarations and cannot include them, so
 * the names rfc_process_rpn() needs are spelled out here (same names, same
 * values, same offsets).
 */
struct tRFC_MCB;
#ifndef PORT_API_H
/* tPORT_STATE (port_api.h): the RFCOMM line parameters of a port */
typedef struct {
    UINT8 baud_rate;    /* 0x00 PORT_BAUD_RATE_* */
    UINT8 byte_size;    /* 0x01 PORT_*_BITS */
    UINT8 stop_bits;    /* 0x02 */
    UINT8 parity;       /* 0x03 */
    UINT8 parity_type;  /* 0x04 */
    UINT8 fc_type;      /* 0x05 flow control, RFCOMM_FC_* */
    UINT8 rx_char1;     /* 0x06 */
    UINT8 xon_char;     /* 0x07 */
    UINT8 xoff_char;    /* 0x08 */
} tPORT_STATE;
#endif
#ifndef PORT_INT_H
/* tPORT_CTRL (port_int.h): the modem status of a port, carried in an MSC frame */
typedef struct {
    UINT8   modem_signal;     /* 0x00 [DTR/DSR | RTS/CTS | RI | DCD] */
    UINT8   break_signal;     /* 0x01 0-3 s in steps of 200 ms */
    UINT8   discard_buffers;  /* 0x02 0 - do not discard, 1 - discard */
    UINT8   break_signal_seq; /* 0x03 RFCOMM_CTRL_BREAK_* */
    BOOLEAN fc;               /* 0x04 TRUE when we cannot accept more frames */
} tPORT_CTRL;
/* tPORT (port_int.h) as far as the RFCOMM port code reaches into it; the tx/rx
 * queues (tPORT_DATA) and the peer's modem control block are left as raw padding. */
typedef struct {
    UINT8   inx;                  /* 0x00 index in the port_info array */
    UINT8   in_use;               /* 0x01 */
    UINT8   state;                /* 0x02 PORT_STATE_* */
    UINT8   scn;                  /* 0x03 service channel number */
    UINT16  uuid;                 /* 0x04 */
    UINT8   bd_addr[6];           /* 0x06 BD ADDR of the multiplexer channel */
    UINT8   is_server;            /* 0x0C */
    UINT8   dlci;                 /* 0x0D DLCI of the connection */
    UINT8   error;                /* 0x0E last error detected */
    UINT8   line_status;          /* 0x0F line status as reported by the peer */
    UINT8   default_signal_state; /* 0x10 */
    UINT8   pad11;                /* 0x11 */
    UINT16  mtu;                  /* 0x12 max MTU this port can receive */
    UINT16  peer_mtu;             /* 0x14 max MTU this port can send */
    UINT8   queues[0x51 - 0x16];  /* 0x16 tPORT_DATA tx and rx */
    tPORT_STATE peer_port_pars;   /* 0x51 peer's port parameters */
        tPORT_CTRL  local_ctrl;        /* 0x5A our modem status, sent to the peer in an MSC */
    tPORT_CTRL  peer_ctrl;         /* 0x5F modem status the peer last reported to us */
    UINT8   port_ctrl;             /* 0x64 PORT_CTRL_* modem status command flags */
    UINT8   rx_flag_ev_pending;    /* 0x65 an RXFLAG character has been received */
    UINT8   pad66[0x68 - 0x66];    /* 0x66 */
    UINT8   rfc_state;            /* 0x68 tRFC_PORT.rfc.state, RFC_STATE_* */
    UINT8   expected_rsp;         /* 0x69 tRFC_PORT.rfc.expected_rsp, RFC_RSP_* */
} tPORT_VIEW;
#endif
#define RFC_RSP_RPN_REPLY       0x02  /* peer answers our RPN request */
#define RFC_RSP_RPN             0x04  /* peer answers our RPN command */
#define RFC_RSP_MSC             0x08  /* peer answers our MSC command */

#define PORT_STATE_OPENED       2     /* tPORT.state: the port is connected */
#define RFC_STATE_ORIG_WAIT_SEC_CHECK 2 /* tRFC_PORT.rfc.state: originator waits for the security check */
#define RFC_STATE_TERM_WAIT_SEC_CHECK 3 /* tRFC_PORT.rfc.state: responder waits for the security check */
#define RFC_STATE_OPENED        4     /* tRFC_PORT.rfc.state: the DLCI is established */

/* Port events of rfc_port_sm_execute() (rfc_int.h's port events) */
#define RFC_EVENT_SEC_COMPLETE  15    /* the Security Manager check has finished */

#define PORT_CTRL_REQ_SENT          0x01  /* tPORT.port_ctrl: we sent a modem status (MSC) request */
#define PORT_CTRL_REQ_CONFIRMED     0x02  /* the peer answered it */
#define PORT_CTRL_IND_RECEIVED      0x04  /* the peer sent us one */
#define PORT_CTRL_IND_RESPONDED     0x08  /* we answered it */

#define RFCOMM_FLOW_STATE_DISABLE   0 /* the port will not accept more data */
#define RFCOMM_FLOW_STATE_ENABLE    1 /* the port can accept data again */

#define RFC_T2_TIMEOUT          60    /* seconds to wait for an MSC/PN reply; the SDK's
                                       * rfc_int.h has 20, this build waits 60 */

#define RFCOMM_FC_OFF               0x00
#define RFCOMM_FC_RTR_ON_INPUT      0x04
#define RFCOMM_FC_RTR_ON_OUTPUT     0x08
#define RFCOMM_FC_RTC_ON_INPUT      0x10
#define RFCOMM_FC_RTC_ON_OUTPUT     0x20

#define RFCOMM_RPN_PM_RTR_ON_INPUT  0x0400
#define RFCOMM_RPN_PM_RTR_ON_OUTPUT 0x0800
#define RFCOMM_RPN_PM_RTC_ON_INPUT  0x1000
#define RFCOMM_RPN_PM_RTC_ON_OUTPUT 0x2000
#define RFCOMM_RPN_PM_MASK          0x3F7F

#define RFCOMM_SUCCESS              0
#define RFC_PORT_T1_TIMEOUT         60  /* seconds to wait for a port reply */

void rfc_set_port_state(void *, void *);
void rfc_process_rpn(struct tRFC_MCB *p_mcb, BOOLEAN is_command, void *is_request, MX_FRAME *p_frame);

/* rfc_ts_frames.c's rfc_calc_fcs() (rfc_int.h's RFCOMM_*_FCS macros expand to
 * it); this auto unit links it under its map name. */
#define rfc_calc_fcs rfcCalcFcs

/* rfcdefs.h's RFCOMM_CR(initiator, is_command) for a response frame
 * (is_command == 0), with the two tests in the order this build emits them. */
#define RFCOMM_CR_RSP(initiator) ((((!(initiator) && 1) || ((initiator) && !1))) << 1)

typedef struct tRFC_MCB tRFC_MCB;


/* Builds and sends an RFCOMM UIH frame for a DLCI, prepending address/control,
 * length (and credits when present), appending FCS, then dispatching control
 * frames (DLCI 0) via RFCOMM or data frames via L2CAP. */
void rfc_send_buf_uih(p_mcb, dlci, p_buf)
tRFC_MCB *p_mcb;
UINT8 dlci;
BT_HDR *p_buf;
{
    UINT8 *headerPtr;
    UINT8 commandResponse;
    UINT8 creditCount;

    commandResponse = (UINT8)((((*(u8 *)((u8 *)p_mcb + 0x6D) && 1)
        || (!*(u8 *)((u8 *)p_mcb + 0x6D) && !1)) << 1));

    p_buf->offset -= 3;
    if (p_buf->len > 127)
        p_buf->offset--;
    if (dlci)
        creditCount = (u8)p_buf->layer_specific;
    else
        creditCount = 0;
    if (creditCount)
        p_buf->offset--;

    headerPtr = (u8 *)(p_buf + 1) + p_buf->offset;
    *headerPtr++ = (u8)(commandResponse | 1 | (dlci << 2));
    *headerPtr++ = (u8)(0xEF | (creditCount ? 0x10 : 0));
    if (p_buf->len <= 127) {
        *headerPtr++ = (u8)(1 | (p_buf->len << 1));
        p_buf->len += 3;
    } else {
        *headerPtr++ = (u8)((p_buf->len & 0x7F) << 1);
        *headerPtr++ = (u8)(p_buf->len >> 7);
        p_buf->len += 4;
    }
    if (creditCount) {
        *headerPtr++ = creditCount;
        p_buf->len++;
    }

    headerPtr = (u8 *)(p_buf + 1) + p_buf->offset + p_buf->len++;
    *headerPtr = rfcCalcFcs(2, (u8 *)(p_buf + 1) + p_buf->offset);

    if (dlci == 0)
        rfc_check_send_cmd(p_mcb, p_buf);
    else
        L2CA_DataWrite(*(u16 *)((u8 *)p_mcb + 0x68), p_buf);
}

#pragma scheduling reset


#pragma scheduling on

extern u8 rfc_validate_fcs();
extern char lbl_80319DD8[];
__declspec(section ".sdata") extern char lbl_80559090[];
__declspec(section ".sdata") extern char lbl_80559098[];

/* ---- RFCOMM MX (UIH multiplexer) frame names ------------------------------
 * From include/revolution/BTE/stack/include/rfcdefs.h; like the RPN block
 * above, this auto unit carries its own copies, so the names
 * rfc_process_mx_message() parses are spelled out here (same names, same
 * values).
 */
#define RFCOMM_EA                       1
#define RFCOMM_EA_MASK                  0x01
#define RFCOMM_CR_MASK                  0x02
#define RFCOMM_SHIFT_CR                 1
#define RFCOMM_SHIFT_DLCI               2
#define RFCOMM_SHIFT_LENGTH1            1
#define RFCOMM_SHIFT_LENGTH2            7
#define RFCOMM_MAX_DLCI                 61
#define RFCOMM_MIN_MTU                  23
#define RFCOMM_MAX_MTU                  32767
#define RFCOMM_CTRL_FRAME_LEN           3
#define RFCOMM_MX_PN                    0x80
#define RFCOMM_MX_PN_LEN                8
#define RFCOMM_MX_TEST                  0x20
#define RFCOMM_MX_FCON                  0xA0
#define RFCOMM_MX_FCOFF                 0x60
#define RFCOMM_MX_MSC                   0xE0
#define RFCOMM_MX_MSC_LEN_WITH_BREAK    3
#define RFCOMM_MX_NSC                   0x10
#define RFCOMM_MX_NSC_LEN               1
#define RFCOMM_MX_RPN                   0x90
#define RFCOMM_MX_RPN_REQ_LEN           1
#define RFCOMM_MX_RPN_LEN               8
#define RFCOMM_MX_RLS                   0x50
#define RFCOMM_MX_RLS_LEN               2
#define RFCOMM_PN_DLCI_MASK             0x3F
#define RFCOMM_PN_FRAME_TYPE_MASK       0x0F
#define RFCOMM_PN_CONV_LAYER_MASK       0xF0
#define RFCOMM_PN_PRIORITY_MASK         0x3F
#define RFCOMM_PN_K_MASK                0x07
#define RFCOMM_MSC_BREAK_PRESENT_MASK   0x02
#define RFCOMM_MSC_BREAK_MASK           0xF0
#define RFCOMM_MSC_SHIFT_BREAK          4
#define RFCOMM_RPN_BITS_MASK            0x03
#define RFCOMM_RPN_STOP_BITS_MASK       0x01
#define RFCOMM_RPN_STOP_BITS_SHIFT      2
#define RFCOMM_RPN_PARITY_MASK          0x01
#define RFCOMM_RPN_PARITY_SHIFT         3
#define RFCOMM_RPN_PARITY_TYPE_MASK     0x03
#define RFCOMM_RPN_PARITY_TYPE_SHIFT    4
#define RFCOMM_FC_MASK                  0x3F
#define RFCOMM_RLS_ERROR                0x01

#pragma push
#pragma scheduling on
u8 rfc_validate_fcs(arg0, arg1, arg2)
u16 arg0;
u8 *arg1;
u8 arg2;
{
    /* Check that the CRC-8 of arg1[arg0] bytes plus arg2 yields 0xCF. */
    u32 crc = 0xFF;
    u8 *ptr = arg1;
    u16 length = arg0;
    while (length-- != 0) {
        crc = rfcCrctable[crc ^ *ptr];
        ptr++;
    }
    crc = rfcCrctable[crc ^ arg2];
    return crc == 0xCF;
}
#pragma pop
extern char lbl_80319EB0[];

extern char lbl_80319EE0[];

extern char lbl_80319F04[];

/* ---- tPORT / tRFC_MCB fields the credit handling reads ---------------------
 * port_int.h is not part of this unit, so the fields are named here at the
 * offsets this build uses (PORT_MCB, tPORT.rfc.p_mcb, is named with the port
 * pool above).  PORT_FC_CREDIT is port_int.h's flow control mechanism value
 * for credit-based RFCOMM.
 */
#define PORT_DLCI               0x0D    /* tPORT.dlci */
#define PORT_TX_PEER_FC         0x24    /* tPORT.tx.peer_fc: sending is stopped */
#define PORT_CREDIT_TX          0x98    /* tPORT.credit_tx: credits we hold */
#define RFC_MCB_FLOW            0x72    /* tRFC_MCB.flow: the mux's flow control */
#define PORT_FC_CREDIT          2       /* port_int.h: credit based flow control */

extern char lbl_80319F28[];             
#define rfc_dec_credit rfc_spend_tx_credit /* BTE rfc_utils.c: spend one TX credit per sent UIH frame */


extern char lbl_80319F40[];

extern void *sdp_find_attribute(void *, u32, u32);

#define BTE_TRACE_LEVEL_OFFSET 0x4630 /* byte offset in btcb of the BTE trace/debug level */
#define BTE_TRACE_LEVEL_QUERY  0xFF    /* passed to leave the stored level unchanged (query only) */


extern BOOLEAN find_uuid_in_seq(UINT8 *p, UINT32 seq_len, UINT8 *p_uuid, UINT16 uuid_len, int nest_level);
tSDP_RECORD *sdp_db_service_search(tSDP_RECORD *p_startRecord, tSDP_UUID_SEQ *p_uuidSeq);

extern char lbl_80319F90[];

extern char lbl_80319FCC[];


extern char lbl_8031A000[];

#pragma opt_propagation off
u8 *sdpu_build_uuid_seq(u8 *out, u32 count, u8 *uuid);
#pragma opt_propagation reset
void sdp_snd_service_search_req(tCONN_CB *p_ccb, u8 num_uuid, u8 *p_uuid_list);

extern void process_service_search_attr_rsp(tCONN_CB *, u8 *, u16);
extern UINT8 *save_attr_seq(tCONN_CB *, UINT8 *, UINT8 *);
extern void sdp_snd_service_search_req(tCONN_CB *, u8, u8 *);

extern void process_service_search_rsp(void *, UINT8 *, UINT16);
extern char lbl_8031A028[];
extern void process_service_search_rsp(void *, UINT8 *, UINT16);
extern char lbl_8031A028[];

extern char lbl_8031A050[];

/* Handle a Service Attribute response from the SDP server.
 *
 * One record handle of a discovery is read at a time.  Each response carries
 * part of that record's attribute list followed by a continuation state; the
 * parts are appended to the connection's own rsp_list and, while a continuation
 * is pending, another ServiceAttr request goes out for the rest.  Once the list
 * is complete save_attr_seq() stores the record into the caller's discovery DB
 * and the code below asks for the next handle; when every handle of the search
 * has been read the connection is closed.  Called with p_reply == NULL right
 * after the handle list arrived, to send the very first request.
 */
static void process_service_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len)
{
    tCONN_CB_ATTR_VIEW *ccb = (tCONN_CB_ATTR_VIEW *)p_ccb;
    UINT8 *p_start, *p_param_len;
    UINT16 param_len, list_byte_count;
    BOOLEAN cont_request_needed = FALSE;

    #pragma unused(len)

    /* If p_reply is NULL, we were called after the records handles were read */
    if (p_reply) {
        /* skip the transaction ID and the PDU length, then read the list length */
        p_reply += 4;
        BE_STREAM_TO_UINT16(list_byte_count, p_reply);

        /* copy the response into the scratchpad; first a safety check on the length */
        if (ccb->list_len + list_byte_count > SDP_BUILD_MAX_LIST_BYTE_COUNT) {
            sdp_disconnect(p_ccb, SDP_INVALID_PDU_SIZE);
            return;
        }

        memcpy(&ccb->rsp_list[ccb->list_len], p_reply, list_byte_count);
        ccb->list_len += list_byte_count;
        p_reply += list_byte_count;

        /* a continuation state means the list is not complete yet */
        if (*p_reply) {
            if (*p_reply > SDP_MAX_CONTINUATION_LEN) {
                sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
                return;
            }
            cont_request_needed = TRUE;
        } else {
            /* save the response in the database. Stop on any error */
            if (!save_attr_seq(p_ccb, ccb->rsp_list,
                               (UINT8 *)ccb + ccb->list_len + SDP_CCB_RSP_LIST_OFFSET)) {
                sdp_disconnect(p_ccb, SDP_DB_FULL);
                return;
            }
            ccb->list_len = 0;
            ccb->cur_handle++;
        }
    }

    /* Now, ask for the next handle. Re-use the buffer we just got. */
    if (ccb->cur_handle < ccb->num_handles) {
        BT_HDR *p_msg = (BT_HDR *)GKI_getpoolbuf(2);  /* pool of the SDP layer */
        UINT8 *p;

        if (!p_msg) {
            sdp_disconnect(p_ccb, SDP_NO_RESOURCES);
            return;
        }

        p_msg->offset = 9;                            /* L2CAP_MIN_OFFSET of this build */
        p = p_start = (UINT8 *)(p_msg + 1) + 9;

        /* Get all the attributes of this record from the server */
        UINT8_TO_BE_STREAM(p, SDP_PDU_SERVICE_ATTR_REQ);
        UINT16_TO_BE_STREAM(p, ccb->transaction_id);
        ccb->transaction_id++;

        /* Skip the length, we need to add it at the end */
        p_param_len = p;
        p += 2;

        UINT32_TO_BE_STREAM(p, ccb->handles[ccb->cur_handle]);

        /* Max attribute byte count */
        UINT16_TO_BE_STREAM(p, sdp_cb_max_attr_list_size);

        /* If no attribute filters, build a wildcard attribute sequence */
        if (ccb->p_db->num_attr_filters)
            p = sdpu_build_attrib_seq(p, ccb->p_db->attr_filters,
                                      ccb->p_db->num_attr_filters);
        else
            p = sdpu_build_attrib_seq(p, NULL, 0);

        /* Was this a continuation request ? */
        if (cont_request_needed) {
            memcpy(p, p_reply, *p_reply + 1);
            p += *p_reply + 1;
        } else {
            UINT8_TO_BE_STREAM(p, 0);
        }

        /* Go back and put the parameter length into the buffer */
        param_len = p - p_param_len - 2;
        UINT16_TO_BE_STREAM(p_param_len, param_len);

        /* Set the length of the SDP data in the buffer */
        p_msg->len = p - p_start;

        L2CA_DataWrite(ccb->connection_id, p_msg);

        /* Start inactivity timer */
        btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);
    } else {
        /* every handle of the search has been read: we are done with the server */
        sdp_disconnect(p_ccb, SDP_SUCCESS);
        return;
    }
}

extern char lbl_8031A078[];
/* Handle a Service Search Attribute response from the SDP server.
 *
 * The attribute list of a search comes back in pieces: each response carries
 * part of it followed by a continuation state.  Every piece is appended to the
 * connection's own rsp_list, and while a continuation is pending another
 * ServiceSearchAttr request goes out (the very first request is sent here with
 * p_reply == NULL).  Once the last piece has arrived the list is a
 * data-element sequence of service records, which save_attr_seq() stores one
 * by one into the caller's discovery DB, and the connection is closed.
 */
static void process_service_search_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len)
{
    tCONN_CB_ATTR_VIEW *ccb = (tCONN_CB_ATTR_VIEW *)p_ccb;
    UINT8 *p, *p_start, *p_end, *p_param_len;
    UINT8 type;
    UINT32 seq_len;
    UINT16 param_len, lists_byte_count = 0;
    register UINT8 *list_end;
    BOOLEAN cont_request_needed = FALSE;
    #pragma unused(len)
    if (p_reply) {
        /* skip the transaction ID and the PDU length, then read the list length */
        p_reply += 4;
        BE_STREAM_TO_UINT16(lists_byte_count, p_reply);

        /* still room left in our response buffer? */
        if (ccb->list_len + lists_byte_count > SDP_BUILD_MAX_LIST_BYTE_COUNT) {
            sdp_disconnect(p_ccb, SDP_INVALID_PDU_SIZE);
            return;
        }

        memcpy(&ccb->rsp_list[ccb->list_len], p_reply, lists_byte_count);
        ccb->list_len += lists_byte_count;
        p_reply += lists_byte_count;

        /* a continuation state means the list is not complete yet */
        if (*p_reply) {
            if (*p_reply > SDP_MAX_CONTINUATION_LEN) {
                sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
                return;
            }
            cont_request_needed = TRUE;
        }
    }
    /* first request of the search, or the next one for the continuation */
    if (cont_request_needed || !p_reply) {
        BT_HDR *p_msg = (BT_HDR *)GKI_getpoolbuf(2);  /* pool of the SDP layer */
        UINT8 *p;
        if (!p_msg) {
            sdp_disconnect(p_ccb, SDP_NO_RESOURCES);
            return;
        }
        p_msg->offset = 9;                    /* L2CAP_MIN_OFFSET of this build */
        p = p_start = (UINT8 *)(p_msg + 1) + 9;

        /* Build a service search attribute request packet */
        UINT8_TO_BE_STREAM(p, SDP_PDU_SERVICE_SEARCH_ATTR_REQ);
        UINT16_TO_BE_STREAM(p, ccb->transaction_id);
        ccb->transaction_id++;

        p_param_len = p;                      /* its length is filled in at the end */
        p += 2;

        p = sdpu_build_uuid_seq(p, ccb->p_db->num_uuid_filters,
                                (UINT8 *)ccb->p_db->uuid_filters);
        UINT16_TO_BE_STREAM(p, sdp_cb_max_attr_list_size);

        /* without attribute filters this is a wildcard attribute sequence */
        if (ccb->p_db->num_attr_filters)
            p = sdpu_build_attrib_seq(p, ccb->p_db->attr_filters,
                                      ccb->p_db->num_attr_filters);
        else
            p = sdpu_build_attrib_seq(p, NULL, 0);

        if (p_reply) {                        /* ask for where the last reply left off */
            memcpy(p, p_reply, *p_reply + 1);
            p += *p_reply + 1;
        } else {                              /* no continuation for the first request */
            UINT8_TO_BE_STREAM(p, 0);
        }

        param_len = p - p_param_len - 2;
        UINT16_TO_BE_STREAM(p_param_len, param_len);
        p_msg->len = p - p_start;

        L2CA_DataWrite(ccb->connection_id, p_msg);
        btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);
        return;
    }
    /* the complete response is now in the connection's list: a sequence of records */
    p = ccb->rsp_list;
    type = *p++;
    if ((type >> 3) != DATA_ELE_SEQ_DESC_TYPE) {
        if (sdp_cb_trace_level >= BT_TRACE_LEVEL_WARNING)
            bteLogMsg1(TRACE_LAYER_SDP | TRACE_TYPE_WARNING, lbl_8031A078, type); /* "SDP - Wrong type: 0x%02x in attr_rsp" */
        return;
    }
    p = sdpu_get_len_from_type(p, type, &seq_len);
    list_end = (UINT8 *)(UINT32)ccb->list_len;
    list_end = (UINT8 *)ccb + (UINT32)list_end;
    p_end = list_end + SDP_CCB_RSP_LIST_OFFSET;
    if (p + seq_len != p_end) {
        sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
        return;
    }
    while (p < p_end) {
        p = (UINT8 *)save_attr_seq(p_ccb, p,
                                   (UINT8 *)ccb + ccb->list_len + SDP_CCB_RSP_LIST_OFFSET);
        if (!p) {
            sdp_disconnect(p_ccb, SDP_DB_FULL);
            return;
        }
    }
    /* we have everything we asked for, so drop the connection */
    sdp_disconnect(p_ccb, SDP_SUCCESS);
}

extern void *add_record(); /* defined below: (tSDP_DISCOVERY_DB *p_db, BD_ADDR p_bda) */
/* This build's tSDP_DISCOVERY_DB was compiled with SDP_MAX_ATTR_FILTERS 12 (the
 * header uses 15), so its p_free_mem field sits at 0x68, not the header's 0x6C. */
#define DB_P_FREE_MEM(db) (*(UINT8 **)((UINT8 *)(db) + 0x68))
extern UINT8 *add_attr(UINT8 *, tSDP_DISCOVERY_DB *, tSDP_DISC_REC *, UINT16, tSDP_DISC_ATTR *, UINT8);


#pragma push
#pragma optimization_level 3
#pragma pop

extern tCONN_CB *l2cu_find_lcb_by_handle_80099E54(UINT16);

extern char lbl_8031A3E8[];
extern void (sdp_server_handle_client_req)(tCONN_CB *, BT_HDR *);

#undef sdp_server_handle_client_req

extern void process_service_search(tCONN_CB *, UINT16, UINT16, UINT8 *);
static void process_service_attr_req(tCONN_CB *, UINT16, UINT16, UINT8 *, UINT8 *);
typedef struct { UINT8 pad0[0x26]; UINT8 data[0x450]; volatile UINT16 cont_off; } tCCB_CONT_VIEW;
static void process_service_search_attr_req(tCONN_CB *, UINT16, UINT16, UINT8 *, UINT8 *);


#pragma opt_common_subs off
static void process_service_attr_req(tCONN_CB *arg0, UINT16 arg1, UINT16 arg2, UINT8 *arg3, UINT8 *arg4) {
    tSDP_ATTR_SEQ attr_seq;
    UINT32 record_handle;
    UINT16 max_list_len;
    UINT16 i;
    UINT16 list_len;
    UINT16 send_len;
    UINT16 cont_offset;
    UINT8 *p;
    UINT8 *out;
    UINT8 *list_base;
    UINT8 *param_len_ptr;
    tSDP_RECORD *record;
    BT_HDR *buf;
    p = arg3;
    BE_STREAM_TO_UINT32(record_handle, p);
    if (p > arg4) {
        sdpu_build_n_send_error(arg0, arg1, 2, NULL);
        return;
    }
    max_list_len = ((UINT16)p[0] << 8) + p[1];
    if (max_list_len > *(UINT16 *)((UINT8 *)arg0 + 0x20) - 10) {
        max_list_len = *(UINT16 *)((UINT8 *)arg0 + 0x20) - 10;
    }
    p = sdpu_extract_attr_seq(p + 2, arg2, &attr_seq);
    if (p == NULL || attr_seq.num_attr == 0 || p > arg4) {
        sdpu_build_n_send_error(arg0, arg1, 3, NULL);
        return;
    }
    record = sdp_db_find_record(record_handle);
    if (record == NULL) {
        sdpu_build_n_send_error(arg0, arg1, 2, NULL);
        return;
    }
    if (*p != 0) {
        if (*p != 2) {
            sdpu_build_n_send_error(arg0, arg1, 5, NULL);
            return;
        }
        if ((UINT16)(((UINT16)p[1] << 8) + p[2]) != ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset) {
            sdpu_build_n_send_error(arg0, arg1, 5, NULL);
            return;
        }
        goto build_response;
    }
    list_base = (UINT8 *)arg0 + 0x29;
    ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset = 0;
    for (i = 0; i < attr_seq.num_attr; i++) {
        UINT8 *entry = (UINT8 *)&attr_seq + ((UINT32)i << 2);
        UINT16 start = *(UINT16 *)(entry + 2);
        UINT16 end = *(UINT16 *)(entry + 4);
        arg4 = (UINT8 *)sdp_find_attribute(record, start, end);
        if (arg4 != NULL) {
            if ((UINT32)((tSDP_ATTRIBUTE *)arg4)->len > (UINT32)((UINT16)(0x3E8 - (UINT16)((list_base - (UINT8 *)arg0) - 0x26)) - 6)) {
                break;
            }
            list_base = sdpu_build_attrib_entry(list_base, (tSDP_ATTRIBUTE *)arg4);
            if (*(UINT16 *)(entry + 2) != *(UINT16 *)(entry + 4)) {
                *(UINT16 *)(entry + 2) = ((tSDP_ATTRIBUTE *)arg4)->id + 1;
                i--;
            }
        }
    }
    list_len = (UINT16)(list_base - ((UINT8 *)arg0 + 0x26));
    *(UINT16 *)((UINT8 *)arg0 + 0x24) = list_len;
    if (list_len > 0xFF) {
        s32 adjusted = list_len - 3;
        *((UINT8 *)arg0 + 0x26) = 0x36;
        *((UINT8 *)arg0 + 0x27) = adjusted >> 8;
        *((UINT8 *)arg0 + 0x28) = adjusted;
    } else {
        ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset = 1;
        *((UINT8 *)arg0 + 0x27) = 0x35;
        *((UINT8 *)arg0 + 0x28) = list_len - 3;
        *(UINT16 *)((UINT8 *)arg0 + 0x24) = list_len - 1;
    }
build_response:
    buf = (BT_HDR *)GKI_getpoolbuf(2);
    if (buf == NULL) {
        if (btcb[0x4630] >= 1) {
            bteLogMsg0(0xA0000, lbl_8031A50C);
        }
        return;
    }
    buf->offset = 9;
    out = (UINT8 *)buf + 0x11;
    out[0] = 5;
    out[1] = arg1 >> 8;
    out[2] = arg1;
    param_len_ptr = out + 3;
    p = param_len_ptr;
    list_len = *(UINT16 *)((UINT8 *)arg0 + 0x24);
    if (list_len <= max_list_len) {
        max_list_len = list_len;
    }
    p[2] = max_list_len >> 8;
    p[3] = max_list_len;
    p += 4;
    memcpy(p, (UINT8 *)arg0 + ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset + 0x26, max_list_len);
    p += max_list_len;
    list_len = *(UINT16 *)((UINT8 *)arg0 + 0x24) - max_list_len;
    *(UINT16 *)((UINT8 *)arg0 + 0x24) = list_len;
    cont_offset = ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset + max_list_len;
    ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset = cont_offset;
    if (list_len != 0) {
        p[0] = 2;
        p[1] = ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset >> 8;
        p[2] = ((tSDP_CCB_CONT_VIEW *)arg0)->cont_offset;
        p += 3;
    } else {
        p[0] = 0;
        p += 1;
    }
    send_len = (UINT16)(p - param_len_ptr - 2);
    param_len_ptr[0] = send_len >> 8;
    param_len_ptr[1] = send_len;
    *(UINT16 *)((UINT8 *)buf + 2) = p - out;
    L2CA_DataWrite(*(UINT16 *)((UINT8 *)arg0 + 0x22), buf);
}
#pragma opt_common_subs reset
static void process_service_search_attr_req(tCONN_CB *p_ccb, UINT16 trans_num,
                                               UINT16 param_len, UINT8 *p_req,
                                               UINT8 *p_req_end) {
    UINT16 xx, max_list_len;
    UINT16 len_to_send, req_offset;
    UINT16 rsp_param_len;
    tSDP_UUID_SEQ uid_seq;
    tSDP_ATTR_SEQ attr_seq, attr_seq_sav;
    UINT8 *p_rsp;
    UINT8 *p_rsp_start;
    UINT8 *p_rsp_param_len;
    UINT8 *p_seq_start;
    UINT16 seq_len;
    tSDP_RECORD *p_rec;
    tSDP_ATTRIBUTE *p_attr;
    BT_HDR *p_buf;
    BOOLEAN maxxed_out = FALSE;
    (void)p_req_end;

    p_req = sdpu_extract_uid_seq(p_req, param_len, &uid_seq);
    if (p_req == NULL || uid_seq.num_uids == 0) {
        sdpu_build_n_send_error(p_ccb, trans_num, 3, NULL);
        return;
    }

    max_list_len = ((UINT16)p_req[0] << 8) + p_req[1];
    if (max_list_len > p_ccb->rem_mtu_size - 0xA)
        max_list_len = p_ccb->rem_mtu_size - 0xA;

    p_req = sdpu_extract_attr_seq(p_req + 2, param_len, &attr_seq);
    if (p_req == NULL || attr_seq.num_attr == 0) {
        sdpu_build_n_send_error(p_ccb, trans_num, 3, NULL);
        return;
    }
    attr_seq_sav = attr_seq;

    if (*p_req != 0) {
        if (*p_req != 2) {
            sdpu_build_n_send_error(p_ccb, trans_num, 5, NULL);
            return;
        }
        req_offset = (UINT16)(((UINT16)p_req[1] << 8) + p_req[2]);
        if (req_offset != ((tSDP_CCB_CONT_VIEW *)p_ccb)->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, 5, NULL);
            return;
        }
    } else {
        p_rsp = (UINT8 *)p_ccb + 0x29;
        *(UINT16 *)((UINT8 *)p_ccb + 0x476) = 0;
        p_rec = sdp_db_service_search(NULL, &uid_seq);
        while (p_rec != NULL) {
            p_seq_start = p_rsp;
            attr_seq = attr_seq_sav;
            p_rsp += 3;
            for (xx = 0; xx < attr_seq.num_attr; xx++) {
                UINT8 *entry = (UINT8 *)&attr_seq + ((UINT32)xx << 2);
                UINT16 start = *(UINT16 *)(entry + 2);
                UINT16 end = *(UINT16 *)(entry + 4);
                p_attr = sdp_find_attribute(p_rec, start, end);
                if (p_attr != NULL) {
                    if ((UINT32)p_attr->len >
                        (UINT32)((UINT16)(0x3E8 - (UINT16)(p_rsp - (UINT8 *)p_ccb - 0x26)) - 6)) {
                        maxxed_out = TRUE;
                        break;
                    }
                    p_rsp = sdpu_build_attrib_entry(p_rsp, p_attr);
                    if (*(UINT16 *)(entry + 2) != *(UINT16 *)(entry + 4)) {
                        *(UINT16 *)(entry + 2) = p_attr->id + 1;
                        xx--;
                    }
                }
            }
            if (maxxed_out)
                break;
            seq_len = (UINT16)((p_rsp - p_seq_start) - 3);
            if (seq_len != 0) {
                p_seq_start[0] = 0x36;
                p_seq_start[1] = seq_len >> 8;
                p_seq_start[2] = (UINT8)seq_len;
            } else {
                p_rsp = p_seq_start;
            }
            p_rec = sdp_db_service_search(p_rec, &uid_seq);
        }
        len_to_send = (UINT16)(p_rsp - ((UINT8 *)p_ccb + 0x26));
        p_ccb->list_len = len_to_send;
        if (len_to_send > 0xFF) {
            s32 adjusted = len_to_send - 3;
            ((tCCB_CONT_VIEW *)p_ccb)->data[0] = 0x36;
            *((UINT8 *)p_ccb + 0x27) = adjusted >> 8;
            *((UINT8 *)p_ccb + 0x28) = adjusted;
        } else {
            ((tSDP_CCB_CONT_VIEW *)p_ccb)->cont_offset = 1;
            *((UINT8 *)p_ccb + 0x27) = 0x35;
            *((UINT8 *)p_ccb + 0x28) = len_to_send - 3;
            p_ccb->list_len = len_to_send - 1;
        }
    }

    p_buf = (BT_HDR *)GKI_getpoolbuf(2);
    if (p_buf == NULL) {
        if (btcb[0x4630] >= 1)
            bteLogMsg0(0xA0000, lbl_8031A50C);
        return;
    }

    p_buf->offset = 9;
    p_rsp_start = (UINT8 *)p_buf + 0x11;
    p_rsp = p_rsp_start;
    p_rsp[0] = 7;
    p_rsp[1] = trans_num >> 8;
    p_rsp[2] = trans_num;
    p_rsp_param_len = p_rsp + 3;
    len_to_send = p_ccb->list_len;
    len_to_send = len_to_send < max_list_len ? len_to_send : max_list_len;
    p_rsp_param_len[2] = len_to_send >> 8;
    p_rsp_param_len[3] = len_to_send;
    p_rsp = p_rsp_param_len + 4;
    memcpy(p_rsp, (UINT8 *)p_ccb + *(UINT16 *)(0x476 + (UINT8 *)p_ccb) + 0x26, len_to_send);
    p_rsp += len_to_send;
    *(volatile UINT16 *)((UINT8 *)p_ccb + 0x476) += len_to_send;
    p_ccb->list_len -= len_to_send;
    if (p_ccb->list_len != 0) {
        p_rsp[0] = 2;
        p_rsp[1] = ((tSDP_CCB_CONT_VIEW *)p_ccb)->cont_offset >> 8;
        p_rsp[2] = ((tSDP_CCB_CONT_VIEW *)p_ccb)->cont_offset;
        p_rsp += 3;
    } else {
        p_rsp[0] = 0;
        p_rsp++;
    }
    rsp_param_len = (UINT16)(p_rsp - p_rsp_param_len - 2);
    p_rsp_param_len[0] = rsp_param_len >> 8;
    p_rsp_param_len[1] = rsp_param_len;
    p_buf->len = p_rsp - p_rsp_start;
    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

#pragma unroll off
#pragma unroll reset

extern char lbl_8031A56C[];
extern char lbl_8031A5A4[];

/* stack/sdp/sdp_utils.c kept its static const sdp_base_uuid[] in .rodata: the
   Bluetooth SIG base UUID 00000000-0000-1000-8000-00805F9B34FB that 16- and
   32-bit UUIDs are expanded into before they are compared.  The game's symbols
   can't be renamed yet, so alias it here. */
#define sdp_base_uuid lbl_802EED40

/* ---------------------------------------------------------------------------
 * Revolution SDK USB library (usb.c) internals.
 *
 * gUusbDeviceFd is the library's IOS heap handle (its static "hId"):
 * IUSB_OpenLib() creates the heap and every work buffer/control block below
 * is allocated from it.  lbl_8031A620 is the pool holding this library's
 * debug format strings; USB_LOG()/USB_ERR() print "USB: "/"USB ERR: " and
 * then the string found at an offset in that pool.
 * ------------------------------------------------------------------------- */
#define usbHeapId gUusbDeviceFd
#define usbDebugStrings lbl_8031A620

/* Offsets of the format strings inside the USB debug string pool. */
enum {
    USB_MSG_IOS_FREE_FAILED = 0x108,      /* "iosFree(%d, 0x%x) failed: %d\n" */
    USB_MSG_IOS_ALLOC_FAILED = 0x13C,     /* "iosAllocAligned(%d, %u) failed: %d\n" */
    USB_MSG_INTRBLK_NO_MEM = 0x294,       /* "__IntrBlkMsgInt: Not enough memory\n" */
    USB_MSG_INTRBLK_RESULT = 0x2B8,       /* "intr/blk ioctl returned: %d\n" */
    USB_MSG_INTRBLK_ASYNC_NO_MEM = 0x2D8, /* "IntBlkMsgInt (async): Not enough memory\n" */
    USB_MSG_INTRBLK_CALLBACK = 0x304      /* "intrblkmsg: cb = 0x%x cbArg = 0x%x\n" */
};

/* IOS work buffers are one cache line, allocated 32 bytes aligned. */
#define USB_WORK_SIZE 0x20

/* IPC results (revolution/IPC/ipcclt.h) and usb.c's IOSAlloc()/IOSFree()
   wrappers, spelled out here for the same reason as IPCIOVector above. */
typedef s32 IPCResult;
typedef void (*USBCallback)(IPCResult result, void *arg);
enum {
    IPC_RESULT_INVALID_INTERNAL = -0x15,
    IPC_RESULT_ALLOC_FAILED = -0x16,
    IPC_RESULT_OK = 0
};
#define IOSAlloc(size) iosAllocAligned(usbHeapId, (size), USB_WORK_SIZE)
#define IOSFree(mem) ((void)iosFree(usbHeapId, (mem)))

/* IPC's IPCIOVector (revolution/IPC/ipcclt.h); this unit cannot include it
   without pulling in IOS_* prototypes that clash with its own. */
typedef struct IPCIOVector {
    void *base; /* 0x0 */
    u32 length; /* 0x4 */
} IPCIOVector;

/* How many entries of USBCommandBlock::clean the async callback frees. */
typedef enum {
    USB_NCLEAN_CLOSEDEVICE = 0,
    USB_NCLEAN_BULKMSG = 3,
    USB_NCLEAN_CTRLMSG = 7,
    USB_NCLEAN_MAX = 8
} USBNClean;

/* One /dev/usb request, allocated from usbHeapId.  For an async request it is
   passed to _intBlkCtrlCb, which frees clean[] and then the block itself. */
typedef struct USBCommandBlock {
    void (*callback)(void);      /* 0x00 completion callback, called (result, arg) */
    void *callbackArg;           /* 0x04 */
    u8 pad08[0x0C - 0x08];
    void *clean[USB_NCLEAN_MAX]; /* 0x0C buffers to free when the request ends */
    s32 nclean;                  /* 0x2C how many of clean[] are in use */
    u8 pad30[0x40 - 0x30];
    union {
        char path[0x40];         /* 0x40 device path (IUSB_OpenDeviceIds) */
        struct {
            void *buffer;        /* 0x40 transfer buffer */
            u16 length;          /* 0x44 transfer length */
        } msg;
    };
} USBCommandBlock;

/* Log a formatted USB debug message when USB debug logging is enabled. */
static void USB_LOG(const char *fmt, ...) {
    va_list list;
    if (lbl_8055DC90) {
        OSReport((const char *)&lbl_805590A4);
        va_start(list, fmt);
        vprintf(fmt, list);
        va_end(list);
    }
}

/* Conditionally prints a "USB ERR: " prefix and the formatted message when the USB debug/error flag is set. */
static void USB_ERR(const char *fmt, ...) {
    va_list list;

    if (lbl_8055DC90) {
        OSReport(lbl_8031A620);
        va_start(list, fmt);
        vprintf(fmt, list);
        va_end(list);
    }
}

s32 _intBlkCtrlCb(s32 arg0, void *arg1);

extern s32 IOS_Open(const char *, s32);

extern s32 gUusbDeviceFd;
extern s32 _intBlkCtrlCb(s32, void *);
extern void *iosAllocAligned(s32, u32, u32);
extern s32 iosFree(s32, void *);
extern s32 IOS_CloseAsync(s32, s32 (*)(s32, void *), void *);
/* Asynchronously closes an IOS USB device, allocating a control block to carry the callback and freeing it on failure. */
s32 IUSB_CloseDeviceAsync(s32 device, void (*callback)(void), void *callbackArg) {
    char *logBase = lbl_8031A620;
    void *ctrlBlock;
    s32 result;
    USB_LOG(logBase + 0x1FC);
    ctrlBlock = iosAllocAligned(gUusbDeviceFd, 0x80, 0x20);
    if (ctrlBlock == 0) USB_ERR(logBase + 0x13C, gUusbDeviceFd, 0x80, ctrlBlock);
    if (ctrlBlock == 0) {
        USB_ERR(logBase + 0x228);
        result = -0x16;
    } else {
        *(void **)ctrlBlock = (void *)callback;
        *(void **)((u8 *)ctrlBlock + 4) = callbackArg;
        *(s32 *)((u8 *)ctrlBlock + 0x2C) = 0;
        result = IOS_CloseAsync(device, _intBlkCtrlCb, ctrlBlock);
        USB_LOG(logBase + 0x20C, result);
        if (result < 0 && ctrlBlock != 0) {
            s32 freeResult = iosFree(gUusbDeviceFd, ctrlBlock);
            if (freeResult < 0) USB_ERR(logBase + 0x108, gUusbDeviceFd, ctrlBlock, freeResult);
        }
    }
    return result;
}

extern s32 IOS_Ioctlv(s32, s32, s32, s32, void *);
extern s32 IOS_IoctlvAsync(s32, s32, s32, s32, void *, void *, void *);
s32 __IntrBlkMsgInt(s32 fd, u32 endpoint, u32 length, void *buffer, s32 ioctl, void (*callback)(void), void *callbackArg, s32 async) {
    register char *base = usbDebugStrings;
    USBCommandBlock *block;
    s32 ret;
    s32 freeResult;
    IPCIOVector *vectors;
    u8 *endpointWork;
    u16 *lengthWork;

    /* One interrupt or bulk USB transfer: the endpoint number and the length go
       to the IOS as the two input vectors, the buffer as the one output vector.
       A synchronous call frees the work buffers itself; an async one lets
       _intBlkCtrlCb free them through the command block's clean[] list. */
    vectors = iosAllocAligned(usbHeapId, 0x60, USB_WORK_SIZE);
    if (vectors == 0) USB_ERR(base + USB_MSG_IOS_ALLOC_FAILED, usbHeapId, 0x60, vectors);
    endpointWork = iosAllocAligned(usbHeapId, USB_WORK_SIZE, USB_WORK_SIZE);
    if (endpointWork == 0) USB_ERR(base + USB_MSG_IOS_ALLOC_FAILED, usbHeapId, USB_WORK_SIZE, endpointWork);
    lengthWork = iosAllocAligned(usbHeapId, USB_WORK_SIZE, USB_WORK_SIZE);
    if (lengthWork == 0) USB_ERR(base + USB_MSG_IOS_ALLOC_FAILED, usbHeapId, USB_WORK_SIZE, lengthWork);

    if (vectors == 0 || endpointWork == 0 || lengthWork == 0) {
        USB_ERR(base + USB_MSG_INTRBLK_NO_MEM);
        ret = -0x16; /* IPC_RESULT_ALLOC_FAILED */
        goto free_all;
    }

    *endpointWork = (u8)endpoint;
    *lengthWork = (u16)length;
    vectors[0].base = endpointWork;
    vectors[0].length = sizeof(u8);
    vectors[1].base = lengthWork;
    vectors[1].length = sizeof(u16);
    vectors[2].base = buffer;
    vectors[2].length = length;
    DCFlushRange(endpointWork, USB_WORK_SIZE);
    DCFlushRange(lengthWork, USB_WORK_SIZE);
    DCFlushRange(vectors, 0x60);

    if (async == 0) {
        ret = IOS_Ioctlv(fd, ioctl, 2, 1, vectors);
        USB_LOG(base + USB_MSG_INTRBLK_RESULT, ret);
        goto free_all;
    }

    block = iosAllocAligned(usbHeapId, sizeof(USBCommandBlock), USB_WORK_SIZE);
    if (block == 0) USB_ERR(base + USB_MSG_IOS_ALLOC_FAILED, usbHeapId, sizeof(USBCommandBlock), block);
    if (block == 0) {
        USB_ERR(base + USB_MSG_INTRBLK_ASYNC_NO_MEM);
        ret = -0x16; /* IPC_RESULT_ALLOC_FAILED */
        goto free_all;
    }

    block->callback = callback;
    block->callbackArg = callbackArg;
    USB_LOG(base + USB_MSG_INTRBLK_CALLBACK, (s32)callback, (s32)callbackArg);
    block->nclean = USB_NCLEAN_BULKMSG;
    block->clean[0] = endpointWork;
    block->clean[1] = lengthWork;
    block->clean[2] = vectors;
    block->msg.buffer = buffer;
    block->msg.length = length;
    ret = IOS_IoctlvAsync(fd, ioctl, 2, 1, vectors, _intBlkCtrlCb, block);
    if (ret >= 0) goto done;
    if (block != 0) {
        freeResult = iosFree(usbHeapId, block);
        if (freeResult < 0) USB_ERR(base + USB_MSG_IOS_FREE_FAILED, usbHeapId, block, freeResult);
    }

free_all:
    if (endpointWork != 0) {
        freeResult = iosFree(usbHeapId, endpointWork);
        if (freeResult < 0) USB_ERR(base + USB_MSG_IOS_FREE_FAILED, usbHeapId, endpointWork, freeResult);
    }
    if (lengthWork != 0) {
        freeResult = iosFree(usbHeapId, lengthWork);
        if (freeResult < 0) USB_ERR(base + USB_MSG_IOS_FREE_FAILED, usbHeapId, lengthWork, freeResult);
    }
    if (vectors != 0) {
        freeResult = iosFree(usbHeapId, vectors);
        if (freeResult < 0) USB_ERR(base + USB_MSG_IOS_FREE_FAILED, usbHeapId, vectors, freeResult);
    }
done:
    return ret;
}

/* Asynchronously reads a USB interrupt message: invalidate the receive buffer
 * so device-written data can be seen, then submit the transfer. */
s32 IUSB_ReadIntrMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                           void (*callback)(void), void* callbackArg) {
    DCInvalidateRange(buffer, length);
    return __IntrBlkMsgInt(fd, endpoint, length, buffer, USB_IOCTLV_INTRMSG,
                           callback, callbackArg, TRUE);
}

s32 IUSB_ReadBlkMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                         void (*callback)(void), void* callbackArg) {
    /* Asynchronously read a USB bulk message into buffer (invalidated before transfer). */
    DCInvalidateRange(buffer, length);
    return __IntrBlkMsgInt(fd, endpoint, length, buffer, USB_IOCTLV_BLKMSG,
                           callback, callbackArg, TRUE);
}

s32 IUSB_WriteBlkMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                         void (*callback)(void), void* callbackArg) {
    /* Asynchronously write a USB bulk message: flush the buffer to memory, then submit the transfer. */
    DCFlushRange(buffer, length);
    return __IntrBlkMsgInt(fd, endpoint, length, buffer, USB_IOCTLV_BLKMSG,
                           callback, callbackArg, TRUE);
}


#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset

extern void __FreeDelayLine(void *);
extern void __BzeroDelayLines(void *);
extern BOOL __AllocDelayLine(AXFX_REVERBHI_EXP_FREE_VIEW *);
extern s32 __InitParams(void *);


#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset

f64 powThunk(f64, f32);
u32 __cvt_fp2unsigned(f32);
extern u8 lbl_8031ABD8[];
extern f32 lbl_80560D58;
extern f32 lbl_80560D5C;
extern f32 lbl_80560D60;
extern f32 lbl_80560D64;
extern f32 lbl_80560D78;
extern f64 lbl_80560D80;
extern f32 lbl_80560D88;
extern f64 lbl_80560D90;
extern u8 lbl_8031AC98[];

extern void *lbl_805590B0;
extern void *lbl_805590B4;


extern char lbl_8031AD78[];
extern char lbl_805590B8;

// The evaluation-board UART driver (revolution/EUART/euart.c in the SDK; this
// unit is C and does not include those headers).  The UART sits on the internal
// EXI port, and its queue is written a byte at a time as 32-bit immediates.
enum {
    EUART_ERROR_OK,     // everything went out
    EUART_ERROR_FATAL,  // __EUARTLastErrorCode: init did not finish
    EUART_ERROR_INVALID,// not enabled / not initialised / EXI busy
    EUART_ERROR_BUSY,   // the EXI peripheral could not be selected
};

enum {
    EUART_EXI_CHAN = 0,  // EXI_CHAN_0
    EUART_EXI_DEV = 1,   // EXI_DEV_INT: the internal port the dev board's UART is on
    EUART_EXI_READ = 0,  // EXI_READ
    EUART_EXI_WRITE = 1, // EXI_WRITE
};

#define EUART_CMD_WRITE 0xB0000100 // write bytes to the UART queue
#define EUART_CMD_QUEUE 0x30000100 // read the UART queue's fill byte
#define EUART_QUEUE_SIZE 32        // bytes the transmit queue holds


u8 WUDGetLinkNumber(void);


#pragma push
#pragma opt_propagation off
#pragma pop

extern char lbl_803140FC[];
extern char sUsbCloseFailureMsg[];
extern u32 gWudReady;


void WUDStoredLinkKeyCallback(void *msg);
extern void *WUDiGetNewDevInfo(void);
extern const char lbl_80558FE8;

extern u8 gWudStringTable[];
extern u8 gWudDevInfo[];


u8 WUDGetLinkNumber(void);


extern s32 StartSyncDevice(u8 syncType, s8 syncLoopNum, BOOL syncSkipChecks);
#pragma push
#pragma scheduling on
#pragma pop
extern u32 euartEnabled;
extern char btmWrongDevHandleStr[];
extern void *jumptable_803159A0[];
extern u8 lbl_80559060[];
extern u8 lbl_803151D8[];
extern char lbl_80319EC0[];
extern char lbl_8031669C[];

