#!/usr/bin/env bash
# tools/capture-usb.sh
#
# Helper script for capturing USB traffic from the Synaptics HP G6
# fingerprint reader (06CB:00B7) on Linux.
#
# This captures ALL USB traffic on the bus that contains the fingerprint
# reader and writes it to a pcap file for analysis in Wireshark.
#
# Prerequisites:
#   sudo apt install usbmon wireshark-common
#   # or load the usbmon module manually:
#   sudo modprobe usbmon
#
# Usage:
#   sudo bash tools/capture-usb.sh [output.pcapng]
#
# After capturing, open the file in Wireshark and filter by:
#   usb.idVendor == 0x06cb && usb.idProduct == 0x00b7
#
# For Windows captures (recommended – captures the real driver traffic):
#   Install USBPcap (https://desowin.org/usbpcap/) and Wireshark on Windows,
#   then exercise the fingerprint reader and save the capture as a .pcapng.
#   Focus on:
#     1. First ~1 second after plugging in / driver load (init sequence)
#     2. A full enroll session (finger placed + confirmed)
#     3. A full verify session (finger placed + result returned)

set -euo pipefail

VENDOR="06cb"
PRODUCT="00b7"
OUTFILE="${1:-synaptics-00b7-capture-$(date +%Y%m%d-%H%M%S).pcapng}"

# ---- Locate the USB bus that contains the device --------------------------

BUS=$(lsusb | awk -v v="$VENDOR" -v p="$PRODUCT" \
      'tolower($0) ~ "id "v":"p { match($0,/Bus ([0-9]+)/,a); print a[1] }')

if [[ -z "$BUS" ]]; then
    echo "ERROR: Device $VENDOR:$PRODUCT not found. Is it plugged in?"
    lsusb | grep -i "06cb" || echo "(no Synaptics devices visible at all)"
    exit 1
fi

echo "Found $VENDOR:$PRODUCT on USB bus $BUS"
echo "Writing capture to: $OUTFILE"
echo "Press Ctrl-C to stop."
echo ""
echo "While capturing, exercise the fingerprint reader (enroll / verify)."
echo ""

# Check that usbmon is available
if [[ ! -e "/dev/usbmon${BUS}" ]]; then
    echo "usbmon device /dev/usbmon${BUS} not found."
    echo "Load the module with:  sudo modprobe usbmon"
    exit 1
fi

# Capture with tcpdump (writes pcap-ng compatible output)
tcpdump -i "usbmon${BUS}" -w "$OUTFILE"

echo ""
echo "Capture saved to $OUTFILE"
echo "Open in Wireshark and filter:  usb.idVendor == 0x06cb && usb.idProduct == 0x00b7"
