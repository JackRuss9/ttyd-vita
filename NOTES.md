# Notas del port

## Base
- Paper Cut 0.7.1 (`54e4352`), variante "headless" (sin dibujar) como primer paso. Cada región es un programa distinto.
- Se compila con clang (los RELs van enlazados y usan `#pragma clang section`) sobre las cabeceras de VitaSDK; enlaza su GCC.
- Sin PIC (`vita-elf-create` no admite relocalizaciones GOT) y con TLS emulado (`-femulated-tls`).
- `pthread_create` va envuelto: sin tamaño de pila la Vita da 32 KB.
- `-Wl,-u,pthread_cancel`: sin ese símbolo libstdc++ cree que el programa no tiene hilos y `std::thread` lanza una excepción (prueba 1 en consola).

## Memoria
- Programa: 16 MB de código, 8 de datos y 34 de bss. Memoria del juego: 64 MB. Montón: 160 MB (necesita ATTRIBUTE2=12).

## Direcciones
- Los guiones distinguen punteros de variables por el valor: un puntero por encima de 0xEFE82080 (-270000000) se toma por variable.
  En la Vita todo queda por debajo. En Linux de 32 bits hay que limitar las direcciones: `setarch i386 -3`.

## Probado en PC (disco europeo en .ciso)
- 32 bits con ese límite: todos los mapas de la tabla del juego, 300 fotogramas cada uno, sin fallos. Los que no arrancan
  (`rsh_02`, `rsh_05_b/c`, `rsh_06_b/c`, `tik_09/10/14`, los escenarios `stg_*`) no son mapas del juego: con 64 bits tampoco.
- Un tercio de los mapas con `-fsanitize=alignment`: ninguna lectura de 4 bytes desalineada.

## Consola
- Prueba 2 (sin dibujar): 60 fotogramas por segundo; procesador por fotograma 1,6 ms en los logos, 10-15 ms en las escenas de la
  demo (picos de 25), 2,5 ms en el título; montón de 92 MB.

## Imagen
- Plataforma "headless" de Paper Cut + el renderizador de tww-vita (Aurora de mh3-wii con `aurora-gxm.patch` de allí y
  `patches/aurora-ttyd.patch` de aquí). `TTYD_GX_AURORA_DIR` es su carpeta `aurora-main`, `TTYD_GX_AURORA_BUILD` la de su
  compilación (los pasos de `scripts/build.sh` de tww-vita) y `TTYD_VITASHARK` la de vitaShaRK. Solo se usan sus cabeceras de GX.
- El puente está en `vita/gx`. Los VI* de Aurora se renombran (`gx-glue.cmake`): solo sirven para el tamaño de la imagen.
- `GXSetZScaleOffset` de Aurora dejaba toda la profundidad en un valor: no se veía ningún mapa. Corregido como en el SDK.
- Prueba 3 en consola: todo en negro. La Vita enseña el propio EFB y la copia a pantalla lo limpia; Wind Waker copia al empezar
  el fotograma y este juego al acabar. La copia se hace ahora al empezar el siguiente (`portGxCopyNow`). En PC, lo mismo que
  enseña la Vita: `TTYD_SHOW_EFB=1` (con `TTYD_COPY_AT_END=1` sale negro, como en la prueba 3).
- La imagen mide 608 de los 640 del EFB: al presentar se recorta.
- En PC, `vita/cmake/gx-pc.cmake` enlaza el mismo renderizador con OpenGL ES: `TTYD_GX_SHOTS=N` guarda uno de cada N fotogramas.
- `GXPeekARGB` da siempre blanco; los arreglos de dibujo que Paper Cut solo activa con `TTYD_BACKEND_AURORA` no están.

## Prueba 4 en consola (4:3, 100 % de resolución, 22 minutos de juego)
- 50-60 fps en la introducción y el título, 20 en casa de Mario, 6-12 en el puerto de Rogueport y en las escenas con mapa.
- Se cerró al abrir el mapa del menú: memoria de vídeo agotada (810 texturas).
- Los shaders de vértices tardan de 4 a 17 s en compilarse: la VPK lleva los que ya se compilaron en consola (`vita/shader-bank`).

## Cambios de la prueba 5
- Un mapa manda de 2.000 a 8.000 listas de unos 5 vértices por fotograma. Las de una malla están seguidas en el fichero: van como
  una (`vita/gx/gx_mesh.c`) y en la Vita la malla se queda en memoria de la gráfica (formas preparadas de tww-vita, modo 3).
