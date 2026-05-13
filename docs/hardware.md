# Hardware: Synaptics Fingerprint Reader [HP G6]

## USB identification

| Field        | Value                                      |
|--------------|--------------------------------------------|
| Vendor ID    | `06CB` (Synaptics, Inc.)                   |
| Product ID   | `00B7`                                     |
| Device name  | `Synaptics, Inc. Fingerprint reader [HP G6]` |
| Sensor type  | `0x0D51` (self-reported during init)       |

The sensor type is reported by the device itself during initialisation.
It was identified during reverse-engineering attempts documented in
[python-validity issue #225](https://github.com/uunicorn/python-validity/issues/225).

## Affected hardware

The USB ID `06CB:00B7` with device string `[HP G6]` appears on the entire
HP EliteBook 8xx G6 platform:

| Model                | Fingerprint reader                    |
|----------------------|---------------------------------------|
| HP EliteBook 830 G6  | `06CB:00B7` Synaptics HP G6           |
| HP EliteBook 840 G6  | `06CB:00B7` Synaptics HP G6 (confirmed) |
| HP EliteBook 850 G6  | `06CB:00B7` Synaptics HP G6 (likely)  |

Confirmation: `lsusb` output from an HP EliteBook 840 G6 running Ubuntu 25.04
shows `ID 06cb:00b7 Synaptics, Inc. Fingerprint reader [HP G6]` (see the
reverse-engineering blog referenced below).

## Checking your device

Run the following to confirm the fingerprint reader is present:

```bash
lsusb | grep -i "06cb"
```

Expected output:
```
Bus 001 Device 004: ID 06cb:00b7 Synaptics, Inc. Fingerprint reader [HP G6]
```

To see full USB descriptor details:
```bash
lsusb -v -d 06cb:00b7 2>/dev/null
```

## Driver support status

| Framework          | Status            | Notes                                             |
|--------------------|-------------------|---------------------------------------------------|
| libfprint (built-in synaptics) | ❌ Not supported | Device listed as "known unsupported" |
| python-validity    | ❌ Not supported  | Sensor type 0xD51 ≠ 0x199; 5 patch attempts failed |
| synaTudor          | ❌ Not supported  | Targets 06CB:00BE (Tudor family) only             |
| **This driver**    | 🚧 Scaffold only  | Protocol not yet implemented                      |

The device was added to the systemd `60-autosuspend-fingerprint-reader.hwdb`
under the "known unsupported" section, meaning the kernel's power management
is configured to leave the device powered on but no driver claim is made.

## Related upstream issue

The libfprint issue tracking this device is:
**https://gitlab.freedesktop.org/libfprint/libfprint/-/issues/274**

## Physical characteristics

- Form factor: Integrated in palm rest (press-type sensor)
- Connection: USB (internal, non-removable)
- Windows driver: Synaptics SMBus driver + SCM/SecureConnect firmware
- Autosuspend: Disabled by udev rule (device cannot wake cleanly from suspend
  without a working driver)

## References

- [python-validity issue #225](https://github.com/uunicorn/python-validity/issues/225) –
  failed attempt to add 06CB:00B7 support; sensor type 0xD51 identified
- [SpencerLommel RE blog, Part 1](https://github.com/SpencerLommel/spencer-portfolio) –
  USB capture setup on HP EliteBook 840 G6; libfprint issue #274 reference
- [jacklipton/synaptics-06cb-00bb-captures](https://github.com/jacklipton/synaptics-06cb-00bb-captures) –
  protocol captures for the related 06CB:00BB "Metallica" sensor; TLS 1.2 / SGX
- [systemd hwdb](https://github.com/systemd/systemd/blob/main/hwdb.d/60-autosuspend-fingerprint-reader.hwdb) –
  official list of supported/unsupported fingerprint USB IDs
