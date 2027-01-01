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
extern u8 rfcCrcTable[];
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
extern char btaHhSdpCmplStatusStr[];
extern char btaHhSdpCmplHostOpenDevFailedStr[];
extern u8 sHidSecurityLevel;
extern char portStartCnfResultStr[];
extern char portStartCnfFailedResultStr[];
extern void RFCOMM_ParNegReq(void *, s32, s32);
extern void rfc_release_multiplexer_channel(void *);
extern void port_release_port(void *);
extern void rfc_check_mcb_active(void *);
extern u8 gHiddControlBlock[];
extern char hiddProcRepageTimeoutStr[];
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

/* Events l2c_csm_execute() (l2c_csm_dispatch) feeds the state handlers. This stack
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
extern char l2capNoBufSetIdleTimeoutStr[];
extern void l2c_csm_dispatch(void *, u8, void *);
extern u8 btaHhDebugStrings[];
extern char l2caDisconnectReqLogStr[];
extern char l2capNoBufDiscReqStr[];
extern char l2caDisconnectRspLogStr[];
extern char l2capNoBufDiscRspStr[];
extern void *l2cu_find_lcb_by_bd_addr(u8 *addr);
extern void l2c_link_hci_conn_req(u8 *bd_addr);
extern u8 l2cuGetDefaultLinkRole(void);
extern char l2capFailedToAllocateLcbStr[];
extern char l2capGotConnReqWhileConnectedStr[];
typedef BOOLEAN l2c_conn_ret;
extern l2c_conn_ret l2cu_create_conn_after_switch(void *p_lcb);
extern u8 gWudStringTable[];
extern u8 wudCB[];
extern u8 gBtDeviceInfoDirty;
extern u8 gWudFoundDevInfo[];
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
extern char devicesStoredIntoScStr[];
extern u8 btaHhCb[];
extern u8 hidHostCb[];
extern u8 HID_HostWriteDev(u8 dev_handle, u8 t_type, u8 param, u16 data, u8 report_id, BT_HDR *pbuf);
typedef s32 hidh_trans_t;
extern u8 hidh_conn_snd_data(u8 dev_handle, hidh_trans_t trans_type, u8 param, u16 data, u8 report_id, BT_HDR *buf);
extern u8 hiddDisconnectStr[];
extern char hidControlRegistrationFailedStr[];
extern void *l2cu_find_ccb_by_cid(void *, u16);
extern u8 sBtaDmSearch[];
extern char btmSecConnectReqFromNotPairedStr[];
extern u32 euartEnabled;
extern void removeTimerFromBtuQueue(void *ptr);
extern u8 btcb[];
extern char sdpNoBufForSearchRspStr[];
extern u8 eventMismatchOpcodeLogStr[];
extern UINT8 sdpBaseUuid[];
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
extern char hiddRcvdL2capCfgIndUnknownCidStr[];
extern char hiddRcvdCfgIndSentCfgCfmStr[];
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
extern u8 sReverbEarlyModeTable[];
extern f32 lbl_80560D58;
extern f32 lbl_80560D5C;
extern f32 lbl_80560D60;
extern f32 lbl_80560D64;
extern f32 lbl_80560D78;
extern f64 lbl_80560D80;
extern f32 lbl_80560D88;
extern f64 lbl_80560D90;
extern u8 sReverbCombAllpassTable[];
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
extern u8 btmSetDiscoverabilityLogStr[];
extern char btmWarningSetEventFilterFailedStr[];
__declspec(section ".sdata") extern u8 lbl_80560D30[];
__declspec(section ".sdata") extern u8 lbl_80560D34[];
extern u8 btmEscoConnRspNoResourcesStr[];
extern void btaDmRmtNameNotifyCback(u8 *, u8 *, u8 *);
extern void bta_dm_disc_remname_cback(u8 *);
extern void bta_dm_find_services(u8 *);
extern u16 btaServiceIdUuidLkupTbl[];
void *sdpFindAttributeInRec(void **head, u32 attr);
extern char btmSecApplicationRegisteredStr[];
extern char btmRoleChangeReqDeclinedStr[];
extern char btmScoConnReqNoOneWantsStr[];
extern char hiddErrNotRegisteredStr[];
extern tBTM_SEC_DEV_REC *btm_find_oldest_dev(void);
extern u8 btmEscoConnRspNoResourcesStr[];
extern u8 btmRssiCompleteLogStr[];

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
extern u8 btmAclCreatedDupLogStr[];
extern u8 sDefaultDevClassBytes[1];
extern s32 btsnd_hcic_reset_800857CC(void);
extern u8 sBtaSys[];
extern u8 sBtaTraceLevel;
extern u8 *sBtaSysConfig;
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
  extern char rfcLcidTraceStrs[];
extern char btmInqComplCallbackLogStr[];
extern char portDiscWaitUaEventIgnoredStr[];
extern char rfcTimerStartTimeoutLogStr[];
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
extern char invalidAppIdStr[];
extern char btaDmDisableTimerCbackStr[];
extern u8 btaDmControlBlock[];
extern void bta_dm_signal_strength_timer_cback(void *);
extern s32 btmSecReadTrustedMask(void *);
extern char sBtaHhCoOpenText[];
extern char sdpRcvdL2capCfgIndUnknownCidStr[];
extern char sdpRcvdCfgIndSentCfgCfmStr[];
extern char btaHhHdlEventLogStr[];
extern char bteReportBuffer[2000];
extern char sBtuMsgHandlerStack[0x5000];
extern char sNewlineReportFmt[4]; /* "%s\n" */
extern u8 sBteTargetMode;
extern u32 uusbCloseNoop(void);
extern void btu_task_msg_handler(void);
extern int vsprintf(char *s, const char *format, va_list arg);
extern int sprintf(char *s, const char *format, ...);
extern void OSReport(const char *msg, ...);

extern void OSReport(const char *msg, ...);

extern const char wudDeviceStatusCallbackStr[];
extern const char wudUsbFatalErrorWarningStr[];
extern const char lbl_805590A4;
extern char usbErrPrefixStr[];
extern u8 sUsbDebugLogFlag;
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
extern void *sHcisuInterface;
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

extern char sAppMemAllocLogStr[];
extern s32 wudAppMemAlloc(void *size);


extern char sAppMemFreeLogStr[];
extern void appMemFree(s32 block);


extern char syncFlushCallbackLogStr[];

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
extern s32 wudSyncBtDeviceInfo(void);

extern s32 wudHandlePairingDone(void);


extern void wudSyncDeviceFiber(void);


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

extern void deleteAllDevicesFiber(void);


extern void WUDStoredLinkKeyCallback(void *);
extern void *WUDiGetDevInfo(u8 *);
#pragma opt_strength_reduction off
#pragma opt_propagation off

#pragma opt_propagation reset
#pragma opt_strength_reduction reset
extern void wudInitFiber(void);


extern u8 wudCB[];
extern u8 gBtDeviceInfoArray[];
extern void wudInitFiber(void);
extern u8 wudPopulateDevInfo(void);
extern void wudBtEnableCallback(u32, u8 *);
extern s32 SCCheckStatus(void);
extern s32 BTA_EnableBluetooth(void *);
extern s32 SCSetBtDeviceInfoArray(void *);
extern void SCFlushAsync(void *);

#pragma use_lmw_stmw off
extern u8 wudPopulateDevInfo(void);


extern void wudSaveBtInfo(void);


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

extern char wudSetSyncDeviceCallbackStr[];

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

extern s32 StartSyncDevice(u8 syncType, s8 syncLoopNum, BOOL syncSkipChecks);

#pragma use_lmw_stmw reset

extern char wudStartSyncSimpleStr[];
extern s32 StartSyncDevice(u8, s8, BOOL);

extern char wudStopSyncSimpleStr[];
extern void btaDmSearchCancel(void);

extern u32 wudDownloadHeader;
extern u32 wudDownloadOffset;
extern u32 wudDownloadTotal;
extern u8 wudDownloadData[];
extern void WUDiDownloadPatchCallback(tBTM_VSC_CMPL *);
#pragma unroll 8

extern void WUDiDownloadPatchCallback(tBTM_VSC_CMPL *p_vsc_cmpl);


extern void wudInitSub(void);


extern u8 BTA_DmAddDevice(u8 *, u8 *, u32, u8);
extern void BTA_HhAddDev(const u8 *, u16, u8, u8, const void *);
extern void wudRegisterDevice(void);


extern void BTA_HhRemoveDev(u8);
extern u8 wudDeleteSecDevice(u8 *);
extern int wudRemoveDevice(void *addr);


#pragma use_lmw_stmw off
extern void *WUDiGetDevInfo(u8 *bdAddr);

#pragma use_lmw_stmw on
extern char newEntryIndexLogStr[];
extern void *WUDiGetNewDevInfo(void);


#pragma use_lmw_stmw off
extern void WUDiMoveTopSmpDevInfoPtr(u8 *arg0, void *arg1);

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
extern void WUDiMoveBottomSmpDevInfoPtr_8006B98C(void *arg0);

#pragma use_lmw_stmw reset
extern char rfcMxSmStateWaitSabmeLogStr[];
extern u16 gWudQueuedSize[];
extern u32 wudDevAddrTable[]; /* the SDK's _dev_handle_to_bda[WUD_MAX_DEV_ENTRY] */

extern u16 gWudQueuedTxSize[];

extern void debugPrint(const char *fmt, ...);


#pragma push
#pragma use_lmw_stmw off
extern void gki_init_free_queue(UINT8 id, UINT16 size, UINT16 total, void *p_mem);

#pragma pop
extern void gki_init_free_queue(UINT8, UINT16, UINT16, void *);

extern void *GKI_getbuf(UINT16 size);


extern void *GKI_getpoolbuf(UINT8 pool_id);


/* GKI_exception() message strings, as offsets into the GKI strings block that
   starts at gkiErrStrBufSizeZero ("getbuf: Size is zero").  See gki_buffer.c. */
#define GKI_STR_FREE_BUF_CORRUPTED  0x30  /* "Free - Buf Corrupted" */
#define GKI_STR_FREEING_LINKED_BUF  0x48  /* "Freeing Linked Buf" */
#define GKI_STR_BAD_BUF_QID         0x5C  /* "Bad Buf QId" */
#define GKI_STR_SEND_BAD_DEST       0x68  /* "Sending to unknown dest" */
#define GKI_STR_SEND_BUF_CORRUPTED  0x80  /* "Send - Buffer corrupted" */
#define GKI_STR_SEND_BUF_LINKED     0x98  /* "Send - buffer linked" */

extern void GKI_freebuf(void *p_buf);


extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);


extern void *GKI_dequeue(BUFFER_Q *p_q);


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
extern char gkiDeletingBadPoolStr[];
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

extern void initTimerListQueue(void *p_queue);


extern void GKI_shutdown(void);


extern u8 gkiTaskIdStub(void);


#pragma dont_inline on
extern void GKI_enableRVL(void);


extern void GKIDisable(void);


extern void gkiExceptionHandler(void);


extern s32 wudAppMemAlloc();
extern s32 gkiOsMalloc(void);


extern void appMemFree(s32);
extern void gkiPoolFree(void);


__declspec(section ".sdata") extern u8 gHcisuTypeLengths[];
__declspec(section ".sdata") extern u8 gHcisuTypeMarkers[];
#pragma push
#pragma use_lmw_stmw off

#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern void uusb_CloseDeviceCB(s8 status);


extern char sHexByteSpace[];
extern char sNewlineStr[];

extern s32 IUSB_ReadBlkMsgAsync(s32, u32, u32, void *, void (*)(void), void *);
#pragma push
#pragma use_lmw_stmw off
extern void uusb_issue_bulk_read(void);


#pragma push
#pragma use_lmw_stmw off
extern void uusb_issue_intr_read(void);


#pragma pop

#pragma pop

#pragma pop
extern s32 IUSB_OpenDeviceIds(const char *, u16, u16, s32 *);
extern char hcisuErrIusbOpenStr[];
extern char hcisuNoSuitableBtStr[];
extern char sIusbOh0[4];
extern char sIusbOh1[4];
extern s32 sUusbDeviceId;
extern u32 sUusbHostId;
extern u32 sUusbMultiHostEnable;
extern s32 uusb_get_devId(u32 vendorId, u32 productId);


extern void UUSB_Register(tUUSB *uusb);



extern void UUSB_Open(tUUSB *uusb, void *callback);


extern u16 UUSB_Write(s32 arg0, u8 *arg1, u16 arg2, BT_HDR *arg3);


extern void UUSB_Close(void *unused);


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
extern void uusbClose(void);


extern void hcisuClose(void);
extern void hcisuSendEvent(u16 *p_buf, u16 event);


extern u32 uusbCloseNoop(void);
extern void hcisuClose(void);


extern void a2dpSendMediaTaskMsg(void *p_msg);


extern void initBteProfiles(void);


extern void bteLogMsg0(u32 trace_set_mask, void *fmt_str);


extern void bteLogMsg1(u32 trace_set_mask, void *fmt_str, u16 param);


extern void bteLogMsg2(u32 traceMask, void *format, u16 param1, u16 param2);


extern void bteLogMsg3(u32 traceMask, void *format);


extern void bteLogMsg6(u32 traceMask, void *format, s32 p1, s32 p2, u16 p3, u16 p4, u8 p5, u16 p6);


extern s32 sUusbOpenPending;
extern char uusbHcisuIfTbl[];
extern u8 lbl_80559048;
extern void initBteLayers();
extern void btuInit();
extern u8 btaDmIsDeviceUp(void);
extern int bteInitStack(void);


typedef int (*ShutdownCallbackFn)(int);

extern void initBteLayers(void);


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
extern void btu_task_msg_handler(void);


extern void btu_start_timer(void *p_tle, UINT16 event, UINT32 timeout);


#pragma pop

extern unsigned char gHcisuH2ChunkCfg[];
extern unsigned char sBtaSys[];
extern void removeTimerFromBtuQueue(void *p_tle);


extern void (*lbl_803C0AD8_callback)(void);
extern void bdAddrCopy(void *dst_addr, const void *src_addr);


typedef void (*tConnOpenCb)(u8, u8, u16);

extern void bta_sys_init(void);


extern void btaPostTaskMsg(void *msg);


extern void btaSysStopTimer(s32 p_tle);


extern void btaStartTimer(s32 p_tle, u16 type, s32 timeout);


extern char btaDmPinCbackFailStr[];
extern int strncpy(char *, const char *, unsigned int);
extern u32 btaServiceIdBtmSrvIdLkupTbl[];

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

extern void bta_dm_rssi_cback(unsigned char *);
extern void bta_dm_link_quality_cback(unsigned char *);
extern void bta_dm_signal_strength_timer_cback(void *timerEnt);


