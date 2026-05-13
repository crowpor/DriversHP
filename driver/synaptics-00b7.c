/*
 * Synaptics Fingerprint Driver for HP EliteBook G6 Series
 * USB ID: 06CB:00B7  ("Synaptics, Inc. Fingerprint reader [HP G6]")
 *
 * Copyright (C) 2024 Contributors
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * IMPORTANT: This driver is a WORK IN PROGRESS / SCAFFOLD.
 *
 * Background
 * ----------
 * The HP EliteBook 830/840/850 G6 fingerprint reader uses a Synaptics sensor
 * that self-reports type 0x0D51.  Despite the vendor sharing the same USB
 * VID (06CB) as the sensors handled by the libfprint "synaptics" driver and
 * python-validity, this particular device is NOT compatible with those
 * protocols.  Five independent patch attempts to alias it to the known
 * 0x0199 profile all failed (see python-validity issue #225).
 *
 * What this file provides
 * -----------------------
 * A compilable libfprint 2.x driver skeleton that:
 *   1. Registers USB ID 06CB:00B7 with libfprint.
 *   2. Claims the USB interface on open().
 *   3. Releases it on close().
 *   4. Returns FP_DEVICE_ERROR_NOT_SUPPORTED for enroll/verify/identify
 *      until the actual protocol is reverse-engineered and implemented.
 *
 * All placeholder TODO sections are clearly marked.
 *
 * Contributing
 * ------------
 * To add real protocol support, capture USB traffic while the device is used
 * on Windows (see tools/capture-usb.sh), then fill in the TODO sections.
 * The related libfprint upstream issue is:
 *   https://gitlab.freedesktop.org/libfprint/libfprint/-/issues/274
 */

#define FP_COMPONENT "synaptics_00b7"

#include "synaptics-00b7.h"

/* -------------------------------------------------------------------------
 * Private device state structure
 *
 * Embedded inside FpiDeviceSyn00b7 via G_DEFINE_FINAL_TYPE.
 * -------------------------------------------------------------------------
 */
struct _FpiDeviceSyn00b7 {
    FpDevice  parent;       /* must be first member                        */

    SynState  state;        /* current driver state machine position       */
    guint32   fw_version;   /* firmware version reported by device (TODO)  */
    guint16   sensor_type;  /* sensor type reported by device (expect D51) */
};

G_DEFINE_FINAL_TYPE (FpiDeviceSyn00b7, fpi_device_syn00b7, FP_TYPE_DEVICE)

/* -------------------------------------------------------------------------
 * USB device-ID table
 * -------------------------------------------------------------------------
 */
static const FpIdEntry id_table[] = {
    { .vid = SYNAPTICS_VENDOR_ID, .pid = SYNAPTICS_00B7_PID },
    { .vid = 0,                   .pid = 0                  }, /* sentinel */
};

/* -------------------------------------------------------------------------
 * Forward declarations
 * -------------------------------------------------------------------------
 */
static void dev_open     (FpDevice *device);
static void dev_close    (FpDevice *device);
static void dev_enroll   (FpDevice *device);
static void dev_verify   (FpDevice *device);
static void dev_identify (FpDevice *device);

/* -------------------------------------------------------------------------
 * Helper – error for unimplemented operations
 * -------------------------------------------------------------------------
 */
static GError *
not_implemented_error (const gchar *op)
{
    return fpi_device_error_new_msg (
        FP_DEVICE_ERROR_NOT_SUPPORTED,
        "Operation '%s' is not yet implemented for Synaptics HP G6 "
        "(06CB:00B7, sensor type 0x%04X).  The USB protocol for this "
        "sensor has not been reverse-engineered.  "
        "See docs/protocol-notes.md and "
        "https://gitlab.freedesktop.org/libfprint/libfprint/-/issues/274",
        op, SYN_SENSOR_TYPE_EXPECTED);
}

/* -------------------------------------------------------------------------
 * dev_open  – claim the USB interface and (TODO) query firmware info
 * -------------------------------------------------------------------------
 */
static void
dev_open (FpDevice *device)
{
    FpiDeviceSyn00b7 *self       = FPI_DEVICE_SYN00B7 (device);
    GUsbDevice       *usb_device = fpi_device_get_usb_device (device);
    GError           *error      = NULL;

    fp_dbg ("Opening Synaptics HP G6 (06CB:00B7)");

    /*
     * Claim interface 0 explicitly.  libfprint does NOT auto-claim
     * interfaces; each driver is responsible for claiming and releasing.
     * (This matches the pattern used by other libfprint USB drivers such
     * as drivers/aes2501.c and drivers/vfs5011.c.)
     */
    if (!g_usb_device_claim_interface (usb_device,
                                       SYN_INTERFACE,
                                       G_USB_DEVICE_CLAIM_INTERFACE_BIND_KERNEL_DRIVER,
                                       &error)) {
        g_prefix_error (&error,
                        "Failed to claim USB interface %d: ",
                        SYN_INTERFACE);
        fpi_device_open_complete (device, error);
        return;
    }

    self->state = SYN_STATE_IDLE;

    /*
     * TODO: Implement device initialisation / firmware query here.
     *
     * On Windows, the Synaptics driver sends an initialisation command
     * sequence immediately after opening the device.  The exact bytes
     * must be determined by capturing USB traffic with USBPcap / Wireshark
     * on Windows (see tools/capture-usb.sh).
     *
     * Sketch of what this section might look like once the protocol is
     * known (all bytes are placeholders):
     *
     *   FpiUsbTransfer *t;
     *   guint8 cmd_get_info[] = { 0x??, 0x??, ... };
     *
     *   t = fpi_usb_transfer_new (device);
     *   fpi_usb_transfer_fill_bulk (t, SYN_EP_OUT,
     *                               cmd_get_info, sizeof (cmd_get_info));
     *   fpi_usb_transfer_submit (t, SYN_USB_TIMEOUT_MS, NULL,
     *                            open_init_cb, self);
     *   return;   // complete asynchronously inside open_init_cb
     *
     * After getting the response, verify self->sensor_type equals
     * SYN_SENSOR_TYPE_EXPECTED (0x0D51).
     */

    fp_dbg ("Device opened (protocol stub – no USB communication performed)");
    fpi_device_open_complete (device, NULL);
}

