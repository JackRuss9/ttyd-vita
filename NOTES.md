# Notas del port

## Base
- Paper Cut 0.7.1 (`54e4352`), variante "headless" (sin dibujar) como primer paso. Cada región es un programa distinto.
- Se compila con clang (los RELs van enlazados y usan `#pragma clang section`) sobre las cabeceras de VitaSDK; enlaza su GCC.
- Sin PIC (`vita-elf-create` no admite relocalizaciones GOT) y con TLS emulado (`-femulated-tls`).
- `pthread_create` va envuelto: sin tamaño de pila la Vita da 32 KB.
- `-Wl,-u,pthread_cancel`: sin ese símbolo libstdc++ cree que el programa no tiene hilos y `std::thread` lanza una excepción (prueba 1 en consola).

## Memoria
- Programa: 16 MB de código, 8 de datos y 34 de bss. Memoria del juego: 64 MB. Montón: 256 MB (necesita ATTRIBUTE2=12).

## Direcciones
- Los guiones distinguen punteros de variables por el valor: un puntero por encima de 0xEFE82080 (-270000000) se toma por variable.
  En la Vita todo queda por debajo. En Linux de 32 bits hay que limitar las direcciones: `setarch i386 -3`.

## Probado en PC (disco europeo en .ciso)
- 32 bits con ese límite: todos los mapas de la tabla del juego, 300 fotogramas cada uno, sin fallos. Los que no arrancan
  (`rsh_02`, `rsh_05_b/c`, `rsh_06_b/c`, `tik_09/10/14`, los escenarios `stg_*`) no son mapas del juego: con 64 bits tampoco.
- Un tercio de los mapas con `-fsanitize=alignment`: ninguna lectura de 4 bytes desalineada.

## Siguiente
1. Tiempo de procesador por fotograma en consola (lo dice la pantalla de la prueba 1).
2. Imagen: Paper Cut usa Aurora, como tww-vita; su renderizador GXM es `patches/aurora-gxm.patch` allí.
3. Sonido, mando, guardado, ajustes.