extern u8 timerStoppedStr[];
extern u8 getBtmAclDiscReason(void);
extern void bta_dm_discover_next_device(void);
extern void signalBtaDmDisableEvent(void);
#pragma opt_propagation off

#pragma opt_propagation reset
extern void bdAddrCopy(void *, const void *);
extern void *GKI_getbuf(unsigned short);
extern void signalBtaDmDisableEvent(void);


extern void bta_dm_rssi_cback(unsigned char *p_data);


extern void bta_dm_link_quality_cback(unsigned char *p_result);


extern u8 lbl_803C0B68[];
extern u8 btaDmL2capServerCompressCbackLogStr[];

extern void bta_dm_compress_cback(s32 event, u8 service, u8 id, s32 addr);


extern u8 *lbl_80559010;

extern s32 BTA_EnableBluetooth(void *p_cback);


u8 btmIsDeviceUp(void);
extern u8 btaDmIsDeviceUp(void);


extern void BTA_DmSetVisibility(u8 disc_mode, u8 conn_mode);


extern void BTA_DmSearch(u8 *services, u32 duration, u32 mode);


extern void btaDmSearchCancel(void);


extern u8 BTA_DmAddDevice(u8 *bd_addr, u8 *link_key, u32 trusted_mask, u8 is_trusted);


extern u8 wudDeleteSecDevice(u8 *bd_addr);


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

extern u8 *pBtaPmCfg;
extern u8 *lbl_8055901C;
extern u8 lbl_802EE8F0[];
extern u8 btaDmActNoMoreConnectedServiceCbsLogStr[];
extern u8 btaDmBondedDevList[];
extern tBTM_STATUS btmGetVersionInfo(u16 *);
extern void bta_dm_pm_set_mode(u8 *, u8);
typedef struct { u8 f0, f1, f2; } PmCfgEntry;
#pragma scheduling 750
extern void bta_dm_pm_cback(u8 status, u8 id, u8 app_id, u8 *peer_addr);

extern tBTM_PM_PWR_MD *sBtaDmPmTargetModes;
extern u8 btaDmActNoMorePmTimersLogStr[];
extern void bta_dm_pm_timer_cback(void *);
extern void bta_dm_pm_set_mode(u8 *peer_addr, u8 timed_out);


extern void bta_dm_pm_btm_cback(void *bd_addr, s8 status, s16 value, s8 hci_status);


extern void bta_dm_pm_timer_cback(void *expiredTimer);


extern u8 HID_HostRegister(void *);
extern void bta_hh_cback(u8, u8, u32, BT_HDR *);
extern void bta_hh_api_enable(void *enableRequest);


extern void bta_hh_api_disable(void);


#pragma scheduling 750
extern void bta_hh_disc_cmpl(void);

extern u8 bta_hh_tod_spt(void *, u8);

extern char btaHhStartSdpSkipKnownDevicesStr[];
extern char btaHhStartSdpGetRecordFailStr[];
extern s32 HID_HostGetSDPRecord(void *, void *, u32, void *);
extern void bta_hh_start_sdp(void *arg0, void *arg1);


extern void btaHhCoOpen();

extern char btaHhOpenActDeviceConnectedStr[];
extern void bta_hh_start_sdp(void *, void *);

extern void btaHhCoClose();

#pragma push
#pragma processor 750
extern void bta_hh_get_acl_q_info(void);

#pragma pop

extern void bta_hh_cback(u8 arg0, u8 arg1, u32 arg2, BT_HDR *arg3);


extern char noResourceHidHostConnStr[];
extern void BTA_HhOpen(const u8 *dev_bda, s8 proto_mode, s8 sec_mask);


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

extern void BTA_HhAddDev(const u8 *bda, tBTA_HH_ATTR_MASK attr_mask, u8 sub_class,
                  u8 app_id, const void *dscp_info);


extern void BTA_HhRemoveDev(u8 dev_handle);


extern void bta_hh_sm_execute(tBTA_HH_DEV_CB *p_cb, UINT16 event, void *p_data);


extern void bta_hh_api_enable(void *);
extern void bta_hh_api_disable(void);
extern void bta_hh_disc_cmpl(void);
extern void bta_hh_get_acl_q_info(void);
extern UINT8 bta_hh_find_cb(BD_ADDR);

extern char btmWrongDevHandleStr[];
extern void *jumptable_803159A0[];
extern char *bta_hh_evt_code(u32 event);


#pragma push
#pragma cplusplus on
extern "C" u8 bta_hh_find_cb(u8 *bd_addr);

#pragma pop
extern void bta_hh_clean_up_kdev(void *dev_cb);


extern u8 btmControlBlock[];
extern u8 btmSecPinCodeReqTimeoutStr[];
extern u8 *pBtaHhCfg;
extern u8 sBtaTraceLevel;
extern u8 btaHhCb[];
extern u8 hidSubclassStr[];
extern void *GKI_getbuf(u16);
extern void bta_hh_free_buf(void *);
extern void bta_hh_add_device_to_list(void *devCb, s8 handle, s16 attrMask, void *desc, s32 subClass, s32 appId);


extern BOOLEAN bta_hh_tod_spt(void *p_dev_cb, UINT8 sub_class);


extern void bta_hh_trace_dev_db(void);


extern u8 *pBtaHhCfg;
extern u8 hidSubclassStr[];
extern void bta_hh_free_buf(void *);
extern void btmSetInitDefaults(void);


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
extern void btm_acl_removed(u8 *bdAddr);

#pragma pop
extern BOOLEAN l2c_link_hci_disc_comp(UINT16, UINT8);

#pragma push
#pragma optimization_level 3
#pragma dont_inline off

#pragma pop

extern void *btmGetLocalFeatures(void);
#pragma push
#pragma dont_inline off

#pragma pop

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

extern u8 getBtmAclDiscReason(void);


#pragma optimization_level 3

#pragma optimization_level 4

extern char btmDelayVariationLogStr[];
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
extern void btm_chg_all_acl_pkt_types(BOOLEAN start);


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
extern tBTM_SEC_DEV_REC *btm_sec_alloc_dev(BD_ADDR bd_addr);


extern tBTM_SEC_DEV_REC *btm_find_dev_by_handle(UINT16 handle);


extern tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr);


extern tBTM_SEC_DEV_REC *btm_find_oldest_dev(void);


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

void btm_discovery_db_reset(void);

extern void BTM_SendHciReset(void (*p_cb)(void));


extern u8 btmIsDeviceUp(void);


extern void l2cu_device_reset(void);

void setL2cNumAclBuffers(s16);
s32 btsnd_hcic_inq_cancel_8008576C(void);
s32 btsnd_hcic_inq_cancel_80085850(void);
#pragma scheduling on

extern char btmSetAfhChannelsLogStr[];
extern void btmSecDevReset(void);

extern tBTM_STATUS btmGetVersionInfo(u16 *outVersion);


extern void *btmGetLocalDeviceClass(void);


extern void *btmGetLocalFeatures(void);


/* btm_cb.dev_status_cb: the WUD device-status callback slot (+0x568). */
#define vsb_p_dev_status_cb(b) (*(s32 *)((b) + 0x568))

extern char btmVendorEventStr[];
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

extern tBTM_STATUS BTM_ReadStoredLinkKey(BD_ADDR bdAddr, tBTM_CMPL_CB *completionCb);


extern char btmWriteStoredLinkKeyStr[];
extern tBTM_STATUS BTM_WriteStoredLinkKey(UINT8 num_keys, BD_ADDR *bd_addr, LINK_KEY *link_key, tBTM_CMPL_CB *p_cb);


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

extern void btm_discovery_db_reset(void);


extern void btsndHcicWriteInquiryScanActivity(u8 *, u16, u16);
extern void *btmGetLocalDeviceClass(void);
extern void btsnd_hcic_write_cur_iac_lap(u8 *, u8, u8 *);

extern void btsndHcicWritePageScanType(void *, u8);

extern void btsndHcicWriteInquiryMode(void *, UINT8);
extern u8 btmIsDeviceUp(void);

extern u8 btmSetConnectabilityLogStr[];
extern void btsndHcicWriteScanEnable(u8 *, u8);
extern void btsndHcicWritePageScanActivity(u8 *, u16, u16);

extern u8 btmCancelInquiryStr[];

#pragma push
#pragma use_lmw_stmw off

#pragma pop

extern tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bda);


extern void btmInitHook(void);


extern tBTM_STATUS btm_set_inq_event_filter(UINT8 filter_cond_type, UINT8 *p_filt_cond);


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

#pragma push
#pragma use_lmw_stmw off
extern tBTM_STATUS btm_initiate_rem_name(BD_ADDR remote_bda, tBTM_INQ_INFO *p_cur, UINT8 origin, UINT32 timeout, tBTM_CMPL_CB *p_cb);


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

extern tBTM_STATUS btm_pm_snd_md_req(UINT8 pm_id, int link_ind, tBTM_PM_PWR_MD *p_mode);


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
extern void btm_sco_init_defaults(void);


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

extern char btmLinkScoBwStr[];
extern char btmScoChkPendUnparkStr[];
extern void btm_chg_all_acl_pkt_types(BOOLEAN);
extern void btm_sco_chk_pend_unpark(UINT8 hci_status, UINT16 hci_handle, UINT8 mode);


extern void btm_remove_sco_links(BD_ADDR bd_addr);


extern u8 sdpIgnoredL2capDataStr[];
extern void btm_sco_acl_removed(BD_ADDR addr);


extern void setBtaTraceLevel(u8 level);


extern void ptim_timer_init(void *p_cb, s32 period, u8 timer_id);


/* GKI tick conversion, as in revolution/BTE/include/gki_target.h (a header this
   file does not include): the stack runs at 100 ticks per second, so a tick is
   10 ms and a protocol timer period in ms converts by dividing by 10. */
#define TICKS_PER_SEC      100
#define GKI_MS_TO_TICKS(x) ((x) / (1000 / TICKS_PER_SEC))

extern void stopProtocolTimer(void *p_queue, s32 p_tle, void *p_sys_cb);


extern void bta_hh_free_buf(void *arg0);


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

#define bta_service_id_to_btm_srv_id_lkup_tbl   btaServiceIdBtmSrvIdLkupTbl
#define BTM_ReadTrustedMask                     btmSecReadTrustedMask  /* -> device record + 0x10 */

extern void bta_dm_inq_results_cb(u8 *);
extern void btaDmInquiryCmpltCback(void *);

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
#define bta_service_id_to_uuid_lkup_tbl         btaServiceIdUuidLkupTbl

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

extern void btaDmSearchTimerCback(void);
void bta_dm_discover_next_device(void);

extern void btaDmSearchTimerCback(void);


extern u8 sBtaDmSearch[];
extern void *GKI_getbuf(u16);

extern u16 lbl_80560D10;
extern u16 lbl_80560D12;
extern u16 btaServiceIdUuidLkupTbl[];
extern void postSdpResultToDmTask(s16);
extern void bta_dm_find_services(u8 *bd_addr);


extern void bta_dm_discover_next_device(void);


extern void postSdpResultToDmTask(s16 arg0);


extern void bta_dm_inq_results_cb(u8 *p_inq);


extern void btaDmInquiryCmpltCback(void *arg0);


extern void btaDmRmtNameNotifyCback(u8 *bdAddr, u8 *devClass, u8 *bdName);


extern void bta_dm_disc_remname_cback(u8 *p_remote_name);


extern u8 btmEscoProcConnChgStr[];

extern unsigned char btmControlBlock[];
extern int memcmp(const void *, const void *, unsigned long);

extern char btmSetPinTypeLogStr[];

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
extern u8 secMgrAuthUnauthStr[];
extern u8 secMgrAuthStatusStr[];

 extern u8 secMgrMxSvcNotFoundStr[];

/* Set the BTM security mode and clear the pairing device address to "none" (all 0xFF). */
/* Set the BTM security mode and clear the pairing device address to none (all 0xFF). */ void btmInitSecurityMode(s8 securityMode) {
    btm_cb_security_mode = securityMode;
    memset(btm_cb_pairing_bda, 0xFF, 6);
}

/* In link-security mode, tell the controller to enable authentication and encryption (the 800854B0 helper is Write_Encrypt_Mode). */
void btmSecDevReset(void) {
    if (btm_cb_security_mode == BTM_SEC_MODE_LINK) {
        btsnd_hcic_write_auth_enable(1);
        btsnd_hcic_write_pin_type_800854B0(1);
    }
}

/* Abort a pending security access request for a device, notifying the callback and clearing its security state. */
void btm_sec_abort_access_req(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    void (*p_callback)(BD_ADDR, void *, void *);
    u8 sec_state;
    u32 *p_sm_cb;

    p_dev_rec = btm_find_dev(bd_addr);
    if (p_dev_rec != 0) {
        p_callback = *(void (**)(BD_ADDR, void *, void *))((u8 *)btmControlBlock + 0x1920);
        if (p_callback != 0) {
            p_callback(bd_addr, (u8 *)p_dev_rec + 0x22, (u8 *)p_dev_rec + 0x35);
        }
        sec_state = *((u8 *)p_dev_rec + 0x7f);
        if (sec_state == 4 || sec_state == 1) {
            *((u8 *)p_dev_rec + 0x7f) = 0;
            if (*((u8 *)p_dev_rec + 0x80) != 0) {
                p_sm_cb = *(u32 **)p_dev_rec;
                if (p_sm_cb != 0 && *p_sm_cb == 3) {
                    p_sm_cb[1] = 0;
                }
            }
            *(u32 *)((u8 *)p_dev_rec + 4) = 0;
        }
    }
}

extern char secMgrRmtNameCompleteStr[];
/* Called when the remote name request for a device ends, with p_bd_name and
 * status from the HCI Remote_Name_Request_Complete event (a failed request
 * carries no address).  The name goes into the device record, everyone waiting
 * for a name is told, then whatever security work was parked behind the name
 * (the owed link key notification, a bonding link that can drop now, or the
 * security procedure the upper layer asked for) is carried on.
 *
 * btm_cb (btmControlBlock) is read at its byte offsets here: taking it through
 * tBTM_CB_SEC_VIEW makes the compiler keep its base in a callee-saved register.
 */
