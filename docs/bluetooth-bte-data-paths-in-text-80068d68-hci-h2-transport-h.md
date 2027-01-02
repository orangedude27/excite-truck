# Bluetooth (BTE) data paths in text_80068D68_: HCI H2 transport, HID reports, RFCOMM frames

# Bluetooth (BTE) data paths in `main/auto/text_80068D68_`

This unit carries the prebuilt Broadcom BTE stack (HCI/H2 transport, HID host, L2CAP,
RFCOMM, SDP) plus the game's WUD glue.  This page covers how bytes move in and out of it:
the HCI H2 receive pump, the HID report sender and the RFCOMM frame parser.  The WUD side
of the unit (paired-device import, init/shutdown fibers) is described in
[WUD Bluetooth init: importing paired devices from System Configuration](wud-bluetooth-init-importing-paired-devices-from-system-conf.md "[[page:wud-bluetooth-init-importing-paired-devices-from-system-conf]]").

## HCI H2 receive pump

[hcisu\_h2\_receive\_msg](../src/revolution/BTE/hcisu_h2.c "[[hcisu_h2_receive_msg]]") is called with a byte count and `&hcisu_h2_cb`; it does nothing
unless the control block's byte at `+0x1E` is 2 (transport open — the open/close paths set
it to 2 and 0).  It then reads **one byte at a time** through `usbBtHciRead` and runs a
per-channel state machine (`state = ctrl + channel`, the state byte is at `+0x1A`):

| state | meaning |
|---|---|
| 0 | idle: allocate a GKI pool buffer for the packet type just seen, stamp the type word and start the header |
| 1 | header: collect the fixed HCI header, then the 1- or 2-byte L2CAP-style length for the ACL channel |
| 2 | no buffer could be allocated: swallow the payload byte by byte until it drains |
| 3 | body: read the remaining payload straight into the buffer with one `usbBtHciRead` call |
| 4 | oversized/invalid packet: discard its remaining bytes one at a time |

The channel index (0..2) selects the pool and the type code (`state+0x14`), and the type
code indexes two `.sdata2` tables captured from the original: `gHcisuTypeMarkers` holds the
u16 word stamped at `BT_HDR` offset 0 (0x0013/0x0011/0x0012/0x0010 for types 1..4) and
`gHcisuTypeLengths` the fixed header length to collect (3/4/3/2 for types 1..4).  With the
type codes the state machine assigns (channel 0 -> 4, 1 -> 2, 2 -> 3) the header lengths come
out as 2, 4 and 3 bytes, i.e. an HCI event header, an ACL header and an SCO header.

A completed packet is handed to the HCI task with
`GKI_send_msg(hcisu_h2_cb.at_0x1F, 0, pkt)` and the slot cleared; the function returns the
number of bytes it consumed.  The transmit direction is [hcisu\_h2\_send\_msg\_now](../src/revolution/BTE/hcisu_h2.c "[[hcisu_h2_send_msg_now]]"), which
builds the H2 header in front of the queued message.

## HID report sender

[hidh\_conn\_snd\_data](../src/revolution/BTE/hidh_conn.c "[[hidh_conn_snd_data]]") sends a report to one device (control block `hidHostCb + handle*0x34`).
It picks the destination CID — `+0x14` for transaction types 1-9, `+0x16` for type 0xA — and
refuses with 8 when the block's `+0x11` bit 0x20 is set.  It then writes an 8-byte-offset HID
header (message type nibble and parameter), an optional report id and an optional 1- or 2-byte
DATA prefix, and transmits in fragments of `dev+0x18 - 1` bytes: the remainder of the caller's
buffer is copied into freshly allocated pool buffers, the transaction type is rewritten to
0xB for the continuation fragments, and a new buffer starts with `fragPending` set when a
fragment came out exactly full.  Returns 0 on success, 3 when a buffer can't be allocated, 5
for an unsupported transaction type, 8 when the channel is down or the L2CAP write fails.

## RFCOMM frame parsing and port lookup

[rfc\_parse\_data](../src/revolution/BTE/rfc_ts_frames.c "[[rfc_parse_data]]") decodes one received RFCOMM frame in place: address octet (DLCI in the low
6 bits, command/response bit), control octet with its EA bits, then the 1- or 2-octet length
field (an extra octet is read when the first EA bit is 0).  The header — plus the credit octet
when a UIH frame carries the P/F bit — is trimmed off the `BT_HDR` (its length and offset
fields are adjusted), the frame check sequence is validated against the start of the frame and
the control field dispatches the result: SABM 0x2F -> 0, UA 0x63 -> 1, DM 0x0F -> 2,
DISC 0x43 -> 3, UIH 0xEF -> 4, with 0x32 returned for a malformed frame, a bad FCS or a
credit-flow violation.

[RFCOMM\_DisconnectInd](../src/revolution/BTE/rfc_l2cap_if_2.c "[[RFCOMM_DisconnectInd]]") maps an LCID to its port: RFCOMM ports live in the 10-entry pointer
table at `lbl_803C4828 + 0x3C`, indexed by `lcid - 0x40`, and a slot only counts when the
port's own LCID at `+0x68` still matches.  It answers the peer with `L2CA_DisconnectRsp` when
the disconnect carried a non-zero result, then dispatches event 0xE to the multiplexer state
machine (`rfcMxSmExecute`).

## ACL link lookup

[BTM\_GetHCIConnHandle](../src/revolution/BTE/btm_acl.c "[[BTM_GetHCIConnHandle]]") scans the four ACL link control blocks (stride 0x11C from
`btmControlBlock + 0x34`), matching the in-use byte at `+0x119` and the 6-byte BD_ADDR at
`+8`; it returns the HCI handle stored at the block start, or 0xFFFF when no link matches.