/* -------------------------------------------------------------------------
 * dev_close  – release the USB interface
 * -------------------------------------------------------------------------
 */
static void
dev_close (FpDevice *device)
{
    GUsbDevice *usb_device = fpi_device_get_usb_device (device);
    GError     *error      = NULL;

    fp_dbg ("Closing Synaptics HP G6 (06CB:00B7)");

    /*
     * TODO: If the real open() starts any background transfers or timers,
     * cancel them here before releasing the interface.
     */

    if (!g_usb_device_release_interface (usb_device, SYN_INTERFACE,
                                         0, &error)) {
        /* Log but don't propagate – the device is going away regardless. */
        fp_warn ("Failed to release USB interface: %s", error->message);
        g_clear_error (&error);
    }

    fpi_device_close_complete (device, NULL);
}

/* -------------------------------------------------------------------------
 * dev_enroll  – capture multiple finger images and store a template
 * -------------------------------------------------------------------------
 */
static void
dev_enroll (FpDevice *device)
{
    /*
     * TODO: Implement fingerprint enrollment.
     *
     * Typical Synaptics MoH enroll flow (adapt once protocol is known):
     *
     *   1. Send an "enroll begin" command to the sensor.
     *   2. Loop SYN_NR_ENROLL_STAGES times:
     *      a. Wait for the user to place their finger (fpi_device_report_finger_status).
     *      b. Send a "capture" command; receive the image/feature data.
     *      c. Call fpi_device_enroll_progress() with the stage index.
     *      d. Ask the user to lift their finger.
     *   3. Send an "enroll commit" command with all captured data.
     *   4. Call fpi_device_enroll_complete() with the resulting FpPrint.
     */

    fp_err ("dev_enroll: protocol not yet implemented for 06CB:00B7");
    fpi_device_enroll_complete (device, NULL, not_implemented_error ("enroll"));
}

/* -------------------------------------------------------------------------
 * dev_verify  – capture one image and compare against a stored template
 * -------------------------------------------------------------------------
 */
static void
dev_verify (FpDevice *device)
{
    /*
     * TODO: Implement fingerprint verification.
     *
     * Typical flow:
     *   1. Send a "verify begin" command.
     *   2. Wait for finger placement.
     *   3. Capture image / feature data.
     *   4. Compare on-host or retrieve match result from device.
     *   5. Call fpi_device_verify_complete (FPI_MATCH_SUCCESS / FAIL).
     */

    fp_err ("dev_verify: protocol not yet implemented for 06CB:00B7");
    fpi_device_verify_complete (device,
                                FPI_MATCH_ERROR,
                                NULL,
                                not_implemented_error ("verify"));
}

/* -------------------------------------------------------------------------
 * dev_identify  – match against a list of stored templates
 * -------------------------------------------------------------------------
 */
static void
dev_identify (FpDevice *device)
{
    /*
     * TODO: Implement fingerprint identification.
     *
     * Similar to verify but iterates over all enrolled prints and returns
     * the matching one (if any) via fpi_device_identify_complete().
     */

    fp_err ("dev_identify: protocol not yet implemented for 06CB:00B7");
    fpi_device_identify_complete (device,
                                  NULL,
                                  NULL,
                                  not_implemented_error ("identify"));
}

/* -------------------------------------------------------------------------
 * GObject instance / class initialisation
 * -------------------------------------------------------------------------
 */

static void
fpi_device_syn00b7_init (FpiDeviceSyn00b7 *self)
{
    self->state = SYN_STATE_UNINITIALIZED;
}

static void
fpi_device_syn00b7_class_init (FpiDeviceSyn00b7Class *klass)
{
    FpDeviceClass *dev_class = FP_DEVICE_CLASS (klass);

    dev_class->id               = "synaptics_00b7";
    dev_class->full_name        = "Synaptics Fingerprint Reader [HP G6] (06CB:00B7)";
    dev_class->type             = FP_DEVICE_TYPE_USB;
    dev_class->id_table         = id_table;
    dev_class->scan_type        = FP_SCAN_TYPE_PRESS;
    dev_class->nr_enroll_stages = SYN_NR_ENROLL_STAGES;

    dev_class->open             = dev_open;
    dev_class->close            = dev_close;
    dev_class->enroll           = dev_enroll;
    dev_class->verify           = dev_verify;
    dev_class->identify         = dev_identify;
}
