project(
  'synaptics-00b7-driver',
  'c',
  version : '0.1.0',
  license : 'LGPL-2.1-or-later',
  meson_version : '>= 0.59',
  default_options : [
    'buildtype=debugoptimized',
    'warning_level=2',
  ],
)

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------

# libfprint-2 (>= 1.94) is required to compile the driver.
# On Debian/Ubuntu:  apt install libfprint-2-dev
# On Fedora:         dnf install libfprint-devel
libfprint = dependency('libfprint-2', version : '>= 1.94',
                        required : false)

gusb    = dependency('gusb',    required : false)
glib    = dependency('glib-2.0', version : '>= 2.56')

if not libfprint.found()
  message('''
  ──────────────────────────────────────────────────────────────────────────
  libfprint-2-dev (>= 1.94) was NOT found on this system.

  This project is a driver PATCH for libfprint, not a standalone library.
  To build the driver you must either:

    (a) Install libfprint development headers:
          sudo apt install libfprint-2-dev        # Debian / Ubuntu
          sudo dnf install libfprint-devel         # Fedora

    (b) Build libfprint from source and apply the driver files manually:
          See docs/building.md for step-by-step instructions.
  ──────────────────────────────────────────────────────────────────────────
  ''')
endif

# ---------------------------------------------------------------------------
# Summary
# ---------------------------------------------------------------------------

summary({
  'Driver'         : 'Synaptics HP G6 (06CB:00B7)',
  'Sensor type'    : '0x0D51 (reverse-engineering in progress)',
  'libfprint-2'    : libfprint.found() ? libfprint.version() : 'NOT FOUND – see above',
  'Status'         : 'SCAFFOLD – protocol not yet implemented',
}, section : 'synaptics-00b7 driver')

subdir('driver')
subdir('udev')
