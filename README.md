# notes

Una página por día con tareas y notas cortas. Escrita en Blood con `pkg/ui`.

## Abrir

```sh
blood build -o ./build/notes && ./build/notes
```

En Linux hacen falta las librerías de desarrollo de Wayland, XCB, xkbcommon, FreeType, HarfBuzz y Fontconfig, y `wgpu-native` v29 en `/usr/local`.

Para tenerla en el menú Inicio de Windows (WSL), una sola vez:

```sh
sudo cp notes.desktop /usr/share/applications/
```

## Uso

| Acción | Cómo |
|---|---|
| Agregar | escribe y pulsa Enter; `! ` al inicio la marca urgente |
| Prioridad | clic en `▲` alta, `■` normal, `▼` baja |
| Repetir | clic en `↻`: diaria, lun-vie, semanal, nunca |
| Editar | clic en el texto; Enter guarda, Esc cancela |
| Ver otros días | RePág y AvPág, o los botones `‹` `›` |
| Ir a tarea o nota | Ctrl+T, Ctrl+N |

## Datos

Todo está en `~/.local/share/notes/notes.db`, un archivo SQLite. Para respaldarlo, cierra la app y copia ese archivo.

## Código

| Archivo | Qué tiene |
|---|---|
| `model.blood` | reglas del día, sin pantalla ni disco |
| `store.blood` | SQLite |
| `app.blood` | estado de la ventana y reacciones |
| `view.blood`, `look.blood` | dibujo, colores y textos |
| `main.blood` | arranque de escritorio |

`blood check && blood test && blood lint` antes de cada cambio.
