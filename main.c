/*
 Main file of the Car store listing project.
 It controls the program menu and calls the required functions.
 it also handles command line argumensts and file operations.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "car.h"
#include "operations.h"
#include "file.h"

int main(int argc, char *argv[])
{
    Car *cars = NULL;
    int count = 0;
    int choice;

    const char *filename = "cars.txt";

    // Load saved cars when the program starts
    loadCars(&cars, &count, filename);

    // Handle command-line arguments
    if (argc > 1)
    {
        if (strcmp(argv[1], "list") == 0)
        {
            displayAllCars(cars, count);
        }
        else if (strcmp(argv[1], "count") == 0)
        {
            showCarCount(count);
        }
        else if (strcmp(argv[1], "add") == 0)
        {
            addCar(&cars, &count);
            saveCars(cars, count, filename);
        }
        else
        {
            printf("Unknown command!\n");
            printf("Available commands: list, count, add\n");
        }

        free(cars);
        return 0;
    }

    // Main menu
    do
    {
        printf("\n========== CAR STORE LISTINGS ==========\n");
        printf("1. Add a car\n");
        printf("2. Display all cars\n");
        printf("3. Search cars\n");
        printf("4. Filter cars\n");
        printf("5. Edit a car\n");
        printf("6. Delete a car\n");
        printf("7. Sort cars\n");
        printf("8. Show total number of cars\n");
        printf("9. Save cars\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                addCar(&cars, &count);
                saveCars(cars, count, filename);
                break;

            case 2:
                displayAllCars(cars, count);
                break;

            case 3:
                searchCars(cars, count);
                break;

            case 4:
                filterCars(cars, count);
                break;

            case 5:
                editCar(cars, count);
                saveCars(cars, count, filename);
                break;

            case 6:
                deleteCar(&cars, &count);
                saveCars(cars, count, filename);
                break;

            case 7:
                sortCars(cars, count);
                saveCars(cars, count, filename);
                break;

            case 8:
                showCarCount(count);
                break;

            case 9:
                saveCars(cars, count, filename);
                break;

            case 0:
                saveCars(cars, count, filename);
                printf("Exiting the program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    // Release dynamically allocated memory
    free(cars);

    return 0;
}
