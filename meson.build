#Proyecto 1: Internet Relay Chat.
project('proyecto1', 'cpp')
install_path = meson.source_root() / 'executables'

#Para el instalar las dependencias necesarias así como el ejecutable:
json_dep = dependency('nlohmann_json', version: '>=3.0.0', required: true)
server_exe = executable('server', 'src/server/main.cpp', dependencies: [json_dep], install: true, install_dir: install_path)

#Para instalar el cliente:
#Buscar el programa dotnet
dotnet = find_program('dotnet', required: true)

#Definimos algunos directorios
csproj_path = meson.source_root() / 'src/client/client.csproj'
bin_path = meson.current_build_dir()  / 'client'

#Se crea un target personalizado para el cliente
client_build = custom_target('client_build',
  output: 'client.bin',
  input: csproj_path,
  command: [dotnet, 'publish',  csproj_path, '-c', 'Release', '--self-contained', 'true', '-o', bin_path],
  build_by_default: true
)

#Se crea un target personalizado para el cliente
client_install = custom_target('client_install',
  output: 'client',
  input: csproj_path,
  command: [dotnet, 'publish',  csproj_path, '-c', 'Release', '--self-contained', 'true', '-o', install_path],
  build_by_default: false
)

alias_target('client_exe', [client_install])