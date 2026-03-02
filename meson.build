project(
  'wisp',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3'],
)

# System dependency
libedit_dep = dependency('libedit')

# All sources including mpc
sources = [
  'src/main.c',
  'src/mpc.c',
]

exe = executable(
  'wisp',
  sources,
  dependencies : [libedit_dep],
  install : true,
)

test('basic', exe)