- La caja de lo dibujado se calcula de verdad y en el hilo del juego (`gx_bbox.c`): antes daba la pantalla entera y cada efecto de
  papel copiaba la pantalla. Las esperas que solo la rodeaban sobran (`portBoxSync`).
- Al cambiar de mapa se olvidan las texturas; más sitio para las que no caben (24 + 32 MB). `GXInvalidateTexAll` cada fotograma
  hacía releer todas las texturas: ahora se miran 512 bytes de cada una.
- Hilos como en Wind Waker: juego en el núcleo 0, lectura de GX en el 1, envío a la gráfica y sonido en el 2. El modo "FULL" no vale:
  el juego reutiliza los datos en cuanto acaba el fotograma.
- Sonido: `vita/src/vita_audio.c`, puerto BGM a 32 kHz.
- 16:9: `widescreen_aurora.c` de Paper Cut, con `GXSetProjectionScaleX` añadido al renderizador.

## Prueba 5 en consola
- 45-50 fps en casa de Mario, 22-26 en el puerto de Rogueport (6-12 antes), 37-41 en el combate. Sin sonido. Se cerró tras el combate.
- Sin sonido: Paper Cut sin ventana usa una "mezcla nula" (`salPcSetNullMix`) si no escribe un WAV.
- Cierre: los 400 X-Nauts se dibujan con copias del EFB hechas antes del combate. `forget_static_textures` tiraba las copias de más de
  1.800 fotogramas, y `GXInitTexObjData` contaba cada llamada como textura nueva: cientos por fotograma (557.879 en la escena, en el PC).

## Cambios de la prueba 6
- `GXCopyTex` deja una marca en la memoria de destino: la copia se conserva mientras la marca siga ahí. La clave de una textura es su
  memoria y su contenido, no el objeto (653 texturas en la misma escena).
- `trimTextures`: con más de 38 MB de texturas se sueltan las que no se usan. La reserva en memoria principal es hasta 12 MB y no es fatal.
- Trozos pequeños de memoria de la gráfica en bloques comunes de 1 MB (`MappedMemory`).
- Menús (`vita_menu.c`); solo se escriben la partida, `settings.txt`, `cheats.txt`, los registros y los shaders (`file_pc.c`).
- `vita_times.c`: reparto del tiempo del hilo del juego en el registro. "loudest" en el registro: 0 es silencio.

## Prueba 6 en consola
- Prólogo completo, con sonido, sin cierres ni falta de memoria. 60 fps en logos y título, 37-40 en casa de Mario, 21 en el puerto, 15 en
  la plaza (gor_01), 22 en gor_02, 21-31 en las alcantarillas.
- Hilo del juego en gor_01: 67 ms (lógica 14, dibujado 36, esperas). Renderizador: 36 ms en el otro núcleo.

## Cambios de la prueba 7
- `PSVECDistance` y compañía imitaban con software la suma-multiplicación de la GameCube (el Cortex-A9 no la tiene): `vita_math.c`.
  Con las colisiones sin raíz cuadrada, la mitad de muestras de procesador del juego en gor_01 (ARM en qemu, sin gráficos).
- Las piezas del mapa fuera de cámara no se dibujan (`partOutOfView`, 15-30 % menos en gor_01 y gor_02; misma imagen en 14 mapas).
- Reloj del juego por fotogramas (`os_pc.c gameClock`): los personajes enviados a un sitio "llegan" a 20 ms de paseo; a menos de 50 fps
  se pasaban y volvían sin fin.
- FRAME SKIP: hasta 1 fotograma sin dibujar cuando va retrasado (`undrawn_pc.c`). CMPR comprimidas y texturas sin rebuscar.
- Copias del EFB: si la marca no está al usarla, esa memoria ya es de otra textura (posible causa de los "5" en la pared).
- Tarjeta de capítulo: espejo en cuatro cuadros con borde sujeto (`eff_itemget.c`). Mar del título: el fondo se ensancha en 16:9.
- Registro: muestreo de los hilos del juego y del renderizador (`vita_times.c`).

## Prueba 7 en consola
- 33 fps en el puerto (21), 60 en combate (39), 49 en casa de Mario (39), 19 en la plaza (15), 29 en gor_02 (22). FRAME SKIP enseña menos
  fotogramas: apagado por defecto.
- Texturas cambiadas (dígitos, bufanda de Crump, telón; y los "5" de la prueba 6): las asociaciones guardadas entre fotogramas iban por la
  dirección de la textura, que otra hereda al borrarse.

