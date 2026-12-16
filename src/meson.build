websdl_lib = library('websdl',
  'version.c',
  include_directories : include_directories('../include'),
  dependencies : [sdl3],
  gnu_symbol_visibility : 'hidden',
  version : meson.project_version(),
  soversion : websdl_abi_major,
  install : true)

websdl_dep = declare_dependency(
  link_with : websdl_lib,
  include_directories : include_directories('../include'))

pkg = import('pkgconfig')
pkg.generate(websdl_lib,
  name : 'websdl',
  description : 'WebSDL: a lightweight web engine for kiosk and HMI displays',
  subdirs : [],
  requires_private : ['sdl3'])
