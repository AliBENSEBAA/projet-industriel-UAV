#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

struct Drone {
    int id;
    float x, y, z;
    float rayon;
};

int comparer(const void *a, const void *b) {
    struct Drone *d1 = (struct Drone *)a;
    struct Drone *d2 = (struct Drone *)b;
    if (d1->rayon < d2->rayon) return -1;
    if (d1->rayon > d2->rayon) return 1;
    return 0;
}

int main() {
    int n = 10000;
    float seuil = 20.0f;

    struct Drone *essaim = malloc(n * sizeof(struct Drone));
    if (essaim == NULL) {
        fprintf(stderr, "Erreur : allocation memoire impossible\n");
        return 1;
    }

    struct Drone *ptr = essaim;
    for (int i = 0; i < n; i++) {
        (ptr + i)->id = i + 1;
        (ptr + i)->x  = (float)(rand() % 5000);
        (ptr + i)->y  = (float)(rand() % 5000);
        (ptr + i)->z  = (float)(rand() % 5000);

        float dx = (ptr + i)->x;
        float dy = (ptr + i)->y;
        float dz = (ptr + i)->z;
        (ptr + i)->rayon = sqrtf(dx*dx + dy*dy + dz*dz);
    }

    qsort(essaim, n, sizeof(struct Drone), comparer);

    float dist_min = FLT_MAX;
    int drone_a = -1, drone_b = -1;

    for (int i = 0; i < n; i++) {
        struct Drone *a = (essaim + i);

        for (int j = i + 1; j < n; j++) {
            struct Drone *b = (essaim + j);

            if ((b->rayon - a->rayon) > seuil) break;

            float dx = a->x - b->x;
            float dy = a->y - b->y;
            float dz = a->z - b->z;
            float dist = sqrtf(dx*dx + dy*dy + dz*dz);

            if (dist < dist_min) {
                dist_min = dist;
                drone_a  = a->id;
                drone_b  = b->id;
            }
        }
    }

    printf("Collision imminente : Drone %d <-> Drone %d | Distance : %.2f m\n",
           drone_a, drone_b, dist_min);

    free(essaim);
    return 0;
}