## Cambios de la prueba 8
- Cada textura tiene su número (`TextureRef::serial`), y las asociaciones van por él.
- El libro del principio en 16:9: la hoja que se pasa se copiaba con la escala de la cámara 3D (`portTexCopySrcGame`).
- PARALLEL DRAWING: `set_gx_thread(2)`; la espera al fotograma anterior pasa de su final a después de dibujar el siguiente y antes de su
  lógica (`portGxSettle`, `main.c`, `DEMOInit.c`). Lo que se escribe al dibujar: anillo de vértices de 32.768 (`animdrv.c`) y
  `sysWaitDrawSync` en los hechizos que escriben sus vértices. Solo existe en la Vita: no se puede probar en el PC.
- Sin los avisos de Paper Cut sobre menús que aquí no hay.

## Cambios de la prueba 9
- El juego no llama a `GXEnd` (en la GameCube está vacío) y el dibujo nativo de tww-vita empieza ahí: ningún personaje, letra ni icono
  pasaba por él. Ahora el último vértice cierra el dibujo (`aurora_ttyd_auto_end`, GXVert.cpp): 297 de 310 en gor_01. NATIVE DRAWS.
- Personajes: los abanicos de una pieza van en un solo mensaje con los vértices ya leídos (`GXTtydFans*`, `animFansNative`). Los 13 que
  quedan por el camino normal: motivo 2 (texturas en otro orden).
- Mapa: los formatos y listas de vértices solo se ponen si cambian (`mapSetPolygonVtxDescOnce`, `aurora_ttyd_vtx_epoch`), y las texturas de
  los materiales sin lista guardan su objeto y su sitio (`mapTexNameKept`, `mapTexObjKept`). MATERIAL REUSE.
- `gx_arrays_pc.c`: lo que es cada puntero se recuerda por trozos de 64 KB (antes, hasta 200 comparaciones, 2.000 veces por fotograma).
  Niebla igual a la anterior: registros guardados. Sin preparar la textura para compañeros de Paper Mario 64 si no hay ninguno.
- El PC dibuja también por el camino nativo (`TTYD_PC_N2D` en `b-gl-compat.h`, `draw_native_2d` en gl.cpp): misma imagen que por GX salvo
  píxeles sueltos de borde en 7 mapas, un combate y la multitud de X-Nauts. Con MATERIAL REUSE, idéntica en 5 mapas.

## Cambios de la prueba 10
- Colisiones (`hitdrv.c`): 130 rayos por fotograma contra 155 superficies y 4.600 triángulos en gor_02. Las esferas de las superficies van
  juntas en una tabla y se miran de cuatro en cuatro (NEON), y las de los triángulos de cada superficie igual. Comparado con el código
  original en más de 200.000 rayos de 7 mapas: mismos resultados bit a bit. Un tercio de las muestras de procesador (ARM en qemu).
  FAST COLLISIONS.
- Al arrancar ya no se fabrican los modelos de "Play as", los compañeros de Luigi ni los trajes de Paper Cut: aquí no hay menú que los use.
- Prueba 7, registro: la espera a la gráfica es de 0,3-0,5 ms en todas las zonas; el hilo del renderizador, de 5 a 31 ms.

## Cambios de la prueba 11
- Perfil del hilo del juego sin gráficos en x64 (muestras con pila cada 1 ms). Los extras de Paper Cut sin menú aquí eran un 12 %:
  `portLean()` (`gx_arrays_pc.c`) los salta (segundo jugador, personajes de otros juegos, online, ventanas). `portUiKitFrame` copiaba
  dos listas de 140 KB cada fotograma, vacías. SKIP UNUSED PC EXTRAS.
- Personajes: luz, colores, niebla, TEV y formatos solo al cambiar entre piezas de la misma pose (`animMaterialSame`); la matriz de cada
  articulación con los términos escritos (una multiplicación en vez de siete) y los senos guardados: 20 millones de nodos, 0 diferencias.
- Mapa: las piezas por nombre se recuerdan, también las que no existen (`mapGetMapObj`); esquinas en una función; la cámara se mira una vez.
- Todo junto: 36 % más fotogramas del hilo del juego en el mismo tiempo (x64, gor_01, sin gráficos). Imagen idéntica en 4 mapas y en 4.800
  fotogramas de prólogo, combate y multitud (con y sin los cambios que tienen interruptor).
- Orden del código: las 1.650 funciones que más se ejecutan (perfil de clang en el PC, 9 mapas y un combate) van juntas, 616 KB de 22 MB
  (`vita/cmake/ttyd.x`, el guion de ld con la lista). Compilar con ese perfil (`-fprofile-instr-use`) se probó y se descartó: en ARM (qemu)
  las colisiones salían casi el doble de caras y lo demás igual.