void btm_sec_rmt_name_request_complete(UINT8 *p_bd_addr, UINT8 *p_bd_name, UINT8 status)
{
    tBTM_SEC_DEV_REC_FULL_VIEW *p_dev_rec;
    int i;
    int j;
    UINT8 *p;
    UINT8 state;
    UINT8 result;
    tBTM_RMT_NAME_CALLBACK *name_cb;
    tBTM_LINK_KEY_NOTIFY_CB *security_cb;
    tBTM_SEC_CBACK *complete_cb;

    if (p_bd_addr) {
        p_dev_rec = (tBTM_SEC_DEV_REC_FULL_VIEW *)btm_find_dev(p_bd_addr);
    } else {
        /* No address with a failed request: only one name is asked for at a
           time, so find the record that is still waiting for its name. */
        p_dev_rec = (tBTM_SEC_DEV_REC_FULL_VIEW *)(btmControlBlock + 0x1F30); /* btm_cb.sec_dev_rec */
        for (i = 0; i < 0x10; i++, p_dev_rec++) { /* BTM_SEC_MAX_DEVICE_RECORDS here */
            if (!(p_dev_rec->sec_flags & BTM_SEC_IN_USE))
                continue;
            if (p_dev_rec->sec_state == BTM_SEC_STATE_GETTING_NAME)
                break;
        }
        if (i == 0x10)
            p_dev_rec = NULL;
    }

    if (btmControlBlock[0x27C0] >= BT_TRACE_LEVEL_EVENT) /* "Security Manager: rmt_name_complete status:%d State:%d" */
        bteLogMsg2(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, secMgrRmtNameCompleteStr, status,
                    p_dev_rec ? p_dev_rec->sec_state : 0);

    if (!p_dev_rec)
        return;

    if (status == HCI_SUCCESS) {
        memcpy(p_dev_rec->sec_bd_name, p_bd_name, 0x40);
        p_dev_rec->sec_flags |= BTM_SEC_NAME_KNOWN;
        /* Tell every client waiting for this name. */
        p = (UINT8 *)btmControlBlock;
        for (j = 0; j < BTM_SEC_MAX_RMT_NAME_CALLBACKS; j++, p += 4) {
            name_cb = *(tBTM_RMT_NAME_CALLBACK **)(p + 0x192C); /* btm_cb.p_rmt_name_callback[j] */
            if (name_cb)
                name_cb(p_bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
        }
    }

    if (p_dev_rec->link_key_not_sent) {
        /* A bonding link whose connection has not come up yet still owes it. */
        if ((p_dev_rec->sec_req & BTM_SEC_BOND) && !p_dev_rec->conn_up)
            return;
        p_dev_rec->link_key_not_sent = 0;
        security_cb = *(tBTM_LINK_KEY_NOTIFY_CB **)(btmControlBlock + 0x1914); /* btm_cb.api.p_link_key_callback */
        if (security_cb)
            security_cb(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                        p_dev_rec->link_key, p_dev_rec->link_key_type);
        p = (UINT8 *)btmControlBlock;
        for (j = 0; j < BTM_SEC_MAX_LINK_KEY_NOTIFY_CALLBACKS; j++, p += 4) {
            security_cb = *(tBTM_LINK_KEY_NOTIFY_CB **)(p + 0x1924); /* btm_cb.p_link_key_notify_callback[j] */
            if (security_cb)
                security_cb(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                            p_dev_rec->link_key, p_dev_rec->link_key_type);
        }
    }

    /* A link brought up only for bonding is done with once the name is known. */
    state = p_dev_rec->sec_req;
    if ((state & BTM_SEC_BOND) && (p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED)) {
        p_dev_rec->sec_req = state & ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
        btsnd_hcic_disconnect(p_dev_rec->hci_handle, HCI_ERR_PEER_USER);
        return;
    }

    if (p_dev_rec->sec_state == BTM_SEC_STATE_GETTING_NAME) {
        p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;
        if (status != HCI_SUCCESS) {
            /* No name: end the security request that was waiting for it. */
            if (p_dev_rec->p_callback) {
                p_dev_rec->p_callback(p_dev_rec->bd_addr, p_dev_rec->p_ref_data,
                                      BTM_ERR_PROCESSING);
                p_dev_rec->p_callback = NULL;
            }
            return;
        }

        result = btm_sec_execute_procedure(p_dev_rec);
        if (result != BTM_CMD_STARTED) { /* not still working on it: report */
            if (p_dev_rec->p_callback) {
                complete_cb = p_dev_rec->p_callback;
                complete_cb(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, result);
                p_dev_rec->p_callback = NULL;
            }
        }
    }
}

/*
 * btm_sec_auth_complete - the link manager finished authenticating the
 * connection whose HCI handle is `handle`; status is the HCI error code
 * (HCI_SUCCESS when the link is authenticated).  It puts back the
 * authentication-enable and the PIN type that pairing raised
 * (btm_restore_mode), drops a link that was only opened to bond, tells the
 * app's authentication callback how it went and then runs the security
 * procedure the service asked for - reporting that to whoever asked for
 * security, unless the controller is still working on it.
 *
 * btm_cb (btmControlBlock) is read at its byte offsets here (the btm_cb_*
 * macros): taking it through tBTM_CB_SEC_VIEW makes the compiler keep its
 * base address in a callee-saved register instead of reloading it.
 */
void btm_sec_auth_complete(register UINT16 handle, register UINT8 status) {
    extern char btmSecAuthCompleteStr[]; /* "Security Manager: auth_complete status:%d State:%d" */
    extern char btmRestoreModeAuthenEnableStr[]; /* "btm_restore_mode: Authen Enable -> %d" */
    extern BOOL btsnd_hcic_write_pin_type_8008543C(u32); /* = btsnd_hcic_write_auth_enable */
    extern u8 btm_sec_execute_procedure(void *);
    register tBTM_SEC_DEV_REC_FULL_VIEW *dev =
        (tBTM_SEC_DEV_REC_FULL_VIEW *)btm_find_dev_by_handle(handle);
    register tBTM_SEC_DEV_REC_FULL_VIEW *disc_rec;
    tBTM_AUTH_COMPLETE_CB *auth_cb;   /* btm_cb.p_auth_complete_callback */
    register tBTM_SEC_SERV_REC *service;
    register UINT8 old_state;
    register UINT8 reason;
    register UINT8 sec_req;
    UINT32 authen_enable;

    if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT) {
        bteLogMsg2(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, btmSecAuthCompleteStr, status,
                    dev ? dev->sec_state : 0);
    }

    /* btm_restore_mode(): put back what raising the security level for
       pairing changed in the controller. */
    if (btm_cb_mode_changed != 0) {
        btm_cb_mode_changed = 0;
        if (btm_cb_trace_level >= BTM_TRACE_LEVEL_DEBUG) {
            authen_enable = (btm_cb_security_mode == BTM_SEC_MODE_LINK);
            ((void (*)(u32, void *, u32))bteLogMsg1)(TRACE_LAYER_BTM | TRACE_TYPE_DEBUG,
                                                      btmRestoreModeAuthenEnableStr, authen_enable);
        }
        btsnd_hcic_write_pin_type_8008543C(
            (u8)(btm_cb_security_mode == BTM_SEC_MODE_LINK));
    }

    if (btm_cb_pin_type_changed != 0) {
        btm_cb_pin_type_changed = 0;
        btsnd_hcic_write_pin_type(btm_cb_cfg_pin_type);
    }

    /* A link opened just for bonding is done with once it is authenticated:
       clear what bonding asked for and drop it (btm_sec_disconnect). */
    if (dev != 0) {
        sec_req = dev->sec_req;
        if ((sec_req & BTM_SEC_BOND) != 0 && btm_cb_bonding == 0) {
            dev->sec_req = sec_req & ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
            reason = btm_cb_disc_reason;
            if (reason != 0) {
                disc_rec = (tBTM_SEC_DEV_REC_FULL_VIEW *)btm_find_dev_by_handle(handle);
                if (disc_rec != 0) {
                    if ((disc_rec->sec_req & BTM_SEC_BOND) != 0) {
                        btm_cb_disc_reason = reason; /* still bonding: drop it later */
                    } else {
                        old_state = disc_rec->sec_state;
                        if (old_state != BTM_SEC_STATE_DISCONNECTING_HERE) {
                            disc_rec->sec_state = BTM_SEC_STATE_DISCONNECTING_HERE;
                            if (!btsnd_hcic_disconnect(handle, reason))
                                disc_rec->sec_state = old_state;
                        }
                    }
                }
            }
        }
    }

    if (dev != 0) {
        if (dev->sec_state != BTM_SEC_STATE_AUTHENTICATING) {
            /* Not the authentication we were waiting for: only a failure is
               worth telling the app about. */
            auth_cb = *(tBTM_AUTH_COMPLETE_CB **)(btmControlBlock + 0x191C);
            if (auth_cb != 0 && status != HCI_SUCCESS)
                auth_cb(dev->bd_addr, dev->dev_class, dev->sec_bd_name, status);
        } else {
            /* The peer encrypted the link before authenticating it, which the
               spec allows: what we wanted is there anyway. */
            if (status == HCI_ERR_COMMAND_DISALLOWED &&
                (dev->sec_flags & (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED)) ==
                    (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED))
                status = HCI_SUCCESS;
            auth_cb = *(tBTM_AUTH_COMPLETE_CB **)(btmControlBlock + 0x191C);
            if (auth_cb != 0)
                auth_cb(dev->bd_addr, dev->dev_class, dev->sec_bd_name, status);
            handle = 0;
            dev->sec_state = (u8)handle; /* BTM_SEC_STATE_IDLE */
            sec_req = dev->sec_req;
            if ((sec_req & BTM_SEC_BOND) != 0) {
                dev->sec_req = sec_req & ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
                btsnd_hcic_disconnect(dev->hci_handle, HCI_ERR_PEER_USER);
            } else if (status != HCI_SUCCESS) {
                if (dev->p_callback != 0) {
                    if (dev->is_originator != 0) {
                        /* An RFCOMM service we called: its channel is free again. */
                        service = dev->p_cur_service;
                        if (service != 0 && service->mx_proto_id == 3)
                            service->orig_mx_chan_id = handle;
                    }
                    ((void (*)(void *, void *, UINT8))dev->p_callback)(
                        dev->bd_addr, dev->p_ref_data, BTM_ERR_PROCESSING);
                    dev->p_callback = 0;
                }
                btsnd_hcic_disconnect(dev->hci_handle, HCI_ERR_AUTH_FAILURE);
            } else {
                dev->sec_flags |= BTM_SEC_AUTHENTICATED;
                status = btm_sec_execute_procedure(dev);
                if (status != BTM_CMD_STARTED && dev->p_callback != 0) {
                    if (dev->is_originator != 0) {
                        service = dev->p_cur_service;
                        if (service != 0 && service->mx_proto_id == 3)
                            service->orig_mx_chan_id = handle;
                    }
                    ((void (*)(void *, void *, UINT8))dev->p_callback)(
                        dev->bd_addr, dev->p_ref_data, status);
                    dev->p_callback = 0;
                }
            }
        }
    }
}

/* Handles master-key completion by logging and notifying the registered callback. */
void btm_sec_mkey_comp_event(u16 handle, u8 status, u8 event) {
    extern char secMgrMkeyCompStr[];
    extern u8 lbl_80560D40;
    extern u8 lbl_80560D41;
    extern u8 lbl_80560D42;
    extern u8 lbl_80560D43;
    extern u8 lbl_80560D44;
    extern u8 lbl_80560D45;
    u8 fallback_bd_addr[6];
    tBTM_SEC_DEV_REC *device;
    void (*callback)(u8 *, u8, u8);

    device = btm_find_dev_by_handle(handle);
    fallback_bd_addr[0] = lbl_80560D40;
    fallback_bd_addr[1] = lbl_80560D41;
    fallback_bd_addr[2] = lbl_80560D42;
    fallback_bd_addr[3] = lbl_80560D43;
    fallback_bd_addr[4] = lbl_80560D44;
    fallback_bd_addr[5] = lbl_80560D45;

    if (btmControlBlock[0x27C0] >= 4) {
        bteLogMsg2(0xD0003, secMgrMkeyCompStr, status,
                    device != 0 ? ((u8 *)device)[0x7F] : 0);
    }

    callback = *(void (**)(u8 *, u8, u8))(btmControlBlock + 0x27B0);
    if (callback != 0) {
        if (device == 0) {
            callback(fallback_bd_addr, status, event);
        } else {
            callback((u8 *)device + 0x1C, status, event);
        }
    }
}

void btm_sec_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable) {
    /* Handle HCI Encryption Change: log, retry on LMP collision (status 0x23), or complete/fail pending security procedure. */
    tBTM_SEC_DEV_REC *p_dev_rec;
    void (*callback)(u8 *, u32, u8);
    u8 result;

    p_dev_rec = btm_find_dev_by_handle(handle);
    if (btmControlBlock[0x27C0] >= 4) {
        bteLogMsg2(0xD0003, btmSecEncryptChangeLogStr, status,
                    p_dev_rec != NULL ? ((u8 *)p_dev_rec)[0x7F] : 0);
    }
    if (p_dev_rec == NULL) {
        return;
    }
    if (status == 0x23) {
        *(void **)(btmControlBlock + 0x1938) = p_dev_rec;
        *(void (**)(void))(btmControlBlock + 0x196C) = btm_sec_collision_timeout;
        btu_start_timer((TIMER_LIST_ENT *)(btmControlBlock + 0x195C), 0x16, 1);
        return;
    }
    if (status != 0) {
        callback = *(void (**)(u8 *, u32, u8))((u8 *)p_dev_rec + 4);
        if (callback != NULL) {
            callback((u8 *)p_dev_rec + 0x1C,
                     *(u32 *)((u8 *)p_dev_rec + 8), 0xA);
            *(void **)((u8 *)p_dev_rec + 4) = NULL;
        }
        return;
    }
    ((u8 *)p_dev_rec)[0x76] |= 6;
    if (((u8 *)p_dev_rec)[0x7F] == 2) {
        ((u8 *)p_dev_rec)[0x7F] = 0;
        result = btm_sec_execute_procedure(p_dev_rec);
        if (result != 1) {
            callback = *(void (**)(u8 *, u32, u8))((u8 *)p_dev_rec + 4);
            if (callback != NULL) {
                callback((u8 *)p_dev_rec + 0x1C,
                         *(u32 *)((u8 *)p_dev_rec + 8), result);
                *(u32 *)((u8 *)p_dev_rec + 4) = 0;
            }
        }
    }
}

/* Return whether the device's security flags mark a role switch as in progress. */
s32 btm_sec_role_switch_in_progress(u16 handle) {
    tBTM_SEC_DEV_REC *dev = btm_find_dev_by_handle(handle);
    if (dev != NULL && ((((u8 *)dev)[0x81] & BTM_SEC_ROLE_SWITCHED) != 0)) {
        return 1;
    }
    return 0;
}

