#include "ticket_system.h"



// Creates and initializes an empty queue.
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    if (!q) {
        perror("Failed to allocate memory for queue");
        exit(EXIT_FAILURE);
    }
    q->front = q->rear = NULL;
    return q;
}

// Adds a ticket to the end of the queue.
void enqueue(Queue* q, Ticket ticket) {
    Node* newNode = createNode(ticket);
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

// Removes and returns the ticket from the front of the queue.
Node* dequeue(Queue* q) {
    if (q->front == NULL) {
        return NULL;
    }
    Node* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    return temp;
}

// Displays all tickets in the queue.
void displayQueue(Queue* q, const char* queueName) {
    Node* temp = q->front;
    printf("--- %s ---\n", queueName);
    if (temp == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    while (temp != NULL) {
        printf("  Ticket ID: %d, Passenger: %s\n", temp->ticket.ticketId, temp->ticket.passengerName);
        temp = temp->next;
    }
    printf("-------------------\n");
}


// --- Linked List Operations ---

// Creates a new node for the linked list.
Node* createNode(Ticket ticket) {
    Node* newNode = (Node*)malloc(sizeof(Node));
     if (!newNode) {
        perror("Failed to allocate memory for node");
        exit(EXIT_FAILURE);
    }
    newNode->ticket = ticket;
    newNode->next = NULL;
    return newNode;
}

// Inserts a new ticket into the sorted linked list of confirmed reservations.
void insertNode(Node** head, Ticket ticket) {
    Node* newNode = createNode(ticket);
    Node *current = *head, *prev = NULL;

    // Find position to insert to keep the list sorted by ticketId
    while (current != NULL && current->ticket.ticketId < ticket.ticketId) {
        prev = current;
        current = current->next;
    }

    if (prev == NULL) { // Insert at the beginning
        newNode->next = *head;
        *head = newNode;
    } else { // Insert in the middle or at the end
        prev->next = newNode;
        newNode->next = current;
    }
}


// Deletes a ticket by its ID from the confirmed list.
// Returns 1 on success, 0 if ticket not found.
int deleteNode(Node** head, int ticketId) {
    Node* temp = *head;
    Node* prev = NULL;

    if (temp != NULL && temp->ticket.ticketId == ticketId) {
        *head = temp->next;
        free(temp);
        return 1;
    }

    while (temp != NULL && temp->ticket.ticketId != ticketId) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return 0; // Not found

    prev->next = temp->next;
    free(temp);
    return 1;
}

// Displays all confirmed reservations.
void displayList(Node* head) {
    Node* temp = head;
     printf("\n========= Confirmed Reservations =========\n");
    if (temp == NULL) {
        printf("No confirmed reservations.\n");
    } else {
        while (temp != NULL) {
            printf("  Ticket ID: %d, Passenger: %s\n", temp->ticket.ticketId, temp->ticket.passengerName);
            temp = temp->next;
        }
    }
    printf("========================================\n");
}


// --- Simulation Core Logic ---

// Handles the reservation process.
void reserveTicket(Queue* reservationQueue, Node** confirmedList, Queue* waitingList, int* availableSeats) {
    Node* reservationNode = dequeue(reservationQueue);
    if (!reservationNode) {
        printf("Reservation queue is empty. No new reservations to process.\n");
        return;
    }

    if (*availableSeats > 0) {
        insertNode(confirmedList, reservationNode->ticket);
        (*availableSeats)--;
        printf("Reservation CONFIRMED for %s (Ticket #%d).\n", reservationNode->ticket.passengerName, reservationNode->ticket.ticketId);
        printf("%d seats remaining.\n", *availableSeats);
    } else {
        enqueue(waitingList, reservationNode->ticket);
        printf("Sorry, %s. No seats available. You have been added to the waiting list (Ticket #%d).\n", reservationNode->ticket.passengerName, reservationNode->ticket.ticketId);
    }
    free(reservationNode);
}

// Handles the cancellation process.
void cancelTicket(int ticketId, Node** confirmedList, int* availableSeats, Queue* waitingList, Queue* reservationQueue) {
    if (deleteNode(confirmedList, ticketId)) {
        printf("Ticket #%d has been successfully CANCELED.\n", ticketId);
        (*availableSeats)++;
        printf("%d seats now available.\n", *availableSeats);

        // Check waiting list and book for the first person
        if (waitingList->front != NULL) {
            printf("Processing waiting list...\n");
            Node* waitingNode = dequeue(waitingList);
            if(waitingNode){
                 // We need to create a temporary reservation queue to process this one person
                Queue* tempReservationQueue = createQueue();
                enqueue(tempReservationQueue, waitingNode->ticket);
                reserveTicket(tempReservationQueue, confirmedList, waitingList, availableSeats);
                free(waitingNode);
                free(tempReservationQueue);
            }
        }
    } else {
        printf("Cancellation FAILED: Ticket #%d not found in confirmed reservations.\n", ticketId);
    }
}