- Colisiones: 16 esferas por paso, no 4 (traer un resultado de NEON a la CPU cuesta unos 20 ciclos). 800.000 rayos en ARM, 0 diferencias.

## Prueba 11 en consola
Mediana de fps / ms de procesador del juego / ms del hilo del renderizador: gor_01 18/54,6/54,1; gor_02 28/34/34; gor_00 30/31/30; tik_00 30/32/30;
tik_04 35/27/25; tik_05 35/27/29; nok_00 34/29/24; hei_01 41; hei_13 42; tik_01 49; hei_00 51; gor_10 51. Espera a la gráfica: 0,2-1,1 ms.
- En Villa Viciosa manda el renderizador: cada pieza de personaje le costaba unos 70 us (283 piezas en la plaza).
- Las caídas a 8-20 fps (avión, tubo, entrar en combate): `portPaperBox` de Paper Cut, que mide el contorno de la captura dibujándola por
  programa: 36 ms por captura, hasta 3 por fotograma.
- hei_00, gor_10, tik_15: `smartAlloc` espera a que todo lo enviado esté dibujado, una vez por fotograma, al pedir memoria para una copia.

## Cambios de la prueba 12
- `vita_fast_model` (command_processor.cpp): las piezas de personaje reutilizan luz, colores, mezcla y textura mientras no cambie el estado del
  que dependen (`s_tevGen`, `s_chanGen`, `s_rasterGen`). Vértices en el orden del procesador. FAST CHARACTERS; contador "quick".
- `planDraw` (animdrv.c): el recorrido de articulaciones de cada pose se guarda mientras no se mueva, y no se dibujan las piezas que quedan fuera
  de la imagen (23 % en la plaza, 72 % en hei_00). Mismo interruptor; contadores "walks" y "outside".
- `portPaperBox`: se recuerdan las 16 últimas figuras, cada textura con su contorno ya medido y solo se miran los extremos: 800 us a 1-200 us (x64),
  mismas cajas que el original en más de 4.000 capturas.
- `smartAllocCopy` (memory.c): la memoria en la que solo escribe una copia de la imagen no espera. COPIES WITHOUT WAITING.
- Título en 16:9: el cielo y la hierba siguen en espejo, y a la altura de los personajes la franja libre del borde, ensanchada.
- Registro: `portGxSettle` y `animPoseMain` aparte, y `marioStDisp` por función de dibujo (`scripts/disp_names.py`).
- Imagen con y sin cada cambio: idéntica en 12 mapas y en el prólogo con combate (37 capturas cada vez).
- `ttyd.x`: hueco de 8 KB tras el código; sin él vita-elf-create fallaba según el tamaño.
- Lógica y dibujo a la vez: no. El dibujo lee poses, cámara, mapa y efectos que la lógica cambia, y las NPC se animan mientras se dibujan.

## Prueba 12 en consola
Mediana de fps (antes): gor_01 29 (18); gor_02 47 (28); gor_00 34 (30); tik_00-04 57 (30-49); nok_00 46 (34). Con la plaza llena, 20-25: juego 32 ms
sin la espera, renderizador 37 ms. Del renderizador: piezas de personaje 12,6 ms (417 mensajes, 5.000 vértices), registros XF 5,2, reparto 5,5,
mapa unos 9,5. Del juego: poses 11,4 (3,7 son objetos: `animPoseDraw` no pasaba por la marca), mapa unos 10,5.
A partir de aquí se trabaja sobre el puerto y la plaza (gor_00-gor_02).

## Cambios de la prueba 13
- MODEL PARTS (`partDraw` en animdrv.c, `GXTtydPartBegin`, `vita_model_part`): cada pieza de personaje es un solo mensaje con su matriz, su
  textura, sus esquinas una vez cada una y sus triángulos (topología guardada por fichero). No pasa por los registros de GX. En el renderizador,
  matriz, luz y proyección de cuatro en cuatro (NEON; 300.000 vértices en ARM con qemu: mismos colores que la versión escalar).
- MAP BATCHES (`batches*` en mapdrv.c, `aurora_ttyd_merge_shapes`): las piezas opacas del mapa que llevan un segundo quietas y comparten todo se
  dibujan juntas, con sus vértices ya en el espacio del mundo. Las que se tapan en el mismo plano (pintadas en una pared) se buscan al cargar la
  sala y van por niveles, para conservar cuál se ve. Si una se mueve o se oculta, el grupo se deshace y se rehace un segundo después.
  gor_01: 550 de 877 piezas en 62 grupos (comprobación en el PC pieza a pieza: el mapa sale igual en 9 salas y en el prólogo con combate; los vértices unidos solo se dibujan en la consola).