extern UINT8 btm_sec_execute_procedure(void *);
extern UINT8 secMgrBtmSecConnectedStr[];
/*
 * btm_sec_connected - the security manager heard that the ACL link to bda came
 * up or failed (HCI Connection Complete, and a connection the host rejected).
 * It finds or allocates the device record and stamps it, puts back the
 * authentication-enable and PIN type that pairing changed (btm_restore_mode),
 * reports the new link key and "pairing done" when dedicated bonding finished -
 * dropping the bonding-only link again - and otherwise starts the security
 * procedure the service asked for.  status is the HCI error code (HCI_SUCCESS
 * for a link that came up) and enc_mode the encryption mode it came up in.
 *
 * btm_cb (btmControlBlock) is read at its byte offsets here: taking it through the
 * tBTM_CB_SEC_VIEW struct makes the compiler keep its base address in a
 * callee-saved register over the whole function instead of reloading it.
 */
void btm_sec_connected(UINT8 *bda, UINT16 handle, UINT8 status, UINT8 enc_mode) {
    extern char btmRestoreModeAuthenEnableStr[]; /* "btm_restore_mode: Authen Enable -> %d" */
    tBTM_SEC_DEV_REC_FULL_VIEW *p_dev_rec;
    UINT8 rc;
    UINT8 *entry;
    INT32 count;
    UINT32 timestamp;

    p_dev_rec = (tBTM_SEC_DEV_REC_FULL_VIEW *)btm_find_dev(bda);
    if (btmControlBlock[0x27C0] >= BT_TRACE_LEVEL_EVENT) /* "Security Manager: btm_sec_connected handle:%d status:%d enc_mode:%d" */
        ((void (*)(UINT32, void *, UINT16, UINT8, UINT8))bteLogMsg3)(
            TRACE_LAYER_BTM | TRACE_TYPE_EVENT, secMgrBtmSecConnectedStr, handle, status, enc_mode);
    if (p_dev_rec == NULL) {
        /* Unknown device: take a record for it, but a failure of a device we
           never heard of is nothing to report. */
        if (status == HCI_SUCCESS) {
            p_dev_rec = (tBTM_SEC_DEV_REC_FULL_VIEW *)btm_sec_alloc_dev(bda);
            if (p_dev_rec == NULL)
                return;
        } else {
            return;
        }
    } else {
        /* Known device: it becomes the most recently used one. */
        /* btm_cb.dev_rec_count: a stamp ordering the device records */
        timestamp = *(UINT32 *)(btmControlBlock + 0x1974);
        p_dev_rec->timestamp = timestamp;
        *(UINT32 *)(btmControlBlock + 0x1974) = timestamp + 1;
        p_dev_rec->conn_up = 1;
    }

    /* btm_restore_mode(): undo what raising the security level for bonding set. */
    if (p_dev_rec->sec_req & BTM_SEC_BOND) {
        if (btmControlBlock[0x197B] != 0) { /* security_mode_changed */
            btmControlBlock[0x197B] = 0;
            if (btmControlBlock[0x27C0] >= BT_TRACE_LEVEL_DEBUG)
                ((void (*)(UINT32, void *, UINT32))bteLogMsg1)(
                    TRACE_LAYER_BTM | TRACE_TYPE_DEBUG, btmRestoreModeAuthenEnableStr,
                    (btmControlBlock[0x1978] - BTM_SEC_MODE_LINK) == 0); /* security_mode */
            btsnd_hcic_write_pin_type_8008543C(/* = btsnd_hcic_write_auth_enable */
                (UINT8)((btmControlBlock[0x1978] - BTM_SEC_MODE_LINK) == 0));
        }
        if (btmControlBlock[0x197C] != 0) { /* pin_type_changed */
            btmControlBlock[0x197C] = 0;
            btsnd_hcic_write_pin_type(btmControlBlock[0x20]); /* cfg_pin_type */
        }
    }

    if (status != HCI_SUCCESS) {
        /* These failures mean the link key is no longer usable (or pairing was
           refused), so forget it; any other failure only ends this attempt. */
        if ((status == HCI_ERR_AUTH_FAILURE || status == HCI_ERR_KEY_MISSING ||
            status == HCI_ERR_HOST_REJECT_SECURITY ||
            status == HCI_ERR_PAIRING_NOT_ALLOWED || status == HCI_ERR_UNIT_KEY_USED ||
            status == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED ||
            status == HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE ||
            status == HCI_ERR_REPEATED_ATTEMPTS ||
            status == HCI_ERR_LMP_RESPONSE_TIMEOUT) ||
            (p_dev_rec->sec_req & BTM_SEC_BOND)) {
            *(volatile UINT8 *)&p_dev_rec->sec_req &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
            p_dev_rec->sec_flags &= ~BTM_SEC_FLAG_LKEY_KNOWN;
            if (*(UINT32 *)(btmControlBlock + 0x194C) != 0) { /* pin_code_tle_cback: a PIN wanted */
                removeTimerFromBtuQueue(btmControlBlock + 0x193C); /* cancel the pin_code_tle timer */
                status = HCI_ERR_HOST_REJECT_SECURITY;
                *(UINT32 *)(btmControlBlock + 0x194C) = 0;
            }
            if (btmControlBlock[0x27BF] == HCI_ERR_HOST_REJECT_SECURITY) /* acl_disc_reason */
                status = HCI_ERR_HOST_REJECT_SECURITY;
            /* p_auth_complete_callback: tell the app pairing ended */
            if (*(tBTM_AUTH_COMPLETE_CB **)(btmControlBlock + 0x191C) != NULL)
                (*(tBTM_AUTH_COMPLETE_CB **)(btmControlBlock + 0x191C))(
                    p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name, status);
            return;
        }
        if (p_dev_rec->p_callback != NULL) { /* btm_sec_dev_rec_cback_event() */
            if (p_dev_rec->is_originator != 0) {
                /* An RFCOMM service we called: its server channel is free again. */
                tBTM_SEC_SERV_REC *p_serv_rec = p_dev_rec->p_cur_service;
                if (p_serv_rec != NULL && p_serv_rec->mx_proto_id == 3)
                    p_serv_rec->orig_mx_chan_id = 0;
            }
            if (status == HCI_ERR_CONNECTION_TOUT || status == HCI_ERR_UNSPECIFIED ||
                status == HCI_ERR_PAGE_TIMEOUT)
                ((void (*)(void *, void *, UINT8))p_dev_rec->p_callback)(
                    p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_DEVICE_TIMEOUT);
            else
                ((void (*)(void *, void *, UINT8))p_dev_rec->p_callback)(
                    p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_ERR_PROCESSING);
        }
        return;
    }

    /* Dedicated bonding over a link that came up: hand out the new link key,
       say pairing is done and drop the link that was only opened to pair. */
    if ((p_dev_rec->sec_req & BTM_SEC_BOND) && p_dev_rec->link_key_not_sent != 0) {
        p_dev_rec->link_key_not_sent = 0;
        /* p_link_key_callback: the app's new-link-key handler */
        if (*(tBTM_LINK_KEY_NOTIFY_CB **)(btmControlBlock + 0x1914) != NULL)
            (*(tBTM_LINK_KEY_NOTIFY_CB **)(btmControlBlock + 0x1914))(
                p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                p_dev_rec->link_key, p_dev_rec->link_key_type);
        /* p_link_key_notify_callback[]: the extra notifiers registered on top */
        entry = btmControlBlock;
        for (count = 0; count < BTM_SEC_MAX_LINK_KEY_NOTIFY_CALLBACKS; count++, entry += 4) {
            if (*(tBTM_LINK_KEY_NOTIFY_CB **)(entry + 0x1924) != NULL)
                (*(tBTM_LINK_KEY_NOTIFY_CB **)(entry + 0x1924))(
                    p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                    p_dev_rec->link_key, p_dev_rec->link_key_type);
        }
        if (*(tBTM_AUTH_COMPLETE_CB **)(btmControlBlock + 0x191C) != NULL)
            (*(tBTM_AUTH_COMPLETE_CB **)(btmControlBlock + 0x191C))(
                p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                HCI_SUCCESS);
        rc = p_dev_rec->sec_req;
        p_dev_rec->sec_req &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
        btsnd_hcic_disconnect(handle, HCI_ERR_PEER_USER);
        return;
    }

    p_dev_rec->hci_handle = handle;
    p_dev_rec->sec_flags &= ~(BTM_SEC_FLAG_AUTHORIZED | BTM_SEC_FLAG_ENCRYPTED |
                              BTM_SEC_FLAG_AUTHENTICATED);
    if (enc_mode != HCI_ENCRYPT_MODE_DISABLED)
        p_dev_rec->sec_flags |= (BTM_SEC_FLAG_AUTHENTICATED | BTM_SEC_FLAG_ENCRYPTED);
    if (btmControlBlock[0x1978] == BTM_SEC_MODE_LINK) /* security_mode */
        p_dev_rec->sec_flags |= BTM_SEC_FLAG_AUTHENTICATED;
    p_dev_rec->link_key_changed = 0;

    /* Only run security for a device we still have to learn about, or one we
       called ourselves: an authorized service may have been registered while
       the link was down. */
    if ((p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) != 0 && p_dev_rec->is_originator == 0)
        return;
    rc = btm_sec_execute_procedure(p_dev_rec);
    if (rc == BTM_CMD_STARTED)
        return;
    if (p_dev_rec->p_callback != NULL) { /* btm_sec_dev_rec_cback_event(p_dev_rec, rc) */
        if (p_dev_rec->is_originator != 0) {
            tBTM_SEC_SERV_REC *p_serv_rec = p_dev_rec->p_cur_service;
            if (p_serv_rec != NULL && p_serv_rec->mx_proto_id == 3)
                p_serv_rec->orig_mx_chan_id = 0;
        }
        ((void (*)(void *, void *, UINT8))p_dev_rec->p_callback)(
            p_dev_rec->bd_addr, p_dev_rec->p_ref_data, rc);
        p_dev_rec->p_callback = NULL;
    }
}

tBTM_STATUS btm_sec_disconnect(UINT16 handle, UINT8 reason) {
    // Requests HCI disconnect for a security device record, storing reason when disconnect is deferred and restoring state on failure.
    tBTM_SEC_DEV_REC *p_dev_rec;
    UINT8 old_state;

    p_dev_rec = btm_find_dev_by_handle(handle);
    if (p_dev_rec == NULL) {
        return (tBTM_STATUS)5;
    }
    if (*((UINT8 *)p_dev_rec + 0x81) & 0x40) {
        btmControlBlock[0x197E] = reason;
        return (tBTM_STATUS)0;
    }
    old_state = *((UINT8 *)p_dev_rec + 0x7F);
    if (old_state == 5) {
        return (tBTM_STATUS)1;
    }
    *((UINT8 *)p_dev_rec + 0x7F) = 5;
    if (btsnd_hcic_disconnect(handle, reason)) {
        return (tBTM_STATUS)1;
    }
    *((UINT8 *)p_dev_rec + 0x7F) = old_state;
    return (tBTM_STATUS)3;
}

/* Handles security-manager cleanup on HCI disconnect: notifies the auth-complete callback (btmControlBlock+0x191C) for the device (found by handle) on disconnect/pair-timeout, cancels a pending PIN-code timer for that BD_ADDR, and resets the device record's connection/security state. */
void btm_sec_disconnected(UINT16 handle, UINT8 reason) {
    register UINT8 disconnectReason = reason;
    tBTM_SEC_DEV_REC_DISCONNECT_VIEW *deviceRec =
        (tBTM_SEC_DEV_REC_DISCONNECT_VIEW *)btm_find_dev_by_handle(handle);
    if (deviceRec == NULL)
        return;
    if ((deviceRec->sm4 & 0x40) &&
        *(void **)(btmControlBlock + 0x191C) != NULL) {
        if (disconnectReason == 0x17) {
            ((void (*)(u8 *, u8 *, u8 *, u32))*(void **)(btmControlBlock + 0x191C))
                (deviceRec->bd_addr, deviceRec->dev_class, deviceRec->sec_bd_name, 0x17);
        } else {
            ((void (*)(u8 *, u8 *, u8 *, u32))*(void **)(btmControlBlock + 0x191C))
                (deviceRec->bd_addr, deviceRec->dev_class, deviceRec->sec_bd_name, 5);
        }
    }
    if (*(u32 *)(btmControlBlock + 0x194C) != 0 &&
        memcmp(btmControlBlock + 0x1954, deviceRec->bd_addr, 6) == 0) {
        removeTimerFromBtuQueue(btmControlBlock + 0x193C);
        *(u32 *)(btmControlBlock + 0x194C) = 0;
        memset(btmControlBlock + 0x1954, 0xFF, 6);
        if (*(void **)(btmControlBlock + 0x191C) != NULL)
            ((void (*)(u8 *, u8 *, u8 *, u32))*(void **)(btmControlBlock + 0x191C))
                (deviceRec->bd_addr, deviceRec->dev_class, deviceRec->sec_bd_name, 0xE);
    }
    deviceRec->hci_handle = 0xFFFF;
    deviceRec->sec_state = 0;
    deviceRec->sec_flags &= 0xF8;
    deviceRec->sm4 &= 0x80;
    deviceRec->unk_0x04 = 0;
}

/* Match note: initialize the callback table at its base, then walk two entries by four bytes.
 * Notifies BTM callbacks of a new/updated link key for a device, allocating/storing device state as needed. */
void btm_sec_link_key_notification(u8 *bd_addr, u8 *link_key, u8 key_type) {
    extern u8 lbl_80316F58[];
    extern u8 lbl_80316F9C[];
    u8 *dev = (u8 *)btm_find_dev(bd_addr);
    u32 (*auth_cb)(void *, void *, void *, void *, u8);
    u32 (*key_cb)(void *, void *, void *, void *, u8);
    u8 *callbackTable;
    s32 i;

    if (dev == NULL) {
        dev = (u8 *)btm_sec_alloc_dev(bd_addr);
        if (dev == NULL)
            return;
    }
    if (btmControlBlock[0x27C0] >= 4)
        bteLogMsg6(0xD0003, lbl_80316F58, bd_addr[0], bd_addr[1], bd_addr[2], bd_addr[3], bd_addr[4], bd_addr[5]);
    if (btmControlBlock[0x27C0] >= 4)
        bteLogMsg1(0xD0003, lbl_80316F9C, key_type);
    if (btmControlBlock[0x636] < 1)
        dev[0x83] = 0xFF;
    else
        dev[0x83] = key_type;
    dev[0x76] |= 0x10;
    memcpy(dev + 0x25, link_key, 0x10);
    if ((dev[0x76] & 8) == 0 || ((dev[0x81] & 0x40) != 0 && dev[0x85] == 0)) {
        dev[0x82] = 1;
        return;
    }
    auth_cb = *(u32 (**)(void *, void *, void *, void *, u8))(btmControlBlock + 0x1914);
    if (auth_cb != NULL)
        auth_cb(bd_addr, dev + 0x22, dev + 0x35, link_key, dev[0x83]);
    callbackTable = btmControlBlock;
    i = 0;
    do {
        key_cb = *(u32 (**)(void *, void *, void *, void *, u8))(callbackTable + 0x1924);
        if (key_cb != NULL)
            key_cb(bd_addr, dev + 0x22, dev + 0x35, link_key, dev[0x83]);
        i++;
        callbackTable += 4;
    } while (i < 2);
}

