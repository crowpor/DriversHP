# meson.build for the synaptics-00b7 driver
#
# This build file is designed to be placed inside the libfprint source tree at:
#   libfprint/drivers/synaptics_00b7/
# and referenced from libfprint/drivers/meson.build.
#
# Alternatively, with the top-level meson.build in this repository, the
# libfprint source tree is fetched automatically as a subproject.
# See docs/building.md for full instructions.

driver_synaptics_00b7_sources = files(
  'synaptics-00b7.c',
  'synaptics-00b7.h',
)

# The driver is compiled into the libfprint shared library as an object file.
# Add this to the `drivers` array in libfprint/drivers/meson.build:
#
#   if get_option('driver-synaptics-00b7')
#     drivers += driver_synaptics_00b7_sources
#   endif