- Producto de matrices por vectores (`vita/gx/gx_mtx.c`); la niebla de los personajes ya no se prepara en cada pieza.
- Lección del poder estelar: el rectángulo iluminado sigue a la barra y al público en 16:9.
- Pista de Stylish (Paper Cut): crece y mengua despacio; antes parpadeaba cada dos fotogramas, 53 seguidos en Tattle.
- Tácticas: solo las opciones del juego (`tactics_extras` a 0).

## Prueba 13 en consola
Sin errores ni cierres en el registro. Mediana de fps: gor_01 29 (igual), gor_02 44, gor_00 36. Con la plaza llena el juego baja de 32 a 27 ms y el
renderizador de 37 a 31, pero el fotograma sigue al renderizador. Lo que quedaba dentro:
- Sombras: unas 21 por fotograma, cada una 3 pasadas de 3 o 4 listas = 240 dibujos por GX con el blending cambiado cada vez.
- Cofres y bloque de guardar: piezas sin textura, que MODEL PARTS no admitía; unos 600 cuadriláteros por fotograma en gor_00 y gor_01.
- Dos de cada tres escrituras de registros XF repetían el valor.
- gor_00 en el prólogo: 400 soldados y 400 sombras, cada uno una lista. gor_02 en la escena de la estrella de cristal (4-17 fps): 3.200 dibujos
  de effStarStoneDisp_1/2; sin tocar todavía.

## Cambios de la prueba 14
- SOMBRAS JUNTAS (`cylinderShadowsTogether` en shadowdrv.c): las que no se tocan en pantalla hacen las tres pasadas a la vez; las que se tocan, por
  rondas. PC: 844 listas a 595 en gor_01, imagen idéntica. `TTYD_NO_SHADOW_BATCHES`.
- MULTITUDES JUNTAS (`extDraw`, `extDrawShadow`, `extDrawColored`): un mensaje por textura y nada de lo que queda fuera. 1.228 listas a 428 en el
  prólogo; menos de 90 píxeles sueltos de diferencia. `TTYD_NO_CROWD_BATCHES`.
- MODEL PARTS admite piezas sin textura, dibujos vacíos y color iluminado con alfa sin iluminar. Una textura que falta un fotograma ya no saca al
  personaje del camino rápido. `[parts]` en el registro dice quién no va entero y por qué.
- Filtro de registros XF y del índice de matriz en el hilo del juego (`fifo::write_xf`); se olvida en cada fotograma y con listas que los escriban.

## Prueba 14 en consola
Mediana de fps: gor_01 32 (29), gor_02 59 (44). gor_00 con los 400 soldados 14 (antes 36): el tiempo era del chip gráfico (50 ms de `task`). Todo lo
que pasaba por `fastmodel::send` usaba el programa nativo completo (dos texturas, comparación de alfa general), no el pequeño. Lo mismo pasaba en las
cortinas y en el papel que tapa la pantalla.

## Cambios de la prueba 15
- Programa pequeño (11/12) también cuando el color cambia de una esquina a otra; el completo solo si la prueba de alfa no es un intervalo. En el registro,
  "programs N whole, N small, N with a test".
- Texturas: el juego las invalida todas en cada fotograma (GXInvalidateTexAll) y se volvían a buscar y a resumir. Ahora solo si se ha escrito algo
  (DCFlushRange, lecturas del disco y de la ARAM) o una de cada 256 veces. El grupo de texturas de cada pieza se conserva entre fotogramas.
- Telón (OFF_d_maku, 756 tiras) como una sola pieza; antes unos 1.500 cuadriláteros por fotograma.
- `mapReCalcMatrix` solo si algo se ha movido; lecturas adelantadas en las listas del mapa; planes de personaje sin recorrer los 64.
- Sombra de la valla de gor_02: la rampa de 16 bits de shadowdrv.c se escribía con los bytes al revés, y la copia Z16 perdía el byte bajo.
- Título en 4:3 con negro a los lados. Trucos nuevos: 100 puntos por combate, ataque, guardia y superguardia automáticos.

## Prueba 15 en consola

Cortinas y puerto con mucha gente, mucho mejor; trucos, bien. gor_01 (la plaza), 30-40 fps (mediana 37). El programa de la
sombra de la valla (TexCopyConv Z16) se compiló en plena escena: 2,2 s, una sola vez. Con la plaza sin mapa en pantalla el
juego iba a 62 fps: dibujar el mapa cuesta unos 10 ms al juego y 12 al hilo de GX, y casi todo es repetir lo mismo.
Pendiente: los libros del estudio de Frankly (en escenas) y el suelo del teatro (combates con Frankly) destellan a veces. En
PC no sale: 2200 fotogramas de esa escena y su combate son iguales con y sin dibujo nativo, y ninguno se aparta de sus vecinos.

