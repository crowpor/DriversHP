# Building the Driver

This driver is designed to be compiled as part of the **libfprint** source
tree (version ≥ 1.94).  It cannot be compiled as a standalone shared library
because it uses libfprint's internal (non-public) driver API.

---

## Prerequisites

### On Debian / Ubuntu

```bash
sudo apt update
sudo apt install \
    git meson ninja-build pkg-config \
    libglib2.0-dev libgusb-dev libnss3-dev \
    libgudev-1.0-dev gobject-introspection \
    libgirepository1.0-dev
```

### On Fedora / RHEL

```bash
sudo dnf install \
    git meson ninja-build pkg-config \
    glib2-devel libgusb-devel nss-devel \
    libgudev-devel gobject-introspection-devel
```

---

## Step 1 – Clone libfprint

```bash
git clone https://gitlab.freedesktop.org/libfprint/libfprint.git
cd libfprint
```

---

## Step 2 – Copy the driver files

Assuming you cloned libfprint next to this repository:

```bash
LIBFPRINT_DIR=../libfprint
cp driver/synaptics-00b7.h  $LIBFPRINT_DIR/libfprint/drivers/
cp driver/synaptics-00b7.c  $LIBFPRINT_DIR/libfprint/drivers/
```

---

## Step 3 – Register the driver in libfprint

Open `libfprint/libfprint/drivers/meson.build` and add the following inside
the `drivers` array (anywhere in the list is fine):

```meson
['synaptics_00b7', 'synaptics-00b7.c'],
```

Then open `libfprint/libfprint/drivers/driver_ids.h` (or the equivalent
registration file for the libfprint version you are using) and add:

```c
DRIVER (synaptics_00b7, FPI_TYPE_DEVICE_SYN00B7)
```

---

## Step 4 – Build

```bash
cd /path/to/libfprint
meson setup _build
ninja -C _build
```

A successful build produces `_build/libfprint/libfprint-2.so`.

---

## Step 5 – Install (optional)

```bash
sudo ninja -C _build install
sudo ldconfig
```

---

## Step 6 – Install udev rules

```bash
sudo cp /path/to/DriversHP/udev/60-synaptics-00b7.rules /lib/udev/rules.d/
sudo udevadm control --reload-rules
sudo udevadm trigger
```

Unplug and re-plug the device (or reboot) for the rules to take effect.

---

## Step 7 – Test

```bash
# Check that libfprint sees the device:
fprintd-list "$USER"

# Attempt an enroll (will fail with "not supported" until the protocol
# is implemented, but confirms the device is recognised):
fprintd-enroll
```

---

## Troubleshooting

| Symptom | Likely cause | Fix |
|---------|-------------|-----|
| Device not found by fprintd | udev rule not active | Re-run `udevadm trigger`; check `udevadm info /dev/bus/usb/...` |
| "Driver not found" in fprintd log | Driver not registered in meson.build | Re-check Step 3 |
| Build error: `fpi_device_get_usb_device` undeclared | Wrong libfprint version | Use libfprint ≥ 1.94 |
| "not supported" error | Expected – protocol not yet implemented | See docs/protocol-notes.md |

---

## See also

- [libfprint contributing guide](https://gitlab.freedesktop.org/libfprint/libfprint/-/blob/master/HACKING.md)
- [Writing a new libfprint driver](https://fprint.freedesktop.org/libfprint-dev/writing-drivers.html)
- `docs/protocol-notes.md` – current protocol research state