extern char btmSecLinkKeyRequestLogStr[];
void btm_sec_link_key_request(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    tBTM_SEC_DEV_REC_MATCH_VIEW *p_dev_view;
    u8 temp_link_key[16];
    u8 (*p_link_key_req_cb)(BD_ADDR, u8 *);

    /* Handle controller link-key request: reply with stored/app key when available, else negative reply. */
    p_dev_rec = btm_find_dev(bd_addr);
    p_dev_view = (tBTM_SEC_DEV_REC_MATCH_VIEW *)p_dev_rec;
    if (btmControlBlock[0x27C0] >= 4)
        bteLogMsg6(0xD0003, btmSecLinkKeyRequestLogStr, bd_addr[0], bd_addr[1], bd_addr[2], bd_addr[3], bd_addr[4], bd_addr[5]);

    if (p_dev_rec != 0 && (p_dev_view->sec_flags_76 & 0x10)) {
        btsnd_hcic_link_key_req_reply(bd_addr, p_dev_view->link_key);
        return;
    }

    if (p_dev_rec == 0) {
        p_dev_rec = btm_sec_alloc_dev(bd_addr);
        p_dev_view = (tBTM_SEC_DEV_REC_MATCH_VIEW *)p_dev_rec;
    }

    if ((p_dev_view->sec_flags_81 & 0x40) == 0) {
        p_link_key_req_cb = *(u8 (**)(BD_ADDR, u8 *))(btmControlBlock + 0x1918);
        if (p_link_key_req_cb != 0) {
            if (p_dev_rec != 0) {
                if (p_link_key_req_cb(bd_addr, p_dev_view->link_key) == 0) {
                    btsnd_hcic_link_key_req_reply(bd_addr, p_dev_view->link_key);
                    return;
                }
            } else if (p_link_key_req_cb(bd_addr, temp_link_key) == 0) {
                btsnd_hcic_link_key_req_reply(bd_addr, temp_link_key);
                return;
            }
        }
    }

    btsnd_hcic_link_key_neg_reply(bd_addr);
}

extern u8 btmSecPinCodeReqTimeoutStr[];
/* Handles PIN code request timeout: logs at high trace levels, clears the pending
 * request state and peer address, then sends a link key negative reply. */
void btm_sec_pin_code_request_timeout(void) {
    u8 *btmCb = btmControlBlock;

    if (btmCb[0x27C0] >= 4) {
        bteLogMsg0(0xD0003, btmSecPinCodeReqTimeoutStr);
    }
    *(u32 *)(btmCb + 0x194C) = 0;
    memset(btmControlBlock + 0x1954, 0xFF, 6);
    btsnd_hcic_link_key_neg_reply_800840C8(btmCb + 0x27B4);
}

void btm_sec_pin_code_request(UINT8 *p_bda) {
    /* Handle the controller's HCI Pin Code Request event for device p_bda:
       answer it from a fixed/stored PIN, reject it, or pass it up to the
       application's PIN callback with a timeout running. */
    u8 *trace = (u8 *)btmSecApplicationRegisteredStr;
    s32 count;
    u8 *cb = btmControlBlock; /* &btm_cb */
    tBTM_SEC_DEV_REC *p_dev_rec;
    tBTM_SEC_DEV_REC_FULL_VIEW *dev;
    u8 *entry;
    void (*p_pin_callback)(u8 *, u8 *, u8 *);
    BOOL do_reject;
    s32 i;

    do_reject = FALSE;
    count = 0;

    if (cb[0x27C0] >= BTM_TRACE_LEVEL_EVENT) { /* btm_cb.trace_level */
        bteLogMsg6(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, trace + 0x7BC, p_bda[0], p_bda[1],
                    p_bda[2], p_bda[3], p_bda[4], p_bda[5]);
    }

    /* pairing enabled and a fixed PIN is configured: reply with it, unless too
       many device records are already waiting for a link key */
    if (cb[0x1979] == 0 && cb[0x20] == HCI_PIN_TYPE_FIXED) { /* pairing_disabled, cfg.pin_type */
        if (btm_find_dev(p_bda) == NULL) {
            entry = btmControlBlock + 0x1F30; /* btm_cb.sec_dev_rec[] */
            for (i = 0; i < 2; i++, entry += 0x440) {
                if (!(entry[0x76] & 0x80)) goto count_done;
                count++;
                if (!(entry[0xFE] & 0x80)) goto count_done;
                count++;
                if (!(entry[0x186] & 0x80)) goto count_done;
                count++;
                if (!(entry[0x20E] & 0x80)) goto count_done;
                count++;
                if (!(entry[0x296] & 0x80)) goto count_done;
                count++;
                if (!(entry[0x31E] & 0x80)) goto count_done;
                count++;
                if (!(entry[0x3A6] & 0x80)) goto count_done;
                count++;
                if (!(entry[0x42E] & 0x80)) goto count_done;
                count++;
            }
        }
count_done:
        if (count >= 0x10) {
            btsnd_hcic_link_key_neg_reply_800840C8(p_bda);
            return;
        }
        btsnd_hcic_pin_code_req_reply(p_bda, cb[0x21], cb + 0x22); /* cfg.pin_code_len, cfg.pin_code */
        return;
    }

    p_dev_rec = btm_find_dev(p_bda);
    if (p_dev_rec == NULL) {
        p_dev_rec = btm_sec_alloc_dev(p_bda);
    }
    memcpy(btm_cb_pairing_bda, p_bda, 6);
    dev = (tBTM_SEC_DEV_REC_FULL_VIEW *)p_dev_rec;
    if (dev != NULL) {
        /* use the connecting device's class of device for this connection */
        if (memcmp(p_bda, cb + 0x27B4, 6) == 0) { /* connecting_bda */
            memcpy(dev->dev_class, cb + 0x27BA, 3); /* connecting_dc */
        }
        if (dev->sec_req & BTM_SEC_BOND) {
            /* a PIN was already supplied by the user: send it to the controller */
            if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT) {
                bteLogMsg0(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, trace + 0x7FC);
            }
            btsnd_hcic_pin_code_req_reply(p_bda, cb[0x197F], cb + 0x1980); /* pin_code_len, pin_code */
            if (btm_cb_mode_changed != 0) {
                btm_cb_mode_changed = 0;
                if (btm_cb_trace_level >= BTM_TRACE_LEVEL_DEBUG) {
                    ((void (*)(u32, void *, u32))bteLogMsg1)(
                        TRACE_LAYER_BTM | TRACE_TYPE_DEBUG, trace + 0x82C,
                        (u32)((btm_cb_security_mode - 3) == 0));
                }
                btsnd_hcic_write_auth_enable(
                    (u8)((btm_cb_security_mode - 3) == 0));
            }
        } else if (cb[0x1979] != 0 || *(void **)(cb + 0x1910) == NULL ||
                   (dev->is_originator == 0 && (dev->dev_class[1] & BTM_COD_MAJOR_CLASS_MASK) == BTM_COD_MAJOR_PERIPHERAL &&
                    (dev->dev_class[2] & BTM_COD_MINOR_KEYBOARD))) {
            /* pairing off, no callback to ask, or a stray keyboard: reject it */
            do_reject = TRUE;
        } else {
            /* remember the device, start the PIN timeout and ask the application */
            memcpy(cb + 0x27B4, p_bda, 6);
            memcpy(cb + 0x27BA, dev->dev_class, 3);
            *(void **)(cb + 0x194C) = btm_sec_pin_code_request_timeout; /* pin timer timeout_func */
            btu_start_timer((TIMER_LIST_ENT *)(cb + 0x193C), 0x16, 0x3C);
            p_pin_callback = *(void (**)(u8 *, u8 *, u8 *))(cb + 0x1910); /* api.p_pin_callback */
            p_pin_callback(p_bda, dev->dev_class, dev->sec_bd_name);
        }
    } else {
        do_reject = TRUE;
    }

    if (do_reject) {
        if (btm_cb_trace_level >= BTM_TRACE_LEVEL_WARNING) {
            ((void (*)(u32, void *, u8, void *, void *))bteLogMsg3)(
                TRACE_LAYER_BTM | TRACE_TYPE_WARNING, trace + 0x85C, cb[0x1979],
                *(void **)(cb + 0x1910), p_dev_rec);
        }
        btsnd_hcic_link_key_neg_reply_800840C8(p_bda);
    }
}

/* Updates the device's clock offset and the corresponding inquiry database entry. */
void btm_sec_update_clock_offset(UINT16 handle, UINT16 clock_offset) {
    tBTM_SEC_DEV_REC *dev;
    tBTM_INQ_INFO *inq;

    dev = btm_find_dev_by_handle(handle);
    if (dev != NULL) {
        clock_offset |= 0x8000;
        *(UINT16 *)((u8 *)dev + 0x1A) = clock_offset;
        inq = BTM_InqDbRead((u8 *)dev + 0x1C);
        if (inq != NULL) {
            *(UINT16 *)inq = clock_offset;
        }
    }
}

/* Run the security procedures the service this device is connecting for still
   requires - open the ACL connection, get the remote name, authenticate,
   encrypt and finally let the application authorize the service - stopping at
   the first one that has to wait for the controller.  Returns BTM_SUCCESS when
   access is granted, BTM_CMD_STARTED while one of them is running and
   BTM_NO_RESOURCES when one of them could not be started. */
u8 btm_sec_execute_procedure(void *p_dev_rec) {
    extern char btmSecApplicationRegisteredStr[];
    char *messages = btmSecApplicationRegisteredStr;
    tBTM_SEC_DEV_REC_FULL_VIEW *dev = (tBTM_SEC_DEV_REC_FULL_VIEW *)p_dev_rec;
    void *p_lcb;
    u8 saved_state;
    u8 sec_flags;
    u8 service_id;

    if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
        ((void (*)(u32, void *, u8, u8, u8))bteLogMsg3)(
            TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x8AC, /* "btm_sec_execute_procedure: Required:0x%x Flags:0x%x State:%d" */
            dev->sec_req, dev->sec_flags, dev->sec_state);

    /* There is a chance that we are getting the name.  Wait until done. */
    if (dev->sec_state != BTM_SEC_STATE_IDLE)
        return BTM_CMD_STARTED;

    /* No connection yet (btm_sec_start_connection): page the device and run the
       security check again when the link comes up. */
    if (dev->hci_handle == BTM_SEC_INVALID_HANDLE) {
        p_lcb = l2cu_allocate_lcb(dev->bd_addr);
        if (p_lcb == NULL) {
            if (l2cb_trace_level >= BT_TRACE_LEVEL_WARNING)
                bteLogMsg0(TRACE_LAYER_L2CAP | TRACE_TYPE_WARNING, messages + 0x8EC); /* "L2CAP - no LCB for L2CA_conn_req" */
            return BTM_NO_RESOURCES;
        }
        if (!l2cu_create_conn(p_lcb))
            return BTM_NO_RESOURCES;
        dev->is_originator = TRUE;
        return BTM_CMD_STARTED;
    }

    /* If any security is required, get the remote name first. */
    if (!(dev->sec_flags & BTM_SEC_NAME_KNOWN) && dev->hci_handle != BTM_SEC_INVALID_HANDLE) {
        u8 started;
        if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
            bteLogMsg0(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x910); /* "Security Manager: Start get name" */
        saved_state = dev->sec_state;
        dev->sec_state = BTM_SEC_STATE_GETTING_NAME;
        if (btm_initiate_rem_name(dev->bd_addr, 0, 2, 0x1E, 0) != BTM_CMD_STARTED) {
            dev->sec_state = saved_state;
            started = FALSE;
        } else {
            started = TRUE;
        }
        if (started)
            return BTM_CMD_STARTED;
        /* The name cannot be had; go on as though it were known. */
        dev->sec_flags |= BTM_SEC_NAME_KNOWN;
    }

    sec_flags = dev->sec_flags;

    /* If the connection is not authenticated and authentication is required,
       start it and return pending to the caller. */
    if (!(sec_flags & BTM_SEC_AUTHENTICATED)
        && ((dev->is_originator && (dev->sec_req & BTM_SEC_OUT_AUTHENTICATE))
            || (!dev->is_originator && (dev->sec_req & BTM_SEC_IN_AUTHENTICATE)))
        && dev->hci_handle != BTM_SEC_INVALID_HANDLE) {
        if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
            bteLogMsg0(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x934); /* "Security Manager: Start authentication" */
        dev->sec_state = BTM_SEC_STATE_AUTHENTICATING;
        if (!btsnd_hcic_auth_request(dev->hci_handle))
            return BTM_NO_RESOURCES;
        return BTM_CMD_STARTED;
    }

    /* If the connection is not encrypted and encryption is required, start it
       and return pending to the caller. */
    if (!(sec_flags & BTM_SEC_ENCRYPTED)
        && ((dev->is_originator && (dev->sec_req & BTM_SEC_OUT_ENCRYPT))
            || (!dev->is_originator && (dev->sec_req & BTM_SEC_IN_ENCRYPT)))
        && dev->hci_handle != BTM_SEC_INVALID_HANDLE) {
        u8 started;
        if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
            bteLogMsg0(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x95C); /* "Security Manager: Start encryption" */
        if (!btsnd_hcic_set_conn_encrypt(dev->hci_handle, TRUE)) {
            started = FALSE;
        } else {
            dev->sec_state = BTM_SEC_STATE_ENCRYPTING;
            started = TRUE;
        }
        if (!started)
            return BTM_NO_RESOURCES;
        return BTM_CMD_STARTED;
    }

    /* If the connection is not authorized and authorization is required, ask
       the application about the service unless every service is trusted. */
    if (!(sec_flags & BTM_SEC_AUTHORIZED)
        && ((dev->is_originator && (dev->sec_req & BTM_SEC_OUT_AUTHORIZE))
            || (!dev->is_originator && (dev->sec_req & BTM_SEC_IN_AUTHORIZE)))) {
        int all_trusted;
        int word;
        /* btm_sec_are_all_trusted(p_dev_rec->trusted_mask) */
        for (word = 0; word < 2; word++) {
            if (dev->trusted_mask[word] != 0xFFFFFFFF) {
                all_trusted = FALSE;
                goto check_all_trusted;
            }
        }
        all_trusted = TRUE;
    check_all_trusted:
        if (all_trusted == FALSE) {
            service_id = ((tBTM_SEC_SERV_REC_HERE *)dev->p_cur_service)->service_id;
            /* BTM_SEC_IS_SERVICE_TRUSTED(p_dev_rec->trusted_mask, service_id);
               this build's BTM_SEC_MAX_SERVICES is 46, two mask words. */
            if (service_id < 0x2E && !((1 << (service_id & 0x1F)) & dev->trusted_mask[service_id >> 5])) {
                if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
                    bteLogMsg0(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x980); /* "Security Manager: Start authorization" */
                return btm_sec_start_authorization((u8 *)dev);
            }
        }
    }

    /* All the required security procedures are established; keep only the role
       switch requirements of the service. */
    dev->sec_req &= ~(BTM_SEC_IN_AUTHORIZE | BTM_SEC_IN_AUTHENTICATE | BTM_SEC_IN_ENCRYPT |
                      BTM_SEC_OUT_AUTHORIZE | BTM_SEC_OUT_AUTHENTICATE | BTM_SEC_OUT_ENCRYPT);
    if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
        ((void (*)(u32, void *, u32, u32))bteLogMsg2)(
            TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x9A8, /* "Security Manager: trusted:0x%04x%04x" */
            dev->trusted_mask[1], dev->trusted_mask[0]);
    if (btm_cb_trace_level >= BTM_TRACE_LEVEL_EVENT)
        bteLogMsg0(TRACE_LAYER_BTM | TRACE_TYPE_EVENT, messages + 0x9D0); /* "Security Manager: access granted" */
    return BTM_SUCCESS;
}

