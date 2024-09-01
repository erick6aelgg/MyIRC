project('proyecto1', 'cpp')

json_dep = dependency('nlohmann_json', version: '>=3.0.0', required: true)

executable('server', 'src/server/main.cpp', dependencies: [json_dep], install: true, install_dir: meson.source_root())
