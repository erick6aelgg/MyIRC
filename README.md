***Proyecto 1: Internet Relay Chat***

Se utiliza meson como sistema de construcción, aquí un enlace que te ayudará a descargar e instalarlo

    https://mesonbuild.com/Getting-meson.html

Para compilar e instalar ambos programas necesitamos los siguientes dos comandos

    meson setup (directorio)
    meson compile -C (directorio)
 
 Por lo general se usa 'builddir' como directorio
 
**Servidor**

Esta escrito en C++.

Para instalar el servidor se utiliza:
    
    meson install -C (directorio)
    
El servidor se guardará en el directorio '/executables'.
Se ejecuta con:

    ./server "Dirección Ip" "puerto"

**Cliente**

Esta escrito en C#.
Se necesita descargar e instalar "SDK-dotnet" para su uso.
Aquí puedes encontrar información para su instalación.
    
    https://learn.microsoft.com/es-es/dotnet/core/install/linux

Se creará un ejecutable en (directorio)/client tras usar el siguiente comando:
    
    meson compile -C (directorio)

Se puede generar en '/executables' utilizando:

    meson compile -C (directorio) client_exe

Se ejecuta con:

    ./client "Dirección Ip" "puerto"