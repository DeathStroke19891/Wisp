project(
  'wisp',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3'],
)

cc = meson.get_compiler('c')
# System dependency
libedit_dep = dependency('libedit')
m_dep = cc.find_library('m')

# All sources including mpc
sources = [
  'src/main.c',
  'src/mpc.c',
  'src/types.c',
  'src/eval.c',
  'src/ops.c',
]

exe = executable(
  'wisp',
  sources,
  dependencies : [libedit_dep, m_dep],
  install : true,
)

test('basic', exe)
