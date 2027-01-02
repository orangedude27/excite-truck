# L2CAP channel state machine (CSM) dispatch

# L2CAP channel state machine dispatch

Every L2CAP channel (CCB) carries its state machine position in `chnl_state`
(+0x04 of the channel control block, a `tL2C_CHNL_STATE`). Events reaching a
channel go through [l2c\_csm\_dispatch](../src/auto/text_80089E20.c "[[l2c_csm_dispatch]]"), which reads that field and calls the
handler for the current state:

| state (value) | handler |
|---|---|
| `CST_CLOSED` (0) | `l2c_csm_closed` |
| `CST_ORIG_W4_SEC_COMP` (1) | `l2c_csm_orig_w4_sec_comp` |
| `CST_TERM_W4_SEC_COMP` (2) | `l2c_csm_term_w4_sec_comp` |
| `CST_W4_L2CAP_CONNECT_RSP` (3) | `l2c_csm_w4_l2cap_connect_rsp` |
| `CST_W4_L2CA_CONNECT_RSP` (4) | `l2c_csm_w4_l2ca_connect_rsp` |
| `CST_CONFIG` (5) | `l2c_csm_config` |
| `CST_OPEN` (6) | `l2c_csm_open` |
| `CST_W4_L2CAP_DISCONNECT_RSP` (7) | `l2c_csm_w4_l2cap_disconnect_rsp` |
| `CST_W4_L2CA_DISCONNECT_RSP` (8) | `l2c_csm_w4_l2ca_disconnect_rsp` |

States 3/4 and 7/8 are the two halves of each handshake: one side waits for
the peer's L2CAP response, the other waits for the upper layer's confirmation.
The numbering matches `l2c_int.h`'s `tL2C_CHNL_STATE`, so the header's enum
names are used directly. An unrecognized state falls through to `default` and
the event is dropped.

The dispatch is a plain switch in this build (no jump table at the call site
in the matched code); the state handlers themselves live in the same unit as
the dispatcher.
