#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h> // Para sleep() en segundos

// Variable compartida entre los 3 hilos
int variable_compartida = 0;

// Mutex para proteger variable_compartida
pthread_mutex_t mutex;

// Semáforos para el orden A -> C -> B -> C
sem_t semAC; // A avisa a C
sem_t semCB; // C avisa a B
sem_t semBC; // B avisa a C

// Hilo A: Desarrollado por Integrante 1 (Mario Sanchez)
void* HiloA(void* arg) {
    printf("[Hilo A - Dev: Mario Sanchez] Paso 1: Iniciando...\n");
    sleep(1);

    // Escribir la cifra 1 en la variable compartida
    pthread_mutex_lock(&mutex);
    variable_compartida = 25;
    printf("[Hilo A - Dev: Mario Sanchez] Paso 1: variable_compartida = %d\n", variable_compartida);
    pthread_mutex_unlock(&mutex);

    printf("[Hilo A - Dev: Mario Sanchez] Paso 1: Liberando Hilo C.\n");

    // Incrementar semáforo semAC (V / Signal)
    sem_post(&semAC);
    pthread_exit(NULL);
}

// Hilo B: Desarrollado por Integrante 2
void* HiloB(void* arg) {
    // TODO: esperar a C, asignar nuevo valor y avisar a C
    pthread_exit(NULL);
}

// Hilo C: Desarrollado por Integrante 3
void* HiloC(void* arg) {
    // TODO parte 1: esperar a A, guardar cifra 1, limpiar variable y avisar a B
    // TODO parte 2: esperar a B, leer cifra 2, sumar e imprimir
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    pthread_t hA, hB, hC;

    // Inicializar mutex y semáforos (todos en 0)
    pthread_mutex_init(&mutex, NULL);
    sem_init(&semAC, 0, 0);
    sem_init(&semCB, 0, 0);
    sem_init(&semBC, 0, 0);

    printf("=== TALLER 1: INTERCAMBIO Y SUMA SINCRONIZADA ===\n\n");

    // Se crean en desorden para probar que el orden lo ponen los semaforos
    pthread_create(&hC, NULL, HiloC, NULL);
    pthread_create(&hB, NULL, HiloB, NULL);
    pthread_create(&hA, NULL, HiloA, NULL);

    pthread_join(hA, NULL);
    pthread_join(hB, NULL);
    pthread_join(hC, NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&semAC);
    sem_destroy(&semCB);
    sem_destroy(&semBC);

    printf("\n=== FIN DE LA EJECUCION ===\n");
    return 0;
}
