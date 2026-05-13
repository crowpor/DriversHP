# udev subdirectory – minimal meson.build
# Installs the udev rules file when building with meson.

# Query the udev rules directory from pkg-config so the install path is
# correct on all distributions (Debian: /lib/udev/rules.d, others may differ).
udev_dep = dependency('udev', required : false)
if udev_dep.found()
  udev_rules_dir = udev_dep.get_variable(pkgconfig : 'udevdir') / 'rules.d'
else
  udev_rules_dir = get_option('prefix') / 'lib' / 'udev' / 'rules.d'
endif

install_data(
  '60-synaptics-00b7.rules',
  install_dir : udev_rules_dir,
)