u8 btm_sec_start_authorization(u8 *devRec) {
    u8 *peerRec;
    u8 *remoteName;
    u8 prevSecState;
    u8 peerFlag;
    u8 authResult;

    remoteName = 0;

    /* Start authorization for a device: if known/connected, invoke the authorization callback (or fail if none); otherwise initiate a remote name request first. */
    if ((devRec[0x76] & 8) != 0 || *(u16 *)(devRec + 0x18) == 0xFFFF) {
        if (*(u32 *)(btmControlBlock + 0x190C) == 0)
            return 4;
        peerRec = *(u8 **)devRec;
        if (peerRec != 0) {
            remoteName = devRec[0x80] ? peerRec + 0x10 : peerRec + 0x26;
            peerFlag = peerRec[0xF];
        } else {
            peerFlag = 0;
        }
        devRec[0x7F] = 4;
        authResult = (*(u8 (**)(void *, void *, void *, void *, u8, u8))(btmControlBlock + 0x190C))(devRec + 0x1C, devRec + 0x22, devRec + 0x35, remoteName, peerFlag, devRec[0x80]);
        if (authResult == 0) {
            prevSecState = devRec[0x76];
            devRec[0x7F] = 0;
            devRec[0x76] = prevSecState | 1;
        }
        return authResult;
    }
    prevSecState = devRec[0x7F];
    devRec[0x7F] = 3;
    if (btm_initiate_rem_name(devRec + 0x1C, 0, 2, 0x1E, 0) != 1)
        devRec[0x7F] = prevSecState;
    return 1;
}

/* Retry the security procedure for the collided device after a collision timeout. */
void btm_sec_collision_timeout(void) {
    extern u8 btm_sec_execute_procedure(void *);
    extern void bteLogMsg0(u32, void *);
    extern char lbl_80317264[];
    u8 status;

    if (btmControlBlock[0x27C0] >= 4) {
        bteLogMsg0(0xD0003, lbl_80317264);
    }

    *(u32 *)(btmControlBlock + 0x196C) = 0;

    status = btm_sec_execute_procedure(*(void **)(btmControlBlock + 0x1938));
    if (status != 1) {
        void *dev_rec = *(void **)(btmControlBlock + 0x1938);
        if (*(u32 *)((u8 *)dev_rec + 4) != 0) {
            if (*((u8 *)dev_rec + 0x80) != 0) {
                void *cur_service = *(void **)dev_rec;
                if (cur_service != 0 && *(u32 *)cur_service == 3) {
                    *(u32 *)((u8 *)cur_service + 4) = 0;
                }
            }

            ((void (*)(void *, void *, u8))(*(void **)(*(u8 **)(btmControlBlock + 0x1938) + 4)))(
                (u8 *)*(void **)(btmControlBlock + 0x1938) + 0x1C,
                *(void **)(*(u8 **)(btmControlBlock + 0x1938) + 8),
                status);
            *(u32 *)(*(u8 **)(btmControlBlock + 0x1938) + 4) = 0;
        }
    }
}

/* BTM_ReadTrustedMask: return a pointer to the trusted-service mask at +0x10 of
 * the security record for bdAddr, or NULL if the device is unknown. */
s32 btmSecReadTrustedMask(void *bdAddr) {
    void *p_dev_rec = btm_find_dev(bdAddr);
    if (p_dev_rec != NULL) {
        return (s32)p_dev_rec + 0x10;
    }
    return 0;
}

extern char ctrlHwErrorEventStr[];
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
extern int btu_hcif_send_cmd();


extern void btu_hcif_connection_comp_evt(u8 *p_event);


extern void btu_hcif_connection_request_evt(u8 *event);


extern void btu_hcif_qos_setup_comp_evt(void *event);


extern void btu_hcif_esco_connection_comp_evt(u8 *p);


extern void btu_hcif_command_complete_evt(UINT8 *eventData, UINT16 dataLength);


extern void l2c_link_role_change_failed(void);

extern void btu_hcif_command_status_evt(UINT8 *p, UINT16 len);


extern void btu_hcif_link_key_notification_evt(u8 *p, u16 evt_len);


extern void initBteCoreLayers(void);


extern void btuInit(void);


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
} tGAP_CONN_VIEW;                       /* 0x60 */

extern void GAP_Init(void);


extern u8 gapControlBlock[];
typedef struct {
    u8 inq[0x3C];
    u8 disc_comp[0x34];
    u8 disc_succ[0x28];
    u8 rem_name[1];
} GapTraceStrings;
extern void gap_connect_cfm(), gap_config_ind(u16, void *), gap_config_cfm(u32, u16 *), gap_disconnect_ind(u16, BOOLEAN), gap_data_ind(u16, void *), gap_congestion_ind(u16, u16);
void gap_connect_ind(BD_ADDR addr, UINT16 cid, UINT16 psm, UINT8 status);


extern u8 sAsterisksStr[],gapConnIndUnexpectedWarningStr[],gapConnRcvdL2capConnIndStr[];
extern void gap_connect_ind(BD_ADDR addr, UINT16 cid, UINT16 psm, UINT8 status);


#pragma optimization_level 4
#pragma opt_propagation off
#pragma opt_dead_assignments off
extern void gap_connect_cfm(u32 cid, s32 result);

extern void gap_config_ind(u16 cid, void *p_cfg);


#pragma push
#pragma optimization_level 4
extern void gap_config_cfm(u32 cid, u16 *p_cfg);

#pragma pop
extern char gapConnRcvdL2capDiscStr[];
extern void gap_disconnect_ind(u16 cid, BOOLEAN ack_needed);


extern void gap_data_ind(u16 cid, void *p_buf);


extern char gapConnRcvdL2capCongestedStr[];
extern void gap_congestion_ind(u16 cid, u16 congest);


extern u8 gapInquiryCompleteEvtStr[];
#pragma scheduling on

extern void gap_conn_cb(void *param);


extern void gap_inq_cb(void *param);


extern char gapFindAddrNameRemNameCmplEvtStr[];
extern char gapFindAddrNameRemNameCmplEvtStr2[];
extern void gap_find_addr_name_cb(void *param);


extern char gapFindAddrNameInqCmplEvtStr[];
extern void gap_find_addr_name_cb(void *);

extern BOOLEAN btsnd_hcic_disconnect(UINT16 handle, UINT8 reason);


extern int btsnd_hcic_accept_conn(void *cmdBuf, u8 *bdAddr, u8 role);


extern int btsnd_hcic_reject_conn(void *p_buf, u8 *bd_addr, u8 reason);


extern BOOLEAN btsnd_hcic_link_key_req_reply(BD_ADDR bd_addr, LINK_KEY link_key);


extern BOOLEAN btsnd_hcic_link_key_neg_reply(BD_ADDR bd_addr);


extern BOOLEAN btsnd_hcic_pin_code_req_reply(BD_ADDR bd_addr, UINT8 pin_code_len, PIN_CODE pin_code);


extern BOOL btsnd_hcic_link_key_neg_reply_800840C8(BD_ADDR bd_addr);


extern BOOLEAN btsnd_hcic_auth_request(UINT16 handle);


extern BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable);


extern s32 btsnd_hcic_link_key_neg_reply_800843D8(BD_ADDR bd_addr);


extern s32 btsnd_hcic_auth_request_80084478(u16 handle);


extern s32 btsnd_hcic_auth_request_800844F4(u16 handle);


extern s32 btsnd_hcic_auth_request_80084570(u16 handle);


extern void btsnd_hcic_accept_esco_conn(BT_HDR *p, BD_ADDR bd_addr, UINT32 tx_bw,
                                     UINT32 rx_bw, UINT16 max_latency,
                                     UINT16 content_fmt, UINT8 retrans_effort,
                                     UINT16 packet_types);


extern int btsnd_hcic_reject_esco_conn(void *p_buf, u8 *bd_addr, u8 reason);


extern s32 btsnd_hcic_hold_mode(u8 *buf, u16 handle, u16 max_hold_period, u16 min_hold_period);


extern BOOLEAN btsnd_hcic_sniff_mode(BT_HDR *p_buf, s16 handle, s16 max_sniff_period, s16 min_sniff_period, s16 sniff_attempt, UINT16 sniff_timeout);


extern s32 btsnd_hcic_exit_sniff_mode(void *p_buf, u16 handle);


extern s32 btsnd_hcic_hold_mode_80084A34(u8 *p, u16 handle, u16 max_interval, u16 min_interval);


extern s32 btsnd_hcic_exit_sniff_mode_80084AE8(u8 *p, u16 handle);


extern BOOLEAN btsnd_hcic_switch_role(BD_ADDR bd_addr, UINT8 role);


extern BOOLEAN btsnd_hcic_set_event_filter(void *p_buf, UINT8 filt_type, UINT8 cond_type, UINT8 *p_cond, UINT8 cond_len);


extern BOOLEAN btsnd_hcic_write_pin_type(UINT8 type);


extern int btsnd_hcic_read_stored_key(void *p_buf, u8 *bd_addr, u8 read_all_flag);


static BOOLEAN btsnd_hcic_read_stored_key_public(BD_ADDR bd_addr, BOOLEAN read_all_flag) {
    u8 *p = GKI_getpoolbuf(2);
    if (p == NULL) return FALSE;
    *(u16 *)(p + 2) = 10;
    *(u16 *)(p + 4) = 0;
    p[8] = 0xD; p[9] = 0xC; p[10] = 7;
    p[11] = bd_addr[5]; p[12] = bd_addr[4]; p[13] = bd_addr[3];
    p[14] = bd_addr[2]; p[15] = bd_addr[1]; p[16] = bd_addr[0];
    p[17] = read_all_flag;
    btu_hcif_send_cmd(p);
    return TRUE;
}

extern void btsndHcicWritePageTimeout(void *cmdBuf, u16 pageTout);


extern void btsndHcicWriteScanEnable(u8 *pCmdBuf, u8 scanEnable);


extern void btsndHcicWritePageScanActivity(u8 *cmdBuf, u16 interval, u16 window);


extern void btsndHcicWriteInquiryScanActivity(u8 *buffer, u16 param1, u16 param2);


extern BOOL btsnd_hcic_write_pin_type_8008543C(u32 pinType);


extern BOOL btsnd_hcic_write_pin_type_800854B0(u32 pin_type);


extern void btsndHcicWriteClassOfDevice(void *arg0, void *arg1);


extern s32 btsnd_hcic_write_policy_set_80085668(u16 handle, u16 settings);


extern void btsnd_hcic_write_cur_iac_lap(u8 *p_buf, u8 num_cur_iac_in, u8 *cur_iac_lap);


extern s32 btsnd_hcic_inq_cancel_8008576C(void);


extern s32 btsnd_hcic_reset_800857CC(void);


extern s32 btsnd_hcic_inq_cancel_80085850(void);


extern s32 btsnd_hcic_auth_request_800858B0(u16 handle);


/* .rodata image of the default AFH channel map: all 79 Bluetooth channels
   (0-78) enabled. A set bit means the channel is in use, so disabling a
   channel clears its bit; the compiler pools the local initialiser here. */
extern u8 sDefaultAfhChannelMap[];
typedef struct { u8 channels[HCI_AFH_CHANNEL_MAP_LEN]; } tAFH_CHANNEL_MAP;

extern void hidd_proc_repage_timeout(void);

extern char hidOriginateStartedStr[];
extern char hidOriginateFailedStr[];

extern void hidd_proc_repage_timeout(void);


#pragma opt_common_subs off

#pragma opt_common_subs reset
typedef void (*hidd_pm_callback)(u32, u8, void *);
extern void hidd_pm_proc_mode_change(s32 arg0, u8 arg1, s32 arg2);


extern void hidd_pm_timer(void *timer);


extern s32 HID_HostGetSDPRecord(void *addr, void *p_db, u32 db_len, void *sdp_cback);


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

extern void hidh_init(void);


extern u8 hidHostCb[];
extern u8 gHiddControlBlock[];
extern u8 hidh_conn_reg(void);
extern u8 hidh_conn_initiate();
extern tHID_STATUS HID_HostRegister(void *dev_cback);


#pragma push
#pragma use_lmw_stmw off
extern u8 HID_HostDeregister(void);


#pragma optimize_for_size on
extern u8 HID_HostAddDev(u8 *addr, u16 attr_mask, u8 *handle);

#pragma optimize_for_size reset

#pragma push
#pragma use_lmw_stmw on
extern u8 HID_HostRemoveDev(u32 dev_handle);

#pragma pop
extern u8 HID_HostOpenDev(u32 arg0);


#pragma push
#pragma optimization_level 3
extern u8 HID_HostWriteDev(u8 dev_handle, u8 t_type, u8 param,
                         u16 data, u8 report_id, BT_HDR *pbuf);

#pragma pop
extern u8 HID_HostCloseDev(u8 dev_handle);

#pragma pop
extern s32 HID_HostSetSecurityLevel(void *serv_name, u8 sec_lvl);


extern u8 hidh_conn_reg(void);


extern u8 hiddDisconnectStr[];

extern char hidOriginateFailedStr2[];

extern char hidRcvdL2capDiscUnknownCidStr[];
extern char hidRcvdL2capDiscStr[];
/* getBtmAclDiscReason is btm_get_acl_disc_reason_code() of stack/btm/btm_acl.c; this unit
   defines it as u8, so the UINT16 the stack wants needs the cast. */
#define btm_get_acl_disc_reason_code() ((UINT16 (*)(void))getBtmAclDiscReason)()

extern char hidRcvdL2capDiscCfmUnknownCidStr[];
extern char hidRcvdL2capDiscCfmStr[];

