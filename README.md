# Brainiac

Una página por día con tareas y notas cortas. Escrita en Blood con `pkg/ui`.

## Abrir

```sh
blood build -o ./build/brainiac && ./build/brainiac
```

En Linux hacen falta las librerías de desarrollo de Wayland, XCB, xkbcommon, FreeType, HarfBuzz y Fontconfig, y `wgpu-native` v29 en `/usr/local`.

Para tenerla en el menú Inicio de Windows (WSL), una sola vez:

```sh
sed "s|^Exec=.*|Exec=$PWD/build/brainiac|" brainiac.desktop | sudo tee /usr/share/applications/brainiac.desktop
```

## Uso

| Acción | Cómo |
|---|---|
| Agregar | escribe y pulsa Enter; `! ` al inicio la marca urgente |
| Completar | clic en la casilla; otro clic la desmarca |
| Prioridad | clic en `▲` alta, `■` normal, `▼` baja |
| Repetir | clic en `↻`: diaria, lun-vie, semanal, nunca |
| Editar | clic en el texto; Enter guarda, Esc cancela |
| Ver otros días | RePág y AvPág, o los botones `‹` `›` |
| Ir a tarea o nota | Ctrl+T, Ctrl+N |

Al completar o cambiar la prioridad, la lista se reordena 1,5 segundos después del último clic.

## Datos

Todo está en `~/.local/share/brainiac/notes.db`, un archivo SQLite. Para respaldarlo, cierra la app y copia ese archivo.

## Código

| Archivo | Qué tiene |
|---|---|
| `model.blood` | reglas del día, sin pantalla ni disco |
| `store.blood` | SQLite |
| `app.blood` | estado de la ventana y reacciones |
| `view.blood`, `look.blood` | dibujo, colores y textos |
| `main.blood` | arranque de escritorio |
| `display.blood` | usa X11 para que la ventana tenga barra de título |
| `keyboard.blood`, `x11_keyboard.c` | corrige el teclado en WSL para que AltGr escriba ñ, ¿, € |

`blood check && blood test && blood lint` antes de cada cambio.

## Licencia

[MIT](LICENSE)
