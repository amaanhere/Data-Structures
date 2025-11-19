#ifndef TICKET_SYSTEM_H
#define TICKET_SYSTEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Represents a single ticket
typedef struct Ticket {
    int ticketId;
    char passengerName[50];
} Ticket;

// Node for the linked list and queue
typedef struct Node {
    Ticket ticket;
    struct Node* next;
} Node;

// Queue structure for managing reservation and cancellation requests
typedef struct Queue {
    Node *front, *rear;
} Queue;

// Function prototypes

// Queue operations
Queue* createQueue();
void enqueue(Queue* q, Ticket ticket);
Node* dequeue(Queue* q);
void displayQueue(Queue* q, const char* queueName);

// Linked List operations (for confirmed reservations)
Node* createNode(Ticket ticket);
void insertNode(Node** head, Ticket ticket);
int deleteNode(Node** head, int ticketId);
void displayList(Node* head);

// Simulation functions
void reserveTicket(Queue* reservationQueue, Node** confirmedList, Queue* waitingList, int* availableSeats);
void cancelTicket(int ticketId, Node** confirmedList, int* availableSeats, Queue* waitingList, Queue* reservationQueue);

#endif // TICKET_SYSTEM_H