extern u8 hidRcvdL2capCongestionStatusStr[];
extern u8 hidRcvdL2capCongestionStatusCidStr[];

extern u8 hidRcvdL2capDataUnknownCidStr[];

extern UINT8 L2CA_DataWrite(UINT16, BT_HDR *);
#pragma scheduling 750
extern UINT8 hidh_conn_snd_data(UINT8 dhandle, s32 trans_type, UINT8 param,
                         UINT16 data, UINT8 rpt_id, BT_HDR *buf);

extern u8 hidh_conn_initiate(u32 dev_handle);


extern char l2caDeregisterCalledLogStr[];
extern char l2capPsmNotFoundForDeregStr[];
extern char l2capSecCompUnknownBdAddrStr[];

extern u8 l2caConfigReqLogStr[];
extern u8 l2capNoCcbForCfgReqStr[];

extern u8 l2capRegisterCalledLogStr[];
extern UINT8 L2CA_DataWrite(UINT16 lcid, BT_HDR *p_buf);


extern u8 lbl_80560D48[];

extern void bteLogMsg1(u32, void *, u16);
extern void *l2cu_find_ccb_by_cid(void *, u16);
extern void l2c_csm_dispatch(void *, u8, void *);
extern char l2caDisconnectReqLogStr[];
extern char l2capNoBufDiscReqStr[];
extern char l2caDisconnectRspLogStr[];
extern char l2capNoBufDiscRspStr[];
extern u8 setL2capTraceLevel(u8 level);


extern void registerL2capCompressCallback(void);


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
extern void l2c_csm_dispatch(void *ccb, u8 event, void *eventData);


extern void l2c_csm_closed(void *p_ccb, u16 event, void *p_msg);


extern void l2c_csm_orig_w4_sec_comp(void *p_ccb, u16 event, void *p_data);


extern char l2capTermW4SecCompEvtStr[];
extern char l2capCallingConnectIndCbStr[];
extern void l2cu_send_peer_connect_rsp(void *, u16, u16);
extern void l2c_csm_closed(void *, u16, void *);
extern void l2c_csm_orig_w4_sec_comp(void *, u16, void *);
extern void l2c_csm_w4_l2ca_connect_rsp(void *, u16, void *);
extern void l2c_csm_config(void *, L2C_CSM_EVT, void *);
extern void l2c_csm_term_w4_sec_comp(void *p_ccb, s32 event, void *p_data);


extern char lbl_803183B0[];
extern void l2c_csm_w4_l2cap_connect_rsp(tL2C_CCB_VIEW *p_ccb, u16 event, void *p_msg);


extern void l2c_csm_w4_l2ca_connect_rsp(void *p_ccb, u16 event, void *p_data);


#pragma push
#pragma scheduling on
extern void l2c_csm_config(void *p_ccb, L2C_CSM_EVT event, void *p_data);

#pragma pop
extern void l2cu_process_peer_cfg_req();
extern void l2cu_send_peer_config_rsp(tL2C_CCB_VIEW *, tL2CAP_CFG_INFO *);
extern void l2cu_send_peer_disc_req(void *);
extern void forward_peer_data(void *, void *);
extern void l2cu_process_our_cfg_req(void *, void *);
extern void l2cu_send_peer_config_req(tL2C_CCB_VIEW *, tL2CAP_CFG_INFO *);
extern void l2c_csm_open(tL2C_CCB_VIEW *p_ccb, u16 event, void *p_data);


extern void l2c_csm_w4_l2cap_disconnect_rsp(void *p_ccb, u16 event, void *p_data);


extern char l2capW4L2caDiscRspEvtStr[];
extern char l2capCallingDisconnectIndCbStr[];
extern void l2c_csm_w4_l2ca_disconnect_rsp(void *p_ccb, u16 event, void *p_data);


extern void forward_peer_data(void *arg0, void *arg1);


extern void l2c_link_hci_conn_req(u8 *bd_addr);


extern BOOLEAN l2c_link_hci_conn_comp(UINT8 status, UINT16 handle, UINT8 *p_bda);


extern void *l2cu_find_lcb_by_handle(u16);
extern void *l2cu_find_lcb_by_state(s32);
extern BOOLEAN l2cu_create_conn(void *);
extern void l2cu_release_lcb(void *);
extern void btm_sco_acl_removed(u8 *);
extern BOOLEAN l2c_link_hci_disc_comp(UINT16 handle, UINT8 reason);


extern void *l2cu_find_lcb_by_handle(u16 handle);
extern s32 l2c_link_hci_qos_violation(u16 handle);


extern char l2capFailedToAllocateLcbStr[];
extern void l2c_link_check_send_pkts(void *arg0, u8 arg1, void *arg2, u8 arg3);


extern char lcbPriorityXmitWindowStr[];
extern void l2c_link_adjust_allocation(void);


extern void l2c_link_process_num_completed_pkts(u8 *p, u16 evt_len);


extern void setL2cNumAclBuffers(s16 numAclBuffers);


extern BT_HDR *l2cap_link_chk_pkt_start(BT_HDR *p_cur_buf);


extern BOOL l2cap_link_chk_pkt_end(void);


extern void l2c_link_role_changed(u8 *bdAddr, u8 newRole);


extern void l2c_link_role_change_failed(void);


extern char l2capSegCompleteUnknownHandleStr[];

extern void l2cPinCodeRequest(u8 *bd_addr);


extern void l2c_init(void);


extern char check_offset[offsetof(tL2CAP_CFG_INFO, flags)];
void bteLogMsg3(u32, void *);
extern char l2capExpectedPktStartStr[];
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

extern char btaDmPinCbackFailStr[];
extern char l2capHoldContinueStr[];
extern char l2capHoldTimeoutStr[];
extern void l2c_process_held_packets(u8 timed_out);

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

extern void *l2cu_allocate_lcb(BD_ADDR p_bd_addr);


extern void *GKI_dequeue(BUFFER_Q *);
extern void btm_remove_sco_links(u8 *);
extern void btm_acl_removed(u8 *);
extern void l2c_link_adjust_allocation(void);
extern void l2cu_release_lcb(void *arg0);


extern u8 l2cbControlBlock[];
extern void *l2cu_find_lcb_by_bd_addr(u8 *addr);
extern l2c_conn_ret l2cu_create_conn_after_switch(void *p_lcb);
extern void *l2cu_find_lcb_by_bd_addr(u8 *bdAddr);


extern void *l2cu_find_lcb_by_handle(u16 handle);


extern u8 l2cuGetDefaultLinkRole(void);


extern void *l2cu_build_header(u16 arg0, u8 arg1, u8 arg2, s32 arg3);


extern char l2capNoBufCmdRejStr[];
extern void l2cu_send_peer_cmd_reject(void *p_lcb, u16 reason, u8 ident, u16 data1, u16 data2);


extern void l2cu_send_peer_connect_req(void *p_ccb);


extern void l2cu_send_peer_connect_rsp(void *p_ccb, u16 result, u16 status);


extern void l2cu_reject_connection(void *p_lcb, u16 remote_cid, u8 rem_id, u16 result);


extern void l2cu_send_peer_config_req(tL2C_CCB_VIEW *p_ccb, tL2CAP_CFG_INFO *p_cfg);


extern void l2cu_send_peer_config_rsp(tL2C_CCB_VIEW *p_ccb, tL2CAP_CFG_INFO *p_cfg);


extern char l2capNoBufForCfgRejStr[];
extern void l2cu_send_peer_config_rej(void *p_ccb, u8 *p_cfg_start, u16 cfg_len, u16 cfg_rej_len);


extern void l2cu_send_peer_disc_req(void *pCcb);


extern void l2cu_send_peer_disc_rsp(void *p_lcb, int remote_id, int local_cid, int remote_cid);


extern void l2cu_send_peer_echo_rsp(void *p_lcb, s32 local_cid, u8 *p_data, u32 data_len_arg);


extern void *l2cu_build_header(u16, u8, u8, s32);
extern void l2c_link_check_send_pkts(void *, u8, void *, u8);
extern void bteLogMsg0(u32, void *);
extern char l2capNoBufConnReqStr[];
extern void l2cu_send_peer_info_rsp(void *p_lcb, s32 id, u16 info_type);


extern void *l2cu_allocate_ccb(void *p_lcb, u16 psm);


extern void l2cu_release_ccb(void *arg0);


extern void *l2cu_find_ccb_by_cid(void *p_lcb, u16 cid);


extern void *l2cu_find_rcb_by_psm(UINT16 psm);


extern void l2cu_process_peer_cfg_req(void *arg0, void *arg1);


/* l2cu_save_peer_cfg_rsp_qos: simplified l2cu_process_peer_cfg_rsp; saves the
   negotiated QoS from a peer config response into the CCB's our_qos. */
#define l2cu_save_peer_cfg_rsp_qos l2cu_save_cfg_qos
extern void l2cu_save_cfg_qos(void *p_ccb, void *p_cfg);


extern void l2cu_process_our_cfg_req(void *p_ccb, void *p_cfg);


extern void l2cu_save_our_cfg_qos(void *p_ccb, void *p_cfg);


extern void l2cu_device_reset(void);


extern char l2cuCreateConnScoActiveStr[];
extern u8 sTrueStr;
extern u8 sFalseStr;
extern BOOLEAN l2cu_create_conn(void *arg0);


extern char l2capNoBufForCreateConnStr[];
extern l2c_conn_ret l2cu_create_conn_after_switch(void *p_lcb);


extern void *l2cu_find_lcb_by_state(s32 state);


extern u8 l2cu_lcb_disconnecting(void);


extern void RFCOMM_Init(void);


extern void PORT_ParNegInd(void *mcb, u8 dlci, u16 mtu, u8 mode, u8 param);


extern void RFCOMM_DlcEstablishReq(void *, u8);
extern char portParNegCnfLogStr[];
extern void PORT_ParNegCnf(void *p_mcb, u8 dlci, u16 mtu, u8 cl_type, u8 k);


extern char portDlcEstablishCnfLogStr[];

extern char portOpenContinueStr[];
extern void rfcommDlcReleaseReq(void *, u8);
extern void RFCOMM_ControlReq(void *, u8, void *);

extern int port_get_signal_changes();
extern char portControlIndStr[];
extern char portControlIndSignalsStr[];

extern void PORT_LineStatusInd(void *mcb, u8 dlci, u8 line_status);


extern char portDlcReleaseIndStr[];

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

extern void port_flow_control_peer(void *, s32, u16);
extern void RFCOMM_LineStatusReq(void *, u8, u8);
extern char portDataIndLenStr[];
extern char portDataIndBufferOverrunStr[];

extern char portFlowIndStr[];
extern void PORT_FlowInd(void *p_mcb, s32 dlci, s32 enable_data);


extern char sSendingRfcommDataReqStr[];
extern void rfcomm_data_req(void *, u8, void *);
extern int port_flow_control_user(void *);
extern u32 port_rfc_send_tx_data(void *port);


extern u8 sPortRfcClosedInOpeningStr[],sPortRfcClosedStateStr[];
extern void port_rfc_closed(struct t_port_info *p_port, u8 reason);


extern char sPortSelectMtuStr[];
#pragma push
#pragma opt_propagation off
extern void port_select_mtu(void *arg0);

#pragma pop
extern void port_release_port(void *arg0);


extern void *port_find_mcb_dlci_port(void *p_mcb, u8 dlci);


extern void *port_find_dlci_port(unsigned int dlci);


extern int port_flow_control_user(void *port);


extern int port_get_signal_changes(void *port, int oldSignals, int newSignals);


extern char sPortDataIndReachedHwStr[];
void RFCOMM_FlowReq(void *, u8, u8);
void rfc_send_credit(void *, u8, u8);
extern void port_flow_control_peer(void *p_port, s32 enable, u16 num_credits);


extern void RFCOMM_ConnectInd(BD_ADDR, UINT16, UINT16, UINT8);
extern void RFCOMM_ConnectCnf(u16, s16);
extern void RFCOMM_ConfigInd(u32, u8 *);
extern void RFCOMM_ConfigCnf_800910D4(u32, u8 *);
extern void RFCOMM_QoSViolationInd_800911DC(void);
extern void RFCOMM_DisconnectInd(u16, s32);
extern void RFCOMM_BufDataInd(u32, BT_HDR *);
extern void RFCOMM_CongestionStatusInd(UINT16, BOOLEAN);
extern void rfcomm_l2cap_if_init(void);


void *rfc_alloc_multiplexer_channel(u8 *, s8);
extern void RFCOMM_ConnectInd(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id);


#pragma push
#pragma opt_propagation off
extern void RFCOMM_ConnectCnf(u16 arg0, s16 arg1);

#pragma pop
extern void RFCOMM_ConfigInd(u32 arg0, u8 *arg1);


extern void RFCOMM_ConfigCnf_800910D4(u32 arg0, u8 *arg1);


extern void RFCOMM_QoSViolationInd_800911DC(void);


extern void RFCOMM_DisconnectInd(u16 arg0, s32 arg1);


extern s32 rfc_parse_data(void *, void *, u8 *);
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
extern void RFCOMM_BufDataInd(u32 lcid, BT_HDR *p_buf);

#pragma push
#pragma opt_common_subs off
extern void RFCOMM_CongestionStatusInd(UINT16 lcid, BOOLEAN is_congested);

#pragma pop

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
extern void rfcMxSmExecute(void *mcb, s32 event, s16 *eventData);


extern void rfc_mx_sm_state_idle(void *muxControlBlock, s32 event, void *eventData);


extern void rfc_mx_sm_state_wait_conn_cnf(void *muxCb, s32 event, void *eventData);


extern void rfc_mx_sm_state_configure(void *p_mcb, s32 event, void *p_data);


extern void rfc_mx_sm_sabme_wait_ua(void *p_mcb, s32 event, void *p_data);


extern void rfc_mx_sm_state_wait_sabme(void *p_mcb, s32 event, void *p_data);


extern void rfc_mx_sm_state_connected(void *arg0, s32 arg1, void *arg2);


extern void rfc_mx_sm_state_disc_wait_ua(void *muxCb, s32 event, void *eventData);


extern void rfc_port_sm_execute(void *p_port, u16 event, void *p_data);


extern void rfc_port_sm_state_closed(void *p_port, u16 event, void *p_data);


extern void rfc_port_sm_sabme_wait_ua(void *p_port, u16 event, void *p_data);


extern void rfc_port_sm_term_wait_sec_check(void *p_port, u16 event, void *p_data);


extern void rfc_port_sm_orig_wait_sec_check(void *port, u16 event, void *data);


extern void rfc_port_sm_opened(void *p_port, u16 event, void *p_data);


extern void rfc_port_sm_disc_wait_ua(void *p_port, s32 event, void *p_data);