## Cambios de la prueba 16

- Dibujos del mapa recordados (mapdrv.c, REMEMBERED PARTS; command_processor.cpp, REMEMBERED DRAWS): cada parte tiene una
  firma con todo lo que toma del juego menos la cámara y su sitio; si no cambia, el procesador ya guarda su dibujo (programa,
  texturas, constantes) y se le pide con una matriz. Se rehace una vez cada 512. `$TTYD_NO_REMEMBER`, menú "REMEMBERED MAP
  DRAWS", registro "map draws remembered".
- En PC se guardan también los vértices, así que se dibuja de verdad desde lo recordado; `$TTYD_REMEMBER_CHECK` compara en su
  lugar lo guardado con lo que manda el juego en cada fotograma.
- Los nodos de grupo, sin nada que dibujar, ya no preparan material ni matrices.

## Prueba 16 en consola

gor_01, mediana 44 (antes 37); la sombra de la valla, bien. Los libros destellan mucho menos y el suelo del teatro ya no: las dos
cosas son mapa que ahora se dibuja desde lo recordado, así que el fallo está en cómo se mandaba cada fotograma (sin localizar).
Menús a 30 fps con el hilo de GX parado: winDisp, 14-26 ms. El barco al girar, 15-27 fps.

## Cambios de la prueba 17

- Menús: portCharPackChosen (nombres de personaje en los textos) intentaba abrir un archivo que no existe por cada texto, porque
  en Vita nunca se leen los paquetes de personajes. También en la pantalla de partidas (loadDraw, 16 ms).
- Copias que cambian de tamaño (GXFrameBuffer.cpp): un personaje hecho papel (el barco al girar) se copia cada fotograma con otro
  tamaño, y cada uno creaba textura y destino nuevos (unos 25 ms). Ahora van por pasos de 64 y se reaprovechan.
- Dibujos macizos (command_processor.cpp SOLID DRAWS, `$TTYD_NO_SOLID`, menú): el telón se dibujaba con prueba de alfa aunque su
  textura no tiene transparencias, y la GPU pintaba todos sus pliegues y la sala de detrás.
- Mapa: solo se recalculan las partes que se mueven y lo que cuelga de ellas (sMoved); más nombres recordados en mapGetMapObj.
- El marcador, guardado fuera de la pantalla, ya no se dibuja (1 ms).
- Trucos: star_pieces, auto_stylish, no_enemy_escape (Dayzees y Bandits: sus escape_event), always_escape (respeta los combates sin huida).
- Shaders de consola al día (338 programas, con el de la sombra de la valla).

## Prueba 17 en consola

Puerto a 60 estables, menús a 60, trucos (stylish, 999 star pieces) bien. gor_01, mediana 48. Barco llegando y girando, 45; telón, 45.

## Cambios de la prueba 18

- Error de las pruebas 16 y 17: los dibujos recordados no dejaban puestos el descarte de caras ni la niebla, y hay efectos (el polvo al
  caer) que no los ponen y dependen de lo que hubiera antes: a veces no se veían. rememberLeave (mapdrv.c). Encontrado
  comparando todos los fotogramas de gor_00 (5657) con y sin recordar: ahora, ninguna diferencia.
- Telón: disp_maku esperaba en cada fotograma a que se dibujara todo (sysWaitDrawSync); aquí no hace falta.
- Personajes: cada parte se manda con las posiciones y normales tal cual y el hilo de GX saca sus esquinas (GXTtydPartArrays,
  `$TTYD_NO_PART_ARRAYS`). No van por dirección: la lógica del fotograma siguiente las cambia con el hilo aún leyendo.
- Mapa: una firma corta por dibujo (rememberQuick; la entera cada 16), marcas de los materiales que cambian las animaciones, y
  los lotes se repasan enteros solo si algo se movió.
- Salpicaduras (effWaterDamage, las cinco del barco): un dibujo por efecto, no uno por gota. `$TTYD_NO_DROPS`.
- Medidas en PC, 38 salas (historia 405): lo que más pesa tras gor_01 es gor_03, gor_02, tou_01, usu_00, usu_01, tou_03, tou_02 y nok_01.

## Prueba 18 en consola

gor_01, mediana 50. Menús y puerto a 60. Subida de nivel, 20-33 (effConfettiDisp, 22-37 ms). Telón de batalla, unos 50.
Los lomos de los libros del estudio pierden su capa algún fotograma suelto.

