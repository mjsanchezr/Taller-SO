# Taller-SO

Taller 1 de Sistemas Operativos (UCAB): Procesos e Hilos. Creación y Sincronización.

- `lanzar_procesos.bat`: parte 1, abre 3 bloc de notas, los lista, espera 5 segundos y los cierra.
- `sync_posix.c`: ejemplo del profesor (actividad 2.1).
- `taller1_so.c`: actividad 2.2, orden A -> C -> B -> C con semáforos y mutex.

## Compilar

```
gcc taller1_so.c -o taller1_so.exe -lmingw32 -mconsole -pthread
.\taller1_so.exe
```
