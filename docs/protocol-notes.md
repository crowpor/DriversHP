# Protocol Notes: Synaptics 06CB:00B7

This document collects everything known (and unknown) about the USB protocol
used by the Synaptics fingerprint sensor in HP EliteBook G6 laptops.

---

## What is known

### Sensor type

The device self-reports **sensor type `0x0D51`** during initialisation.
This was discovered when a user tried to patch python-validity to support
the device and found that a firmware query returned `0x0D51` instead of the
expected `0x0199` used by the already-supported `06CB:009A` sensor.

Source: [python-validity #225](https://github.com/uunicorn/python-validity/issues/225)

### USB topology

- **Interface:** 0  
- **Endpoints:** Likely Bulk IN (`0x81`) and Bulk OUT (`0x01`), based on
  analogy with other Synaptics USB sensors. **Must be verified** with a
  USB capture (see tools/capture-usb.sh).

### Related sensor families

The `06CB` vendor namespace covers several distinct sensor families:

| PID range     | Family name          | Protocol               | Driver                    |
|---------------|----------------------|------------------------|---------------------------|
| `009A`        | Validity (rebranded) | VFS/Validity binary    | python-validity           |
| `00BD`-`01A0` | Prometheus MoH       | Synaptics MoH binary   | libfprint `synaptics`     |
| `00BB`        | Metallica            | TLS 1.2 + Intel SGX    | No open-source driver     |
| `00BE`        | Tudor                | Tudor binary (via DLL) | synaTudor (libfprint-tod) |
| **`00B7`**    | **Unknown**          | **Unknown**            | **This project**          |

`06CB:00B7` does NOT belong to the Prometheus MoH family (sensor type mismatch)
and is unlikely to use the Tudor protocol (different PID range). The closest
relative by PID proximity is the "Metallica" family (`00BB`), but this has
**not** been confirmed.

---

## What is NOT known

- **USB command set:** No USB captures from a Windows driver session have been
  published for this device.
- **Initialisation sequence:** Which control/bulk transfers the Windows driver
  sends immediately after opening the device.
- **Image capture protocol:** How to trigger a fingerprint scan and retrieve
  image or feature data.
- **Template storage:** Whether templates are stored on the host or on-device.
- **Security channel:** Whether this device uses a TLS/SGX handshake similar
  to the `06CB:00BB` "Metallica" sensor. If it does, a matching SGX enclave
  would be required, which is a significant barrier to open-source support.

---

## Failed reverse-engineering attempts

### python-validity aliases (2022–2024)

Five patch attempts were made in [python-validity issue #225](https://github.com/uunicorn/python-validity/issues/225):

1. Added `06CB:00B7` to `SupportedDevices` with the `009A` firmware profile.
   **Result:** Device opened but sensor init returned type `0xD51`, not `0x199`.

2. Aliased sensor type `0xD51 → 0x199` in firmware selection logic.
   **Result:** Firmware blob loaded but USB transfers returned error codes.

3. Forced `blobs_9a` firmware with `0xD51` sensor type passthrough.
   **Result:** Device reported "unsupported sensor type" and disconnected.

4. Used the Prometheus MoH capture program with `0xD51` sensor.
   **Result:** Timeout waiting for image data.

5. Combined aliases (type + firmware + capture program).
   **Result:** USB transfer completed but returned garbage/empty data.

**Conclusion:** `06CB:00B7` requires its own protocol implementation.
It is not a profile swap away from any currently supported sensor.

---

## Active reverse-engineering effort

**SpencerLommel** published "Reverse Engineering a Synaptics Fingerprint Sensor,
Part 1" (HP EliteBook 840 G6, Ubuntu 25.04).  That article covers:
- USB capture setup using Wireshark + USBPcap on Windows
- Confirming the USB ID is `06cb:00b7`
- Referencing libfprint issue #274

Part 2 (actual protocol analysis) had not been published at the time this
document was written.

---

## Recommended next steps

1. **Capture USB traffic** while the Synaptics driver is in use on Windows.
   Use the script in `tools/capture-usb.sh` or follow SpencerLommel's guide.
   Key operations to capture:
   - Device open (first few seconds after Windows driver loads)
   - Fingerprint enroll (complete session)
   - Fingerprint verify (complete session)

2. **Analyse the captures** to identify:
   - The initialisation command sequence (what the host sends first)
   - The sensor query response (should contain sensor type `0x0D51`)
   - The capture trigger command
   - The image/feature data format

3. **Implement** the identified commands in `driver/synaptics-00b7.c` in the
   TODO sections and add real `FpiUsbTransfer` calls.

4. **Test** using the `fprintd-enroll` and `fprintd-verify` tools, and submit
   a patch to libfprint upstream once working.

---

## Useful tools and references

- `lsusb -v -d 06cb:00b7` – dump full USB descriptor
- `usbmon` / Wireshark USB – capture USB traffic on Linux
- USBPcap + Wireshark – capture USB traffic on Windows (recommended)
- [libfprint issue #274](https://gitlab.freedesktop.org/libfprint/libfprint/-/issues/274)
- [python-validity issue #225](https://github.com/uunicorn/python-validity/issues/225)
- [jacklipton/synaptics-06cb-00bb-captures](https://github.com/jacklipton/synaptics-06cb-00bb-captures)