## Cambios de la prueba 19

- Confeti de la subida de nivel: un dibujo por cada 64 trozos, con el color en las esquinas (`$TTYD_NO_CONFETTI`). Los demás
  efectos de Paper Mario 64 mandan sus esquinas por valor y se juntan (`$TTYD_NO_DIRECT_EFFECTS`).
- Personajes (KEPT PARTS, animdrv.c y command_processor.cpp): en gor_01 son unas 280 partes de 7 esquinas de media, y el 96 %
  tiene las mismas que el fotograma anterior. El renderizador las guarda y el juego manda número y matriz. Mismas operaciones y
  en el mismo orden que el camino largo: con las dos matrices en una, las profundidades cambian en el último bit y las capas de
  papel se pelean. 92 % de las partes en PC. `$TTYD_NO_KEPT_PARTS`.
- Las partes por arrays de la prueba 18 no se usaban nunca (las formas dicen no tener normales): arreglado.
- Libros: hipótesis, no reproducida. La capa y la base son coplanarias y pueden dibujarse por caminos distintos (malla unida o
  matriz propia). Lo que va encima se acerca un 0,04 % por nivel (`$TTYD_NO_MAP_LIFT`).
- Capturas de papel (tuberías, avión, barco): la caja se medía por píxeles en cada fotograma; se guarda por pose.
  `$TTYD_NO_PAPER_KEEP`.
- La pantalla que se rompe en tik_05 (1140 trozos) y las Estrellas Cristal (34 listas): juntas.
- Sombras: quien está quieto reutiliza el suelo del fotograma anterior (se mira de nuevo cada 4).
- Revisión de lo de PC: sin accesos a ficheros por fotograma en plaza, menú, estudio y batalla; quitados los ganchos de extras
  de Paper Cut y las lecturas de variables de entorno repetidas.
- Truco `always_bingo`. Registro: qué hacían los fotogramas que tardan más de 17,8 ms ("late frames").

## Prueba 19 en consola
- Subida de nivel mejor, aún con bajadas; la plaza llega a ratos a 60; el agua del puerto parpadea; un libro del estudio cambia de color tras un corte de cámara; cierre en tik_19 (primer cofre negro).

## Cambios de la prueba 20
- **Cierre**: los modelos sin textura (MOBJ_BlackTreasureBox) no tienen paleta y `keepOf` (animdrv.c) la leía.
- **Libro del estudio (y probablemente el agua)**: en la Vita, un dibujo del mapa con el mismo material que el anterior reutiliza sus texturas (`sameMaterial`), pero el tamaño de la textura para las coordenadas sale de `g_gxState.textures`, y `vita_model_texture` dejaba ahí la del último personaje. Ahora sube la generación de texturas. El PC no tiene ese atajo: allí no se ve.
- **Plaza**: las partes guardadas de los personajes buscaban su textura otra vez en cada fotograma (9 de cada 10 muestras de ese trabajo). Se reutiliza su grupo.
- **Subida de nivel**: el confeti va en mensajes de hasta 1024 esquinas (`GXTtydPartBegin`); vértices directos sencillos con cambio de bytes solo.
- **Lotes del mapa**: las parejas de piezas distinguen «en el mismo plano» de «justo delante», cuentan el lado visible y las piezas iguales; se miran en cada fotograma con cámara nueva; las que cambian de orden una y otra vez salen de los lotes. Lo que un grupo pinta después de una capa transparente va en su turno (`batchesLate`: carteles sobre pintadas).
- Para PC: `TTYD_DEPTH_NOISE` (profundidad con ruido, como el redondeo de la Vita) y `TTYD_REMEMBER_SOME=n`.

## Prueba 20 en consola
- Mar y libros bien, plaza mejor (54-57). Puerto con la multitud: de 60 a ~50. Parón fijo en la intro cuando se va el cartero. Sin probar el cofre negro.

## Cambios de la prueba 21
- **Puerto**: el confeti usaba el hueco 62 de las partes, el de la multitud (extdrv.c). El renderer lo rechazaba (3.9: un color pasa de blanco) y con él a la multitud para el resto de la partida. Ahora tiene hueco propio (61) y manda sus dos colores en cada esquina (bandera 32 de `GXTtydPartFlags`).
- **Parón de la intro**: los logros de Paper Cut decían su lista (unas 180 líneas) a los pocos segundos de cargar la partida, y cada línea era una escritura en la tarjeta en el hilo del juego: 1,1 s. Los logros no hacen nada en la Vita (ni página ni fichero): fuera.
- **Registro**: las líneas se guardan en memoria y las escribe un hilo propio diez veces por segundo (vita_main.c). En un cierre se pueden perder las de la última décima.
- **Lotes del mapa**: rehacerlos (65-94 ms en los cortes de cámara) ya no olvida las piezas guardadas, y las iguales se buscan por una marca.

