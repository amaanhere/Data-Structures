#include <stdio.h>
#include "ticket_system.h"

#define TOTAL_SEATS 5

void printMenu() {
    printf("\n--- Ticket Reservation System ---\n");
    printf("1. Reserve a Ticket\n");
    printf("2. Cancel a Ticket\n");
    printf("3. Display Confirmed Reservations\n");
    printf("4. Display Waiting List\n");
    printf("5. Exit\n");
    printf("---------------------------------\n");
    printf("Enter your choice: ");
}

int main() {
    Queue* reservationQueue = createQueue();
    Queue* waitingList = createQueue();
    Node* confirmedList = NULL;

    int availableSeats = TOTAL_SEATS;
    int nextTicketId = 1;
    int choice;

    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            // Clear the input buffer
            while (getchar() != '\n');
            choice = 0; // Reset choice to avoid infinite loop
            continue;
        }


        switch (choice) {
            case 1: {
                Ticket newTicket;
                newTicket.ticketId = nextTicketId++;
                printf("Enter passenger name: ");
                // Clear the input buffer before reading the name
                while (getchar() != '\n'); 
                fgets(newTicket.passengerName, sizeof(newTicket.passengerName), stdin);
                // Remove trailing newline character from fgets
                newTicket.passengerName[strcspn(newTicket.passengerName, "\n")] = 0;

                // Add to reservation queue and process it
                enqueue(reservationQueue, newTicket);
                printf("\nProcessing reservation for %s...\n", newTicket.passengerName);
                reserveTicket(reservationQueue, &confirmedList, waitingList, &availableSeats);
                break;
            }
            case 2: {
                int ticketToCancel;
                printf("Enter Ticket ID to cancel: ");
                 if (scanf("%d", &ticketToCancel) != 1) {
                    printf("Invalid input. Please enter a valid Ticket ID.\n");
                    while (getchar() != '\n'); // Clear buffer
                    break;
                }
                printf("\nProcessing cancellation for ticket #%d...\n", ticketToCancel);
                cancelTicket(ticketToCancel, &confirmedList, &availableSeats, waitingList, reservationQueue);
                break;
            }
            case 3:
                displayList(confirmedList);
                break;
            case 4:
                displayQueue(waitingList, "Waiting List");
                break;
            case 5:
                printf("Exiting system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
    
    // Free allocated memory
    free(reservationQueue);
    free(waitingList);
    // Code to free the linked list nodes would go here
    Node *current = confirmedList, *next;
    while(current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    return 0;
}
