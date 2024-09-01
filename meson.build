#Proyecto 1: Internet Relay Chat.
project('proyecto1', 'cpp')

install_path = meson.source_root()

#Para el instalar las dependencias necesarias así como el ejecutable:
json_dep = dependency('nlohmann_json', version: '>=3.0.0', required: true)
executable('server', 'src/server/main.cpp', dependencies: [json_dep], install: true, install_dir: install_path)

#Para instalar el cliente:

'''
#Definimos algunos directorios
client_path = 'src/client/Program.cs'
client_bin_dir = 'src/client/bin/release/net7.0'
client_dll = client_bin_dir + '/Client.dll'

#Se crea un target personalizado para el cliente
client_build = custom_target('client_build',
  command: ['dotnet', 'build', client_path, '-o', client_bin_dir],
  output: 'client_build.log', build_by_default: true)

#El binario para ejecutar el cliente
#install_data(client_dll, install: true, install_dir: install_path)
'''