void PORT_ParNegInd(void *, u8, u16, u8, u8);
void PORT_ParNegCnf(void *, u8, u16, u8, u8);
  void rfc_send_dm(void *, u8, BOOLEAN);
void rfc_port_timer_stop(void *);
void *port_find_mcb_dlci_port(void *, u8);
extern u8 sMxPnWhileDisconnectingStr[];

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

extern void rfc_process_l2cap_congestion(void *p_mcb, s32 is_congested);


extern void rfc_set_port_state(void *portState, void *frame);


extern void RFCOMM_DlcEstablishReq(void *p_mcb, u8 dlci);


extern void RFCOMM_ParNegReq(void *mcb, s32 dlci, s32 mtu);


extern void rfcommParNegRsp(void *p_mcb, u16 dlci, u16 mtu, u16 cl, u16 k, u16 a5, u16 a6);


extern void RFCOMM_ControlReq(void *p_mcb, u8 dlci, void *p_pars);


extern void RFCOMM_FlowReq(void *p_mcb, u8 dlci, u8 enable);


extern void RFCOMM_LineStatusReq(void *p_mcb, u8 dlci, u8 status);


extern void rfcommDlcReleaseReq(void *p_mcb, u8 dlci);


extern void rfcomm_data_req(void *p_mcb, u8 dlci, void *p_buf);


/* rfc_ts_frames.c's rfc_calc_fcs() (rfc_int.h's RFCOMM_*_FCS macros expand to
 * it); this auto unit links it under its map name. */
#define rfc_calc_fcs rfcCalcFcs

/* rfcdefs.h's RFCOMM_CR(initiator, is_command) for a response frame
 * (is_command == 0), with the two tests in the order this build emits them. */
#define RFCOMM_CR_RSP(initiator) ((((!(initiator) && 1) || ((initiator) && !1))) << 1)

extern void rfc_send_dm(void *p_mcb, u8 dlci, u8 pf);


typedef struct tRFC_MCB tRFC_MCB;

extern void rfc_send_buf_uih();


extern void rfc_send_pn(void *p_mcb, s32 dlci, s32 is_command, s32 mtu, s32 cl, s32 k);


extern void rfc_send_fcon(void *p_mcb, s32 is_command, void *unused);


extern void rfc_send_fcon_80093FDC(void *arg0, s32 arg1);


#pragma scheduling reset
extern void rfc_send_msc(void *p_mcb, s32 dlci, s32 is_command, u8 *p_pars);

extern void rfc_send_rls(void *p_mcb, u8 dlci, s32 isCommand, u8 lineStatus);


extern void rfc_send_rpn(void *p_mcb, s32 dlci, s32 is_command, u8 *p_pars, s32 mask);


#pragma scheduling on

extern void rfc_send_credit(void *p_mcb, UINT8 credits, UINT8 credit);


extern u8 rfc_validate_fcs();
extern char sBadLength1Str[];
__declspec(section ".sdata") extern char lbl_80559090[];
__declspec(section ".sdata") extern char lbl_80559098[];
extern s32 rfc_parse_data(void *arg0, void *arg1, u8 *arg2);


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

extern void rfc_process_mx_message(struct tRFC_MCB *p_rfc_mcb, BT_HDR *p_buf);


extern u8 rfcCalcFcs(u16 length, u8 *buffer);


#pragma push
#pragma scheduling on
extern u8 rfc_validate_fcs();

#pragma pop
extern char sRfcTimerStopStr[];
extern void *rfc_alloc_multiplexer_channel(u8 *addr, s8 is_initiator);


extern void rfc_release_multiplexer_channel(void *p_mcb);


extern void rfc_timer_stop(void *p_mcb);


extern char sRfcPortTimerStartStr[];
extern void rfc_port_timer_start(void *port, u16 timeout);


extern char sRfcPortTimerStopStr[];
extern void rfc_port_timer_stop(void *port);


extern void rfc_check_mcb_active(void *p_mcb);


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

extern char sRfcIncCreditStr[];             /* "rfc_inc_credit:%d" */
extern void rfc_inc_credit(struct t_port_info *p_port, u8 credit);


#define rfc_dec_credit rfc_spend_tx_credit /* BTE rfc_utils.c: spend one TX credit per sent UIH frame */
extern void rfc_spend_tx_credit(void *arg0);


extern void rfc_check_send_cmd(void *p_mcb, void *p_cmd);


extern char sSdpInitDiscoveryDbStr[];

extern void *sdpFindAttributeInRec(void **p_rec, u32 attr);


extern void *sdp_find_attribute(void *, u32, u32);

#define BTE_TRACE_LEVEL_OFFSET 0x4630 /* byte offset in btcb of the BTE trace/debug level */
#define BTE_TRACE_LEVEL_QUERY  0xFF    /* passed to leave the stored level unchanged (query only) */

extern u8 setBteTraceLevel(u8 level);


extern BOOLEAN find_uuid_in_seq(UINT8 *p, UINT32 seq_len, UINT8 *p_uuid, UINT16 uuid_len, int nest_level);

extern BOOLEAN find_uuid_in_seq(UINT8 *p, UINT32 seq_len, UINT8 *p_uuid, UINT16 uuid_len, int nest_level);


extern void *sdp_find_attribute(void *record, u32 firstId, u32 lastId);


extern char sSdpAddAttributeStr[];

extern char sSdpAddUuidSequenceStr[];

extern char sdpDeletingAttrLogStr[];

#pragma opt_propagation off

#pragma opt_propagation reset
extern void sdp_snd_service_search_req(tCONN_CB *p_ccb, u8 num_uuid, u8 *p_uuid_list);


extern void process_service_search_attr_rsp(tCONN_CB *, u8 *, u16);
extern UINT8 *save_attr_seq(tCONN_CB *, UINT8 *, UINT8 *);
extern void sdp_snd_service_search_req(tCONN_CB *, u8, u8 *);

extern void process_service_search_rsp(void *, UINT8 *, UINT16);
extern char sdpUnexpPduLogStr[];
extern void process_service_search_rsp(void *, UINT8 *, UINT16);
extern char sdpUnexpPduLogStr[];

extern char sdpRcvdServiceSearchRspNoMatchesStr[];
extern void process_service_search_rsp(void *p_ccb, UINT8 *p_reply, UINT16 len);


extern void process_service_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);


extern char sdpWrongTypeInAttrRspStr[];
extern void process_service_search_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);


extern void *add_record(); /* defined below: (tSDP_DISCOVERY_DB *p_db, BD_ADDR p_bda) */
/* This build's tSDP_DISCOVERY_DB was compiled with SDP_MAX_ATTR_FILTERS 12 (the
 * header uses 15), so its p_free_mem field sits at 0x68, not the header's 0x6C. */
#define DB_P_FREE_MEM(db) (*(UINT8 **)((UINT8 *)(db) + 0x68))
extern UINT8 *add_attr(UINT8 *, tSDP_DISCOVERY_DB *, tSDP_DISC_REC *, UINT16, tSDP_DISC_ATTR *, UINT8);
extern UINT8 *save_attr_seq(tCONN_CB *p_ccb, UINT8 *p, UINT8 *p_msg_end);


extern void *add_record(tSDP_DISCOVERY_DB *p_db, BD_ADDR p_bda);


#pragma push
#pragma optimization_level 3
extern UINT8 *add_attr(UINT8 *p, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_REC *p_rec, UINT16 attr_id, tSDP_DISC_ATTR *p_parent_attr, UINT8 nest_level);

#pragma pop

extern void sdp_connect_ind(u8 *addr, u16 cid, u16 psm, u8 status);


extern void sdp_connect_cfm(u16 cid, u16 result);


extern tCONN_CB *l2cu_find_lcb_by_handle_80099E54(UINT16);
extern void sdp_config_ind(u16 cid, void *config);


extern void sdp_config_cfm(u16 cid, u16 *p_cfg_result);


extern void sdp_disconnect_ind(u16 handle, u8 reason);


extern char sdpRcvdL2capDataUnknownCidStr[];
extern void (sdp_server_handle_client_req)(tCONN_CB *, BT_HDR *);
extern void sdp_data_ind(u16 l2cap_cid, void *p_msg);


extern void sdp_disconnect_cfm(u16 cid, u16 result);


#undef sdp_server_handle_client_req

extern void process_service_search(tCONN_CB *, UINT16, UINT16, UINT8 *);
static void process_service_attr_req(tCONN_CB *, UINT16, UINT16, UINT8 *, UINT8 *);
typedef struct { UINT8 pad0[0x26]; UINT8 data[0x450]; volatile UINT16 cont_off; } tCCB_CONT_VIEW;
static void process_service_search_attr_req(tCONN_CB *, UINT16, UINT16, UINT8 *, UINT8 *);
extern void sdp_server_handle_client_req(tCONN_CB *p_ccb, BT_HDR *p_msg);


extern void process_service_search(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req);


#pragma opt_common_subs off
extern void process_service_attr_req(tCONN_CB *arg0, UINT16 arg1, UINT16 arg2, UINT8 *arg3, UINT8 *arg4);

#pragma opt_common_subs reset
extern void process_service_search_attr_req(tCONN_CB *p_ccb, UINT16 trans_num,
                                               UINT16 param_len, UINT8 *p_req,
                                               UINT8 *p_req_end);


extern tCONN_CB *l2cu_find_lcb_by_handle_80099E54(UINT16 handle);


extern void sdp_deactivate_ccb(void *arg0);


#pragma unroll off

#pragma unroll reset

extern char sdpBuildNSendErrorLogStr[];
extern char sdpNoBufForErrMsgStr[];

/* stack/sdp/sdp_utils.c kept its static const sdp_base_uuid[] in .rodata: the
   Bluetooth SIG base UUID 00000000-0000-1000-8000-00805F9B34FB that 16- and
   32-bit UUIDs are expanded into before they are compared.  The game's symbols
   can't be renamed yet, so alias it here. */
#define sdp_base_uuid sdpBaseUuid

/* ---------------------------------------------------------------------------
 * Revolution SDK USB library (usb.c) internals.
 *
 * gUusbDeviceFd is the library's IOS heap handle (its static "hId"):
 * IUSB_OpenLib() creates the heap and every work buffer/control block below
 * is allocated from it.  usbErrPrefixStr is the pool holding this library's
 * debug format strings; USB_LOG()/USB_ERR() print "USB: "/"USB ERR: " and
 * then the string found at an offset in that pool.
 * ------------------------------------------------------------------------- */
#define usbHeapId gUusbDeviceFd
#define usbDebugStrings usbErrPrefixStr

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

extern void USB_LOG(const char *fmt, ...);


extern void USB_ERR(const char *fmt, ...);


extern s32 IUSB_OpenLib(void);


extern u32 uusbCloseNoop(void);


extern s32 _intBlkCtrlCb(s32 arg0, void *arg1);


extern s32 IOS_Open(const char *, s32);
extern s32 IUSB_OpenDeviceIds(const char *name, u16 vendorId, u16 productId, s32 *fd);


extern s32 gUusbDeviceFd;
extern s32 _intBlkCtrlCb(s32, void *);
extern void *iosAllocAligned(s32, u32, u32);
extern s32 iosFree(s32, void *);
extern s32 IOS_CloseAsync(s32, s32 (*)(s32, void *), void *);
extern s32 IUSB_CloseDeviceAsync(s32 device, void (*callback)(void), void *callbackArg);


extern s32 IOS_Ioctlv(s32, s32, s32, s32, void *);
extern s32 IOS_IoctlvAsync(s32, s32, s32, s32, void *, void *, void *);
extern s32 __IntrBlkMsgInt(s32 fd, u32 endpoint, u32 length, void *buffer, s32 ioctl, void (*callback)(void), void *callbackArg, s32 async);


extern s32 IUSB_ReadIntrMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                           void (*callback)(void), void* callbackArg);


extern s32 IUSB_ReadBlkMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                         void (*callback)(void), void* callbackArg);


#pragma use_lmw_stmw off

#pragma use_lmw_stmw reset

extern void __FreeDelayLine(void *);
extern void __BzeroDelayLines(void *);
extern BOOL __AllocDelayLine(AXFX_REVERBHI_EXP_FREE_VIEW *);
extern s32 __InitParams(void *);
extern BOOL AXFXReverbHiExpInit(void *arg0);


extern void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP_VIEW* fx);


#pragma use_lmw_stmw off
extern void AXFXReverbHiExpCallback(AXFX_BUFFERUPDATE_VIEW* update,
                             AXFX_REVERBHI_EXP_VIEW* fx);

#pragma use_lmw_stmw reset

extern BOOL __AllocDelayLine(AXFX_REVERBHI_EXP_FREE_VIEW *reverb);


extern void __BzeroDelayLines(void *arg0);


extern void __FreeDelayLine(void *arg0);


f64 powThunk(f64, f32);
u32 __cvt_fp2unsigned(f32);
extern u8 sReverbEarlyModeTable[];
extern f32 lbl_80560D58;
extern f32 lbl_80560D5C;
extern f32 lbl_80560D60;
extern f32 lbl_80560D64;
extern f32 lbl_80560D78;
extern f64 lbl_80560D80;
extern f32 lbl_80560D88;
extern f64 lbl_80560D90;
extern u8 sReverbCombAllpassTable[];
extern s32 __InitParams(void *arg0);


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

extern u8 WUDGetLinkNumber(void);


#pragma push
#pragma opt_propagation off
extern void wudAppCallback(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, u32 appId);

#pragma pop
extern void btaHhCoOpen(void);


extern char lbl_803140FC[];
extern char sUsbCloseFailureMsg[];
extern u32 gWudReady;
extern void btaHhCoClose(void);


void WUDStoredLinkKeyCallback(void *msg);
extern void *WUDiGetNewDevInfo(void);
extern const char sWudSourceFileName;
extern void WUDStoredLinkKeyCallback(void *msg);


extern u8 gWudStringTable[];
extern u8 gWudDevInfo[];

u8 WUDGetLinkNumber(void);
extern void wudBtEnableCallback(u32 event, u8 *data);


extern void btaDmSearchCallback(s32 searchEvent, void *arg);


extern s32 StartSyncDevice(u8 syncType, s8 syncLoopNum, BOOL syncSkipChecks);
#pragma push
#pragma scheduling on

#pragma pop
extern u32 euartEnabled;
extern char btmWrongDevHandleStr[];
extern void *jumptable_803159A0[];
extern u8 sDefaultDevClassBytes[];
extern u8 btaHhDebugStrings[];
extern char rfcTimerStartTimeoutLogStr[];
extern char btmScoConnReqNoOneWantsStr[];
extern void btsndHcicWriteInquiryMode(void *cmdBuf, u8 mode);


extern void btsndHcicWritePageScanType(void *pCmdBuf, u8 scanType);

