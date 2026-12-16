project('websdl', 'c',
  version : '0.0.1',
  license : 'MIT',
  meson_version : '>= 1.1.0',
  default_options : ['c_std=c17', 'warning_level=3', 'buildtype=debugoptimized'])

# The public ABI major version of libwebsdl (and of Native Binding plugins).
websdl_abi_major = 0

sdl3 = dependency('sdl3', version : '>= 3.2.0')

if get_option('library')
  subdir('include')
  subdir('src')
else
  websdl_dep = dependency('websdl', version : meson.project_version())
endif

if get_option('launcher')
  subdir('launcher')
endif
