project('rtod', ['c', 'cpp'],
  version : '0.1',
  default_options : ['warning_level=3',
                     'cpp_std=c++2a'])

srcs=[
  'src/tigr.c',
  'src/v4.cpp',
  'rtod.cpp',
  'src/sphere.cpp',
  'src/hit.cpp'
  ]

deps = [
  dependency('threads'),
  dependency('X11'),
  dependency('GL'),
  dependency('openmp')
  ]

exe = executable('rtod', srcs, dependencies : deps,
  install : true, cpp_args: ['-mavx', '-fopenmp'])

test('render', exe, args : ['--headless', '-s', '1', '-o', 'test-render.png'], timeout : 300)
