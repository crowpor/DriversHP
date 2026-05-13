/*
 * Synaptics Fingerprint Driver for HP EliteBook G6 Series
 * USB ID: 06CB:00B7  ("Synaptics, Inc. Fingerprint reader [HP G6]")
 *
 * Copyright (C) 2024 Contributors
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * IMPORTANT: This driver is a WORK IN PROGRESS / SCAFFOLD.
 * The USB protocol for sensor type 0x0D51 (this device) has not been
 * fully reverse-engineered.  All USB command bytes are placeholders.
 * See docs/protocol-notes.md for the current state of knowledge.
 */

#pragma once

#include "drivers_api.h"   /* provided by the libfprint source tree */

G_BEGIN_DECLS

/* ---- USB identifiers --------------------------------------------------- */

#define SYNAPTICS_VENDOR_ID     0x06CB
#define SYNAPTICS_00B7_PID      0x00B7

/* ---- USB interface / endpoints ----------------------------------------- */

#define SYN_INTERFACE           0

/*
 * TODO: Confirm endpoint addresses with a USB capture on the real device.
 * The values below are educated guesses based on other Synaptics sensors
 * (e.g. 06CB:00BD used by the upstream libfprint synaptics driver).
 * See tools/capture-usb.sh for capture instructions.
 */
#define SYN_EP_OUT  0x01    /* Bulk OUT – host sends commands to device  */
#define SYN_EP_IN   0x81    /* Bulk IN  – device sends responses to host */

/* ---- Known sensor characteristics -------------------------------------- */

/*
 * The device self-reports sensor type 0x0D51.
 * Source: python-validity issue #225
 *   https://github.com/uunicorn/python-validity/issues/225
 *
 * This type is NOT handled by any known open-source driver and is
 * incompatible with:
 *   0x0199 – 06CB:009A (python-validity)
 *   Prometheus Match-on-Host – 06CB:00BD+ (libfprint synaptics driver)
 *   Tudor sensors – 06CB:00BE   (synaTudor / libfprint-tod)
 *
 * Related open issue in libfprint:
 *   https://gitlab.freedesktop.org/libfprint/libfprint/-/issues/274
 */
#define SYN_SENSOR_TYPE_EXPECTED  0x0D51

/* Number of enrollment stages used by HP Synaptics sensors */
#define SYN_NR_ENROLL_STAGES      8

/* USB operation timeout in milliseconds */
#define SYN_USB_TIMEOUT_MS        3000

/* Maximum single USB transfer buffer (in bytes) */
#define SYN_MAX_BUF               65536

/* ---- Driver state machine ----------------------------------------------- */

typedef enum {
    SYN_STATE_UNINITIALIZED = 0,  /* before dev_open() completes            */
    SYN_STATE_IDLE,               /* device open, waiting for operation     */
    SYN_STATE_ENROLLING,          /* capture loop running for enrollment    */
    SYN_STATE_VERIFYING,          /* capture loop running for verification  */
    SYN_STATE_IDENTIFYING,        /* capture loop running for identification */
    SYN_STATE_ERROR,              /* unrecoverable error; close required    */
} SynState;

/* ---- GObject type boilerplate ------------------------------------------ */

#define FPI_TYPE_DEVICE_SYN00B7  (fpi_device_syn00b7_get_type ())
G_DECLARE_FINAL_TYPE (FpiDeviceSyn00b7, fpi_device_syn00b7,
                      FPI, DEVICE_SYN00B7, FpDevice)

G_END_DECLS