## Prueba 21 en consola
- Puerto con la multitud a 60, tik_19 (primer cofre negro) sin cierre, hasta tik_05 en la historia 17. Bajadas sueltas a 47-55 con el renderer parado en `task`.

## Cambios de la prueba 22
- **El ritmo del juego** (vi_pc.c): iba a 60,000 Hz y la pantalla de la Vita va a 59,94. Los 17 us de cada fotograma se acumulaban («render thread» sube de 2 a 16 ms en el registro) hasta llenar la cola de la pantalla; desde ahí `portGxSettle`, `portGxFrameBegin` y `GXDrawDone` esperaban hasta un fotograma entero. Ahora usa la frecuencia de la pantalla y, si el renderer se para más de 0,9 ms de media en 16 fotogramas, cede 0,1 ms por fotograma durante 90.

## Prueba 22 en consola
- Hasta gon_00 (historia 34), casi todo a 60. Sin música en el título y la selección de partida en una partida; en otra posterior, sí. En el registro la mezcla lleva la música con su volumen (los picos son los del PC): se pierde a la salida.
- Plaza a 42-45: los lotes del mapa se quedaban a cero para el resto de la sala al llegar a 32 rehechuras.
- Combates a 45-55 (hei_*): renderer 17-20 ms, y en los combates no había lotes.

## Cambios de la prueba 23
- **Sonido**: puerto MAIN a 48 kHz (remuestreo 3/2 en vita_audio.c) en lugar del BGM a 32, que el sistema puede callar (sospecha, sin confirmar). Si el puerto da error, el registro lo dice.
- **Lotes del mapa** (mapdrv.c): cada lote tiene su nombre y su malla. Al moverse una pieza solo se deshacen los suyos; los nuevos se hacen poco a poco (1 ms por fotograma) y entran todos a la vez. Sin límite de veces. También en los combates (`TTYD_NO_BATTLE_BATCHES` los quita).
- **Mallas del mapa**: se preparan todas al cargar la sala, no al verse por primera vez.
- **Renderer**: cada dibujo se copiaba siete veces hasta la lista (ahora dos); la caché de texturas de los personajes tiene cuatro sitios por entrada; los grupos y las mallas no se buscan en cada dibujo.
- **Texto**: el color del arcoíris solo se calcula cuando se usa. **Humo** (eff_kemutest.c) sin productos de matrices. Público sin senos de ángulos cero.
- Pendiente: hei_00 al final del capítulo 1 (dos copias de pantalla por fotograma, límite de la GPU), el enjambre de hei_10, el menú de pausa (winDisp) y la carga al empezar un combate.

## Prueba 23 en consola
- Bien en general, con música. El poder estelar del mapa (Dulce premio, `sac_genki.c`) a 21-28: unos 3200 dibujos por fotograma, 27-36 ms solo en `effStarStoneDisp_1/2`.

## Cambios de la prueba 24
- **Estrellas de cristal** (eff_starstone.c): el poder crea 35 y guarda las que no usa mil unidades por debajo del escenario, donde se dibujaban igual, con su polvo y su sombra. Ya no. Las tiras de cada una (un dibujo por tira) son una sola lista de triángulos. En PC, durante el poder: de 3316 listas a unas 200, y de unos 5140 dibujos a 2050.
- En PC la imagen es la misma salvo el orden de dos efectos a la misma distancia (el destello y la estrella que choca).

## Prueba 24 en consola
- El poder estelar pasa de 21-28 a 42-49.

## Cambios de la prueba 25 (v0.25)
- **Tablas de vértices sin tamaño** (gx_compat_aurora.c): una tabla del programa que llega como puntero se trata como los 64 KB que la siguen, y se comprueba página a página con llamadas al sistema. Solo se recordaban ocho tramos y las estrellas usan más, así que se repetía en cada una. Ahora van con su tamaño (eff_starstone.c), y los tramos se recuerdan en 32 sitios y se juntan. En PC, durante el poder: las estrellas pasan de 54 muestras a 12, con la misma imagen.

## Siguiente
1. Ver en consola lo que gana la prueba 15; después, lo que quede de `marioStDisp` y `animPoseDrawMtx`.
2. Estados guardados, imágenes de LiveArea, programas USA y JPN.
