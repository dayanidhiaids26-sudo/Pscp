#include <stdio.h>
#include <string.h>

#define BOOKED 1
#define MEAL 2

// Function to calculate fare recursively
float calculateFare(float fare, int tickets)
{
    if(tickets == 0)
        return 0;

    return fare + calculateFare(fare, tickets - 1);
}

// Function to display destinations
void displayDestinations()
{
    printf("\n===== DESTINATION MENU =====\n");
    printf("1. Chennai to Coimbatore - Rs. 300\n");
    printf("2. Chennai to Madurai - Rs. 250\n");
    printf("3. Chennai to Trichy    - Rs. 200\n");
}

// Function to display ticket categories
void displayTicketTypes()
{
    printf("\n===== TICKET CATEGORY =====\n");
    printf("1. General - Base Fare\n");
    printf("2. Sleeper - Base Fare + Rs. 150\n");
    printf("3. AC     - Base Fare + Rs. 400\n");
}

int main()
{
    char name[30], mealChoice, again;
    int destination, ticketType;
    int age, tickets, status;
    float baseFare, fare, total, discount, finalAmount;

    do
    {
        status = 0;

        printf("\n================================\n");
        printf(" RAILWAY TICKET RESERVATION\n");
        printf("================================\n");

        printf("Enter Passenger Name: ");
        scanf("%29s", name);

        printf("Enter Age: ");
        scanf("%d", &age);

        displayDestinations();

        printf("Select Destination: ");
        scanf("%d", &destination);

        switch(destination)
        {
            case 1: baseFare = 300; break;
            case 2: baseFare = 250; break;
            case 3: baseFare = 200; break;

            default:
                printf("Invalid destination!\n");
                continue;
        }

        displayTicketTypes();

        printf("Select Ticket Type: ");
        scanf("%d", &ticketType);

        switch(ticketType)
        {
            case 1: fare = baseFare; break;
            case 2: fare = baseFare + 150; break;
            case 3: fare = baseFare + 400; break;

            default:
                printf("Invalid ticket type!\n");
                continue;
        }

        printf("Enter Number of Tickets (1-6): ");
        scanf("%d", &tickets);

        if(tickets < 1 || tickets > 6)
        {
            printf("Invalid ticket quantity!\n");
            continue;
        }

        // Recursive fare calculation
        total = calculateFare(fare, tickets);

        // Discount calculation
        if(age < 12)
            discount = total * 0.50;
        else
            discount = 0;

        finalAmount = total - discount;

        // Bitwise booking status
        status |= BOOKED;

        printf("Meal required? (Y/N): ");
        scanf(" %c", &mealChoice);

        if(mealChoice == 'Y' || mealChoice == 'y')
            status |= MEAL;

        printf("\n======= BOOKING CONFIRMATION =======\n");

        printf("Passenger Name : %s\n", name);
        printf("Passenger Age  : %d\n", age);

        if(destination == 1)
            printf("Route      : Chennai - Coimbatore\n");
        else if(destination == 2)
            printf("Route      : Chennai - Madurai\n");
        else
            printf("Route      : Chennai - Trichy\n");

        if(ticketType == 1)
            printf("Ticket Type : General\n");
        else if(ticketType == 2)
            printf("Ticket Type : Sleeper\n");
        else
            printf("Ticket Type : AC\n");

        printf("Ticket Count : %d\n", tickets);
        printf("Total Fare   : Rs. %.2f\n", total);
        printf("Discount     : Rs. %.2f\n", discount);
        printf("Final Amount : Rs. %.2f\n", finalAmount);

        if(status & BOOKED)
            printf("Booking Status : Confirmed\n");

        if(status & MEAL)
            printf("Meal Preference: Selected\n");
        else
            printf("Meal Preference: Not Selected\n");

        printf("====================================\n");

        printf("Do you want another booking? (Y/N): ");
        scanf(" %c", &again);

    } while(again == 'Y' || again == 'y');

    printf("\nThank you for using Railway Reservation System!\n");

    return 0;
}
