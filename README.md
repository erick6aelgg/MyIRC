***Proyecto 1: Internet Relay Chat***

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

    ./server "puerto"

**Cliente**

Esta escrito en C#.
Se necesita descargar e instalar "SDK-dotnet" para su uso.

Se creará un ejecutable en (directorio)/client tras usar el siguiente comando:
    
    meson compile -C (directorio)

Se puede generar en '/executables' utilizando:

    meson compile -C (directorio) client_exe
