Proyecto 1: Internet Relay Chat

Para instalar el servidor se utiliza:
    
    meson setup builddir
    meson compile -C builddir
    meson install -C builddir
    
Se ejecuta con

    ./server "puerto"
