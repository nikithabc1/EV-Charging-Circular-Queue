#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 6
#define VEHICLE_ID_LEN 16

typedef struct {
    char (*items)[VEHICLE_ID_LEN];
    int front;
    int rear;
    int count;
    int capacity;
} CircularQueue;

void initQueue(CircularQueue *q, int capacity) {
    q->items = malloc((size_t)capacity * sizeof(*q->items));
    if (q->items == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    q->front = -1;
    q->rear = -1;
    q->count = 0;
    q->capacity = capacity;
}

/* Double capacity and copy elements in FIFO order. */
void resizeQueue(CircularQueue *q) {
    int newCapacity = q->capacity * 2;
    char (*newItems)[VEHICLE_ID_LEN] =
        malloc((size_t)newCapacity * sizeof(*newItems));

    if (newItems == NULL) {
        fprintf(stderr, "Memory allocation failed while resizing.\n");
        free(q->items);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < q->count; i++) {
        int oldIndex = (q->front + i) % q->capacity;
        strcpy(newItems[i], q->items[oldIndex]);
    }

    free(q->items);
    q->items = newItems;
    q->capacity = newCapacity;

    if (q->count == 0) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = 0;
        q->rear = q->count - 1;
    }

    printf("Queue resized: capacity is now %d\n", q->capacity);
}

void enqueue(CircularQueue *q, const char *vehicle) {
    if (q->count == q->capacity) {
        resizeQueue(q);
    }

    if (q->count == 0) {
        q->front = 0;
        q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % q->capacity;
    }

    snprintf(q->items[q->rear], VEHICLE_ID_LEN, "%s", vehicle);
    q->count++;

    printf("Arrived: %-3s | front = %d, rear = %d, count = %d\n",
           vehicle, q->front, q->rear, q->count);
}

void dequeue(CircularQueue *q) {
    if (q->count == 0) {
        printf("Queue is empty; no vehicle can depart.\n");
        return;
    }

    printf("Departed: %-3s", q->items[q->front]);

    if (q->count == 1) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % q->capacity;
    }

    q->count--;
    printf(" | front = %d, rear = %d, count = %d\n",
           q->front, q->rear, q->count);
}

void displayQueue(const CircularQueue *q) {
    printf("\nVehicles currently waiting (FIFO): ");
    if (q->count == 0) {
        printf("none");
    } else {
        for (int i = 0; i < q->count; i++) {
            int index = (q->front + i) % q->capacity;
            printf("%s ", q->items[index]);
        }
    }
    printf("\nCapacity = %d, front = %d, rear = %d\n",
           q->capacity, q->front, q->rear);
}

void freeQueue(CircularQueue *q) {
    free(q->items);
    q->items = NULL;
}

int main(void) {
    CircularQueue q;
    char vehicle[VEHICLE_ID_LEN];

    initQueue(&q, INITIAL_CAPACITY);

    printf("EV CHARGING STATION - DYNAMIC CIRCULAR QUEUE\n");
    printf("Initial capacity: %d\n\n", INITIAL_CAPACITY);

    printf("---- 8 vehicle arrivals ----\n");
    for (int i = 1; i <= 8; i++) {
        snprintf(vehicle, sizeof(vehicle), "V%d", i);
        enqueue(&q, vehicle);
    }

    printf("\n---- 5 vehicle departures ----\n");
    for (int i = 0; i < 5; i++) {
        dequeue(&q);
    }

    displayQueue(&q);
    freeQueue(&q);
    return 0;
}
